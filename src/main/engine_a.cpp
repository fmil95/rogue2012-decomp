#include "engine_a.h"
#include "engine_font.h"
#include "engine_hit.h"
#include "engine_math.h"
#include "engine_render.h"
#include "sdk.h"

extern "C"
{

u8 D_801BC150[32] = {
    0, 16, 0, 0, 0, 0, 0, 0, 0, 16, 0, 0, 0, 0, 0, 0, 0, 16, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0};

s32 D_801C3614 = 0;
Car *D_801C3618 = 0;
DbScanRec *D_801C361C = (DbScanRec *)D_801BC2B8;
DbScanRec *D_801C3620 = (DbScanRec *)PSX_SPAD(0x1F800000);

static s32 D_801C386C;
static s32 D_801C3870;
static s32 D_801C3874;
static ClutDef D_801ECA18[15];
static ClutAnim D_801ECB48[7];
static Cs D_801ECD60[128];

void clutAnimInit(void)
{
    s32 i;

    for (i = 0; i < 7; i++)
    {
        D_801ECB48[i].active = 0;
    }
    D_801C3614 = -1;
}

void clutAnimStartSweep(s32 id, s32 sub, s32 rate)
{
    ClutDef *def;
    ClutAnim *a;

    def = clutAnimFindDef(id, sub);
    if (def != 0)
    {
        a = clutAnimFreeSlot();
        if (a != 0)
        {
            a->active = 1;
            a->tick = 0;
            a->pos = -1;
            a->rate = rate;
            a->def = def;
            a->toggle = 0;
            gpuStoreImageLine(a->cur, def->x, def->y, def->count);
            gpuStoreImageLine(a->orig, def->x, def->y, def->count);
            a->last = 8;
        }
    }
}

void func_80163A60(ClutSrc *d, u32 rate)
{
    ClutDef *a;

    if (d->hdr.kind)
    {
        printf("Expecting an object node for clut anim %d \n", d->hdr.kind);
        return;
    }
    a = clutAnimNewDef(d->hdr.type, d->hdr.unk2);
    if (a != 0)
    {
        s32 old;
        u16 clut;

        old = d->unk4;
        clut = d->prim->clut;

        a->x = (clut & 63) * 16;
        a->y = clut >> 6;
        a->count = 8;
        a->id = d->hdr.type;
        a->sub = d->hdr.unk2;
        a->type = rate;
        if ((u32)a->type < 9)
        {
            clutAnimStartSweep(a->id, a->sub, a->type);
        }
    }
}

void func_80163B54(void)
{
    s32 i;
    ClutAnim *a;

    for (i = 0, a = D_801ECB48; i < 7; i++, a++)
    {
        if (a->active)
        {
            if ((u32)a->def->type < 9)
            {
                clutAnimStepCycle(a);
                clutAnimStepCycle(a);
            }
        }
    }
}

/* palette animation types 0/3: rotate the palette by one colour, ping-ponging the two buffers */
void clutAnimStepCycle(ClutAnim *a)
{
    s32 i;

    a->tick++;
    if (a->tick > a->rate)
    {
        if (a->toggle != 0)
        {
            for (i = 0; i < a->last; i++)
            {
                a->orig[i + 1] = a->cur[i];
            }
            a->orig[0] = a->cur[a->last];
            gpuLoadImageLine(a->orig, a->def->x, a->def->y, a->def->count);
        }
        else
        {
            for (i = 0; i < a->last; i++)
            {
                a->cur[i + 1] = a->orig[i];
            }
            a->cur[0] = a->orig[a->last];
            gpuLoadImageLine(a->cur, a->def->x, a->def->y, a->def->count);
        }
        a->toggle = (a->toggle == 0);
        a->tick = 0;
    }
}

ClutDef *clutAnimNewDef(s32 id, s32 sub)
{
    s32 i;

    for (i = 0; i <= D_801C3614; i++)
    {
        if (D_801ECA18[i].id == id && D_801ECA18[i].sub == sub)
        {
            return 0;
        }
    }
    D_801C3614++;
    if (D_801C3614 < 15)
    {
        return &D_801ECA18[D_801C3614];
    }
    return 0;
}

ClutDef *clutAnimFindDef(s32 id, s32 sub)
{
    s32 i;

    for (i = 0; i <= D_801C3614; i++)
    {
        if (D_801ECA18[i].id == id && D_801ECA18[i].sub == sub)
        {
            return &D_801ECA18[i];
        }
    }
    return 0;
}

/* the first free palette animation slot */
ClutAnim *clutAnimFreeSlot(void)
{
    s32 i;

    for (i = 0; i < 7; i++)
    {
        if (D_801ECB48[i].active == 0)
        {
            return &D_801ECB48[i];
        }
    }
    return 0;
}

/* wrap three angles into [-2048, 2048) */
void mathBoundVector(VECTOR *v)
{
    while (v->vx >= 2048)
    {
        v->vx -= 4096;
    }
    while (v->vx < -2048)
    {
        v->vx += 4096;
    }
    while (v->vy >= 2048)
    {
        v->vy -= 4096;
    }
    while (v->vy < -2048)
    {
        v->vy += 4096;
    }
    while (v->vz >= 2048)
    {
        v->vz -= 4096;
    }
    while (v->vz < -2048)
    {
        v->vz += 4096;
    }
}

/* wrap three halfword angles into [-2048, 2048) */
void mathBoundSVector(SVECTOR *v)
{
    while (v->vx >= 2048)
    {
        v->vx -= 4096;
    }
    while (v->vx < -2048)
    {
        v->vx += 4096;
    }
    while (v->vy >= 2048)
    {
        v->vy -= 4096;
    }
    while (v->vy < -2048)
    {
        v->vy += 4096;
    }
    while (v->vz >= 2048)
    {
        v->vz -= 4096;
    }
    while (v->vz < -2048)
    {
        v->vz += 4096;
    }
}

/* wrap an angle into [-2048, 2048) */
void mathBoundAngle(s32 *a)
{
    while (*a >= 2048)
    {
        *a -= 4096;
    }
    while (*a < -2048)
    {
        *a += 4096;
    }
}

/* mathBoundAngle for a halfword angle */
void mathBoundSAngle(s16 *a)
{
    while (*a >= 2048)
    {
        *a -= 4096;
    }
    while (*a < -2048)
    {
        *a += 4096;
    }
}

/* the first coordinate system in the list */
Car *func_8016415C(void)
{
    return D_801C3618;
}

/* TM2 csListAdd: put it in front of the list */
void func_80164168(Car *cs)
{
    Car *head = D_801C3618;

    D_801C3618 = cs;
    cs->next = head;
}

void csReset(Car *cs)
{
    cs->obj = 0;
    cs->light = func_8016F210(0);
    *(u32 *)&cs->unk8 = 0x808080;
    cs->unkC = 1;
    cs->unkD = 1;
    cs->next = 0;
    cs->rot.vx = 0;
    cs->rot.vy = 0;
    cs->rot.vz = 0;
    cs->pos.vx = 0;
    cs->pos.vy = 0;
    cs->pos.vz = 0;
    memcpy(&cs->mat, D_801BC150, sizeof(MATRIX));
}

Car *csAlloc(void)
{
    Car *cs;

    if (D_801C3870 < 128)
    {
        cs = (Car *)&D_801ECD60[D_801C3870];
        csReset(cs);
        D_801C3870++;
        return cs;
    }
    printf("internal error: too many coordinate systems (%d)\n", D_801C3870);
    return 0;
}

/* TM2 csSetModel */
void func_80164274(Car *cs, Obj *model)
{
    cs->obj = model;
}

void func_80164280(s32 v)
{
    D_801C386C = v;
}

void func_8016428C(void)
{
    D_801C3870 = 0;
    D_801C3618 = 0;
}

void csSetDrawEnable(Car *cs, s32 on)
{
    cs->unkC = on;
}

static inline void putRec(DbScanRec *r, s32 a, s32 b, Vec3 *v, s32 c, s32 d)
{
    r->a = a;
    r->b = b;
    r->v.vx = v->vx;
    r->v.vy = v->vy;
    r->v.vz = v->vz;
    r->c = c;
    r->d = d;
}

static inline void getRec(DbScanRec *out, DbScanRec *r)
{
    out->a = r->a;
    out->b = r->b;
    out->v.vx = r->v.vx;
    out->v.vy = r->v.vy;
    out->v.vz = r->v.vz;
    out->c = r->c;
    out->d = r->d;
}

void dbscanPush(s32 a, s32 b, Vec3 *v, s32 c, s32 d)
{
    s32 n = D_801C3874;

    if (n < 35)
    {
        putRec((DbScanRec *)(n * sizeof(DbScanRec) + (u32)D_801C3620), a, b, v, c, d);
    }
    else
    {
        putRec((DbScanRec *)(n * sizeof(DbScanRec) + (u32)D_801C361C), a, b, v, c, d);
    }
    if (D_801C3874 < 0x4B78)
    {
        D_801C3874++;
    }
    else
    {
        printf("********Overflow of db scan stack********** \n");
    }
}

s32 dbscanPop(DbScanRec *out)
{
    s32 n = D_801C3874 - 1;

    D_801C3874 = n;
    if (n >= 0)
    {
        if (n < 35)
        {
            getRec(out, (DbScanRec *)(n * sizeof(DbScanRec) + (u32)D_801C3620));
        }
        else
        {
            getRec(out, (DbScanRec *)(n * sizeof(DbScanRec) + (u32)D_801C361C));
        }
    }
    return D_801C3874;
}

static inline void toMatrix(s32 i, VECTOR *in, VECTOR *out)
{
    mathMulVec(&D_801BF968[i], in, out);
}
void func_801643F8(Obj *o, s32 shift, void (*fn)(...))
{
    VECTOR at, out, turned;
    DbScanRec rec;
    Vec3 zero = {0, 0, 0};
    MATRIX ident = {{{0x1000, 0, 0}, {0, 0x1000, 0}, {0, 0, 0x1000}}, {0, 0, 0}};
    s32 scale;
    u32 type;

    if (D_801C361C == 0)
    {
        printf("Memory stack not set via dbscanInit, can't scan \n");
        return;
    }
    scale = shift;
    D_801C3874 = 0;
    dbscanPush((s32)o, 0, &zero, scale, 0);
    D_801BF968[0] = ident;
    while (dbscanPop(&rec) >= 0)
    {
        switch (((DbNode *)rec.a)->hdr.f.kind)
        {
        case 0:
        {
            SpriteSource *s = (SpriteSource *)rec.a;

            type = ((DbNode *)s)->hdr.f.type;
            if (s->depth >= 0x600)
            {
                s->depth = 0;
            }
            func_80166340(s);
            break;
        }
        case 14:
        {
            DbNode *n = (DbNode *)rec.a;

            type = n->hdr.f.type;
            dbscanPush((s32)n->u.child, rec.b, &rec.v, rec.c, rec.d);
            break;
        }
        case 1:
        {
            DbNode *n = (DbNode *)rec.a;

            type = n->hdr.f.type;
            s32 i;

            for (i = 0; i < (s32)n->hdr.f.count; i++)
            {
                dbscanPush((s32)n->u.parts.child[i], rec.b, &rec.v, rec.c, (s32)n);
            }
            break;
        }
        case 2:
        {
            DbNode *n = (DbNode *)rec.a;

            type = n->hdr.f.type;
            s32 i;

            for (i = 0; i < (s32)n->hdr.f.count; i++)
            {
                dbscanPush((s32)n->u.levels.of[i].child, rec.b, &rec.v, rec.c, rec.d);
            }
            break;
        }
        case 3:
        {
            Anim *n = (Anim *)rec.a;

            type = n->hdr.f.type;
            if (n->manual == 1)
            {
                animRegister(n);
            }
            s32 i;

            for (i = 0; i < n->padB; i++)
            {
                dbscanPush((s32)((DbNode *)n)->u.frames.child[i], rec.b, &rec.v, rec.c, rec.d);
            }
            break;
        }
        case 4:
        {
            DbNode *n = (DbNode *)rec.a;

            type = n->hdr.f.type;
            rec.v.vx += n->u.moved.at.vx;
            rec.v.vy += n->u.moved.at.vy;
            rec.v.vz += n->u.moved.at.vz;
            s32 i;

            for (i = 0; i < (s32)n->hdr.f.count; i++)
            {
                dbscanPush((s32)n->u.moved.child[i], rec.b, &rec.v, rec.c, rec.d);
            }
            break;
        }
        case 5:
        {
            DbNode *n = (DbNode *)rec.a;
            MATRIX inv;
            s32 top;

            type = n->hdr.f.type;
            rec.v.vx += n->u.turned.mat.t[0];
            rec.v.vy += n->u.turned.mat.t[1];
            rec.v.vz += n->u.turned.mat.t[2];
            turned.vx = rec.v.vx;
            turned.vy = rec.v.vy;
            turned.vz = rec.v.vz;
            mathMulVec(&n->u.turned.mat, &turned, (VECTOR *)&rec.v);
            TransposeMatrix(&n->u.turned.mat, &inv);
            SetRotMatrix(&D_801BF968[rec.b]);
            MulRotMatrix0(&inv, &D_801BF968[D_801C3874 + 1]);
            top = D_801C3874 + 1;
            s32 i;

            for (i = 0; i < (s32)n->hdr.f.count; i++)
            {
                dbscanPush((s32)n->u.turned.child[i], top, &rec.v, rec.c, rec.d);
            }
            break;
        }
        case 8:
            type = ((DbNode *)rec.a)->hdr.f.type;
            break;
        case 10:
            type = ((DbNode *)rec.a)->hdr.f.type;
            break;
        case 13:
        {
            DbNode *n = (DbNode *)rec.a;

            type = n->hdr.f.type;
            if (type == 0x191)
            {
                rec.v.vx += n->u.light.at.vx;
                rec.v.vy += n->u.light.at.vy;
                rec.v.vz += n->u.light.at.vz;
            }
            break;
        }
        case 9:
        {
            DbNode *n = (DbNode *)rec.a;

            type = n->hdr.f.type;
            s32 i;

            for (i = 0; i < (s32)n->hdr.f.count; i++)
            {
                dbscanPush((s32)n->u.group.child[i], rec.b, &rec.v, rec.c, rec.d);
            }
            break;
        }
        case 11:
        {
            DbNode *n = (DbNode *)rec.a;

            type = n->hdr.f.type;
            dbscanPush((s32)n->u.pair.child[0], rec.b, &rec.v, rec.c, rec.d);
            dbscanPush((s32)n->u.pair.child[1], rec.b, &rec.v, rec.c, rec.d);
            break;
        }
        case 12:
        {
            DbNode *n = (DbNode *)rec.a;
            s32 d = rec.c - n->u.scaled.shift;

            type = 0;
            if (d < 0)
            {
                d = ABS(d);
                rec.v.vx <<= d;
                rec.v.vy <<= d;
                rec.v.vz <<= d;
            }
            else if (d > 0)
            {
                rec.v.vx >>= d;
                rec.v.vy >>= d;
                rec.v.vz >>= d;
            }
            s32 i;

            for (i = 0; i < (s32)n->hdr.f.count; i++)
            {
                dbscanPush((s32)n->u.scaled.child[i], rec.b, &rec.v, n->u.scaled.shift, rec.d);
            }
            break;
        }
        case 15:
        {
            DbNode *n = (DbNode *)rec.a;

            type = n->hdr.f.type;
            s32 i;

            for (i = 0; i < (s32)n->hdr.f.count; i++)
            {
                dbscanPush((s32)n->u.group.child[i], rec.b, &rec.v, rec.c, rec.d);
            }
            break;
        }
        case 6:
            type = 0;
            break;
        default:
            printf("Bad hierarchy opcode %d \n", ((DbNode *)rec.a)->hdr.f.kind);
            type = 0;
            break;
        }
        if (type != 0)
        {
            s32 d = rec.c - scale;
            VECTOR *from;

            if (d < 0)
            {
                s32 n = ABS(d);

                at.vx = rec.v.vx << n;
                at.vy = rec.v.vy << n;
                at.vz = rec.v.vz << n;
            }
            else if (d > 0)
            {
                at.vx = rec.v.vx >> d;
                at.vy = rec.v.vy >> d;
                at.vz = rec.v.vz >> d;
            }
            else
            {
                at.vx = rec.v.vx;
                at.vy = rec.v.vy;
                at.vz = rec.v.vz;
            }
            if (((DbNode *)rec.a)->hdr.f.kind == 5)
            {
                if (d < 0)
                {
                    s32 n = ABS(d);

                    turned.vx <<= n;
                    turned.vy <<= n;
                    turned.vz <<= n;
                }
                else if (d > 0)
                {
                    turned.vx >>= d;
                    turned.vy >>= d;
                    turned.vz >>= d;
                }
                from = &turned;
            }
            else
            {
                from = &at;
            }
            toMatrix(rec.b, from, &out);
            fn(type, rec.a, &D_801BF968[rec.b], &out, rec.d);
        }
    }
}

} /* extern "C" */
