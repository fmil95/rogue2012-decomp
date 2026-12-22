#include "particles.h"
#include "engine_anim.h"
#include "engine_draw.h"
#include "engine_font.h"
#include "engine_math.h"
#include "funcs_a.h"
#include "game_c.h"
#include "main_b.h"
#include "objects.h"
#include "timer.h"
#include "world.h"

extern "C"
{

u8 D_801823B0[64] = {
    1, 4, 7, 2, 5, 3, 0, 6, 14, 8, 11, 13, 9, 12, 15, 10, 20, 21, 22, 23, 19, 18, 17, 16, 31, 30, 29, 28,
    24, 25, 26, 27, 41, 44, 47, 42, 45, 43, 40, 46, 32, 33, 34, 35, 36, 37, 38, 39, 62, 56, 59, 61, 57,
    60, 63, 58, 48, 49, 50, 51, 52, 53, 54, 55};

s32 D_801C32C0 = 0;
s32 D_801C32C4 = 1;
s32 D_801C32C8 = 9;
s16 D_801C32CC = 0;
u8 D_801C32D0[4] = {4, 4, 4, 0};

Rec12 D_801823F0[150];
Rec12 D_80182AF8[150];
Rec12 D_80183200[20];
Rec12 D_801832F0[20];
#ifdef PLATFORM_PC
SpriteTables rt_sprites;
#else
IdPair D_801833E0[62];
SpriteRect D_801834D8[240];
#endif

static s32 D_801C3788;
static s32 D_801C378C;
static s32 D_801C3790;
static s32 D_801C3794;
static Unk3798 *D_801C3798[2];
static Rec110 D_801C7030[5];
static Rec58 D_801C7580[150];
static Particle D_801CA910[20];
static SpinUv D_801CAE10[80];

void func_8011AC14(ObjRef *a, Vec3 *pos)
{
    s32 done = 0;
    s32 n = 0;
    s32 i = 0;
    Rec110 *r = D_801C7030;

    while (i < 5 && !done)
    {
        if (r->unk103 == 0)
        {
            if ((a->unk10->unk3 & 0x7F) >= 4)
            {
                s32 j;
                s32 *src;
                s32 *dst;
                s32 size;

                r->pos.vx = pos->vx;
                r->pos.vy = pos->vy;
                r->pos.vz = pos->vz;
                memCopyWords((s32 *)&r->head, (s32 *)a->unk14, 9);
                a->unk10->unk18 = (s32 *)&r->head;
                a->unk10->unk4 = 3;
                r->unk101 = 0;
                r->unk102 = 0;
                r->unk103 = 2;
                r->unkF4 = a->unk10;
                src = a->unk14->prims;
                r->head.prims = r->words;
                j = 0;
                do
                {
                    if (j >= a->unk14->unk12)
                    {
                        break;
                    }
                    dst = &r->words[n];
                    size = ((ModelPrim *)src)->len;
                    memCopyWords(dst, src, size);
                    if (j == a->unk14->unk2)
                    {
                        u16 *t = (u16 *)(dst + 3);

                        r->unkFA = t[1];
                        t[1] = r->unkF8;
                    }
                    n += size;
                    src += ((ModelPrim *)src)->len;
                    j++;
                } while (j < 4);
                done = 1;
            }
        }
        r++;
        i++;
    }
}

void func_8011ADE4(void)
{
    s32 i;

    for (i = 0; i < 5; i++)
    {
        D_801C7030[i].unkF8 = 0x3E80 + i * 0x40;
        D_801C7030[i].unkFC = 0;
        D_801C7030[i].unkFE = i + 250;
        D_801C7030[i].unk103 = 0;
    }
}

static inline void clutPosition(s16 *x, s16 *y, Rec110 *r)
{
    *x = (r->unkFA & 0x3F) << 4;
    *y = r->unkFA >> 6;
}
void func_8011AE24(void)
{
    RECT rc;
    u16 buf[256];
    s32 i, j, done;

    for (i = 0; i < 5; i++)
    {
        Rec110 *r = &D_801C7030[i];

        if (r->unk103 != 0)
        {
            func_8013CEBC((SfxDue *)&((SoundBank *)D_801C34F4)->unk8C[0], &r->pos, 0);
            if (r->unk103 == 2)
            {
                clutPosition(&rc.x, &rc.y, r);
                rc.w = 256;
                rc.h = 1;
                MoveImage(&rc, r->unkFC, r->unkFE);
                DrawSync(0);
                r->unk103 = 1;
            }
            else if (r->unk103 == 1)
            {
                clutPosition(&rc.x, &rc.y, r);
                rc.w = 256;
                rc.h = 1;
                StoreImage(&rc, (u_long *)buf);
                j = 0;
                done = 0;
                r->unk100 = 240;
                for (; j < 255 && done == 0; j++)
                {
                    if (buf[j] == 0)
                    {
                        r->unk100 = j - 1;
                        done = 1;
                    }
                }
                r->unk103 = 3;
                DrawSync(0);
            }
            else if (r->unk103 == 3)
            {
                s32 over;

                r->unk102 += r->unk100 >> 6;
                if (r->unk102 > 1)
                {
                    rc.x = r->unk101;
                    rc.y = r->unkFE;
                    rc.w = 1;
                    rc.h = 1;
                    LoadImage(&rc, &D_801C32B0);
                    DrawSync(0);
                    r->unk101++;
                    r->unk102 = 0;
                    over = r->unk101 >= r->unk100 >> 3;
                    if (over)
                    {
                        rc.x = r->unk101 - (r->unk100 >> 3);
                        LoadImage(&rc, &D_801C32B4);
                    }
                    if (r->unk101 > r->unk100 - 2)
                    {
                        r->unk103 = 0;
                        ((Obj *)r->unkF4)->state = 2;
                    }
                }
            }
        }
    }
}

void func_8011B0B0(void)
{
    s32 i;
    Vec3 pos;
    Particle *p;

    D_801C32C0 = 0;
    D_801C32CC = 0;
    func_8016B4CC(D_801823F0, 150, &D_801C3788);
    func_8016B4CC(D_80182AF8, 150, &D_801C378C);
    for (i = 0; i < 150; i++)
    {
        func_8016B504(D_80182AF8, i, &D_801C378C);
    }
    func_8016B4CC(D_80183200, 20, &D_801C3790);
    func_8016B4CC(D_801832F0, 20, &D_801C3794);
    for (i = 0; i < 20; i++)
    {
        func_8016B504(D_801832F0, i, &D_801C3794);
    }
    switch (D_801C34EC->unk12688)
    {
    case 0:
        break;
    case 8:
        pos.vx = 0xB18;
        pos.vy = -0x1708;
        pos.vz = 64;
        p = func_8011D40C(&pos, 0, 0, 63);
        p->vel.vx = 0;
        p->vel.vy = 0;
        p->vel.vz = 8;
        p->unk33 = 0;
        p->unk34 = 40;
        p->unk35 = 7;
        p->unk36 = 0;
        p->unk37 = 25;
        p->unk38 = 0;
        p->unk2A = 8000;
        pos.vx = 0x200;
        pos.vy = -0x1200;
        pos.vz = 64;
        p = func_8011D40C(&pos, 0, 0, 47);
        p->unk28 = pos.vz;
        p->vel.vx = 0;
        p->vel.vy = 0;
        p->vel.vz = 30;
        p->unk33 = 0;
        p->unk34 = 15;
        p->unk35 = 3;
        p->unk36 = 0;
        p->unk37 = 6;
        p->unk38 = 0;
        p->unk2A = 12000;
        p->unk3F = -32;
        break;
    case 1:
        pos.vx = -0x14D8;
        pos.vy = 0x348;
        pos.vz = -24;
        for (i = 0; i < 3; i++)
        {
            p = func_8011D40C(&pos, 0, 0, 51);
            p->unk28 = pos.vz;
            p->vel.vx = 0;
            p->vel.vy = 0;
            p->vel.vz = 0;
            p->unk33 = 0;
            p->unk34 = 60;
            p->unk35 = 15;
            p->unk36 = 0;
            p->unk37 = 4;
            p->unk38 = 1;
            p->unk2A = 4000;
            p->unk32 = 127;
            pos.vx += 240;
        }
        break;
    case 5:
        for (i = 0; i < 3; i++)
        {
            switch (i)
            {
            case 0:
                pos.vx = -0x1B48;
                pos.vy = -0x4E8;
                pos.vz = 0xC90;
                break;
            case 1:
                pos.vx = -0xB48;
                pos.vy = -0x16E8;
                pos.vz = 0xD88;
                break;
            case 2:
                pos.vx = -0x1B48;
                pos.vy = -0x16E8;
                pos.vz = 0xD88;
                break;
            }
            p = func_8011D40C(&pos, 0, 0, 62);
            p->vel.vx = 0;
            p->vel.vy = 0;
            p->vel.vz = 20;
            p->unk33 = 0;
            p->unk34 = 45;
            p->unk35 = 7;
            p->unk36 = 0;
            p->unk37 = 20;
            p->unk38 = 7;
            p->unk2A = 8000;
            p->unk3B = 68;
            p->unk3C = 128;
            p->unk3F = 0;
        }
        pos.vx = 0xFB8;
        pos.vy = 0x180;
        pos.vz = 0x490;
        for (i = 0; i < 4; i++)
        {
            p = func_8011D40C(&pos, 0, 0, 51);
            p->unk28 = pos.vz;
            p->vel.vx = 0;
            p->vel.vy = 0;
            p->vel.vz = 0;
            p->unk33 = 0;
            p->unk34 = 45;
            p->unk35 = 7;
            p->unk36 = 0;
            p->unk37 = 6;
            p->unk38 = 1;
            p->unk2A = 4000;
            p->unk32 = 63;
            pos.vx += 0x400;
        }
        break;
    }
}

void func_8011B4F0(s32 i, SpriteSource *source)
{
    s32 n = source->count;

    if (D_801C32C0 + n < 240)
    {
        grutilsParseSpriteRects(source, &D_801834D8[D_801C32C0], n);
        D_801833E0[i].sub = n;
        D_801833E0[i].id = D_801C32C0;
        D_801C32C0 += n;
    }
}

void func_8011B57C(s32 kind, SpriteObj *m)
{
    u8 *prim;
    SpinUv *r;
    u16 *idx;
    s16 i, j;
    s32 fresh;

    if ((u8)m->unk2 == 0)
    {
        m->unk2 = 1;
        prim = m->prims;
        for (i = 0; i < m->count;)
        {
            r = &D_801CAE10[D_801C32CC];
            r->unk20 = kind == 0x1B7;
            r->unk14 = (s32 *)(prim + 0x18);
            r->unk1C = *r->unk14;
            idx = (u16 *)(prim + 4);
            r->unk8 = (rand() & 0xFFF) + 1;
            if (kind == 0x1B7)
            {
                r->unk18 = (rand() & 0x1FF) + 0x100;
            }
            else
            {
                r->unk18 = (rand() & 0x3FF) + 0x200;
            }
            for (j = 0, fresh = 1; j < D_801C32CC && fresh; j++)
            {
                fresh = D_801CAE10[j].unkC != &m->verts[idx[0]];
            }
            if (fresh)
            {
                r->unkC = &m->verts[idx[0]];
                r->unk10 = &m->verts[idx[1]];
                r->dx = r->unkC->vy >> 3;
                r->dy = -(r->unkC->vx >> 3);
                r->dz = 0;
            }
            else
            {
                r->unkC = 0;
            }
            i++;
            prim += ((ModelPrim *)prim)->len * 4;
            D_801C32CC++;
        }
    }
}

void func_8011B7A4(s32 i, u8 *id, u8 *sub)
{
    *id = D_801833E0[i].id;
    *sub = D_801833E0[i].sub;
}

#ifdef NON_MATCHING
void func_8011B7D4(Vec3 *pos, s32 size, s32 kind)
{
    Vec3 v;
    s32 id, n, bits, mask, half, t;

    bits = Lzc(size & 0xFFFF);
    size *= 2;
    t = 14;
    n = 8;
    v.vz = (size & 0xFFFF) * 2;
    mask = (1 << (31 - bits)) - 1;
    while (n != 0 && v.vz > 0)
    {
        half = mask >> 1;
        v.vx = (rand() & mask) - half;
        n--;
        v.vy = (rand() & mask) - half;
        id = size & 0xFFFF;
        size += 16;
        func_8011D3A4(func_8011BC6C(pos, &v, id, kind, pos->vz, 0), t);
        v.vz -= 4;
        t += 4;
    }
}
#else
INCLUDE_ASM("asm/main/nonmatchings/particles", func_8011B7D4);
#endif

void func_8011B8DC(Unk3798 *p)
{
    D_801C3798[p->unk2] = p;
    D_801C3798[p->unk2]->unk4 = 0;
}

void func_8011B918(u8 v, s32 i)
{
    D_801C3798[i]->unk4 = v;
}

void func_8011B93C(u32 i)
{
    if (i < 150)
    {
        func_8016B574(D_801823F0, i, &D_801C3788);
        func_8016B504(D_80182AF8, i, &D_801C378C);
    }
}

void func_8011B994(Particle *p)
{
    s32 ok = 0;

    if (p && p->slot >= 0)
    {
        ok = p->slot < 20;
    }
    if (ok)
    {
        func_8016B574(D_80183200, p->slot, &D_801C3790);
        func_8016B504(D_801832F0, p->slot, &D_801C3794);
    }
}

SpriteRect *func_8011BA28(s32 i)
{
    return &D_801834D8[D_801833E0[i].id];
}

/* a point of a car (in bytes) in the world */
void func_8011BA5C(Vec3 *out, Car *car, s8 *at)
{
    SVECTOR v;

    v.vx = at[0];
    v.vy = at[1];
    v.vz = at[2];
    mathMulTransVecShort(&car->mat, &v, (VECTOR *)out);
    out->vx = out->vx + car->pos.vx;
    out->vy = out->vy + car->pos.vy;
    out->vz = out->vz + car->pos.vz;
}

s32 func_8011BB04(Spark *s, s32 a)
{
    s32 lo, hi;

    lo = s->pos.vz - s->size;
    if (lo < s->floor)
    {
        hi = s->pos.vz + s->size;
        if (s->floor >= hi)
        {
            func_8011B93C(a);
            return 0;
        }
        s->unk28 = (hi - s->floor) >> 5;
        s->unk20 = (s->pos.vz + ((s->floor - lo) >> 1)) >> 4;
        if (s->unk24 & 0x1000)
        {
            s->unk54 = D_801834D8[s->unk46 + s->unk4F].h * (s->floor - lo) / (hi - lo);
        }
        else
        {
            s->unk54 = D_801834D8[s->unk47].h * (s->floor - lo) / (hi - lo);
        }
    }
    else
    {
        s->unk20 = s->pos.vz >> 4;
        s->unk28 = s->size >> 4;
        s->unk54 = 0;
    }
    return 1;
}

static inline void sparkSprite(Rec58 *p, s32 kind)
{
    p->unk46 = p->unk47 = D_801833E0[kind].id;
    p->unk48 = D_801833E0[kind].sub;
}
static inline u32 sparkGrowth(u32 size, u32 n) { return (size << 12) / (size + n); }
static inline u8 sparkByte(s32 v) { return v < 256 ? v : -1; }
static inline s32 sparkSpread(s32 r, u16 v)
{
    s32 w = v + 512;

    return w - r;
}
static inline void sparkCentre(Rec58 *p)
{
    p->u.vel[0] -= p->unk4A * 4;
    p->u.vel[1] -= p->unk4B * 4;
    p->u.vel[2] -= p->unk4C * 4;
}
static inline void sparkStepBack(Rec58 *p)
{
    p->pos.vx -= p->u.vel[0];
    p->pos.vy -= p->u.vel[1];
    p->pos.vz -= p->u.vel[2];
}
s32 func_8011BC6C(Vec3 *pos, Vec3 *vel, u16 size, s32 kind, s32 e, s32 f)
{
    s32 id = D_801C378C;
    Rec58 *p;
    IdPair *q;
    s32 n;
    u32 rate;

    if (id != -1)
    {
        func_8016B574(D_80182AF8, id, &D_801C378C);
        func_8016B504(D_801823F0, id, &D_801C3788);
        p = &D_801C7580[id];
        if (size == 0)
        {
            size = 1;
        }
        q = &D_801833E0[kind];
        p->unk49 = kind;
        p->unk46 = p->unk47 = q->id;
        p->unk48 = q->sub;
        p->unk24 = f & 1 ? 0x4C00 : 0x4800;
        p->unk34 = 0;
        p->unk4E = p->unk53 = p->unk54 = 0;
        if (f & 2)
        {
            p->unk24 |= 0x100;
            p->u.on.car = (Car *)pos;
            if (vel != 0)
            {
                p->u.on.at[0] = vel->vx;
                p->u.on.at[1] = vel->vy;
                p->u.on.at[2] = vel->vz;
            }
            else
            {
                p->u.on.at[0] = 0;
                p->u.on.at[1] = 0;
                p->u.on.at[2] = 0;
            }
            func_8011BA5C(&p->pos, p->u.on.car, p->u.on.at);
        }
        else
        {
            p->pos.vx = pos->vx << 4;
            p->pos.vy = pos->vy << 4;
            p->pos.vz = pos->vz << 4;
            if (vel != 0)
            {
                p->u.vel[0] = vel->vx << 4;
                p->u.vel[1] = vel->vy << 4;
                p->u.vel[2] = vel->vz << 4;
                p->unk24 |= 1;
            }
            else
            {
                p->u.vel[0] = p->u.vel[1] = p->u.vel[2] = 0;
            }
        }
        p->unk4F = 0;
        switch (kind)
        {
        case 71:
            p->unk34 = sparkGrowth(size, 4);
            p->unk38 = p->unk34 * 400 >> 12;
        case 72:
            sparkSprite(p, 4);
        case 4:
        case 73:
            if (kind == 73)
            {
                sparkSprite(p, 5);
            }
        case 5:
            if (kind != 71)
            {
                p->unk34 = sparkGrowth(size, 12);
                p->unk38 = p->unk34 * 600 >> 11;
            }
            p->unk4C = sparkByte(((size + rand() % size) >> 3) + 16);
            p->unk14 = p->unk38 + 1;
            p->unk3C = (size >> 1) + 5;
            if (p->unk3C > 40)
            {
                p->unk3C = 40;
            }
            p->unk4D = rand() & 7;
            p->unk4A = (rand() & 7) + 7;
            p->unk4B = (rand() & 7) + 7;
            sparkCentre(p);
            p->unk4E = 3;
            p->unk50 = p->unk48;
            p->unk51 = 0;
            p->unk52 = p->unk53 = 20;
            p->unk24 |= 0x1007;
            break;
        case 74:
        {
            n = size;
            rate = n << 12;
            rate /= n + 12;
            sparkSprite(p, 4);
            p->unk34 = rate;
            p->unk38 = p->unk34 * 600 >> 11;
            n += rand() % n;
            n >>= 2;
            p->unk4C = sparkByte(n + 16);
            p->unk14 = p->unk38 + 1;
            p->unk3C = size + 5;
            if (p->unk3C > 80)
            {
                p->unk3C = 80;
            }
            p->unk4D = rand() & 7;
            p->unk4A = (rand() & 7) + 7;
            p->unk4B = (rand() & 7) + 7;
            sparkCentre(p);
            p->unk4E = 3;
            p->unk50 = p->unk48;
            p->unk51 = 0;
            p->unk52 = 10;
            p->unk53 = 20;
            p->unk4F = rand() & (p->unk48 - 1);
            p->unk24 |= 0x3007;
            break;
        }
        case 70:
            rate = size << 12;
            rate /= size + 4;
            sparkSprite(p, 2);
            p->unk49 = 2;
            p->unk34 = rate;
            p->unk38 = p->unk34 * 400 >> 12;
            p->unk14 = p->unk38;
            p->unk3C = size + 10;
            p->unk4D = rand() & 7;
            p->unk4E = 2;
            p->unk24 |= 5;
            break;
        case 52:
            kind += rand() & 7;
            sparkSprite(p, kind);
        case 9:
        case 12:
        {
            n = size;
            p->unk34 = sparkGrowth(n, 4);
            p->unk38 = p->unk34 * 400 >> 12;
            p->unk14 = p->unk38;
            p->unk3C = size + 10;
            p->unk4D = rand() & 7;
            p->unk4A = ((rand() & 7) + 7) >> 2;
            p->unk4B = ((rand() & 7) + 7) >> 2;
            n += rand() % n;
            n >>= 2;
            p->unk4C = sparkByte(n + 16);
            sparkCentre(p);
            p->unk4E = kind == 9 || kind == 12 ? 4 : 6;
            p->unk24 |= 7;
            break;
        }
        case 8:
        case 10:
        case 11:
        case 13:
        case 33:
        case 34:
            p->unk14 = (u16)((size << 4) + 16);
            p->unk38 = (size >> 1) + 32;
            p->unk3C = size + 10;
            p->unk4D = rand() & 7;
            p->unk4A = ((rand() & 7) + 7) >> 1;
            p->unk4B = ((rand() & 7) + 7) >> 1;
            p->unk4C = ((size + rand() % size) >> 3) + 4;
            sparkCentre(p);
            p->unk4E = 2;
            p->unk24 |= 0x3007;
            p->unk50 = p->unk48;
            p->unk51 = 0;
            p->unk52 = 10;
            p->unk53 = 20;
            break;
        case 63:
            sparkSprite(p, 12);
        case 62:
            if (kind == 62)
            {
                sparkSprite(p, 8);
            }
            p->unk14 = (u16)((size << 4) + 16);
            p->unk38 = (size >> 1) + 32;
            p->unk3C = (size << 2) + 10;
            p->unk4D = rand() & 7;
            p->unk4A = ((rand() & 7) + 7) >> 1;
            p->unk4B = ((rand() & 7) + 7) >> 1;
            p->unk4C = ((size + rand() % size) >> 2) + 2;
            sparkCentre(p);
            p->unk24 |= 0x3007;
            p->unk50 = p->unk48;
            p->unk4E = 3;
            p->unk52 = 10;
            p->unk51 = 0;
            p->unk53 = 20;
            p->unk4F = rand() & (p->unk48 - 1);
            break;
        case 7:
        case 26:
            if (kind == 26)
            {
                p->unk38 = 0x6E0;
            }
            else
            {
                p->unk38 = 0x1B80;
            }
            p->unk14 = p->unk38 >> 1;
            p->unk3C = (size >> 3) + 1;
            p->unk4D = 0;
            p->unk24 |= 0x84;
            p->unk55 = 0;
            break;
        case 69:
            sparkSprite(p, 7);
            p->unk38 = 0x6E0;
            p->unk14 = p->unk38 >> 1;
            p->unk3C = (size >> 3) + 1;
            p->unk4D = 0;
            p->unk24 |= 0x8004;
            break;
        case 40:
            p->unk24 |= 0x80;
            p->unk55 = 20;
        case 35:
        case 36:
        {
            s32 life = (size >> 3) + 2;
            s32 twice;

            p->unk14 = size << 4;
            twice = p->unk14 * 2;
            p->unk38 = p->unk14 + twice;
            p->unk3C = life;
            p->unk4D = rand() & 7;
            p->unk24 |= 4;
            break;
        }
        case 14:
        case 15:
            p->unk14 = size << 8;
            p->unk3C = size >> 1;
            p->unk4D = 0;
            p->unk24 |= 1;
            break;
        case 39:
            p->unk14 = size << 7;
            p->unk38 = size << 5;
            p->unk3C = size;
            p->unk24 |= 0x84;
            p->unk55 = 10;
            break;
        case 6:
            p->unk14 = size << 8;
            p->unk3C = size;
            p->unk24 |= 0x81;
            p->unk55 = 0;
            break;
        case 31:
            p->unk24 |= 0x1000;
            p->unk50 = p->unk52 = p->unk53 = p->unk48;
            p->unk51 = rand() % p->unk48;
            p->unk4E = 3;
        case 20:
        case 21:
        case 22:
        case 23:
            p->unk38 = (size << 1) + 40;
            p->unk14 = p->unk38;
            p->unk3C = (size >> 1) + 1;
            p->unk4D = rand() & 7;
            p->unk24 |= 0xD;
            if (kind != 31)
            {
                p->unk4E = 4;
            }
            break;
        case 44:
            p->unk50 = p->unk53 = p->unk48;
            p->unk52 = p->unk48 * 2;
            p->unk51 = rand() % p->unk52;
            p->unk14 = size << 7;
            p->unk3C = 120;
            p->floor = e * 16 - p->unk14;
            p->unk4D = rand() & 7;
            p->unk24 &= ~0x4000;
            p->unk24 |= 0x1049;
            p->unk4E = 2;
            break;
        case 17:
        case 18:
        case 19:
        case 27:
        case 28:
        case 29:
        case 30:
            p->unk24 &= ~0x800;
        case 16:
            p->unk14 = size << 5;
            p->unk3C = 60;
            p->floor = e * 16 + p->unk14;
            p->u.vel[0] = sparkSpread(rand() & 1023, p->u.vel[0]);
            p->u.vel[1] = sparkSpread(rand() & 1023, p->u.vel[1]);
            p->u.vel[2] += rand() & 511;
            p->unk4E = 8;
            p->unk24 &= ~0x4000;
            p->unk24 |= 0x19;
            if (p->unk48 == 1)
            {
                p->unk24 |= 0x200;
                p->unk4D = rand() & 63;
            }
            else
            {
                p->unk24 |= 0x1000;
                p->unk4D = rand() & 7;
                p->unk50 = p->unk48;
                p->unk52 = 40 - Lzc(size);
                p->unk51 = rand() % p->unk52;
                p->unk53 = p->unk48;
            }
            break;
        case 24:
            p->unk4F = rand() & (p->unk48 - 1);
            p->unk14 = size << 6;
            p->pos.vz += p->unk14 * 2;
            if (e > 0)
            {
                p->unk3C = e;
                p->unk24 = 0x5800;
            }
            else
            {
                p->unk3C = 1;
                p->unk24 = 0x5000;
            }
            p->unk4D = rand() & 1;
            p->unk50 = p->unk48;
            p->unk52 = 40 - Lzc(size);
            p->unk51 = rand() % p->unk52;
            p->unk53 = p->unk48;
            p->unk18 = p->unk14 * 2;
            break;
        case 66:
            p->unk4E = 4;
        case 2:
            if (kind != 66)
            {
                p->unk4E = 5;
            }
            p->unk14 = size << 4;
            p->unk38 = p->unk14;
            p->unk3C = size >> 1;
            sparkSprite(p, 25);
            p->unk55 = 5;
            p->unk24 |= 0x80;
        case 25:
            p->unk50 = p->unk52 = p->unk53 = p->unk48;
            p->unk51 = rand() & 15;
            if (kind == 25)
            {
                p->unk14 = size << 4;
                p->unk38 = p->unk14 >> 2;
                p->unk3C = size;
            }
            p->unk4D = rand() & 7;
            p->unk24 |= 0x1005;
            break;
        case 68:
            sparkSprite(p, 24);
            p->unk50 = p->unk52 = p->unk53 = p->unk48;
            p->unk14 = size << 4;
            p->unk38 = p->unk14 >> 2;
            p->unk3C = size;
            p->unk4D = rand() & 7;
            p->unk24 |= 0x1005;
            p->unk51 = rand() & 15;
            break;
        case 46:
            sparkStepBack(p);
            p->unk24 &= ~0x4000;
        case 47:
            p->unk14 = size << 5;
            p->unk18 = vel->vz << 5;
            p->unk38 = size + 3;
            p->unk3A = vel->vz << 4;
            p->unk4D = rand() & 1;
            p->unk3C = 200;
            p->floor = e * 16;
            p->unk4E = 0;
            if (kind == 47)
            {
                p->unk24 &= ~0x800;
            }
            p->unk24 |= 0x2D;
            break;
        case 48:
            sparkStepBack(p);
            p->unk24 |= 0x81;
            p->unk55 = 0;
        case 51:
            p->unk14 = size << 5;
            p->unk38 = size + 3;
            p->unk3C = (size >> 1) + 1;
            p->unk4D = rand() & 7;
            p->unk24 |= 0x8004;
            p->unk4E = 5;
            break;
        case 61:
            p->unk50 = p->unk53 = p->unk48;
            p->unk52 = p->unk48 * 2;
            p->unk51 = rand() & 3;
            p->unk14 = size << 6;
            p->unk3C = 120;
            p->floor = e * 16;
            p->unk4D = rand() & 1;
            p->unk24 &= ~0x4000;
            p->unk24 |= 0x1001;
            p->unk4E = 2;
            break;
        }
        if (p->unk3C == 0)
        {
            p->unk3C = 1;
        }
        if (!(p->unk24 & 0x80))
        {
            s8 z;

            p->unk55 = (p->unk14 >> 8) + 10;
            z = p->unk55;
            p->unk55 = z < 64 ? z : 63;
        }
        p->unk3E = p->unk40 = p->unk3C;
        if (p->unk24 & 0x4000)
        {
            p->unk42 = 0x1000;
            p->unk44 = (p->unk48 << 12) / p->unk3C;
            p->unk2C = ((Rec12 *)D_801834D8)[p->unk46].unk8;
        }
        else
        {
            p->unk2C = 0x808080;
        }
        if (kind != 46 && kind != 24)
        {
            p->unk18 = p->unk14;
        }
        p->unk28 = p->unk18 >> 4;
        p->unk26 = p->unk14 >> 4;
        if (p->unk24 & 0x100)
        {
            p->unk1C = p->pos.vx;
            p->unk1E = p->pos.vy;
            p->unk20 = p->pos.vz;
        }
        else
        {
            p->unk1C = p->pos.vx >> 4;
            p->unk1E = p->pos.vy >> 4;
            if (p->unk24 & 0x20)
            {
                func_8011BB04((Spark *)p, id);
            }
            else
            {
                p->unk20 = p->pos.vz >> 4;
            }
        }
    }
    else
    {
        return -1;
    }
    return id;
}

void func_8011D3A4(s32 i, s32 v)
{
    if (i != -1)
    {
        D_801C7580[i].unk55 = v;
        D_801C7580[i].unk24 |= 0x80;
    }
}

void func_8011D3E4(s32 i, u8 v)
{
    D_801C7580[i].unk4E = v;
}

static inline void particleSet(Particle *p, s16 life, s8 kind)
{
    p->life = life;
    p->unk39 = 5;
    p->unk3A = kind;
    p->unk3C = 0;
    p->unk32 = 0;
    p->unk33 = 0;
    p->unk34 = 20;
    p->unk35 = 7;
    p->unk36 = -1;
    p->unk37 = 4;
    p->unk38 = 0;
    p->unk2A = 32000;
    p->unk3F = -128;
}
Particle *func_8011D40C(void *at, s32 life, s32 moves, s32 kind)
{
    s32 i = D_801C3794;
    Particle *p;

    if (i != -1)
    {
        func_8016B574(D_801832F0, i, &D_801C3794);
        func_8016B504(D_80183200, i, &D_801C3790);
        p = &D_801CA910[i];
        p->slot = i;
        p->unk18 = moves;
        if (p->unk18 == 0)
        {
            p->pos.vx = ((Vec3 *)at)->vx;
            p->pos.vy = ((Vec3 *)at)->vy;
            p->pos.vz = ((Vec3 *)at)->vz;
            p->unk1C = 0;
        }
        else
        {
            p->pos.vx = p->pos.vy = p->pos.vz = 0;
            p->unk1C = (Vec3 *)at;
        }
        p->unk2C = p->unk2D = 0;
        p->unk2E = 24;
        p->unk3E = 0;
        p->rot.vx = p->rot.vy = p->rot.vz = 0;
        particleSet(p, life, kind);
        return p;
    }
    return 0;
}

void func_8011D5A0(Vec3 *pos, Vec3 *vel, s32 spread, s32 up, s32 size, s32 rnd, s32 kind, s32 other, s32 odds, s32 n)
{
    Vec3 v;
    s32 mask = spread * 2 + 1;
    s32 maskUp = up * 2 + 1;
    s32 r;
    s32 usual = kind;
    s32 rare = other;
    s32 left = n;

    do
    {
        u16 sz;

        v.vx = (rand() & mask) - spread;
        v.vy = (rand() & mask) - spread;
        v.vz = (rand() & maskUp) - up;
        sz = size + (rand() & rnd);
        if (vel != 0)
        {
            v.vx += vel->vx;
            v.vy += vel->vy;
            v.vz += vel->vz;
        }
        r = func_8011BC6C(pos, &v, sz, (rand() & 0xFF) < odds ? usual : rare, 0, 0);
        left--;
        if (left == 0)
        {
            break;
        }
    } while (r != -1);
}

void func_8011D704(Vec3 *pos)
{
    Vec3 v;
    s32 a;
    Particle *p;

    v.vx = v.vy = 0;
    v.vz = 80;
    func_8011BC6C(pos, &v, 100, 74, 0, 0);
    for (a = 0; a < 4096; a += 512)
    {
        v.vx = rsin(a) >> 5;
        v.vy = rcos(a) >> 5;
        v.vx >>= 1;
        v.vy >>= 1;
        v.vz = 60;
        func_8011BC6C(pos, &v, (rand() & 31) + 60, 74, 0, 0);
    }
    func_8011BC6C(pos, 0, 100, 14, 0, 0);
    func_8011BC6C(pos, 0, 75, 14, 0, 0);
    func_8011BC6C(pos, 0, 40, 7, 0, 0);
    p = func_8011D40C(pos, 120, 0, 62);
    p->unk34 = 80;
    p->unk35 = 0;
    p->unk36 = -8;
    p->unk37 = 20;
    p->unk38 = 0;
    p->vel.vx = 0;
    p->vel.vy = 0;
    p->vel.vz = 10;
    p->unk33 = 0;
    p = func_8011D40C(pos, 42, 0, 69);
    p->rot.vx = 0;
    p->rot.vy = 0;
    p->rot.vz = 400;
    p->unk3E = 0;
    p->unk34 = 90;
    p->unk35 = 0;
    p->unk36 = 20;
    p->unk37 = 20;
    p->unk38 = 0;
}

void func_8011D8AC(Vec3 *pos, MATRIX *m)
{
    VECTOR v;
    VECTOR at;
    s32 size, kind;

    if (func_80178A70() & 1)
    {
        v.vx = 0x600 - (rand() & 0xC00);
        v.vy = 2800;
        v.vz = 0;
        mathMulTransVec(m, &v, &at);
        func_80124FC8(pos, (Vec3 *)&at, (Vec3 *)&at);
        at.vz = pos->vz + 160;
        v.vx = 64 - (rand() & 0x7F);
        v.vy = 64 - (rand() & 0x7F);
        v.vz = (rand() & 0x1F) + 80;
        size = (rand() & 15) + 65;
        switch (rand() & 7)
        {
        case 0:
            kind = 23;
            break;
        case 1:
            kind = 21;
            break;
        case 2:
            kind = 22;
            break;
        case 3:
            kind = 20;
            break;
        case 4:
            kind = 31;
            break;
        case 5:
            kind = 14;
            size -= 55;
            break;
        case 6:
            kind = 6;
            size -= 55;
            break;
        default:
            kind = 15;
            size -= 55;
            break;
        }
        if (rand() & 1)
        {
            func_8013CAE0((SoundBank *)D_801C34F4, 14, (Vec3 *)&at);
        }
        func_8013CDD4((U298 *)D_801C34F4, (Vec3 *)&at);
        func_8011D3A4(func_8011BC6C((Vec3 *)&at, (Vec3 *)&v, (u16)size, kind, 0, 0), 0);
    }
}

void func_8011DA64(void)
{
    s32 i = D_801C3790;
    Particle *p;
    s32 next;
    Vec3 pos, vel;
    s32 dist, size, kind;

    while (i != -1)
    {
        next = (D_80183200 + i)->unk8;
        p = &D_801CA910[i];
        p->unk39--;
        if (p->unk39 == 0)
        {
            if (p->unk18 != 0)
            {
                func_8011BA5C(&pos, (Car *)p->unk18, &p->unk2C);
                if (p->unk1C != 0)
                {
                    mathMulTransVec(&((Car *)p->unk18)->mat, (VECTOR *)&p->vel, (VECTOR *)&vel);
                    vel.vx += p->unk1C->vx;
                    vel.vy += p->unk1C->vy;
                    vel.vz += p->unk1C->vz;
                }
                else
                {
                    vel.vx = vel.vy = vel.vz = 0;
                }
            }
            else
            {
                pos.vx = p->pos.vx;
                pos.vy = p->pos.vy;
                pos.vz = p->pos.vz;
                vel.vx = p->vel.vx;
                vel.vy = p->vel.vy;
                vel.vz = p->vel.vz;
            }
            p->pos.vx += p->rot.vx;
            p->pos.vy += p->rot.vy;
            p->rot.vz -= p->unk3E;
            p->pos.vz += p->rot.vz;
            p->unk34 += p->unk36;
            p->unk39 = p->unk37 + (p->unk38 & rand());
            if (func_80122F24(D_801C34EC, &pos, (u16)p->unk2A, &dist))
            {
                size = p->unk34 + (p->unk35 & rand());
                kind = (rand() & 0xFF) < p->unk3C ? p->unk3B : p->unk3A;
                if (p->unk32)
                {
                    func_80124CF4(&pos, &pos, p->unk32, p->unk32, 0);
                }
                if (p->unk33)
                {
                    func_80124CF4(&vel, &vel, p->unk33, p->unk33, p->unk33);
                }
                i = func_8011BC6C(&pos, &vel, size, kind, p->unk28, 0);
                if (p->unk3F != -128)
                {
                    func_8011D3A4(i, p->unk3F);
                }
            }
        }
        if (p->life != 0)
        {
            p->life--;
            if (p->life == 0)
            {
                func_8011B994(p);
            }
        }
        i = next;
    }
}

static inline s32 awayFrom(s32 v, s32 at, s32 step)
{
    return at > 0 ? v - step : v + step;
}
static inline s32 awayFrom80(s32 v, s32 at, s32 step)
{
    return at > 80 ? v - step : v + step;
}
static inline s32 absOf(s32 v)
{
    return v < 0 ? -v : v;
}
void func_8011DDD0(s32 a)
{
    u8 *colour;
    s32 id = D_801C3788;
    SpinUv *s;

    if (id != -1)
    {
        do
        {
            Rec12 *link = &D_801823F0[id];
            Rec58 *r = &D_801C7580[id];
            s32 next = link->unk8;
            s32 flags = r->unk24;
            s32 state;

            state = 3;
            r->unk3E--;
            if (r->unk3E <= 0)
            {
                if (flags & 0x400)
                {
                    r->unk3E += r->unk3C;
                    r->unk47 = r->unk46;
                }
                else if (r->unk49 >= 70)
                {
                    IdPair *k;

                    r->unk3C = r->unk49 == 70 ? r->unk3C >> 1 : r->unk3C << 1;
                    r->unk40 = r->unk3C;
                    r->unk3E = r->unk40;
                    k = &D_801833E0[10];
                    r->unk47 = k->id;
                    r->unk46 = r->unk47;
                    r->unk48 = k->sub;
                    r->unk24 |= 0x2800;
                    flags = r->unk24;
                    r->unk2C = ((Rec12 *)D_801834D8)[r->unk46].unk8;
                    r->unk44 = (r->unk48 << 12) / r->unk3C;
                    r->unk42 = 0x1000;
                    if (r->unk38 < 8)
                    {
                        r->unk38 = 8;
                    }
                    r->unk49 = 10;
                    state = 2;
                }
                else
                {
                kill:
                    func_8011B93C(id);
                    id = next;
                    continue;
                }
            }
            if (state & 2)
            {
                if (flags & 4)
                {
                    if (r->unk34 != 0)
                    {
                        r->unk38 = r->unk38 * r->unk34 >> 12;
                    }
                    r->unk14 += r->unk38;
                    r->unk26 = r->unk14 >> 4;
                    if (!(flags & 0x80))
                    {
                        s8 v;

                        r->unk55 = (r->unk14 >> 8) + 10;
                        v = r->unk55;
                        if (v > 63)
                        {
                            v = 63;
                        }
                        r->unk55 = v;
                    }
                    if (flags & 0x20)
                    {
                        r->unk3A += -r->unk3A >> 5;
                        r->unk18 += r->unk3A;
                    }
                    else if (r->unk49 == 0x18)
                    {
                        r->unk18 = r->unk14;
                        r->unk28 = r->unk18 >> 4;
                    }
                    else
                    {
                        r->unk28 = r->unk26;
                    }
                }
                if (flags & 0x100)
                {
                    func_8011BA5C(&r->pos, r->u.on.car, r->u.on.at);
                    r->unk1C = r->pos.vx;
                    r->unk1E = r->pos.vy;
                    r->unk20 = r->pos.vz;
                }
                else if (flags & 1)
                {
                    if (r->unk4E != 0)
                    {
                        r->u.vel[0] -= r->u.vel[0] >> r->unk4E;
                        r->u.vel[1] -= r->u.vel[1] >> r->unk4E;
                        r->u.vel[2] -= r->u.vel[2] >> r->unk4E;
                    }
                    r->pos.vx += r->u.vel[0];
                    r->pos.vy += r->u.vel[1];
                    r->pos.vz += r->u.vel[2];
                    if (r->unk49 == 0x3D)
                    {
                        r->u.vel[2] += 25;
                        if (r->pos.vz > r->floor)
                        {
                            func_8011B93C(id);
                            id = next;
                            continue;
                        }
                    }
                    else if (flags & 8)
                    {
                        r->u.vel[2] -= 25;
                        if (flags & 0x10)
                        {
                            if (r->pos.vz < r->floor)
                            {
                                if (r->u.vel[2] > 0)
                                {
                                    func_8011B93C(id);
                                    id = next;
                                    continue;
                                }
                                r->pos.vz = r->floor * 2 - r->pos.vz;
                                r->u.vel[2] = -r->u.vel[2] >> 1;
                                if (r->u.vel[2] < 125)
                                {
                                    func_8011B93C(id);
                                    id = next;
                                    continue;
                                }
                                r->unk4D ^= rand() & 0x38;
                                r->u.vel[0] -= r->u.vel[0] >> 2;
                                r->u.vel[1] -= r->u.vel[1] >> 2;
                            }
                        }
                        else
                        {
                            if (flags & 0x40)
                            {
                                if (r->pos.vz + r->unk18 <= r->floor)
                                {
                                    func_8011B93C(id);
                                    id = next;
                                    continue;
                                }
                            }
                            if (flags & 0x20)
                            {
                                if (func_8011BB04((Spark *)r, id) == 0)
                                {
                                    id = next;
                                    continue;
                                }
                            }
                        }
                    }
                    if (flags & 2)
                    {
                        r->pos.vx += r->unk4A * 4;
                        r->pos.vy += r->unk4B * 4;
                        r->pos.vz += r->unk4C * 4;
                    }
                    r->unk1C = r->pos.vx >> 4;
                    r->unk1E = r->pos.vy >> 4;
                    if (!(flags & 0x20))
                    {
                        r->unk20 = r->pos.vz >> 4;
                    }
                }
            }
            if (state & 1)
            {
                r->unk42 -= r->unk44;
                r->unk40 -= r->unk48;
                if (r->unk40 <= 0)
                {
                    do
                    {
                        r->unk40 += r->unk3C;
                        r->unk47++;
                    } while (r->unk40 < 0);
                    r->unk42 = 0x1000;
                }
            }
            if (flags & 0x4000)
            {
                colour = (r->unk47 + 1 == r->unk46 + r->unk48
                        ? (flags & 0x400 ? &D_801834D8[r->unk46].r : D_801C32D0)
                        : &D_801834D8[r->unk47 + 1].r);
                LoadAverageCol(&D_801834D8[r->unk47].r, colour, r->unk42, 0x1000 - r->unk42, (u8 *)&r->unk2C);
            }
            if (flags & 0x200)
            {
                r->unk4D = D_801823B0[r->unk4D];
            }
            if (flags & 0x1000)
            {
                for (r->unk51 = r->unk51 - r->unk53; r->unk51 <= 0; r->unk51 = r->unk51 + r->unk52)
                {
                    r->unk4F++;
                    if (r->unk4F == r->unk50)
                    {
                        r->unk4F = 0;
                    }
                }
                if (flags & 0x2000)
                {
                    if (r->unk52 < 0x7F)
                    {
                        r->unk52++;
                    }
                }
            }
            id = next;

        } while (id != -1);
    }
    id = 0;
    if (id < D_801C32CC)
        do
        {
            s = &D_801CAE10[id];

            if (s->unkC != 0)
            {
                if (s->unk20 != 0)
                {
                    s->dx = awayFrom(s->dx, s->unkC->vx, 2);
                    s->dy = awayFrom(s->dy, s->unkC->vy, 2);
                    s->dz = awayFrom(s->dz, s->unkC->vz, 2);
                    if (absOf(s->dx) > 20)
                    {
                        s->dx = s->dx > 0 ? 20 : -20;
                    }
                    if (absOf(s->dy) > 20)
                    {
                        s->dy = s->dy > 0 ? 20 : -20;
                    }
                    if (absOf(s->dz) > 20)
                    {
                        s->dz = s->dz > 0 ? 10 : -10;
                    }
                }
                else
                {
                    s->dx = awayFrom(s->dx, s->unkC->vx, 9);
                    s->dy = awayFrom(s->dy, s->unkC->vy, 9);
                    s->dz = awayFrom80(s->dz, s->unkC->vz, 6);
                }
                s->unkC->vx += s->dx;
                s->unkC->vy += s->dy;
                s->unkC->vz += s->dz;
                if (absOf(s->dy) > 40)
                {
                    s->dy = s->dy > 0 ? 40 : -40;
                }
                s->unk8 += s->unk18;
                if (s->unk8 > 0x1000)
                {
                    s->unk8 = 0x1000;
                    s->unk18 = -s->unk18;
                }
                else if (s->unk8 < 0)
                {
                    s->unk8 = 0;
                    s->unk18 = -s->unk18;
                }
                colour = (u8 *)s->unk14;
                LoadAverageCol((u8 *)&s->unk1C, D_801C32D0, s->unk8, 0x1000 - s->unk8, colour);
            }
        } while (++id < D_801C32CC);
    func_8011DA64();
}

void func_8011E990(void *ot)
{
    s32 id = D_801C3788;
    Prim *spad = (Prim *)PSX_SPAD(0x1F800000);

    if (id != -1)
    {
        func_800F0318(spad, 5);
    }
    while (id != -1)
    {
        Rec58 *r = &D_801C7580[id];
        SpriteRect *s;

        if (r->unk24 & 0x1000)
        {
            s = (SpriteRect *)((u32)&D_801834D8[r->unk46] + r->unk4F * sizeof(SpriteRect));
        }
        else
        {
            s = &D_801834D8[r->unk47];
        }
        if (r->unk24 & 0x8000)
        {
            s32 x, y;
            u8 u0, u1, v0, v1;

            func_800F0318(spad, 5);
            x = r->unk1C + r->unk26;
            y = r->unk1E - r->unk28;
            func_800F0180(spad, x, y, r->unk20);
            x = r->unk1C - r->unk26;
            func_800F0190(spad, x, y, r->unk20);
            y = r->unk1E + r->unk28;
            func_800F01B0(spad, x, y, r->unk20);
            func_800F01A0(spad, r->unk1C + r->unk26, y, r->unk20);
            ((u8 *)spad)[3] |= 0x80;
            u0 = s->u;
            v0 = s->v;
            u1 = u0;
            v1 = v0;
            if (r->unk4D & 1)
            {
                u1 += s->w;
            }
            else
            {
                u0 += s->w;
            }
            if (r->unk4D & 2)
            {
                v1 += s->h;
            }
            else
            {
                v0 += s->h;
            }
            if (r->unk4D & 4)
            {
                func_800F023C(spad, u0, v1);
                func_800F0248(spad, u0, v0);
                func_800F0254(spad, u1, v0);
                func_800F0260(spad, u1, v1);
            }
            else
            {
                func_800F023C(spad, u1, v1);
                func_800F0248(spad, u0, v1);
                func_800F0254(spad, u0, v0);
                func_800F0260(spad, u1, v0);
            }
        }
        else
        {
            func_800F01CC(spad, 2);
            func_800F0180(spad, r->unk1C, r->unk1E, r->unk20);
            func_800F0190(spad, r->unk26, r->unk28, 0);
            func_800F029C(spad, r->unk4D, s->u, s->v, s->w, s->h - r->unk54);
        }
        func_800F0220(spad, r->unk24 & 0x800);
        func_800F012C(spad, r->unk2C);
        func_800F01C0(spad, s->tpage, s->clut);
        func_800F01E8(spad, 0, -r->unk55);
        func_8016679C(ot, spad);
        id = D_801823F0[id].unk8;
    }
}

} /* extern "C" */
