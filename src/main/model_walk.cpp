/* C versions of the three hand-written walkers over a model tree (hdp_walk.s, hdp_walk2.s, hdp_walk3.s).
 * They behave like the assembly, but are not part of the build that matches: only NON_MATCHING
 * compiles them. They need neither the GTE nor the tables of node handlers (hdpInitKindTable...), and
 * keep their stack in a local array instead of the scratchpad and the buffer that follows it.
 *
 *   func_80169BB8  finds what the corners of a car are inside of
 *   func_8016AE78  finds what a point is inside of
 *   func_8016DC60  lists the models to draw, with their matrices
 *   hdpWalkCar     the same for one car alone (func_8016EB48)
 */
#include "model_walk.h"
#include "engine_font.h"
#include "engine_hdp.h"
#include "engine_render.h"
#ifdef PLATFORM_PC
#include "rt_tween.h"
extern "C" void *psx_memcpy(void *, const void *, unsigned int);
extern "C" void *psx_memset(void *, int, unsigned int);
#define DRAWN(m) drawn /* the turn of the picture being made, which m is on the PS1 */
#else
#define DRAWN(m) m
#endif

#ifdef NON_MATCHING
extern "C"
{

#ifdef PLATFORM_PC
/* what the node being walked has of these (WalkEntry) */
static struct WalkSide *walkSide;
static float walkPlace[3], walkRadius;
static s32 walkPlaced;
static s32 walkWorld; /* the level, not a car or another object: a car can have a split too */
static s32 walkOther; /* REC_OTHER_SIDE for the model being added, or 0 */
#endif

static inline void push(WalkStack *st, WalkNode *node, Vec3 *pos, u32 tag)
{
    if (st->n < WALK_DEPTH)
    {
        st->e[st->n].node = node;
        st->e[st->n].pos = *pos;
        st->e[st->n].tag = tag;
#ifdef PLATFORM_PC
        st->e[st->n].part[0] = rt_tween_part[0];
        st->e[st->n].part[1] = rt_tween_part[1];
        st->e[st->n].part[2] = rt_tween_part[2];
        st->e[st->n].side = walkSide;
        st->e[st->n].place[0] = walkPlace[0];
        st->e[st->n].place[1] = walkPlace[1];
        st->e[st->n].place[2] = walkPlace[2];
        st->e[st->n].radius = walkRadius;
        st->e[st->n].placed = walkPlaced;
#endif
        st->n++;
    }
}

static inline void pushAll(WalkStack *st, WalkNode **child, s32 n, Vec3 *pos, u32 tag)
{
    s32 i;

    for (i = 0; i < n; i++)
    {
        push(st, child[i], pos, tag);
    }
}

/* one row of a matrix times a vector split in two, like libgte's ApplyMatrixLV */
static inline s32 turnRow(s16 *r, Vec3 *hi, Vec3 *lo)
{
    return ((u32)(r[0] * (s16)hi->vx + r[1] * (s16)hi->vy + r[2] * (s16)hi->vz) << 3) +
        ((r[0] * lo->vx + r[1] * lo->vy + r[2] * lo->vz) >> 12);
}

static inline void split(s32 v, s32 *hi, s32 *lo)
{
    if (v < 0)
    {
        *hi = -(-v >> 15);
        *lo = -(-v & 0x7FFF);
    }
    else
    {
        *hi = v >> 15;
        *lo = v & 0x7FFF;
    }
}

/* out = m * in (they can be the same) */
static void turn(s16 (*m)[3], Vec3 *in, Vec3 *out)
{
    Vec3 hi, lo;

    split(in->vx, &hi.vx, &lo.vx);
    split(in->vy, &hi.vy, &lo.vy);
    split(in->vz, &hi.vz, &lo.vz);
    out->vx = turnRow(m[0], &hi, &lo);
    out->vy = turnRow(m[1], &hi, &lo);
    out->vz = turnRow(m[2], &hi, &lo);
}

static inline void shiftUp(Vec3 *v, s32 n)
{
    v->vx <<= n;
    v->vy <<= n;
    v->vz <<= n;
}

static inline void shiftDown(Vec3 *v, s32 n)
{
    v->vx >>= n;
    v->vy >>= n;
    v->vz >>= n;
}

static inline void sub(Vec3 *a, Vec3 *b, Vec3 *out)
{
    out->vx = a->vx - b->vx;
    out->vy = a->vy - b->vy;
    out->vz = a->vz - b->vz;
}

static inline void add(Vec3 *a, Vec3 *b, Vec3 *out)
{
    out->vx = a->vx + b->vx;
    out->vy = a->vy + b->vy;
    out->vz = a->vz + b->vz;
}

/* squared length; only the low half of each component counts, as in the GTE's registers */
static inline u32 squareLen(Vec3 *v)
{
    return (s16)v->vx * (s16)v->vx + (u32)((s16)v->vy * (s16)v->vy) + (u32)((s16)v->vz * (s16)v->vz);
}

/* is the point in front of the first n faces? dist: how far from each, when it is wanted */
static s32 insideHull(HullBlock *b, s32 n, Vec3 *pos, s32 *dist)
{
    s32 i = 0;

    for (;; b++)
    {
        Vec3 d;
        s32 k;

        turn(b->m, pos, &d);
        add(&d, &b->d, &d);
        for (k = 0; k < 3; k++)
        {
            s32 v = k == 0 ? d.vx : k == 1 ? d.vy
                                           : d.vz;

            if (v <= 0)
            {
                return 0;
            }
            if (dist != 0)
            {
                dist[i] = v;
            }
            if (++i >= n)
            {
                return 1;
            }
        }
    }
}

/* the side of a split that the point is on: `in` when it is inside any of the hulls */
static WalkNode *splitSide(NodeSplit *node, Vec3 *pos)
{
    s32 n = NODE_COUNT(node->head);
    HullSet *h = node->hulls;

    do
    {
        if (insideHull(h->block, h->n, pos, 0))
        {
            return node->in;
        }
        h = (HullSet *)((u8 *)h->block + h->size);
    } while (--n > 0);
    return node->out;
}

#ifdef PLATFORM_PC
static s32 insideSplit(NodeSplit *node, Vec3 *pos)
{
    s32 n = NODE_COUNT(node->head);
    HullSet *h = node->hulls;

    do
    {
        if (insideHull(h->block, h->n, pos, 0))
        {
            return 1;
        }
        h = (HullSet *)((u8 *)h->block + h->size);
    } while (--n > 0);
    return 0;
}
#endif

/* push the detail that suits a distance */
static inline void pushDetail(WalkStack *st, NodeDetail *node, u32 dist, Vec3 *pos, u32 tag)
{
    s32 n = NODE_COUNT(node->head);
    s32 i;

    for (i = 0; i < n; i++)
    {
        if (dist >= node->band[i].min && dist < node->band[i].max)
        {
            push(st, node->band[i].child, pos, tag);
            break;
        }
    }
}

/* ---- first walker: a car's corners ---- */

/* out = m transposed * v */
static inline void turnBack(MATRIX *m, SVECTOR *v, Vec3 *out)
{
    out->vx = (m->m[0][0] * v->vx + m->m[1][0] * v->vy + m->m[2][0] * v->vz) >> 12;
    out->vy = (m->m[0][1] * v->vx + m->m[1][1] * v->vy + m->m[2][1] * v->vz) >> 12;
    out->vz = (m->m[0][2] * v->vx + m->m[1][2] * v->vy + m->m[2][2] * v->vz) >> 12;
}

/* take an offset into the space of the node with this tag */
static void intoNode(Vec3 *v, u32 tag)
{
    s32 n = TAG_TOP(tag);
    s32 i, s;

    for (i = 0; i < n; i++)
    {
        turn(WALK1->turns[i], v, v);
    }
    s = TAG_SHIFT(tag) - WALK1->shift;
    if (s < 0)
    {
        shiftDown(v, -s);
    }
    else if (s > 0)
    {
        shiftUp(v, s);
    }
}

/* the corners against a solid hull: which face each came through, and how deep it is */
static void hullTestCorners(NodeHull *node, Vec3 *pos, u32 tag)
{
    s32 i;

    for (i = 0; i < WALK1->count; i++)
    {
        HdpPoint *hit = &WALK1->hits[i];
        s32 total = NODE_COUNT(node->head);
        /* how far inside each face it is: before moving, then now. In this order: when no face is
         * left to choose the original reads the word before `now` */
        struct
        {
            s32 before[12];
            s32 now[12];
        } d;
        Vec3 corner, at, v;
        s16 *row;
        s32 face, n, k, s, depth;

        if (hit->hit != 0)
        {
            continue;
        }
        turnBack(&WALK1->car->mat, &WALK1->pts[i], &v);
        add(&v, &WALK1->car->pos, &corner);
        intoNode(&v, tag);
        add(&v, pos, &at);
        if (!insideHull(node->block, total, &at, d.now))
        {
            continue;
        }

        face = node->face;
        if (face < 0)
        {
            s32 min = 0x7FFF0000;
            Vec3 old;

            turnBack(WALK1->oldMat, &WALK1->pts[i], &old);
            add(&old, WALK1->oldPos, &old);
            sub(&old, &corner, &old);
            intoNode(&old, tag);
            add(&old, &at, &old);
            n = 0;
            do
            {
                HullBlock *b = &node->block[n / 3];

                turn(b->m, &old, &v);
                add(&v, &b->d, (Vec3 *)&d.before[n]);
                n += 3;
            } while (n < total);
            /* of the faces it was outside of, the nearest one now */
            for (k = 0; k < total; k++)
            {
                if (!(node->hidden & 1 << k) && d.before[k] <= 0 && d.now[k] < min)
                {
                    min = d.now[k];
                    face = k;
                }
            }
            if (face < 0)
            {
                /* it was inside already: the face it was nearest to */
                for (k = 0; k < total; k++)
                {
                    if (!(node->hidden & 1 << k) && d.before[k] < min)
                    {
                        min = d.before[k];
                        face = k;
                    }
                }
            }
        }

        depth = face < 0 ? d.before[11] : d.now[face];
        s = TAG_SHIFT(tag) - WALK1->shift;
        if (s < 0)
        {
            depth <<= -s;
        }
        else
        {
            depth >>= s;
        }
        hit->hit = 1;
        hit->unk14 = (s32)WALK1->hitCar;
        hit->depth = depth;

        /* the face's normal, out of the matrices */
        row = node->block[0].m[0] + face / 3 * 16 + face % 3 * 3;
        v.vx = row[0];
        v.vy = row[1];
        v.vz = row[2];
        for (k = TAG_TOP(tag) - 1; k >= 0; k--)
        {
            s16(*m)[3] = WALK1->turns[k];
            Vec3 t = v;

            v.vx = (m[0][0] * t.vx + m[1][0] * t.vy + m[2][0] * t.vz) / 4096;
            v.vy = (m[0][1] * t.vx + m[1][1] * t.vy + m[2][1] * t.vz) / 4096;
            v.vz = (m[0][2] * t.vx + m[1][2] * t.vy + m[2][2] * t.vz) / 4096;
        }
        hit->nx = v.vx;
        hit->ny = v.vy;
        hit->nz = v.vz;
        if (NODE_ID(node->head) != 0)
        {
            hit->unk1C = NODE_SURFACE(node->head);
            hit->unk1E = NODE_ID(node->head);
        }
        else
        {
            hit->unk1C = TAG_SURFACE(tag);
            hit->unk1E = TAG_ID(tag);
        }
        hit->unk18 = node->kind;
    }
}

/* the tag for the children of a node: it can have a number and a surface of its own */
static inline u32 walk1Tag(u32 head, u32 tag)
{
    return NODE_ID(head) != 0 ? (tag & 0xFF00000F) | (head & 0xFFFFF0) : tag;
}

static void walkCorners(WalkNode *node, Vec3 *start, u32 tag)
{
    WalkStack st;
    Vec3 pos = *start;
    Vec3 d;

    st.n = 0;
    while (WALK1->left != 0)
    {
        u32 head = node->head;
        s32 n = NODE_COUNT(head);

        switch (NODE_KIND(head))
        {
        case NODE_GROUP:
        {
            NodeGroup *g = (NodeGroup *)node;

            if (!(g->flags & GROUP_SOLID))
            {
                break;
            }
            if (!(g->flags & GROUP_ALWAYS) && g->radius < FAR_RADIUS)
            {
                s32 dist;

                sub(&g->center, &pos, &d);
                dist = squareLen(&d);
                if (dist >= 0 && WALK1->range + g->radius * g->radius < dist)
                {
                    break;
                }
            }
            pushAll(&st, g->child, n, &pos, walk1Tag(head, tag));
            break;
        }
        case NODE_DETAIL:
            sub(&((NodeDetail *)node)->center, &pos, &d);
            shiftDown(&d, TAG_SHIFT(tag));
            pushDetail(&st, (NodeDetail *)node, squareLen(&d), &pos, tag);
            break;
        case NODE_ANIM:
            push(&st, ((NodeAnim *)node)->child[((NodeAnim *)node)->frame], &pos, walk1Tag(head, tag));
            break;
        case NODE_MOVE:
            sub(&pos, &((NodeMove *)node)->pos, &pos);
            pushAll(&st, ((NodeMove *)node)->child, n, &pos, walk1Tag(head, tag));
            break;
        case NODE_TURN:
        {
            NodeTurn *t = (NodeTurn *)node;

            sub(&pos, &t->pos, &pos);
            turn(t->m, &pos, &pos);
            WALK1->turns[TAG_TOP(tag)] = t->m;
            pushAll(&st, t->child, n, &pos, walk1Tag(head, tag + (1 << 24)));
            break;
        }
        case NODE_HULL:
            if (((NodeHull *)node)->solid)
            {
                hullTestCorners((NodeHull *)node, &pos, tag);
            }
            break;
        case NODE_SWITCH:
            push(&st, ((NodeSwitch *)node)->child[((NodeSwitch *)node)->which], &pos, walk1Tag(head, tag));
            break;
        case NODE_SPLIT:
        {
            WalkNode *side = splitSide((NodeSplit *)node, &pos);

            if (side != 0)
            {
                push(&st, side, &pos, walk1Tag(head, tag));
            }
            break;
        }
        case NODE_SCALE:
        {
            s32 shift = (u16)((NodeScale *)node)->shift;
            s32 s = TAG_SHIFT(tag) - shift;

            if (s < 0)
            {
                shiftUp(&pos, -s);
            }
            else
            {
                shiftDown(&pos, s);
            }
            pushAll(&st, ((NodeScale *)node)->child, n, &pos, (tag & ~0xF) | shift);
            break;
        }
        case NODE_GROUND:
            WALK1->nodeShift = TAG_SHIFT(tag);
            WALK1->top = TAG_TOP(tag);
            WALK1->id = TAG_ID(tag);
            WALK1->surface = TAG_SURFACE(tag);
            func_801689D4((ObjRef *)node, pos.vx, pos.vy, pos.vz);
            pushAll(&st, ((NodeGround *)node)->child, n, &pos, walk1Tag(head, tag));
            break;
        }
        if (--st.n < 0)
        {
            break;
        }
        node = st.e[st.n].node;
        pos = st.e[st.n].pos;
        tag = st.e[st.n].tag;
    }
}

/* what each corner of the car is inside of: the world, and then the other cars.
 * oldMat, oldPos: where the car was */
void func_80169BB8(Car *car, HdpPoints *hp, s32 world, s32 oldMat, s32 oldPos)
{
    WalkNode *node;
    Car *other;
    s32 radius, i;

    WALK1->car = car;
    WALK1->left = WALK1->count = car->unk48;
    WALK1->pts = &car->unk4C;
    WALK1->hits = hp->pts;
    WALK1->oldMat = (MATRIX *)oldMat;
    WALK1->oldPos = (Vec3 *)oldPos;
    WALK1->unkB0 = 0;
    WALK1->all = 0;
    WALK1->idMask = 0xFF00000F;
    WALK1->headMask = 0xFFFFF0;
    i = 0;
    do
    {
        hp->pts[i].unk14 = 0;
        hp->pts[i].unk1E = -1;
        hp->pts[i].unk1C = 0;
    } while (++i < WALK1->count);
    for (i = 0; i < 10; i++)
    {
        WALK1->unkB4[i] = 0;
    }

    node = (WalkNode *)car->obj;
    radius = 100;
    if (node != 0 && NODE_KIND(node->head) == NODE_GROUP)
    {
        radius = ((NodeGroup *)node)->radius;
    }
    WALK1->radius = radius;
    node = WALK1->world->node;
    if (world && node != 0)
    {
        s32 off = WALK1->nodeShift; /* here: the car is off the grid, skip the world */

        WALK1->hitCar = 0;
        WALK1->range = radius * radius;
        if (!off)
        {
            walkCorners(node, &car->pos, WALK1->shift);
        }
    }

    for (i = 0; i < WALK1->count; i++)
    {
        if (WALK1->all || hp->pts[i].hit == 2)
        {
            hp->pts[i].hit = 0;
            WALK1->left++;
        }
    }

    for (other = WALK1->cars; WALK1->left != 0 && other != 0; other = other->next)
    {
        WALK1->hitCar = other;
        if ((other->unkC & other->unkD) && other != car)
        {
            Vec3 pos;

            WALK1->turns[0] = other->mat.m;
            sub(&car->pos, &other->pos, &pos);
            turn(other->mat.m, &pos, &pos);
            walkCorners((WalkNode *)other->obj, &pos, 1 << 24 | WALK1->shift);
        }
    }
}

/* ---- second walker: a point ---- */

static inline u32 walk2Tag(u32 head, u32 tag)
{
    return NODE_ID(head) != 0 ? (head & 0xFFFFFF) | (tag & 0xFF000000) : tag;
}

/* is a sphere within reach? (unlike in the first walker, one too far away for 32 bits is not) */
static inline s32 inReach(Vec3 *center, s32 radius, Vec3 *pos)
{
    Vec3 d;
    s32 dist;

    if (radius >= FAR_RADIUS)
    {
        return 1;
    }
    sub(center, pos, &d);
    dist = squareLen(&d);
    return dist >= 0 && WALK2->range + radius * radius >= dist;
}

static void walkPoint(WalkNode *node, Vec3 *start, u32 tag)
{
    WalkStack st;
    Vec3 pos = *start;
    Vec3 d;

    st.n = 0;
    for (;;)
    {
        u32 head = node->head;
        s32 n = NODE_COUNT(head);

        switch (NODE_KIND(head))
        {
        case NODE_GROUP:
        {
            NodeGroup *g = (NodeGroup *)node;

            if ((g->flags & GROUP_SOLID) &&
                ((g->flags & GROUP_ALWAYS) || inReach(&g->center, g->radius, &pos)))
            {
                pushAll(&st, g->child, n, &pos, walk2Tag(head, tag));
            }
            break;
        }
        case NODE_DETAIL:
            sub(&((NodeDetail *)node)->center, &pos, &d);
            shiftDown(&d, TAG2_SHIFT(tag));
            pushDetail(&st, (NodeDetail *)node, squareLen(&d), &pos, tag);
            break;
        case NODE_ANIM:
            push(&st, ((NodeAnim *)node)->child[((NodeAnim *)node)->frame], &pos, walk2Tag(head, tag));
            break;
        case NODE_MOVE:
            sub(&pos, &((NodeMove *)node)->pos, &pos);
            pushAll(&st, ((NodeMove *)node)->child, n, &pos, walk2Tag(head, tag));
            break;
        case NODE_TURN:
        {
            NodeTurn *t = (NodeTurn *)node;

            sub(&pos, &t->pos, &pos);
            turn(t->m, &pos, &pos);
            pushAll(&st, t->child, n, &pos, walk2Tag(head, tag));
            break;
        }
        case NODE_HULL:
        {
            NodeHull *h = (NodeHull *)node;

            if (h->solid && insideHull(h->block, n, &pos, 0))
            {
                PointHit *hit = WALK2->hit;

                if (NODE_ID(head) != 0)
                {
                    tag = head;
                }
                if (h->kind != 8 && !(TAG_ID(tag) == WALK2->skipId && TAG_SURFACE(tag) == WALK2->skipSurface))
                {
                    hit->word = TAG_ID(tag) << 16 | TAG_SURFACE(tag) << 8 | 1;
                    hit->kind = h->kind;
                    return;
                }
            }
            break;
        }
        case NODE_SWITCH:
            push(&st, ((NodeSwitch *)node)->child[((NodeSwitch *)node)->which], &pos, walk2Tag(head, tag));
            break;
        case NODE_SPLIT:
        {
            WalkNode *side = splitSide((NodeSplit *)node, &pos);

            if (side != 0)
            {
                push(&st, side, &pos, walk2Tag(head, tag));
            }
            break;
        }
        case NODE_SCALE:
        {
            s32 shift = (u16)((NodeScale *)node)->shift;
            s32 s = TAG2_SHIFT(tag) - shift;

            if (s < 0)
            {
                shiftUp(&pos, -s);
            }
            else
            {
                shiftDown(&pos, s);
            }
            pushAll(&st, ((NodeScale *)node)->child, n, &pos, (tag & 0xFFFFFF) | shift << 24);
            break;
        }
        case NODE_GROUND:
            WALK2->nodePos = pos;
            func_8016A3C4((ObjRef *)node, TAG2_SHIFT(tag), TAG_ID(tag), TAG_SURFACE(tag));
            pushAll(&st, ((NodeGround *)node)->child, n, &pos, walk2Tag(head, tag));
            break;
        }
        if (--st.n < 0)
        {
            return;
        }
        node = st.e[st.n].node;
        pos = st.e[st.n].pos;
        tag = st.e[st.n].tag;
    }
}

/* what the point is inside of: the world, or one of the cars.
 * An object with this number and surface does not count (it is the one that asks) */
void func_8016AE78(s32 id, s32 surface, s32 *point)
{
    WalkNode *node = WALK2->world->node;
    PointHit *hit = WALK2->hit;
    Car *car;

    WALK2->skipId = id;
    WALK2->skipSurface = surface;
    hit->word = 0xFFFFFF00;
    hit->depth = 0;
    hit->car = 0;
    WALK2->range = 0;
    WALK2->point = *(Vec3 *)point;
    if (!WALK2->offGrid && node != 0)
    {
        walkPoint(node, &WALK2->point, WALK2->shift << 24);
    }

    WALK2->range = WALK2->carRange;
    for (car = WALK2->cars; car != 0 && hit->hit == 0; car = car->next)
    {
        s32 carId, carSurface;

        if (!(car->unkC & car->unkD))
        {
            continue;
        }
        node = (WalkNode *)car->obj;
        carId = NODE_ID(node->head);
        carSurface = NODE_SURFACE(node->head);
        if (carId == id && carSurface == surface)
        {
            continue;
        }
        if (car->unkD == 3)
        {
            Vec3 pos;

            sub(&WALK2->point, &car->pos, &pos);
            turn(car->mat.m, &pos, &pos);
            WALK2->cars = car;
            walkPoint(node, &pos, WALK2->shift << 24);
        }
        else if (inReach(&car->pos, ((NodeGroup *)node)->radius, &WALK2->point))
        {
            hit->car = car;
            hit->word = carId << 16 | carSurface << 8 | 1;
            break;
        }
    }
}

/* ---- third walker: what to draw ---- */

static inline s16 clamp16(s32 v) { return v < -0x8000 ? -0x8000 : v > 0x7FFF ? 0x7FFF
                                                                             : v; }

/* out = a * b transposed; the last element fills the word, as the GTE stores it */
static void mulTransposed(s16 (*a)[3], s16 (*b)[3], MATRIX *out)
{
    s32 i, j;

    for (i = 0; i < 3; i++)
    {
        for (j = 0; j < 3; j++)
        {
            out->m[i][j] = clamp16((a[i][0] * b[j][0] + a[i][1] * b[j][1] + a[i][2] * b[j][2]) >> 12);
        }
    }
    *(s32 *)&out->m[2][2] = out->m[2][2];
}

/* a new pair of matrices, under a parent's */
static void addMatrices(s16 (*view)[3], s16 (*light)[3], s16 (*m)[3], s32 i)
{
    MatrixPair *p = &WALK3->matrix[i];

    p->view = &WALK3->views[i];
    mulTransposed(view, m, p->view);
    p->light = &WALK3->lights[i];
    mulTransposed(light, m, p->light);
}

/* is any of a sphere in the picture? (4 wide by 3 high; the margins are of the wider side) */
static s32 inPicture(s16 (*view)[3], Vec3 *center, s32 radius)
{
    Vec3 v;
    s32 z, wide;

    turn(view, center, &v);
    z = v.vz + radius;
    if (z < 0)
    {
        return 0;
    }
    wide = z + ((u32)radius >> 2);
    return ABS(v.vx) < WIDER(wide) && ABS(v.vy) < (s32)(((u32)(wide * 3) >> 2) + ((u32)wide >> 4));
}

/* the same for an object: its margin at the top and bottom is smaller */
static s32 objectInPicture(s16 (*view)[3], Vec3 *center, s32 radius)
{
    Vec3 v;
    s32 z;

    turn(view, center, &v);
    z = v.vz + radius;
    if (z < 0)
    {
        return 0;
    }
    return ABS(v.vx) < WIDER((s32)(z + ((u32)radius >> 2))) && ABS(v.vy) < (s32)((u32)(z * 3) >> 2);
}

/* add a model to a list. What is the same as for the one before it is left out */
static s32 *addModel(s32 *rec, WalkNode *node, Vec3 *pos, u32 tag, LastModel *last, u16 *count)
{
    s32 len = 2;

    rec[0] = (s32)node;
    if (last->node != TAG3_NODE(tag))
    {
        *(Vec3 *)&rec[2] = *pos;
#ifdef PLATFORM_PC
        rtTweenAdd(rec);
#endif
        last->node = TAG3_NODE(tag);
        len = 5;
        if (last->matrix != TAG3_MATRIX(tag))
        {
            last->matrix = TAG3_MATRIX(tag);
            rec[5] = (s32)WALK3->root;
            len = 6;
        }
    }
#ifdef PLATFORM_PC
    rec[1] = (tag & 0xFFFF0000) | walkOther | (walkWorld ? REC_WORLD : 0) | len;
#else
    rec[1] = (tag & 0xFFFF0000) | len;
#endif
    (*count)++;
    return rec + len;
}

/* a new number for what is below a node that moves */
static inline u32 movedTag(u32 shift, u32 matrix)
{
    return ++WALK3->moves | TAG3_MOVED(shift, matrix);
}

#ifdef PLATFORM_PC
/* A place that has an inside is one of two trees: the one for a camera in it, or the one for a camera
 * elsewhere. Each has what the PS1 had time for, so from the outside a room looks empty until one is in it.
 * In full detail both are drawn, as what a wall hides is left out by depth. Each has a rough copy of some
 * of the other place too, so what is drawn of it is only what stands on its side, once. */
typedef struct WalkSide
{
    struct WalkSide *up; /* the one that this split is in */
    NodeSplit *split;
    s32 in;              /* which side */
    s32 both;            /* is the other side drawn too? */
    s32 camera;          /* is the camera there? */
    Vec3 pos;            /* the split's, as in WalkEntry */
    s32 shift, matrix;
} WalkSide;
#define MAX_SIDES 256
static WalkSide walkSides[MAX_SIDES];
static s32 numSides;

/* where a point is from the camera, in the level's units */
static void setPlace(Vec3 *pos, u32 tag, float *place)
{
    s16(*m)[3] = WALK3->matrix[TAG3_MATRIX(tag)].view->m;
    float unit = 1.0f / (1 << TAG3_SHIFT(tag)) / 4096;
    s32 i;

    for (i = 0; i < 3; i++)
    {
        place[i] = ((float)m[i][0] * pos->vx + (float)m[i][1] * pos->vy + (float)m[i][2] * pos->vz) * unit;
    }
}

/* how far a sphere is inside a split's hulls: 2 all of it, 1 its middle, -1 a part, -2 none */
static s32 placeInside(WalkSide *s, float *place, float radius)
{
    s16(*m)[3] = WALK3->matrix[s->matrix].view->m;
    float v[3], d[3], unit = 4096.0f * (1 << s->shift);
    s32 i, n, result = -2;
    HullSet *h = s->split->hulls;

    for (i = 0; i < 3; i++)
    {
        d[i] = place[i] / ((float)m[i][0] * m[i][0] + (float)m[i][1] * m[i][1] + (float)m[i][2] * m[i][2]);
    }
    for (i = 0; i < 3; i++)
    {
        v[i] = (m[0][i] * d[0] + m[1][i] * d[1] + m[2][i] * d[2]) * unit;
    }
    v[0] -= s->pos.vx;
    v[1] -= s->pos.vy;
    v[2] -= s->pos.vz;
    radius *= 1 << s->shift;
    for (n = NODE_COUNT(s->split->head); n > 0; n--)
    {
        float least = 1e9f;
        s32 is;

        for (i = 0; i < h->n; i++)
        {
            HullBlock *b = &h->block[i / 3];
            s16 *r = b->m[i % 3];
            float dist = (r[0] * v[0] + r[1] * v[1] + r[2] * v[2]) / 4096 + (&b->d.vx)[i % 3];

            if (dist < least)
            {
                least = dist;
            }
        }
        is = least > radius ? 2 : least > 0 ? 1 : least > -radius ? -1 : -2;
        if (is > result)
        {
            result = is;
        }
        h = (HullSet *)((u8 *)h->block + h->size);
    }
    return result;
}

/* Is something of a side to be drawn? Of the camera's own, all but what is wholly in the other place. */
static s32 onItsSide(float *place, float radius, s32 placed)
{
    WalkSide *s;

    for (s = walkSide; s != 0; s = s->up)
    {
        s32 in;

        if (!placed)
        {
            if (!s->camera)
            {
                return 0;
            }
            continue;
        }
        in = s->in ? placeInside(s, place, radius) : -placeInside(s, place, radius);
        if (s->camera ? in == -2 : in < 0)
        {
            return 0;
        }
    }
    return 1;
}

/* A floor of the place that the camera is not in can lie in the camera's: a rough one, over the one that is
 * driven on (the arches in So Cal). The camera's side has all that stands there, so such polygons are left
 * out. They are the same in every picture, so what was found is kept. */
#define EDGE 8 /* units: nearer than this to the edge is in both places */
typedef struct LeftOut
{
    void *node;
    NodeSplit *split;
    s32 in;
    float at[2][3];  /* two points of the model from the split, as the level lies */
    u32 left;        /* polygons that are drawn */
    u32 out[8];      /* the others, a bit for each */
} LeftOut;
#define LEFT_SLOTS 4096 /* a power of two */
#define LEFT_TRIES 8
static LeftOut leftOuts[LEFT_SLOTS];
static LeftOut *leftOutOf[0x10000]; /* by the record's address, as the fractions in tween.cpp */

u32 *walkLeftOut(void *rec)
{
    return leftOutOf[(u32)rec >> 2 & 0xFFFF]->out;
}

/* a point of the model at `pos`, from the split's own origin */
static void fromSplit(WalkSide *s, Vec3 *pos, SVECTOR *v, u32 tag, float *out)
{
    s16(*m)[3] = WALK3->matrix[0].view->m;
    float a[3], b[3];
    Vec3 p = *pos;
    s32 i;

    p.vx += v->vx;
    p.vy += v->vy;
    p.vz += v->vz;
    setPlace(&p, tag, a);
    setPlace(&s->pos, TAG3_MOVED(s->shift, s->matrix), b);
    for (i = 0; i < 3; i++)
    {
        out[i] = (m[0][i] * (a[0] - b[0]) + m[1][i] * (a[1] - b[1]) + m[2][i] * (a[2] - b[2])) / 4096;
    }
}

/* does all of a polygon stand in the other place than its own? */
static s32 misplaced(WalkSide *s, SVECTOR *verts, u32 *poly, Vec3 *pos, u32 tag)
{
    s32 four = poly[0] & 1;
    s32 at[4] = {four ? (s16)poly[1] : (u16)poly[1], (s32)poly[1] >> 16, (s16)poly[2], (s32)poly[2] >> 16};
    s32 clear = 0, i;

    for (i = 0; i < 3 + four; i++)
    {
        SVECTOR *v = &verts[at[i]];
        Vec3 p = *pos;
        float place[3];

        p.vx += v->vx;
        p.vy += v->vy;
        p.vz += v->vz;
        setPlace(&p, tag, place);
        if ((placeInside(s, place, 0) > 0) == s->in)
        {
            return 0;
        }
        clear |= ABS(placeInside(s, place, EDGE)) == 2;
    }
    return clear;
}

/* what is left out of a model of the other place, or 0 */
static LeftOut *findLeftOut(PolyModel *model, Vec3 *pos, u32 tag)
{
    static SVECTOR points[2] = {{0, 0, 0}, {4096, 2048, 1024}};
    WalkSide *s = 0;
    WalkSide *q;
    LeftOut *l = 0;
    float at[2][3];
    u32 h, *poly;
    s32 i, k, t;

    for (q = walkSide; q != 0; q = q->up)
    {
        if (!q->camera)
        {
            if (s != 0)
            {
                return 0; /* the camera is not in either place of this split */
            }
            s = q;
        }
    }
    if (s == 0 || !s->both)
    {
        return 0;
    }
    fromSplit(s, pos, &points[0], tag, at[0]);
    fromSplit(s, pos, &points[1], tag, at[1]);
    h = (((u32)model >> 2) * 31 + ((u32)s->split >> 2)) * 0x9E3779B1 >> 16;
    for (t = 0; t < LEFT_TRIES; t++)
    {
        LeftOut *o = &leftOuts[(h + t) & (LEFT_SLOTS - 1)];
        s32 same = o->node == model && o->split == s->split && o->in == s->in;

        for (i = 0; same && i < 3; i++)
        {
            same = ABS(o->at[0][i] - at[0][i]) < 3 && ABS(o->at[1][i] - at[1][i]) < 3;
        }
        if (same)
        {
            return o;
        }
        if (l == 0 && o->node == 0)
        {
            l = o;
        }
    }
    if (l == 0)
    {
        static u32 next;

        l = &leftOuts[(h + next++ % LEFT_TRIES) & (LEFT_SLOTS - 1)];
    }
    l->node = model;
    l->split = s->split;
    l->in = s->in;
    memcpy(l->at, at, sizeof(at));
    memset(l->out, 0, sizeof(l->out));
    l->left = model->numPolys;
    for (k = 0, poly = model->polys; k < model->numPolys && k < 256; k++, poly += PRIM_NEXT(poly[0]))
    {
        if ((!(poly[0] & 1) || PRIM_KIND(poly[0]) == KIND_QUAD) && misplaced(s, model->verts, poly, pos, tag))
        {
            l->left--;
            l->out[k >> 5] |= 1u << (k & 31);
        }
    }
    return l;
}

/* the next level has other models in the same memory */
void walkForget(void)
{
    memset(leftOuts, 0, sizeof(leftOuts));
}

/* Is its inside all that is above some height? That is no room, but a place that cannot be seen from the
 * other (the moon over Area 51) */
static s32 otherLevel(NodeSplit *s)
{
    return NODE_COUNT(s->head) <= 1 && s->hulls[0].n == 1 && s->hulls[0].block[0].m[0][2] > 4000;
}

static void pushSide(WalkStack *st, NodeSplit *split, s32 in, s32 camera, Vec3 *pos, u32 tag)
{
    WalkNode *node = in ? split->in : split->out;
    WalkSide *up = walkSide;

    if (node == 0)
    {
        return;
    }
    if (numSides < MAX_SIDES)
    {
        WalkSide *s = &walkSides[numSides++];

        s->up = up;
        s->split = split;
        s->in = in;
        s->both = (in ? split->out : split->in) != 0;
        s->camera = camera;
        s->pos = *pos;
        s->shift = TAG3_SHIFT(tag);
        s->matrix = TAG3_MATRIX(tag);
        walkSide = s;
    }
    else if (!camera)
    {
        return;
    }
    push(st, node, pos, tag);
    walkSide = up;
}

#define SEEN_SLOTS 8192
static struct
{
    u32 picture, hash;
} seenModels[SEEN_SLOTS];
static u32 seenPicture = 1, seenCount;

static s32 seenBefore(WalkNode *node, Vec3 *pos, u32 tag)
{
    const u32 *m = (const u32 *)WALK3->matrix[TAG3_MATRIX(tag)].view;
    u32 h = ((u32)((PolyModel *)node)->verts * 31 + (u32)((PolyModel *)node)->polys) * 31 + TAG3_SHIFT(tag);
    u32 i;

    h = (h ^ pos->vx) * 0x9E3779B1;
    h = (h ^ h >> 15 ^ pos->vy) * 0x85EBCA77;
    h = (h ^ h >> 13 ^ pos->vz) * 0xC2B2AE3D;
    for (i = 0; i < 5; i++)
    {
        h = (h ^ h >> 15 ^ m[i]) * 0x9E3779B1;
    }
    h ^= h >> 16;
    for (i = h; seenModels[i % SEEN_SLOTS].picture == seenPicture; i++)
    {
        if (seenModels[i % SEEN_SLOTS].hash == h)
        {
            return 1;
        }
    }
    if (seenCount < SEEN_SLOTS / 2)
    {
        seenCount++;
        seenModels[i % SEEN_SLOTS].picture = seenPicture;
        seenModels[i % SEEN_SLOTS].hash = h;
    }
    return 0;
}
#endif

static void walkDraw(DrawWalk *w)
{
#ifdef PLATFORM_PC
    walkSide = 0;
    walkPlaced = 0;
#endif
    WalkStack st;
    WalkNode *node = w->node;
    u32 tag = TAG3_MOVED(WALK3->shift, WALK3->matrices) | WALK3->moves;
    Vec3 d;

    st.n = 0;
    for (;;)
    {
        u32 head = node->head;
        s32 n = NODE_COUNT(head);

        switch (NODE_KIND(head))
        {
        case NODE_MODEL:
        case NODE_GLOW:
        {
            NodeModel *m = (NodeModel *)node;

            if (!((m->flags & 1) | WALK3->noCull))
            {
                add(&w->pos, &m->center, &d);
                if (!inPicture(WALK3->matrix[TAG3_MATRIX(tag)].view->m, &d, m->radius))
                {
                    break;
                }
            }
#ifdef PLATFORM_PC
            LeftOut *out = 0;

            walkOther = 0;
            if (walkSide != 0)
            {
                float place[3];
                WalkSide *side;
                s32 own = !(m->flags & 1);
                s32 back = ((PolyModel *)node)->otz != 0; /* the sky, or on it: each side has its own */

                if (own)
                {
                    add(&w->pos, &m->center, &d);
                    setPlace(&d, tag, place);
                }
                if (!onItsSide(own ? place : walkPlace, own ? (float)m->radius / (1 << TAG3_SHIFT(tag)) : walkRadius,
                               (own | walkPlaced) && !back) ||
                    seenBefore(node, &w->pos, tag))
                {
                    break;
                }
                if (NODE_KIND(head) == NODE_MODEL && !back)
                {
                    out = findLeftOut((PolyModel *)node, &w->pos, tag);
                    if (out != 0 && out->left == 0)
                    {
                        break;
                    }
                }
                for (side = walkSide; side != 0; side = side->up)
                {
                    if (!side->camera)
                    {
                        walkOther = REC_OTHER_SIDE;
                    }
                }
                /* above the hall in Eternal Acres: it sticks out of the hill */
                if (walkOther && own && m->radius == 928 && m->center.vx == 16949 && m->center.vy == -3981)
                {
                    break;
                }
            }
#endif
            if (NODE_KIND(head) == NODE_MODEL)
            {
                if (w->lit < WALK3->litEnd)
                {
#ifdef PLATFORM_PC
                    if (out != 0 && out->left != ((PolyModel *)node)->numPolys)
                    {
                        walkOther |= REC_PARTLY;
                        leftOutOf[(u32)w->lit >> 2 & 0xFFFF] = out;
                    }
#endif
                    w->lit = addModel(w->lit, node, &w->pos, tag, &WALK3->lastLit, &WALK3->numLit);
                }
            }
            else
            {
                if (w->glow < WALK3->glowEnd)
                {
                    w->glow = addModel(w->glow, node, &w->pos, tag, &WALK3->lastGlow, &WALK3->numGlow);
                }
            }
            break;
        }
        case NODE_GROUP:
        {
            NodeGroup *g = (NodeGroup *)node;

            if (!(g->flags & GROUP_SHOWN))
            {
                break;
            }
            if (!((g->flags & GROUP_ALWAYS) | WALK3->noCull))
            {
                add(&w->pos, &g->center, &d);
                if (!inPicture(WALK3->matrix[TAG3_MATRIX(tag)].view->m, &d, g->radius))
                {
                    break;
                }
            }
#ifdef PLATFORM_PC
            if (walkSide != 0 && !(g->flags & GROUP_ALWAYS))
            {
                add(&w->pos, &g->center, &d);
                setPlace(&d, tag, walkPlace);
                walkRadius = (float)g->radius / (1 << TAG3_SHIFT(tag));
                walkPlaced = 1;
            }
#endif
            pushAll(&st, g->child, n, &w->pos, tag);
            break;
        }
        case NODE_DETAIL:
            add(&((NodeDetail *)node)->center, &w->pos, &d);
            shiftDown(&d, TAG3_SHIFT(tag));
            pushDetail(&st, (NodeDetail *)node, WALK3->fullDetail ? 100 : squareLen(&d), &w->pos, tag);
            break;
        case NODE_FAR:
        {
            NodeFar *f = (NodeFar *)node;

            add(&f->center, &w->pos, &d);
            shiftDown(&d, TAG3_SHIFT(tag));
            if (f->dist < (s32)(WALK3->fullDetail ? 100 : squareLen(&d)))
            {
                push(&st, f->child, &w->pos, tag);
            }
            break;
        }
        case NODE_ANIM:
#ifdef PLATFORM_PC
            if (!((NodeAnim *)node)->manual && !rt_tween)
#else
            if (!((NodeAnim *)node)->manual)
#endif
            {
                animUpdateOne((Anim *)node);
            }
            push(&st, ((NodeAnim *)node)->child[((NodeAnim *)node)->frame], &w->pos, tag);
            break;
        case NODE_MOVE:
#ifdef PLATFORM_PC
            if (rt_tween_on)
            {
                rtTweenMove((NodeMove *)node, TAG3_SHIFT(tag), &w->pos);
            }
            else
#endif
            add(&w->pos, &((NodeMove *)node)->pos, &w->pos);
            tag = movedTag(TAG3_SHIFT(tag), TAG3_MATRIX(tag));
            pushAll(&st, ((NodeMove *)node)->child, n, &w->pos, tag);
            break;
        case NODE_TURN:
        {
            NodeTurn *t = (NodeTurn *)node;


#ifdef PLATFORM_PC
            s16 made[3][3];
            s16(*drawn)[3] = rt_tween_on ? made : t->m;
            Vec3 from = w->pos;
#endif
            add(&w->pos, &t->pos, &w->pos);
            turn(t->m, &w->pos, &w->pos);
#ifdef PLATFORM_PC
            if (rt_tween_on)
            {
                w->pos = from;
                rtTweenTurn(t, TAG3_SHIFT(tag), made, &w->pos);
            }
#endif
            if (WALK3->matrices < MAX_MATRICES)
            {
                MatrixPair *up = &WALK3->matrix[TAG3_MATRIX(tag)];

                addMatrices(up->view->m, up->light->m, DRAWN(t->m), ++WALK3->matrices);
            }
            tag = movedTag(TAG3_SHIFT(tag), WALK3->matrices);
            pushAll(&st, t->child, n, &w->pos, tag);
            break;
        }
        case NODE_SWITCH:
            push(&st, ((NodeSwitch *)node)->child[((NodeSwitch *)node)->which], &w->pos, tag);
            break;
        case NODE_SPLIT:
        {
            NodeSplit *s = (NodeSplit *)node;

            if (s->hulls[0].both)
            {
                push(&st, s->out, &w->pos, tag);
                push(&st, s->in, &w->pos, tag);
            }
            else
            {
                WalkNode *side;

                d.vx = -w->pos.vx;
                d.vy = -w->pos.vy;
                d.vz = -w->pos.vz;
#ifdef PLATFORM_PC
                if (WALK3->fullDetail && walkWorld && !otherLevel(s))
                {
                    s32 in = insideSplit(s, &d);

                    pushSide(&st, s, !in, 0, &w->pos, tag);
                    pushSide(&st, s, in, 1, &w->pos, tag);
                    break;
                }
#endif
                side = splitSide(s, &d);
                if (side != 0)
                {
                    push(&st, side, &w->pos, tag);
                }
            }
            break;
        }
        case NODE_SCALE:
        {
            s32 shift = ((NodeScale *)node)->shift;
            s32 s = TAG3_SHIFT(tag) - shift;

#ifdef PLATFORM_PC
            if (rt_tween_on)
            {
                rtTweenScale(-s, &w->pos);
            }
            else
#endif
            if (s < 0)
            {
                shiftUp(&w->pos, -s);
            }
            else
            {
                shiftDown(&w->pos, s);
            }
            tag = movedTag((u8)shift, TAG3_MATRIX(tag));
            pushAll(&st, ((NodeScale *)node)->child, n, &w->pos, tag);
            break;
        }
        case NODE_GROUND:
            pushAll(&st, ((NodeGround *)node)->child, n, &w->pos, tag);
            break;
        }
        if (--st.n < 0)
        {
            return;
        }
        node = st.e[st.n].node;
        w->pos = st.e[st.n].pos;
        tag = st.e[st.n].tag;
#ifdef PLATFORM_PC
        rt_tween_part[0] = st.e[st.n].part[0];
        rt_tween_part[1] = st.e[st.n].part[1];
        rt_tween_part[2] = st.e[st.n].part[2];
        walkSide = st.e[st.n].side;
        walkPlace[0] = st.e[st.n].place[0];
        walkPlace[1] = st.e[st.n].place[1];
        walkPlace[2] = st.e[st.n].place[2];
        walkRadius = st.e[st.n].radius;
        walkPlaced = st.e[st.n].placed;
#endif
    }
}

/* get ready to walk an object: its position from the camera, and its matrices. Returns whether it shows */
static s32 startObject(DrawWalk *w, Car *car)
{
    DrawView *view = WALK3->view;
    NodeGroup *g = (NodeGroup *)car->obj;
    s32 shown = 1;
    Vec3 pos;

    w->node = (WalkNode *)g;
    add(&WALK3->pos, &car->pos, &pos);
    if (NODE_KIND(g->head) == NODE_GROUP && !(g->flags & GROUP_ALWAYS))
    {
        shown = objectInPicture(view->mat.m, &pos, g->radius);
    }
    shown |= WALK3->showAll;
#ifdef PLATFORM_PC
    s16 made[3][3];
    s16(*drawn)[3] = rt_tween_on ? made : car->mat.m;

    if (rt_tween_on)
    {
        rtTweenCar(car, made, &w->pos);
    }
    if (!rt_tween)
#endif
    car->padE[0] = shown;
    if (shown)
    {
#ifdef PLATFORM_PC
        if (!rt_tween_on)
#endif
        turn(car->mat.m, &pos, &w->pos);
        if (WALK3->matrices < MAX_MATRICES)
        {
            addMatrices(view->mat.m, ((LightEnv *)car->light)->light.m, DRAWN(car->mat.m), ++WALK3->matrices);
        }
    }
    return shown;
}

static inline void startLists(DrawWalk *w)
{
    WALK3->lastLit.node = WALK3->lastLit.matrix = 0xFFFF;
    WALK3->lastGlow.node = WALK3->lastGlow.matrix = 0xFFFF;
    WALK3->numGlow = WALK3->numLit = 0;
#ifdef PLATFORM_PC
    numSides = 0;
    seenCount = 0;
    seenPicture++;
#endif
    w->lit = WALK3->lit;
    w->glow = WALK3->glow;
    WALK3->matrices = 0;
}

/* a matrix without its translation */
static inline void copyTurn(void *from, MATRIX *to)
{
    s32 i;

    for (i = 0; i < 5; i++)
    {
        ((s32 *)to)[i] = ((s32 *)from)[i];
    }
}

/* the world, the object that comes with the view, and the list of cars */
void func_8016DC60(void)
{
    DrawView *view = WALK3->view;
    DrawWalk w;
    Car *car;

    startLists(&w);
    WALK3->moves = 0;
    WALK3->pos = w.pos = view->pos;
    w.node = view->node;
    if (w.node != 0)
    {
        copyTurn(&((LightEnv *)WALK3->root->light)->light, WALK3->lights);
        WALK3->matrix[0].light = WALK3->lights;
        copyTurn(&view->mat, WALK3->views);
        WALK3->matrix[0].view = WALK3->views;
#ifdef PLATFORM_PC
        if (rt_tween_on)
        {
            rtTweenCamera(&w.pos);
        }
        walkWorld = 1;
#endif
        walkDraw(&w);
#ifdef PLATFORM_PC
        walkWorld = 0;
#endif
        if (view->car != 0)
        {
            WALK3->moves++;
            startObject(&w, view->car);
            walkDraw(&w);
        }
    }
    if (!WALK3->showAll)
    {
        WALK3->noCull = 1;
    }
    for (car = WALK3->cars; car != 0; car = car->next)
    {
        if (car->unkC != 0 && car->obj != 0)
        {
            WALK3->root = car;
            if (startObject(&w, car))
            {
                WALK3->moves++;
                walkDraw(&w);
            }
        }
    }
}

/* one car alone, where it is: the car that is being chosen */
void hdpWalkCar(Car *car)
{
    DrawWalk w;

    startLists(&w);
    w.pos = car->pos;
    w.node = (WalkNode *)car->obj;
    if (w.node != 0)
    {
        copyTurn(&car->mat, WALK3->views);
        WALK3->matrix[0].view = WALK3->views;
        walkDraw(&w);
    }
}

} /* extern "C" */
#endif
