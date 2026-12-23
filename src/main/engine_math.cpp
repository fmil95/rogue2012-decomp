#include "engine_math.h"
#include "engine_c.h"
#include "engine_font.h"
#include "model_walk.h"
#include "sdk.h"
#include "view.h"
#ifdef PLATFORM_PC
#include "rt_tween.h"
#endif

extern "C"
{

s32 D_801C3688;

static RECT D_801C38E4;
static s16 D_801C38EC;
static s16 D_801C38EE;
static Vec3 D_801F3748;
static s32 D_801F3758[4];
static s32 D_801F3768[4][3];
static s32 D_801F3798[4][3];
static LightEnv D_801F37C8[4];
static Scroll D_801F3988[8];

/* the third walker's handler for each of the 16 node kinds. They are labels in
 * hdp_walk3.s; the kinds it does not handle share an address */
void hdpInitKindTable3(HdpKindFn *table)
{
#ifndef PLATFORM_PC /* only the asm walkers use the tables */
    table[0] = hdp3Kind0;
    table[1] = hdp3Kind1;
    table[2] = hdp3Kind2;
    table[3] = hdp3Kind3;
    table[4] = hdp3Kind4;
    table[5] = hdp3Kind5;
    table[6] = hdp3Kind6;
    table[7] = hdp3Kind7;
    table[8] = hdp3Kind8;
    table[9] = hdp3Kind9;
    table[10] = hdp3Kind10;
    table[11] = hdp3Kind11;
    table[12] = hdp3Kind12;
    table[13] = hdp3Kind13;
    table[14] = hdp3Kind14;
    table[15] = hdp3Kind15;
#endif
}

/* list one car's models to draw, on its own */
#ifdef NON_MATCHING
/* hand-written: it saves the registers in the scratchpad and calls into the third walker */
void func_8016EB48(void *car, s32 b, s32 c, s32 d)
{
    hdpWalkCar((Car *)car);
}
#else
INCLUDE_ASM("asm/main/nonmatchings/engine_math", func_8016EB48);
#endif

void func_8016EC58(s32 env, s32 l, s32 az, s32 el, s16 r, s16 g, s16 b)
{
    if (env < 5 && l < 3)
    {
        s32 x, y, z;

        D_801F37C8[env].angles[l][0] = el;
        D_801F37C8[env].angles[l][1] = 0;
        D_801F37C8[env].angles[l][2] = az;
        x = -(rsin(az * 4096 / 360) * rcos(el * 4096 / 360)) / 4096;
        y = -(rcos(az * 4096 / 360) * rcos(el * 4096 / 360)) / 4096;
        z = rsin(-el * 4096 / 360);
        D_801F37C8[env].light.m[l][0] = -x;
        D_801F37C8[env].light.m[l][1] = -y;
        D_801F37C8[env].light.m[l][2] = -z;
        D_801F37C8[env].color.m[0][l] = r << 4;
        D_801F37C8[env].color.m[1][l] = g << 4;
        D_801F37C8[env].color.m[2][l] = b << 4;
    }
}

void lightSetEnvDirection(s32 env, s32 l, s16 az, s16 el)
{
    s32 x, y, z;

    if (env < 5 && l < 3)
    {
        D_801F37C8[env].angles[l][0] = el;
        D_801F37C8[env].angles[l][1] = 0;
        D_801F37C8[env].angles[l][2] = az;
        x = -(rsin((az << 12) / 360) * rcos((el << 12) / 360)) / 4096;
        y = -(rcos((az << 12) / 360) * rcos((el << 12) / 360)) / 4096;
        z = rsin((-el << 12) / 360);
        D_801F37C8[env].light.m[l][0] = -x;
        D_801F37C8[env].light.m[l][1] = -y;
        D_801F37C8[env].light.m[l][2] = -z;
    }
}

/* the colour of a light: a column of the environment's colour matrix */
void func_8016EFC0(s32 env, s32 l, s32 r, s32 g, s16 b)
{
    if (env < 5 && l < 3)
    {
        D_801F37C8[env].color.m[0][l] = r << 4;
        D_801F37C8[env].color.m[1][l] = g << 4;
        D_801F37C8[env].color.m[2][l] = b << 4;
    }
}

void func_8016F018(s32 env, s16 a, s16 b, s16 c)
{
    if (env < 5)
    {
        D_801F37C8[env].unk0[0] = a;
        D_801F37C8[env].unk0[1] = b;
        D_801F37C8[env].unk0[2] = c;
    }
}

void func_8016F064(void)
{
    D_801C3688 = 0;
    func_8016F088(0);
}

void func_8016F088(s32 i)
{
    func_8016F018(D_801C3688, D_801F3758[0], D_801F3758[1], D_801F3758[2]);
    func_8016EC58(D_801C3688, 0, D_801F3768[0][2], D_801F3768[0][0], D_801F3798[0][0], D_801F3798[0][1], D_801F3798[0][2]);
    func_8016EC58(D_801C3688, 1, D_801F3768[1][2], D_801F3768[1][0], D_801F3798[1][0], D_801F3798[1][1], D_801F3798[1][2]);
    func_8016EC58(D_801C3688, 2, D_801F3768[2][2], D_801F3768[2][0], D_801F3798[2][0], D_801F3798[2][1], D_801F3798[2][2]);
    func_8016F490(0);
}

LightEnv *func_8016F168(s32 i)
{
    return &D_801F37C8[i];
}

s32 *func_8016F184(s32 env, s32 l)
{
    return D_801F37C8[env].angles[l];
}

Vec3 *func_8016F1B0(s32 env, s32 l)
{
    D_801F3748.vx = D_801F37C8[env].color.m[0][l] >> 4;
    D_801F3748.vy = D_801F37C8[env].color.m[1][l] >> 4;
    D_801F3748.vz = D_801F37C8[env].color.m[2][l] >> 4;
    return &D_801F3748;
}

LightEnv *func_8016F210(s32 i)
{
    if (i < 4)
    {
        return &D_801F37C8[i];
    }
    else
    {
        return D_801F37C8;
    }
}

void func_8016F240(s32 a, s32 b, s32 out, s32 t)
{
    s32 w = 255 - t;

    D_801F37C8[out].color.m[0][0] = (D_801F37C8[a].color.m[0][0] * w + D_801F37C8[b].color.m[0][0] * t) >> 8;
    D_801F37C8[out].color.m[1][0] = (D_801F37C8[a].color.m[1][0] * w + D_801F37C8[b].color.m[1][0] * t) >> 8;
    D_801F37C8[out].color.m[2][0] = (D_801F37C8[a].color.m[2][0] * w + D_801F37C8[b].color.m[2][0] * t) >> 8;
    D_801F37C8[out].color.m[0][1] = (D_801F37C8[a].color.m[0][1] * w + D_801F37C8[b].color.m[0][1] * t) >> 8;
    D_801F37C8[out].color.m[1][1] = (D_801F37C8[a].color.m[1][1] * w + D_801F37C8[b].color.m[1][1] * t) >> 8;
    D_801F37C8[out].color.m[2][1] = (D_801F37C8[a].color.m[2][1] * w + D_801F37C8[b].color.m[2][1] * t) >> 8;
    D_801F37C8[out].color.m[0][2] = (D_801F37C8[a].color.m[0][2] * w + D_801F37C8[b].color.m[0][2] * t) >> 8;
    D_801F37C8[out].color.m[1][2] = (D_801F37C8[a].color.m[1][2] * w + D_801F37C8[b].color.m[1][2] * t) >> 8;
    D_801F37C8[out].color.m[2][2] = (D_801F37C8[a].color.m[2][2] * w + D_801F37C8[b].color.m[2][2] * t) >> 8;
    D_801F37C8[out].unk0[0] = (D_801F37C8[a].unk0[0] * w + D_801F37C8[b].unk0[0] * t) >> 8;
    D_801F37C8[out].unk0[1] = (D_801F37C8[a].unk0[1] * w + D_801F37C8[b].unk0[1] * t) >> 8;
    D_801F37C8[out].unk0[2] = (D_801F37C8[a].unk0[2] * w + D_801F37C8[b].unk0[2] * t) >> 8;
}

void func_8016F490(s32 unused)
{
    s32 i;

    D_801F3758[0] = D_801F37C8[D_801C3688].unk0[0];
    D_801F3758[1] = D_801F37C8[D_801C3688].unk0[1];
    D_801F3758[2] = D_801F37C8[D_801C3688].unk0[2];
    for (i = 0; i < 3; i++)
    {
        D_801F3768[i][0] = D_801F37C8[D_801C3688].angles[i][0];
        D_801F3768[i][1] = D_801F37C8[D_801C3688].angles[i][1];
        D_801F3768[i][2] = D_801F37C8[D_801C3688].angles[i][2];
        D_801F3798[i][0] = D_801F37C8[D_801C3688].color.m[0][i] >> 4;
        D_801F3798[i][1] = D_801F37C8[D_801C3688].color.m[1][i] >> 4;
        D_801F3798[i][2] = D_801F37C8[D_801C3688].color.m[2][i] >> 4;
    }
}

/* the first light environment's */
void func_8016F564(void)
{
    D_801F3758[0] = 160;
    D_801F3758[1] = 160;
    D_801F3758[2] = 200;
    D_801F3768[0][2] = -100;
    D_801F3768[0][0] = 10;
    D_801F3768[0][1] = 0;
    D_801F3798[0][0] = 255;
    D_801F3798[0][1] = 225;
    D_801F3798[0][2] = 195;
    D_801F3768[1][2] = -170;
    D_801F3768[1][0] = 20;
    D_801F3768[1][1] = 0;
    D_801F3798[1][1] = 235;
    D_801F3798[1][2] = 215;
    D_801F3798[1][0] = 255;
    D_801F3768[2][2] = 90;
    D_801F3768[2][0] = 10;
    D_801F3768[2][1] = 0;
    D_801F3798[2][0] = 32;
    D_801F3798[2][1] = 64;
    D_801F3798[2][2] = 255;
}

/* out = m * in / 4096 */
void mathMulVec(MATRIX *m, VECTOR *in, VECTOR *out)
{
    out->vx = (in->vx * m->m[0][0] + in->vy * m->m[0][1] + in->vz * m->m[0][2]) / 4096;
    out->vy = (in->vx * m->m[1][0] + in->vy * m->m[1][1] + in->vz * m->m[1][2]) / 4096;
    out->vz = (in->vx * m->m[2][0] + in->vy * m->m[2][1] + in->vz * m->m[2][2]) / 4096;
}

/* out = transpose(m) * in / 4096 */
void mathMulTransVec(MATRIX *m, VECTOR *in, VECTOR *out)
{
    out->vx = (in->vx * m->m[0][0] + in->vy * m->m[1][0] + in->vz * m->m[2][0]) / 4096;
    out->vy = (in->vx * m->m[0][1] + in->vy * m->m[1][1] + in->vz * m->m[2][1]) / 4096;
    out->vz = (in->vx * m->m[0][2] + in->vy * m->m[1][2] + in->vz * m->m[2][2]) / 4096;
}

/* a second copy of mathMulVec */
void mathMulVec2(MATRIX *m, VECTOR *in, VECTOR *out)
{
    out->vx = (in->vx * m->m[0][0] + in->vy * m->m[0][1] + in->vz * m->m[0][2]) / 4096;
    out->vy = (in->vx * m->m[1][0] + in->vy * m->m[1][1] + in->vz * m->m[1][2]) / 4096;
    out->vz = (in->vx * m->m[2][0] + in->vy * m->m[2][1] + in->vz * m->m[2][2]) / 4096;
}

/* out = transpose(m) * in / 4096, for a halfword vector */
void mathMulTransVecShort(MATRIX *m, SVECTOR *in, VECTOR *out)
{
    out->vx = (in->vx * m->m[0][0] + in->vy * m->m[1][0] + in->vz * m->m[2][0]) / 4096;
    out->vy = (in->vx * m->m[0][1] + in->vy * m->m[1][1] + in->vz * m->m[2][1]) / 4096;
    out->vz = (in->vx * m->m[0][2] + in->vy * m->m[1][2] + in->vz * m->m[2][2]) / 4096;
}

/* out = in scaled to length 4096 (the zero vector when the length is not positive) */
void mathNormalizeVec(VECTOR *in, VECTOR *out)
{
    s32 len;

    len = SquareRoot0(in->vx * in->vx + in->vy * in->vy + in->vz * in->vz);
    if (len > 0)
    {
        out->vx = (in->vx << 12) / len;
        out->vy = (in->vy << 12) / len;
        out->vz = (in->vz << 12) / len;
    }
    else
    {
        out->vx = 0;
        out->vy = 0;
        out->vz = 0;
    }
}

/* scale a vector to a length */
s32 func_8016FC78(Vec3 *in, Vec3 *out, s32 len)
{
    s32 l = SquareRoot0(in->vx * in->vx + in->vy * in->vy + in->vz * in->vz);

    if (l > 0 && len > 0)
    {
        s32 k = (len << 12) / l;

        out->vx = k * in->vx >> 12;
        out->vy = k * in->vy >> 12;
        out->vz = k * in->vz >> 12;
        return 1;
    }
    out->vx = 0;
    out->vy = 0;
    out->vz = 0;
    return 0;
}

/* copy n words */
void memCopyWords(s32 *dst, s32 *src, s32 n)
{
    s32 i;

    for (i = 0; i < n; i++)
    {
        *dst++ = *src++;
    }
}

s32 func_8016FDC4(Vec3 *a, Vec3 *b)
{
    s32 dx = a->vx - b->vx;
    s32 dy = a->vy - b->vy;
    s32 dz = a->vz - b->vz;

    dx = ABS(dx);
    dy = ABS(dy);
    dz = ABS(dz);
    if (dx > dy)
    {
        if (dx > dz)
        {
            if (dy > dz)
                return dx + (dy >> 1) + (dz >> 2);
            return dx + (dz >> 1) + (dy >> 2);
        }
        return dz + (dx >> 1) + (dy >> 2);
    }
    if (dy > dz)
    {
        if (dx > dz)
            return dy + (dx >> 1) + (dz >> 2);
        return dy + (dz >> 1) + (dx >> 2);
    }
    return dz + (dy >> 1) + (dx >> 2);
}

/* the approximate distance on two axes: the longer one plus half the other */
s32 func_8016FEA4(Vec3 *a, Vec3 *b)
{
    s32 dx = a->vx - b->vx;
    s32 dy = a->vy - b->vy;

    dx = __builtin_abs(dx);
    dy = __builtin_abs(dy);
    if (dy < dx)
    {
        return dx + (dy >> 1);
    }
    return dy + (dx >> 1);
}

/* scale a pair down by the texture page's colour mode */
void func_8016FEF8(s16 *a, s16 *b, u32 tpage)
{
    s32 mode = (tpage >> 7) & 3;

    switch (mode)
    {
    case 0:
        *a >>= 2;
        *b >>= 2;
        break;
    case 1:
        *a >>= 1;
        *b >>= 1;
        break;
    case 2:
        break;
    }
}

void func_8016FF7C(void)
{
    D_801C38EC = D_801C38EE = 0;
}

void func_8016FF8C(void *model, u16 fixed)
{
    struct Rated
    {
        u32 kind : 16;
        u32 rate : 8;
        u32 unk18 : 8;
    };
    SpriteSource *source = (SpriteSource *)model;
    u8 *prim = source->prims;
    u8 *points = prim + 12;
    u16 i;
    Scroll *s;
    s32 tx, ty;

    if (fixed)
    {
        s32 x, y;

        grutilsUvBounds(points, (u16 *)&D_801C38E4.x, (u16 *)&D_801C38E4.y, (u16 *)&D_801C38E4.w, (u16 *)&D_801C38E4.h);
        y = (*(u16 *)(points + 6) << 4) & 0x100;
        x = (*(u16 *)(points + 6) << 6) & 0x3FF;
        D_801C38E4.w++;
        D_801C38E4.h++;
        func_8016FEF8(&D_801C38E4.x, &D_801C38E4.w, (s16) * (u16 *)(points + 6));
        D_801C38EC = 1;
        D_801C38E4.x += x;
        D_801C38E4.y += y;
    }
    else
    {
        for (i = 0; i < source->count; i++)
        {
            if (D_801C38EE >= 8)
            {
                break;
            }
            s = &D_801F3988[D_801C38EE];
            s->speed = (u8)(((Rated *)model)->rate / 60);
            s->unkC = (u8)(((Rated *)model)->rate % 60);
            s->unkE = 0;
            grutilsUvBounds(points, (u16 *)&s->rc.x, (u16 *)&s->rc.y, (u16 *)&s->rc.w, (u16 *)&s->rc.h);
            s->rc.w++;
            s->rc.h++;
            func_8016FEF8(&s->rc.x, &s->rc.w, (s16) * (u16 *)(points + 6));
            ty = (*(u16 *)(points + 6) << 4) & 0x100;
            tx = (*(u16 *)(points + 6) << 6) & 0x3FF;
            s->rc.x += tx;
            s->rc.y += ty;
            prim += (prim[1] >> 4) * 4;
            points = prim + 12;
            D_801C38EE++;
        }
    }
}

void func_801701E4(s16 frames)
{
    RECT rc;
    s32 i, k, n;
    Scroll *s;

    for (i = 0; i < D_801C38EE; i++)
    {
        s = &D_801F3988[i];
        n = 0;
        for (k = frames; k != 0; k--)
        {
            s->unkE -= s->unkC;
            if (s->unkE < 0)
            {
                n++;
                s->unkE += 60;
            }
            n += s->speed;
        }
        if (n > D_801C38E4.h)
        {
            n = D_801C38E4.h;
        }
        if (n != 0)
        {
            rc.x = s->rc.x;
            rc.y = s->rc.y;
            rc.w = s->rc.w;
            rc.h = n;
            MoveImage(&rc, D_801C38E4.x, D_801C38E4.y);
            rc.y = s->rc.y + n;
            rc.h = s->rc.h - n;
            MoveImage(&rc, s->rc.x, s->rc.y);
            rc.x = D_801C38E4.x;
            rc.y = D_801C38E4.y;
            rc.w = s->rc.w;
            rc.h = n;
            MoveImage(&rc, s->rc.x, s->rc.y + s->rc.h - n);
        }
    }
#ifdef PLATFORM_PC
    rtTweenScrolls(D_801F3988, D_801C38EE, frames, D_801C38E4.h);
#endif
}

void func_80170388(U47C *p)
{
    s32 i;

    p->unk3D0 = 24;
    p->unk3D4 = 0;
    p->unk3D8 = 0;
    for (i = 0; i < 24; i++)
    {
        func_8017173C(p, i);
        SsUtKeyOffV(i);
    }
    func_80170C14(p, 24);
    SsUtFlush();
    for (i = 0; i < 24; i++)
    {
        p->unk370[i] = 0;
    }
    for (i = 0; i < 40; i++)
    {
        p->unk3DC[i] = -1;
    }
    for (i = 0; i < 16; i++)
    {
        SsVabClose(i);
    }
    func_80171998(p, -1);
}

s32 func_8017046C(U484 *p, s32 i, Vec3 *pos)
{
    Vec3 e;
    Vec3 v;
    SVECTOR *n = (SVECTOR *)func_8017929C(i);
    Vec3 *o = func_80179278(i);
    s32 r, d;

    v.vx = -o->vx;
    v.vy = -o->vy;
    v.vz = -o->vz;
    r = func_8016FDC4(pos, &v) >> 1;
    e.vx = pos->vx - v.vx;
    e.vy = pos->vy - v.vy;
    e.vz = pos->vz - v.vz;
    d = (e.vx * n->vx + e.vy * n->vy + e.vz * n->vz) >> 13;
    if (i == 0)
    {
        p->unk484 = d;
    }
    else
    {
        p->unk488 = d;
    }
    return r;
}

void func_80170598(U484 *p, SoundReq req)
{
    if (req.pos == 0)
    {
        p->unk3D4 = 0;
    none:
        p->unk3D8 = 0;
        return;
    }
    if (req.unk4 & 1)
    {
        p->unk3D4 = 0;
    }
    else
    {
        if (func_8017976C() != 0)
        {
            s32 a = func_8017046C(p, 0, req.pos);
            s32 b = func_8017046C(p, 1, req.pos);

            if (a < b)
            {
                p->unk3D4 = a;
                p->unk480 = p->unk484;
            }
            else
            {
                p->unk3D4 = b;
                p->unk480 = p->unk488;
            }
        }
        else
        {
            p->unk3D4 = func_8017046C(p, 0, req.pos);
            p->unk480 = p->unk484;
        }
    }
    if ((req.unk4 & 3) || req.unk28 < p->unk3D4)
    {
        goto none;
    }
    if (p->unk3D4 == 0)
    {
        p->unk3D4 = 1;
    }
    p->unk3D8 = p->unk480 * 90 / p->unk3D4;
}

s32 func_80170704(U47C *p, SoundReq req)
{
    s32 i, full;

    func_80170598((U484 *)p, (SoundReq)req);
    if (req.unk28 < p->unk3D4)
    {
        return 0;
    }
    SsUtGetProgAtr(p->unk3DC[req.unk34], req.unk36, &p->prog);
    full = 0;
    if (p->unk3D0 < p->prog.tones)
    {
        full = 1;
    }
    else if (p->prog.tones >= 24)
    {
        full = 1;
    }
    if (full)
    {
        return 0;
    }
    for (i = 0; i < p->prog.tones; i++)
    {
        s16 v;

        SsUtGetVagAtr(p->unk3DC[req.unk34], req.unk36, i, &p->vag);
        v = func_801716F0(p);
        func_80170C50((UVoice *)p, (SoundReq)req, v);
        p->unk240[i].unk0 = v;
        p->unk240[i].unk2 = p->vag.center;
        p->unk240[i].unk4 = p->vag.shift;
        p->unk240[i].unk6 = p->vag.vol;
        p->unk0[p->unk240[i].unk0].unk0 = req.id;
        p->unk0[p->unk240[i].unk0].unk4 = req.idx;
        p->unk0[p->unk240[i].unk0].unk8 = req.unk20;
        p->unk0[p->unk240[i].unk0].unk10 = i;
        p->unk0[p->unk240[i].unk0].unkC = p->unk3D4;
        p->unk0[p->unk240[i].unk0].unk14 = 1;
    }
    for (i = 0; i < p->prog.tones; i++)
    {
        SsUtKeyOnV(p->unk240[i].unk0, p->unk3DC[req.unk34], req.unk36, i, p->unk240[i].unk2, p->unk240[i].unk4, 0, 0);
    }
    for (i = 0; i < p->prog.tones; i++)
    {
        func_80170DF0(p, (SoundReq)req, i);
    }
    func_80170C14(p, p->prog.tones);
    return 1;
}

void func_80170C14(U47C *p, s16 n)
{
    s32 i;

    for (i = 0; i < n; i++)
    {
        p->unk240[i].unk0 = -1;
        p->unk240[i].unk2 = -1;
        p->unk240[i].unk4 = -1;
        p->unk240[i].unk6 = -1;
    }
}

void func_80170C50(UVoice *v, SoundReq req, s16 voice)
{
    s32 centre = v->unk304;
    s32 pitch = -1;
    s32 note, fine;

    if (req.unk30 != 0)
    {
        note = req.unk14;
        fine = req.unk10;
    }
    else
    {
        if (req.unk14 != -1)
        {
            pitch = (v->unk307 - v->unk306) * req.unk14;
        }
        if (pitch != -1)
        {
            s32 semi = pitch / 100;
            s32 part = pitch - semi * 100;

            if (part > 127)
            {
                part = 127;
            }
            part = part < 0 ? 0 : part;
            v->unk304 = v->unk306 + semi;
            v->unk305 = part * 127 / 100;
        }
        else
        {
            v->unk304 = 60;
            v->unk305 = 0;
        }
        if (v->unk304 < D_801C36B4)
        {
            note = v->unk304;
        }
        else
        {
            note = D_801C36B4;
        }
        if (v->unk305 < D_801C36A4)
        {
            fine = v->unk305;
        }
        else
        {
            fine = D_801C36A4;
        }
    }
    v->attr.voice = 1 << voice;
    v->attr.mask = SPU_VOICE_NOTE | SPU_VOICE_SAMPLE_NOTE;
    v->attr.note = note << 8;
    v->attr.note += fine;
    v->attr.sample_note = centre << 8;
    SpuSetVoiceAttr(&v->attr);
}

void func_80170DF0(U47C *m, SoundReq r, s32 n)
{
    s32 voice = m->unk240[n].unk0;
    s32 vol = ((u8 *)m)[0x321] * D_801C36CC / 127;
    s16 left, right;

    vol = vol * m->unk240[n].unk6 / 127;
    if (m->unk3D4 >= r.unk28)
    {
        vol = 0;
    }
    else if (r.unk24 < m->unk3D4 && r.unk24 != r.unk28)
    {
        vol = vol * (m->unk3D4 - r.unk28) / (r.unk24 - r.unk28);
    }
    if (r.unk18 != -1)
    {
        vol = vol * r.unk18 / 99;
    }
    if (m->unk3D8 > 0)
    {
        right = vol;
        left = vol - vol * m->unk3D8 / 90;
    }
    else if (m->unk3D8 < 0)
    {
        left = vol;
        right = vol - vol * m->unk3D8 / -90;
    }
    else
    {
        right = vol;
        left = vol;
    }
    if (left < 0)
    {
        left = 0;
    }
    if (left > 127)
    {
        left = 127;
    }
    if (right < 0)
    {
        right = 0;
    }
    if (right > 127)
    {
        right = 127;
    }
    SsUtSetVVol(voice, left, right);
}

void func_80171058(U47C *p, SoundReq req)
{
    s32 i;
    s16 v;

    SsUtGetProgAtr(p->unk3DC[req.unk34], req.unk36, &p->prog);
    func_80170598((U484 *)p, SoundReq(req));
    if (req.unk28 >= p->unk3D4)
    {
        for (i = 0; i < p->prog.tones; i++)
        {
            v = func_80171500((Rec18 *)p, SoundReq(req), i);
            if (v != -1)
            {
                SsUtGetVagAtr(p->unk3DC[req.unk34], req.unk36, i, &p->vag);
                p->unk240[i].unk0 = v;
                p->unk240[i].unk6 = p->vag.vol;
                func_80170C50((UVoice *)p, SoundReq(req), v);
                func_80170DF0(p, SoundReq(req), i);
                p->unk0[v].unkC = p->unk3D4;
                p->unk0[v].unk14 = 0;
            }
        }
    }
    else
    {
        func_80171580(p, SoundReq(req));
    }
}

/* the voice playing a request, or -1 */
s16 func_80171500(Rec18 *p, SoundReq req, s16 pri)
{
    s32 i;
    s32 found = -1;
    s32 same;

    for (i = 0; i < 24; i++, p++)
    {
        same = 0;
        if (p->unk0 == req.id)
        {
            if (p->unk4 == req.idx)
            {
                same = p->unk10 == pri;
            }
        }
        if (same)
        {
            found = i;
            break;
        }
    }
    return (s16)found;
}

void func_80171580(U47C *p, SoundReq req)
{
    s32 i;

    for (i = 0; i < 24; i++)
    {
        u16 rr;

        if (p->unk0[i].unk0 == req.id)
        {
            if (req.idx == -1 || p->unk0[i].unk4 == req.idx)
            {
                SpuGetVoiceRR(i, &rr);
                if (rr < 5)
                {
                    SpuSetVoiceRR(i, 5);
                }
                SsUtKeyOffV(i);
                func_8017173C(p, i);
            }
        }
    }
}

void func_80171658(U47C *p)
{
    s32 i;

    for (i = 0; i < 24; i++)
    {
        SpuSetVoiceRR(i, 5);
        SsUtKeyOffV(i);
        func_8017173C(p, i);
        p->unk370[i] = 0;
    }
    SsUtFlush();
}

s32 func_801716DC(U47C *p, s32 i)
{
    return p->unk370[i];
}

s32 func_801716F0(U47C *p)
{
    s32 i;

    for (i = 0; i < 24; i++)
    {
        if (p->unk0[i].unk0 == -1)
        {
            p->unk3D0--;
            return i;
        }
    }
    return -1;
}

void func_8017173C(U47C *p, s16 i)
{
    Rec18 *r;

    p->unk3D0++;
    r = &p->unk0[i];
    r->unk14 = 0;
    if (r->unk0 != -1)
    {
        r->unk0 = -1;
        r->unk4 = -1;
        r->unk8 = -1;
        r->unk10 = -1;
        r->unkC = -1;
    }
}

void func_80171790(U47C *p)
{
    s32 i;

    SsUtFlush();
    for (i = 0; i < 24; i++)
    {
        p->unk370[i] = 0;
    }
    p->unk3D0 = 0;
    for (i = 0; i < 24; i++)
    {
        if (SpuGetKeyStatus(1 << i) != 1)
        {
            if (p->unk0[i].unk14 != 0)
            {
                p->unk0[i].unk14 = 0;
            }
            else
            {
                func_8017173C(p, i);
            }
        }
        if (p->unk0[i].unk8 != -1)
        {
            p->unk370[p->unk0[i].unk8] = 1;
        }
    }
}

s32 func_80171864(U47C *p, u_char *head, u_char *body, s16 i)
{
    p->unk3DC[i] = SsVabTransfer(head, body, -1, 1);
    if (p->unk3DC[i] < 0)
    {
        return 0;
    }
    SsVabTransCompleted(SS_WAIT_COMPLETED);
    return 1;
}

s32 func_801718D8(void *p, s16 v)
{
    return v != -1;
}

void func_801718EC(U47C *p, s16 i)
{
    if (func_801718D8(p, p->unk3DC[i]))
    {
        SsVabClose(p->unk3DC[i]);
        p->unk3DC[i] = -1;
    }
}

void func_8017194C(U47C *p)
{
    s32 i;

    for (i = 0; i < 40; i++)
    {
        func_801718EC(p, i);
    }
}

void func_80171998(U47C *p, s32 v)
{
    p->unk47C = v;
}

void func_801719A4(void *p, s16 type)
{
    SsUtSetReverbType(type);
    func_8017240C();
}

void func_801719D0(void *p, s16 depth)
{
    SsUtSetReverbDepth(depth, depth);
}

void func_801719F8(void)
{
    func_801723EC();
}

s32 func_80171A18(U47C *p, s32 v)
{
    s32 i;

    for (i = 0; i < 24; i++)
    {
        if (p->unk0[i].unk0 == v)
        {
            return p->unk0[i].unkC;
        }
    }
    return -1;
}

} /* extern "C" */
