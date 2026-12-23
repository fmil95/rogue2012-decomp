#include "engine_b.h"
#include "engine_math.h"
#include "engine_render.h"

extern "C"
{

HdpEntry *D_801C368C = (HdpEntry *)D_801BC2B8;
s32 D_801C3690 = 0;
HdpEntry *D_801C3694 = (HdpEntry *)PSX_SPAD(0x1F800000);

static s32 D_801C38F4;

void hdpPush(void *hit, Vec3 *pos, u32 type, s32 unk2, s32 shift)
{
    if (D_801C38F4 < 41)
    {
        D_801C3694[D_801C38F4].hit = hit;
        D_801C3694[D_801C38F4].pos.vx = pos->vx;
        D_801C3694[D_801C38F4].pos.vy = pos->vy;
        D_801C3694[D_801C38F4].pos.vz = pos->vz;
        D_801C3694[D_801C38F4].type = type;
        D_801C3694[D_801C38F4].unk12 = unk2;
        D_801C3694[D_801C38F4].shift = shift;
    }
    else
    {
        D_801C368C[D_801C38F4].hit = hit;
        D_801C368C[D_801C38F4].pos.vx = pos->vx;
        D_801C368C[D_801C38F4].pos.vy = pos->vy;
        D_801C368C[D_801C38F4].pos.vz = pos->vz;
        D_801C368C[D_801C38F4].type = type;
        D_801C368C[D_801C38F4].unk12 = unk2;
        D_801C368C[D_801C38F4].shift = shift;
    }
    if (D_801C38F4 < 200)
    {
        D_801C38F4++;
    }
}

s32 func_80177C2C(HdpEntry **out)
{
    s32 i = --D_801C38F4;

    if (i >= 0)
    {
        if (i < 41)
        {
            *out = &D_801C3694[i];
        }
        else
        {
            *out = &D_801C368C[i];
        }
    }
    return D_801C38F4;
}

void func_80177C7C(s32 *type, s32 *sub, HdpProbe *pr, s32 a, s32 b)
{
    if (!a)
    {
        *type = pr->tag.f.type;
        *sub = pr->tag.f.unk2;
    }
    else
    {
        *type = a;
        *sub = b;
    }
}

/* is point p within radius r of centre c? (a radius too large to square says yes) */
s32 hdpIsPtInSphere(s32 *p, s32 r, s32 *c)
{
    s32 d[3];
    s32 sum;

    if (r <= 0xB504)
    {
        d[0] = p[0] - c[0];
        d[1] = p[1] - c[1];
        d[2] = p[2] - c[2];
        sum = d[0] * d[0] + d[1] * d[1] + d[2] * d[2];
        if (sum < 0 || sum >= r * r)
        {
            return 0;
        }
    }
    return 1;
}

void func_80177D5C(s32 list, s32 a, s32 *b)
{
    VECTOR v;
    HdpEntry *e;
    s32 type;
    s32 sub;
    s32 i;
    s32 done;
    s32 shift;
    HitList *out = (HitList *)b;

    e = 0;
    D_801C38F4 = 0;
    shift = func_8016CE84();
    done = 0;
    hdpPush((void *)list, (Vec3 *)a, 0, 0, shift);
    while (!done && func_80177C2C(&e) >= 0)
    {
        switch (*(u8 *)e->hit & 0xF)
        {
        case 0:
            break;
        case 13:
        {
            PlaneBox *box = (PlaneBox *)e->hit;
            if (func_801784A8(box, &e->pos))
            {
                if (!((AnimHdr *)box)->f.type)
                {
                    out->hits[out->count].type = e->type;
                    out->hits[out->count].unk2 = (u8)((Obj *)((s32 *)e + 4))->hdr.f.unk2;
                }
                else
                {
                    out->hits[out->count].type = ((AnimHdr *)box)->f.type;
                    out->hits[out->count].unk2 = ((AnimHdr *)box)->f.unk2;
                }
                out->hits[out->count].unk4 = box->unkC;
                out->count++;
                if (box->unk8)
                {
                    animControl(box->unk8, box->unk6);
                }
            }
            break;
        }
        case 1:
        {
            HdpSphere *n = (HdpSphere *)e->hit;
            if (hdpIsPtInSphere(&n->pos.vx, n->r, &e->pos.vx))
            {
                func_80177C7C(&type, &sub, (HdpProbe *)e, n->hdr.f.type, n->hdr.f.unk2);
                for (i = 0; i < (s32)n->hdr.f.count; i++)
                {
                    hdpPush(n->hit[i], &e->pos, type, sub, e->shift);
                }
            }
            break;
        }
        case 2:
            hdpTestSphereBands((HdpBands *)e->hit, (HdpProbe *)e);
            break;
        case 4:
        {
            HdpMove *n = (HdpMove *)e->hit;
            e->pos.vx -= n->pos.vx;
            e->pos.vy -= n->pos.vy;
            e->pos.vz -= n->pos.vz;
            func_80177C7C(&type, &sub, (HdpProbe *)e, n->hdr.f.type, n->hdr.f.unk2);
            for (i = 0; i < (s32)n->hdr.f.count; i++)
            {
                hdpPush(n->hit[i], &e->pos, type, sub, e->shift);
            }
            break;
        }
        case 5:
        {
            HdpTurn *n = (HdpTurn *)e->hit;
            e->pos.vx -= n->mat.t[0];
            e->pos.vy -= n->mat.t[1];
            e->pos.vz -= n->mat.t[2];
            v.vx = e->pos.vx;
            v.vy = e->pos.vy;
            v.vz = e->pos.vz;
            mathMulVec(&n->mat, &v, (VECTOR *)&e->pos);
            func_80177C7C(&type, &sub, (HdpProbe *)e, n->hdr.f.type, n->hdr.f.unk2);
            for (i = 0; i < (s32)n->hdr.f.count; i++)
            {
                hdpPush(n->hit[i], &e->pos, type, sub, e->shift);
            }
            break;
        }
        case 9:
        {
            HdpSteps *n = (HdpSteps *)e->hit;
            func_80177C7C(&type, &sub, (HdpProbe *)e, n->hdr.f.type, n->hdr.f.unk2);
            hdpPush(n->hit[n->at], &e->pos, type, sub, e->shift);
            break;
        }
        case 3:
        {
            HdpFrames *n = (HdpFrames *)e->hit;
            func_80177C7C(&type, &sub, (HdpProbe *)e, n->hdr.f.type, n->hdr.f.unk2);
            hdpPush(n->hit[n->at], &e->pos, type, sub, e->shift);
            break;
        }
        case 11:
        {
            AnimHdr *n = (AnimHdr *)e->hit;
            func_80177C7C(&type, &sub, (HdpProbe *)e, n->f.type, n->f.unk2);
            func_801785C4((HdpWork *)e, type, sub);
            break;
        }
        case 12:
        {
            HdpScale *n = (HdpScale *)e->hit;
            s32 by = e->shift - n->shift;
            if (by < 0)
            {
                by = ABS(by);
                e->pos.vx <<= by;
                e->pos.vy <<= by;
                e->pos.vz <<= by;
            }
            else if (by > 0)
            {
                e->pos.vx >>= by;
                e->pos.vy >>= by;
                e->pos.vz >>= by;
            }
            for (i = 0; i < (s32)n->hdr.f.count; i++)
            {
                hdpPush(n->hit[i], &e->pos, e->type, e->unk12, n->shift);
            }
            break;
        }
        }
    }
}

void hdpTestSphereBands(HdpBands *node, HdpProbe *pr)
{
    s32 d[3];
    u32 dist;
    s32 i;
    s32 first;

    d[0] = node->pos.vx - pr->pos.vx;
    d[1] = node->pos.vy - pr->pos.vy;
    d[2] = node->pos.vz - pr->pos.vz;
    d[0] = d[0] >> pr->shift;
    d[1] = d[1] >> pr->shift;
    d[2] = d[2] >> pr->shift;
    dist = d[0] * d[0] + d[1] * d[1] + d[2] * d[2];
    first = 1;
    for (i = 0; i < (s32)node->hdr.f.count && first; i++)
    {
        if (dist >= node->band[i].min && dist < node->band[i].max)
        {
            hdpPush(node->band[i].hit, &pr->pos, pr->tag.f.type, pr->tag.f.unk2, pr->shift);
            first = 0;
        }
    }
}

#ifdef NON_MATCHING
s32 func_801784A8(PlaneBox *b, Vec3 *pos)
{
    VECTOR d;
    s32 in;

    mathMulVec(&b->mat[0], (VECTOR *)pos, &d);
    if (!(in = b->mat[0].t[0] + d.vx > 0 && b->mat[0].t[1] + d.vy > 0 && b->mat[0].t[2] + d.vz > 0))
    {
        return 0;
    }
    if (b->count < 4)
    {
        return 1;
    }
    mathMulVec(b->mat + 1, (VECTOR *)pos, &d);
    if (b->mat[1].t[0] + d.vx <= 0)
    {
        return 0;
    }
    if (b->count < 5)
    {
        return 1;
    }
    if (b->mat[1].t[1] + d.vy <= 0)
    {
        return 0;
    }
    if (b->count < 6)
    {
        return 1;
    }
    if (b->mat[1].t[2] + d.vz <= 0)
    {
        return 0;
    }
    return 1;
}
#else
INCLUDE_ASM("asm/main/nonmatchings/engine_b", func_801784A8);
#endif

void func_801785C4(HdpWork *w, u32 type, s32 b)
{
    HdpSplit *n = w->node;
    s32 i = 0;
    s32 out = 1;
    PlaneSet *s = n->sets;

    do
    {
        if (i >= (n->count & 0x7F))
        {
            break;
        }
        s32 in = func_801786C8(s, &w->pos);

        if (in != 0)
        {
            out = 0;
        }
        i++;
        s = (PlaneSet *)((u8 *)s + (s->size & 0xFFFC) + 4);
    } while (out != 0);
    if (out != 0)
    {
        if (n->unk4 != 0)
        {
            hdpPush(n->unk4, &w->pos, type, b, w->shift);
        }
    }
    else
    {
        if (n->unk8 != 0)
        {
            hdpPush(n->unk8, &w->pos, type, b, w->shift);
        }
    }
}

/* in front of all of a convex shape's planes? (up to six, in threes) */
s32 func_801786C8(PlaneSet *s, Vec3 *pos)
{
    Vec3 d;
    s32 i = 0;
    s32 k;

    for (k = 0; i < s->count; k++)
    {
        mathMulVec(&s->tri[k].mat, (VECTOR *)pos, (VECTOR *)&d);
        if (s->tri[k].mat.t[0] + d.vx <= 0)
        {
            return 0;
        }
        i++;
        if (i < s->count)
        {
            if (s->tri[k].mat.t[1] + d.vy <= 0)
            {
                return 0;
            }
        }
        i++;
        if (i < s->count)
        {
            if (s->tri[k].mat.t[2] + d.vz <= 0)
            {
                return 0;
            }
        }
        i++;
    }
    return 1;
}

void func_801787CC(s32 v)
{
    D_801C3690 = v;
#ifdef PLATFORM_PC
    rtUpgradersNewLevel();
#endif
}

void func_801787D8(s32 a, s32 *b)
{
    s32 list = D_801C3690;

    *b = 0;
    if (list)
    {
        func_80177D5C(list, a, b);
    }
}

} /* extern "C" */
