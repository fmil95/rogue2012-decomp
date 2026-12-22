#include "engine_hdp.h"
#include "engine_a.h"
#include "engine_anim.h"
#include "engine_font.h"
#include "model_walk.h"
#include "view.h"

extern "C"
{

s32 D_801C364C = 3;

static void *D_801C3884;
static HdpKindFn D_801F3188[16];
static u8 D_801F31C8[64];

/* the first walker's handler for each of the 16 node kinds. They are labels in
 * hdp_walk.s; the kinds it does not handle share an address */
void hdpInitKindTable(HdpKindFn *table)
{
#ifndef PLATFORM_PC /* only the asm walkers use the tables */
    table[0] = hdpKind0;
    table[1] = hdpKind1;
    table[2] = hdpKind2;
    table[3] = hdpKind3;
    table[4] = hdpKind4;
    table[5] = hdpKind5;
    table[6] = hdpKind6;
    table[7] = hdpKind7;
    table[8] = hdpKind8;
    table[9] = hdpKind9;
    table[10] = hdpKind10;
    table[11] = hdpKind11;
    table[12] = hdpKind12;
    table[13] = hdpKind13;
    table[14] = hdpKind14;
    table[15] = hdpKind15;
#endif
}

s32 func_80169F08(void *a, Vec3 *v, s32 shift, SVECTOR *p, SVECTOR *q)
{
    struct Normal
    {
        s32 x : 10;
        s32 y : 10;
        s32 z : 10;
        u32 f : 2;
    };
    struct Cell
    {
        Normal n[2];
        s16 d[2];
    };
    struct Grid
    {
        s32 unk0;
        u16 w, h;
        s16 x, y;
        s16 unkC;
        u8 cx, sx, cy, sy;
        u16 flags;
    };
    Grid *g = *(Grid **)((u8 *)a + 4);
    s32 in = 0;
    s32 ok, size, col, row, sx, sy, stride;
    u32 dx, dy, mx, my, fx, fy, ax;
    Cell *c;

    if (v->vx < g->x)
    {
    }
    else if (v->vx > g->x + g->w)
    {
    }
    else if (v->vy < g->y)
    {
    }
    else
    {
        in = !(v->vy > g->y + g->h);
    }
    if (in)
    {
        c = (Cell *)(g + 1);
        ok = 1;
        size = 12;
        sx = g->cx;
        sx += shift;
        sy = g->cy + shift;
        dx = v->vx - g->x;
        dy = v->vy - g->y;
        mx = (1 << (sx - g->sx)) - 1;
        my = (1 << (sy - g->sy)) - 1;
        col = dx >> sx;
        row = dy >> sy;
        stride = g->w >> sx;
        if (g->flags & 1)
        {
            size = 40;
        }
        s32 t1 = (s32)((u8 *)c + (row * stride + col) * size);
        c = (Cell *)t1;
        dx >>= g->sx;
        dy >>= g->sy;
        ax = dx;
        if (c->n[0].f & 2)
        {
            dx = ~ax;
        }
        if ((dx & mx) > (dy & my))
        {
            if (c->n[0].f & 1)
            {
                p->vx = c->n[0].x << 4;
                p->vy = c->n[0].y << 4;
                p->vz = c->n[0].z << 4;
                p->pad = c->d[0];
            }
            else
            {
                ok = 0;
            }
        }
        else
        {
            if (!(c->n[1].f & 1))
            {
                ok = 0;
            }
            else
            {
                p->vx = c->n[1].x << 4;
                p->vy = c->n[1].y << 4;
                p->vz = c->n[1].z << 4;
                p->pad = c->d[1];
            }
        }
        if (g->flags & 1)
        {
            c++;
            if (2 & c->n[0].f)
            {
                ax = ~ax;
            }
            if ((ax & mx) > (dy & my))
            {
                if (c->n[0].f & 1)
                {
                    q->vx = c->n[0].x;
                    q->vy = c->n[0].y;
                    q->vz = c->n[0].z;
                    q->pad = c->d[0];
                }
                else
                {
                    ok = 0;
                }
            }
            else
            {
                if (!(c->n[1].f & 1))
                {
                    ok = 0;
                }
                else
                {
                    q->vx = c->n[1].x;
                    q->vy = c->n[1].y;
                    q->vz = c->n[1].z;
                    q->pad = c->d[1];
                }
            }
        }
        return ok;
    }
    return 0;
}

#ifdef NON_MATCHING
static inline void hdpInit(HitOut *out, s32 shift, void *grid)
{
    HDP_SPAD->hit = out;
    HDP_SPAD->unk14 = shift;
    HDP_SPAD->unk18 = grid;
}
void func_8016A274(s32 a, s32 b, s32 *pos, s32 range, U14B *out)
{
    HDP_SPAD->unk0 = (s32)D_801C3884;
    HDP_SPAD->unk4 = (s32)D_801F3188;
    hdpInit((HitOut *)out, D_801C364C, D_801F31C8);
    HDP_SPAD->view = func_801793C0(0);
    HDP_SPAD->unk20 = func_8016415C();
    HDP_SPAD->unk44 = range * range;
    if (func_8016B374(pos[0] >> D_801C364C, pos[1] >> D_801C364C, pos[2] >> D_801C364C))
    {
        HDP_SPAD->unk10.word = 1;
    }
    else
    {
        HDP_SPAD->unk10.word = 0;
    }
    func_8016AE78(a, b, pos);
    if (*(u8 *)out == 0 && D_801BC1F8.unkC == 1)
    {
        func_8016A5A0(pos, out);
    }
}
#else
INCLUDE_ASM("asm/main/nonmatchings/engine_hdp", func_8016A274);
#endif

void func_8016A390(void *p)
{
    D_801C3884 = p;
    hdpInitKindTable2(D_801F3188);
}

void func_8016A3B8(s32 v)
{
    D_801C364C = v;
}

s32 func_8016A3C4(ObjRef *a, s32 shift, s32 id, s32 kind)
{
    SVECTOR p, q;
    s32 d = 0;
    Vec3 *v = &HDP_SPAD->pos;
    HitOut *hit = HDP_SPAD->hit;

    if (func_80169F08(a, &HDP_SPAD->pos, shift, &p, &q) != 0)
    {
        if (!(((u16 *)*(void **)((u8 *)a + 4))[9] & 1))
        {
            d = PLANE_DIST(p, v);
        }
        else
        {
            d = PLANE_DIST(p, v);
            if (d >= 0)
            {
                d = PLANE_DIST(q, v);
            }
        }
        if (d < 0)
        {
            if (d > -50 << shift)
            {
                hit->unk0 = 1;
                hit->depth = d;
                hit->id = id;
                hit->kind = kind;
            }
        }
    }
    return d;
}

/* is the point behind the hit plane? */
void func_8016A5A0(s32 *pos, U14B *out)
{
    if ((pos[0] * D_801BC1F8.x + pos[1] * D_801BC1F8.y + pos[2] * D_801BC1F8.z) / 4096 + D_801BC1F8.d > 0)
    {
        out->unk0 = 1;
        out->unk2 = D_801BC1F8.unkE;
        out->unk1 = 0;
        out->unk14 = 0;
    }
}

void func_8016A630(void)
{
}

} /* extern "C" */
