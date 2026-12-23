#include "engine_hit.h"
#include "engine_a.h"
#include "engine_math.h"
#include "engine_render.h"
#include "view.h"

extern "C"
{

s32 D_801C3624;

static LightList *D_801C3878;
static DebrisChunk D_801F2360[8];
static Car D_801F2480;
static Car D_801F2530;
static Slot218 D_801F25E0[4];

void func_80164D98(void)
{
    s32 i;
    Car *cs;

    for (i = 0; i < 8; i++)
    {
        cs = csAlloc();
        D_801F2360[i].cs = cs;
        func_80164168(cs);
        csSetDrawEnable(D_801F2360[i].cs, 0);
        D_801F2360[i].active = 0;
    }
    for (i = 0; i < 4; i++)
    {
        D_801F25E0[i].active = 0;
    }
    csReset(&D_801F2480);
    csReset(&D_801F2530);
}

void debrisClear(void)
{
    s32 i;

    for (i = 0; i < 8; i++)
    {
        D_801F2360[i].active = 0;
        csSetDrawEnable(D_801F2360[i].cs, 0);
    }
    for (i = 0; i < 4; i++)
    {
        D_801F25E0[i].active = 0;
    }
}

void func_80164EA0(void)
{
    func_801652F4();
}

void debrisDraw(s32 a, s32 b)
{
    s32 i;

    for (i = 0; i < 4; i++)
    {
        if (D_801F25E0[i].active != 0)
        {
            func_80165438((RenderFrame *)a, &D_801F25E0[i], b);
        }
    }
}

void func_80164F34(Obj *o, Vec3 *pos, SVECTOR *rot, s32 a, s32 b)
{
    if (o != 0)
    {
        if (OBJ_KIND(o) == 4)
        {
            D_801F2530.pos.vx = pos->vx - ((ObjPos *)o)->pos.vx;
            D_801F2530.pos.vy = pos->vy - ((ObjPos *)o)->pos.vy;
            D_801F2530.pos.vz = pos->vz - ((ObjPos *)o)->pos.vz;
        }
        else
        {
            D_801F2530.pos.vx = pos->vx;
            D_801F2530.pos.vy = pos->vy;
            D_801F2530.pos.vz = pos->vz;
        }
        D_801F2530.obj = o;
        func_80164FEC(&D_801F2530, rot, a, b);
    }
}

void func_80164FEC(Car *cs, SVECTOR *rot, s32 a, s32 b)
{
    SVECTOR n;
    s32 i;
    Slot218 *s = func_801652BC();

    if (s != 0)
    {
        s->vel[0].vx = rand() & 0x1F;
        s->vel[0].vy = rand() & 0x1F;
        s->vel[0].vz = (rand() & 0xF) + a;
        s->vel[1].vx = rand() & 0x1F;
        s->vel[1].vy = -(rand() & 0x1F);
        s->vel[1].vz = (rand() & 7) + 5;
        s->vel[2].vx = -(rand() & 0x1F);
        s->vel[2].vy = rand() & 0x1F;
        s->vel[2].vz = a;
        s->vel[3].vx = -(rand() & 0x1F);
        s->vel[3].vy = -(rand() & 0x1F);
        s->vel[3].vz = (rand() & 0x1F) + a;
        s->vel[4].vx = rand() & 0x1F;
        s->vel[4].vy = rand() & 0x1F;
        s->vel[4].vz = (rand() & 0x1F) + a;
        s->vel[5].vx = rand() & 0x1F;
        s->vel[5].vy = -(rand() & 0x1F);
        s->vel[5].vz = (rand() & 7) + a;
        s->vel[6].vx = -(rand() & 0x1F);
        s->vel[6].vy = rand() & 0x1F;
        s->vel[6].vz = (rand() & 7) + a;
        s->vel[7].vx = -(rand() & 0x1F);
        s->vel[7].vy = -(rand() & 0x1F);
        s->vel[7].vz = (rand() & 7) + a;
        for (i = 0; i < 8; i++)
        {
            s->pos[i].vx = 0;
            s->pos[i].vy = 0;
            s->pos[i].vz = 0;
        }
        if (rot == 0)
        {
            s->unkD0 = 0;
            s->unkD2 = 0;
            s->unkD4 = 0;
        }
        else
        {
            VectorNormalSS(rot, &n);
            s->unkD0 = n.vx / 64;
            s->unkD2 = n.vy / 64;
            s->unkD4 = n.vz / 64;
        }
        if (cs != 0)
        {
            s->unk8 = 0;
            s->unkC = b;
            D_801C3878 = (LightList *)s;
            s->count = 0;
            func_8016CD60(cs);
            s->active = 1;
        }
    }
}

/* the first free slot of D_801F25E0 */
Slot218 *func_801652BC(void)
{
    s32 i;

    for (i = 0; i < 4; i++)
    {
        if (D_801F25E0[i].active == 0)
        {
            return &D_801F25E0[i];
        }
    }
    return 0;
}

void func_801652F4(void)
{
    Slot218 *s;
    s32 i, n;

    for (n = 0; n < 4; n++)
    {
        s = &D_801F25E0[n];
        if (s->active != 0)
        {
            for (i = 0; i < 8; i++)
            {
                s->pos[i].vx += s->vel[i].vx;
                s->pos[i].vy += s->vel[i].vy;
                s->pos[i].vz += s->vel[i].vz;
                s->vel[i].vz -= 5;
                if (s->unk8 > D_801F25E0[n].unkC)
                {
                    s->active = 0;
                    s->count = 0;
                }
            }
            for (i = 0; i < s->count; i++)
            {
                s->unkD8[i].pos.vx += s->unkD0;
                s->unkD8[i].pos.vy += s->unkD2;
                s->unkD8[i].pos.vz += s->unkD4;
            }
            s->unk8++;
        }
    }
}

void func_80165438(RenderFrame *f, Slot218 *s, s32 b)
{
    Vec3 at[8];
    SVECTOR v0, v1, v2, v3;
    MATRIX zero;
    long p, flag;
    s32 sz0, sz1, sz2;
    s32 otz;
    s32 sz3;
    long sxy;
    SVECTOR *norms;
    View *view;
    SpriteSource *src;
    s32 shift, k, i;
    s32 tpage = 0;
    LightEnv *l;
    SVECTOR *verts;
    ModelPoly *poly;
    s32 *data;
    u8 *prim;
    u8 *xy;
    u16 *idx;
    s32 j, x, y, z, kind, stride, shade;

    prim = (u8 *)f->unk8;
    SetDrawMode(&DRAW_SPAD->plain, f->draw.dfe, f->draw.dtd, f->draw.tpage, &f->draw.tw);
    SetDrawMode(&DRAW_SPAD->unk6C, f->draw.dfe, 1, f->draw.tpage, &f->draw.tw);
    view = func_801793C0(b);
    SetRotMatrix((MATRIX *)&view->unk14);
    l = func_8016F210(0);
    SetLightMatrix(&l->light);
    SetColorMatrix(&l->color);
    SetBackColor(l->unk0[0], l->unk0[1], l->unk0[2]);
    zero.t[0] = 0;
    zero.t[1] = 0;
    zero.t[2] = 0;
    SetTransMatrix(&zero);
    for (i = 0; i < s->count; i++)
    {
        x = s->unkD8[i].pos.vx + view->unk8.vx;
        y = s->unkD8[i].pos.vy + view->unk8.vy;
        z = s->unkD8[i].pos.vz + view->unk8.vz;
        for (j = 0; j < 8; j++)
        {
            at[j].vx = x + s->pos[j].vx;
            at[j].vy = y + s->pos[j].vy;
            at[j].vz = z + s->pos[j].vz;
        }
        src = (SpriteSource *)s->unkD8[i].unk0;
        shift = s->unkD8[i].unk10;
        verts = (SVECTOR *)src->unk4;
        norms = (SVECTOR *)src->unk8;
        poly = (ModelPoly *)src->prims;
        for (k = 0; k < src->count; k++, poly = (ModelPoly *)((s32 *)poly + poly->len))
        {
            if ((u8 *)f->end < prim)
            {
                goto done;
            }
            if (s->pos[poly->piece].vz + s->unkD8[i].pos.vz < -view->unk8.vz - 500)
            {
                continue;
            }
            xy = prim + 8;
            idx = poly->idx;
            kind = POLY_FLAGS(poly) & 0xF;
            stride = poly->stride;
            x = at[poly->piece].vx;
            y = at[poly->piece].vy;
            z = at[poly->piece].vz;
            if (kind == 0)
            {
                PIECE_CORNER(v0, idx[0]);
                PIECE_CORNER(v1, idx[1]);
                PIECE_CORNER(v2, idx[2]);
                RotTransPers3(&v0, &v1, &v2, (long *)xy, (long *)(xy + stride * 4), (long *)(xy + stride * 8), &p, &flag);
                ReadSZfifo3((long *)&sz0, (long *)&sz1, (long *)&sz2);
                otz = LARGER(LARGER(sz0, sz1), sz2);
                otz = otz >> shift;
                func_801661D4(&otz);
            }
            else if (kind == 3)
            {
                PIECE_CORNER(v0, idx[0]);
                PIECE_CORNER(v1, idx[1]);
                PIECE_CORNER(v2, idx[2]);
                PIECE_CORNER(v3, idx[3]);
                RotTransPers4(&v0, &v1, &v2, &v3, (long *)xy, (long *)(xy + stride * 4), (long *)(xy + stride * 8),
                    (long *)(xy + stride * 12), &p, &flag);
                ReadSZfifo4((long *)&sz0, (long *)&sz1, (long *)&sz2, (long *)&sz3);
                otz = LARGER(LARGER(LARGER(sz0, sz1), sz2), sz3);
                otz = otz >> shift;
                func_801661D4(&otz);
            }
            else if (kind == 7 || kind == 5)
            {
                s32 w, h;

                PIECE_CORNER(v0, idx[0]);
                RotTransPers(&v0, &sxy, &p, &flag);
                ReadSZfifo4((long *)&sz0, (long *)&sz1, (long *)&sz2, (long *)&sz3);
                otz = sz3 >> shift;
                func_801661D4(&otz);
                if (otz <= 0 || otz >= 0x1000)
                {
                    continue;
                }
                w = idx[1] * func_801797B4(0) / sz3;
                h = idx[2] * func_801797B4(0) / sz3;
                if (w < 1)
                {
                    w = 1;
                }
                if (h < 1)
                {
                    h = 1;
                }
                if (w > 500)
                {
                    w = 500;
                }
                if (h > 500)
                {
                    h = 500;
                }
                *(s32 *)xy = sxy;
                ((DVECTOR *)xy)->vx -= w;
                ((DVECTOR *)xy)->vy -= h;
                w *= 2;
                h *= 2;
                ((DVECTOR *)(xy + stride * 4))->vx = ((DVECTOR *)xy)->vx + w;
                ((DVECTOR *)(xy + stride * 4))->vy = ((DVECTOR *)xy)->vy;
                ((DVECTOR *)(xy + stride * 8))->vx = ((DVECTOR *)xy)->vx;
                ((DVECTOR *)(xy + stride * 8))->vy = ((DVECTOR *)xy)->vy + h;
                ((DVECTOR *)(xy + stride * 12))->vx = ((DVECTOR *)xy)->vx + w;
                ((DVECTOR *)(xy + stride * 12))->vy = ((DVECTOR *)xy)->vy + h;
            }
            if (otz <= 0 || otz >= 0x1000)
            {
                continue;
            }
            data = poly->data;
            if (POLY_FLAGS(poly) & POLY_TEXTURED)
            {
                xy = prim + 12;
                *(s32 *)xy = *data;
                xy += stride * 4;
                data++;
                tpage = ((s16 *)data)[1];
                *(s32 *)xy = *data;
                xy += stride * 4;
                data++;
                *(s32 *)xy = *data;
                if (kind != 0)
                {
                    xy += stride * 4;
                    *(s32 *)xy = ((s16 *)data)[1];
                }
                data++;
            }
            xy = prim + 4;
            shade = poly->shade;
            if (shade == 0)
            {
                *(s32 *)xy = *data;
            }
            else if (shade == 2)
            {
                *(s32 *)xy = *data;
                data++;
                xy += stride * 4;
                *(s32 *)xy = *data;
                data++;
                xy += stride * 4;
                *(s32 *)xy = *data;
                if (kind != 0)
                {
                    data++;
                    xy += stride * 4;
                    *(s32 *)xy = *data;
                }
            }
            else if (shade == 1)
            {
                s32 n = 1;
                s32 c;
                u16 *normal;

                if (POLY_FLAGS(poly) & POLY_COLORS)
                {
                    n = 3;
                    if (POLY_FLAGS(poly) & POLY_QUAD)
                    {
                        n = 4;
                    }
                }
                normal = (u16 *)(data + n);
                for (c = 0; c < n; c++)
                {
                    NormalColorCol(&norms[*normal], (CVECTOR *)data, (CVECTOR *)xy);
                    data++;
                    xy += stride * 4;
                }
            }
            else
            {
                s32 n = 1;
                s32 m, c;
                u16 *normal;

                if (POLY_FLAGS(poly) & POLY_COLORS)
                {
                    n = 3;
                    if (POLY_FLAGS(poly) & POLY_QUAD)
                    {
                        n = 4;
                    }
                }
                m = 3;
                if (POLY_FLAGS(poly) & POLY_QUAD)
                {
                    m = 4;
                }
                normal = (u16 *)(data + n);
                for (c = 0; c < m; c++)
                {
                    NormalColorCol(&norms[*normal], (CVECTOR *)data, (CVECTOR *)xy);
                    if (POLY_FLAGS(poly) & POLY_COLORS)
                    {
                        data++;
                    }
                    xy += stride * 4;
                    normal++;
                }
            }
            if (src->depth != 0)
            {
                otz = src->depth;
            }
            if (POLY_FLAGS(poly) & POLY_WINDOW)
            {
                u8 *first = prim;

                prim = prim + poly->words * 4 + 4;
                ((DR_MODE *)prim)->tag = DRAW_SPAD->plain.tag;
                ((DR_MODE *)prim)->code[0] = DRAW_SPAD->plain.code[0];
                ((DR_MODE *)prim)->code[1] = DRAW_SPAD->plain.code[1];
                AddPrim((s32 *)f->ot + otz, prim);
                setlen(first, poly->words);
                AddPrim((s32 *)f->ot + otz, first);
                prim += sizeof(DR_MODE);
                ((DR_MODE *)prim)->tag = DRAW_SPAD->plain.tag;
                ((DR_MODE *)prim)->code[0] = DRAW_SPAD->plain.code[0];
                ((DR_MODE *)prim)->code[1] = DRAW_SPAD->plain.code[1];
                {
                    s32 *end = (s32 *)poly + poly->len;

                    ((DR_MODE *)prim)->code[1] = end[-1]; /* its texture window */
                }
                *(u8 *)&((DR_MODE *)prim)->code[0] = tpage;
                AddPrim((s32 *)f->ot + otz, prim);
                prim += sizeof(DR_MODE);
            }
            else
            {
                setlen(prim, poly->words);
                AddPrim((s32 *)f->ot + otz, prim);
                prim = prim + poly->words * 4 + 4;
            }
        }
    }
done:
    f->unk8 = (s32)prim;
}

void func_801661D4(s32 *p)
{
    if (*p >= 0x400)
    {
        if (*p < 0x1000)
        {
            *p = (*p >> 3) + 0x380;
        }
        else
        {
            *p = (*p >> 8) + 0x570;
        }
    }
}

void func_80166234(LightRec *r, s32 n, MATRIX *m)
{
    LightRec *p = r;
    VECTOR v;
    s32 i, color;

    for (i = 0; i < n; i++)
    {
        color = p->unk0;
        if (p->len >= 3)
        {
            v.vx = p->unk8.vx;
            v.vy = p->unk8.vy;
            v.vz = p->unk8.vz;
        }
        if (i < 16)
        {
            D_801C3878->count++;
            D_801C3878->ent[i].unk0 = color;
            D_801C3878->ent[i].unk10 = p->unk6;
            mathMulVec(&m[p->unk7], &v, (VECTOR *)&D_801C3878->ent[i].dir);
        }
#ifdef PLATFORM_PC
        p = (LightRec *)((s32 *)p + (p->len & 0xFF));
#else
        p = (LightRec *)((s32 *)p + p->len);
#endif
    }
}

/* number the primitives of a sprite 0 to 7, in turn */
void func_80166340(SpriteSource *source)
{
    PrimHead *prim;
    s32 i;

    if (D_801C3624 < 0)
    {
        D_801C3624 = 0;
    }
    prim = (PrimHead *)source->prims;
    for (i = 0; i < source->count; i++)
    {
        prim->order = D_801C3624;
        D_801C3624++;
        if (D_801C3624 >= 8)
        {
            D_801C3624 = 0;
        }
        prim = (PrimHead *)((u32 *)prim + prim->len);
    }
}

} /* extern "C" */
