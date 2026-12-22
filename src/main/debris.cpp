#include "debris.h"
#include "engine_anim.h"
#include "engine_draw.h"
#include "engine_math.h"
#include "funcs_a.h"
#include "game_c.h"
#include "game_mode.h"
#include "main_b.h"
#include "particles.h"
#include "timer.h"
#include "trails.h"
#include "world.h"

extern "C"
{

DebrisDef D_801B439C[16] = {
    {{23, -62, 10, 0}, {24, 0, 16}, 9, 8, 0},
    {{-15, -35, 12, 0}, {2, -58, -1}, 7, 5, 0},
    {{0, 0, 14, 0}, {-10, -23, -6}, 7, 5, 0},
    {{0, 2, 25, 0}, {-6, 30, 2}, 5, 4, 0},
    {{0, -67, 20, 0}, {-10, -19, 7}, 6, 4, 0},
    {{0, -92, 18, 0}, {40, 8, -2}, 8, 7, 0},
    {{0, 72, 17, 0}, {-29, -35, -1}, 10, 9, 0},
    {{0, 0, 20, 0}, {40, 8, -2}, 8, 6, 0},
    {{0, 67, 15, 0}, {-29, -35, -1}, 10, 9, 0},
    {{200, -24, 248, 0}, {-6, -3, 74}, 10, 9, 0},
    {{176, -24, 448, 0}, {5, -7, -12}, 10, 9, 0},
    {{-200, -24, 312, 0}, {-26, -27, 93}, 10, 9, 0},
    {{64, -24, 140, 0}, {-43, 23, 120}, 10, 9, 0},
    {{-72, -24, 80, 0}, {-8, -5, 15}, 10, 9, 0},
    {{-72, -8, 312, 0}, {-4, -7, -74}, 10, 9, 0},
    {{0, -8, 408, 0}, {-51, 37, 57}, 10, 9, 0}};

static s32 D_801C3854;
static s32 D_801C3858;
static s16 D_801C385C;
static s16 D_801C385E;
static Vec3 D_801DFF60[200][4];
static Rec12 D_801E24E0[200];
static Rec12 D_801E2E40[200];
static s16 D_801E37A0[200];
static s16 D_801E3930[200];
static s16 D_801E3AC0[200];
static s16 D_801E3C50[200];
static u8 D_801E3DE0[208];
static u8 D_801E3EB0[200];
static Rec28 D_801E3F78[16];

void func_8013D090(void)
{
    SVECTOR up;
    s32 i;

    func_8016B4CC(D_801E24E0, 200, &D_801C3854);
    func_8016B4CC(D_801E2E40, 200, &D_801C3858);
    up.vx = 0;
    up.vy = 0;
    up.vz = -0x1000;
    for (i = 0; i < 200; i++)
    {
        D_801E37A0[i] = 0;
        func_8016B504(D_801E2E40, i, &D_801C3858);
    }
}

static inline void skidStop(s32 id, Player *p)
{
    D_801C31CC.id = id;
    D_801C31CC.idx = p->unk7C4;
    func_8013BEA8((s32)D_801C34F4);
}
static inline void skidId(s32 id)
{
    D_801C31CC.id = id;
}
void func_8013D134(Player *p)
{
    Vec3 v;
    Vec3 w;
    s32 slip = 0;
    s32 i;

    if (p->unk91 == 0)
    {
        s32 turning = p->unk86 != 0 || p->unk7F != 0 || p->unk96 != 0;
        s32 kind = 0;

        if (turning)
        {
            s32 hard = p->unk7F != 0 || p->unk96 != 0;

            if (hard)
            {
                slip = 1;
                kind = 2;
            }
            else if (p->unk7A4 > p->unkC8)
            {
                s32 d = p->unk1F8 - p->unk1FC.vz;

                mathBoundAngle(&d);
                if (ABS(d) > 113)
                {
                    slip = 1;
                }
            }
            if (slip && func_8013DB18(p, (U4C *)&p->wheels[2]) != 0)
            {
                if (p->unk829 != 0)
                {
                    if (p->unk96 != 0)
                    {
                        func_801254DC(&v, (rand() & 15) - 7, (rand() & 7) - 80, rand() & 7);
                        mathMulTransVec(&p->unk738->mat, (VECTOR *)&v, (VECTOR *)&w);
                        w.vx = (w.vx >> 1) + p->unk244.vx;
                        w.vy = (w.vy >> 1) + p->unk244.vy;
                        w.vz = (w.vz >> 1) + p->unk244.vz;
                    }
                    else
                    {
                        w.vx = (p->unk244.vx >> 1) + (rand() & 15) - 7;
                        w.vy = (p->unk244.vy >> 1) + (rand() & 15) - 7;
                        w.vz = (p->unk244.vz >> 1) + (rand() & 7);
                    }
                    func_8011BC6C(&p->wheels[2].pos, &w, (rand() & 3) + 6, (rand() & 1) + 33, 0, 0);
                    func_8011BC6C(&p->wheels[3].pos, &w, (rand() & 3) + 6, (rand() & 1) + 33, 0, 0);
                }
                else if (kind == 0)
                {
                    func_8013D7BC(p, 0);
                    func_8013D7BC(p, 1);
                }
                func_8013D7BC(p, 2);
                func_8013D7BC(p, 3);
                p->unk9C = 1;
            }
        }
        {
            s32 spray = p->unk829 != 0 && (p->wheels[0].unk4A == 2 || p->wheels[1].unk4A == 2 || p->unk9F != 0);

            if (spray)
            {
                s32 col = func_80133AE0(p->unk7C0, p->unk78);
                s32 size = (p->unk7A4 >> 8) + 12;

                if (p->unk7C0 >> 4 != 16)
                {
                    w.vx = (p->unk244.vx >> 2) - (p->unk244.vy >> 4);
                    w.vy = (p->unk244.vy >> 2) + (p->unk244.vx >> 4);
                    w.vz = 0;
                    func_8011BC6C(rand() & 1 ? &p->wheels[0].pos : &p->wheels[3].pos, &w, (u16)size, 48, col, 0);
                    w.vx = (p->unk244.vx >> 2) + (p->unk244.vy >> 4);
                    w.vy = (p->unk244.vy >> 2) - (p->unk244.vx >> 4);
                    w.vz = 0;
                    func_8011BC6C(rand() & 1 ? &p->wheels[1].pos : &p->wheels[2].pos, &w, (u16)size, 48, col, 0);
                }
            }
        }
        {
            s32 rough = p->wheels[0].unk4A == 2 || p->wheels[1].unk4A == 2 || p->wheels[2].unk4A == 2 || p->wheels[3].unk4A == 2 || p->unk9F != 0;

            if (rough)
            {
                func_8013CD5C((U25C *)D_801C34F4, p->unk7A4 * 127 / p->unk25C, &p->unk1E4, 10);
            }
        }
    }
    if (!slip && p->unk9C != 0)
    {
        for (i = 0; i < 4; i++)
        {
            p->wheels[i].unk48 = -1;
            p->wheels[i].unk4E = 0;
            p->wheels[i].unk50 = 0;
            p->wheels[i].unk51 = 0;
        }
        skidStop(3, p);
        p->unk9C = 0;
    }
    if (p->unk9C != 0)
    {
        s32 lift = p->wheels[0].unk4A == 0 || p->wheels[0].unk4A == 6 || p->wheels[1].unk4A == 0 || p->wheels[1].unk4A == 6 || p->wheels[2].unk4A == 0 || p->wheels[2].unk4A == 6 || p->wheels[3].unk4A == 0 || p->wheels[3].unk4A == 6;

        if (lift)
        {
            if (p->unk96 != 0)
            {
                skidId(4);
            }
            else
            {
                skidId(3);
            }
            D_801C31CC.idx = p->unk7C4;
            soundSetPos(&p->unk1E4);
            func_8013BDCC((s32 *)D_801C34F4, 0, 0);
        }
    }
}

void func_8013D7BC(Player *p, s32 i)
{
    VECTOR half, side;
    s32 done = 0;
    s32 on, k, n;
    s32 most;
    Wheel *w = &p->wheels[i];

    on = p->unk829 != 0 && func_8013DB18(p, (U4C *)w) != 0;
    if (on)
    {
        if (p->unk738->rot.vz != p->unk1F8)
        {
            mathMulTransVec(&p->unk738->mat, (VECTOR *)&w->unk24, (VECTOR *)&w->pos);
            func_80124FC8(&p->unk738->pos, &w->pos, &w->pos);
        }
        if (w->unk48 >= 0)
        {
            done = func_8013DD50(p, w);
        }
        if (done == 0)
        {
            k = D_801C3858;
            if (k == -1)
            {
                n = 0;
                most = n;
                for (k = D_801C3854; k != -1; k = D_801E24E0[k].unk8)
                {
                    if (D_801E37A0[k] > most)
                    {
                        most = D_801E37A0[k];
                        n = k;
                    }
                }
                k = n;
            }
            else
            {
                func_8016B574(D_801E2E40, k, &D_801C3858);
                func_8016B504(D_801E24E0, k, &D_801C3854);
            }
            if (p->unk208.vy == 0)
            {
                func_8013DBB4(p, (U4E *)w, k);
            }
            else
            {
                half.vx = p->unk170 >> 1;
                half.vy = 0;
                half.vz = 0;
                mathMulTransVec(&p->unk1A4, &half, &side);
                D_801E3EB0[k] = 0;
                if (p->unk208.vy > 0)
                {
                    func_80125050((Vec3 *)&side, &w->pos, &D_801DFF60[k][0]);
                    func_80124FC8((Vec3 *)&side, &w->pos, &D_801DFF60[k][1]);
                    func_80124FC8((Vec3 *)&side, &w->unkC, &D_801DFF60[k][3]);
                    func_80125050((Vec3 *)&side, &w->unkC, &D_801DFF60[k][2]);
                    D_801E3DE0[k] = 1;
                }
                else
                {
                    func_80125050((Vec3 *)&side, &w->pos, &D_801DFF60[k][3]);
                    func_80124FC8((Vec3 *)&side, &w->pos, &D_801DFF60[k][2]);
                    func_80124FC8((Vec3 *)&side, &w->unkC, &D_801DFF60[k][1]);
                    func_80125050((Vec3 *)&side, &w->unkC, &D_801DFF60[k][0]);
                    D_801E3DE0[k] = 0;
                }
                D_801E3930[k] = p->unk738->rot.vz;
            }
            w->unk48 = k;
            D_801E3C50[k] = w->unk4A;
            D_801E37A0[k] = 0;
            D_801E3AC0[k] = 0;
        }
    }
}

s32 func_8013DB18(Player *p, U4C *q)
{
    s32 r = 1;

    if (q->unk4C)
    {
        r = 0;
    }
    else
    {
        switch (q->unk4A)
        {
        case 2:
        case 7:
        case 8:
        case 9:
            r = 0;
            break;
        }
    }
    if (D_801C34EC->unk12688 == 7)
    {
        s32 in = 0;

        if (p->unk1E4.vy > 0xA00)
        {
            in = p->unk1E4.vz < 400;
        }
        if (in)
        {
            r = 0;
        }
    }
    return r;
}

/* the ribbon i gets the segment from p to at */
void func_8013DBB4(Player *p, U4E *at, s32 i)
{
    Vec3 v;
    VECTOR w;
    s32 flip;

    D_801E3930[i] = p->unk70E;
    D_801E3EB0[i] = 1;
    if (at->unk4E == 0)
    {
        at->unk4F = p->unk70E > 0;
        flip = at->unk4F;
    }
    else
    {
        flip = at->unk4F == 0;
    }
    v.vx = 0;
    v.vy = 8;
    v.vz = 0;
    mathMulTransVec(&p->unk3C->mat, (VECTOR *)&v, &w);
    if (flip)
    {
        func_80125050((Vec3 *)&w, &at->unk0, &D_801DFF60[i][0]);
        func_80124FC8((Vec3 *)&w, &at->unk0, &D_801DFF60[i][1]);
        func_80124FC8((Vec3 *)&w, &at->unkC, &D_801DFF60[i][3]);
        func_80125050((Vec3 *)&w, &at->unkC, &D_801DFF60[i][2]);
    }
    else
    {
        func_80125050((Vec3 *)&w, &at->unk0, &D_801DFF60[i][3]);
        func_80124FC8((Vec3 *)&w, &at->unk0, &D_801DFF60[i][2]);
        func_80124FC8((Vec3 *)&w, &at->unkC, &D_801DFF60[i][1]);
        func_80125050((Vec3 *)&w, &at->unkC, &D_801DFF60[i][0]);
    }
}

s32 func_8013DD50(Player *p, Wheel *w)
{
    VECTOR v;
    Vec3 d;
    VECTOR out;
    s32 done;
    s32 n;

    done = 0;
    if (p->unk208.vy == 0)
    {
        if (D_801E3EB0[w->unk48] != 0)
        {
            done = 1;
            if (w->unk50 == 0 || w->unk51 == 0)
            {
                if (w->unk4F != 0)
                {
                    func_80125050(&w->pos, &D_801DFF60[w->unk48][3], &d);
                }
                else
                {
                    func_80125050(&w->pos, &D_801DFF60[w->unk48][1], &d);
                }
                if (func_801250C8(&d, 0) < 0x50)
                {
                    v.vx = 0;
                    v.vy = 8;
                    v.vz = 0;
                    mathMulTransVec(&p->unk3C->mat, &v, &out);
                    if ((w->unk4F != 0 && w->unk50 == 0) || (w->unk4F == 0 && w->unk51 != 0))
                    {
                        if (D_801E3930[w->unk48] < p->unk70E)
                        {
                            func_80125050((Vec3 *)&out, &w->pos, &D_801DFF60[w->unk48][0]);
                            func_80124FC8((Vec3 *)&out, &w->pos, &D_801DFF60[w->unk48][1]);
                        }
                        else
                        {
                            if (w->unk51 == 0)
                            {
                                done = 0;
                            }
                            w->unk50 = 1;
                        }
                    }
                    else
                    {
                        if ((w->unk4F == 0 && w->unk51 == 0) || (w->unk4F != 0 && w->unk50 != 0))
                        {
                            if (D_801E3930[w->unk48] > p->unk70E)
                            {
                                func_80125050((Vec3 *)&out, &w->pos, &D_801DFF60[w->unk48][2]);
                                func_80124FC8((Vec3 *)&out, &w->pos, &D_801DFF60[w->unk48][3]);
                            }
                            else
                            {
                                if (w->unk50 == 0)
                                {
                                    done = 0;
                                }
                                w->unk51 = 1;
                            }
                        }
                    }
                    D_801E3930[w->unk48] = p->unk70E;
                }
            }
        }
        else
        {
            w->unk4E = 0;
            w->unk50 = 0;
            w->unk51 = 0;
        }
    }
    else if (D_801E3EB0[w->unk48] == 0)
    {
        if (D_801E3C50[w->unk48] == w->unk4A && D_801E3DE0[w->unk48] == (p->unk208.vy > 0))
        {
            if (p->unk208.vy > 0)
            {
                func_80125050(&w->pos, &D_801DFF60[w->unk48][3], &d);
            }
            else
            {
                func_80125050(&w->pos, &D_801DFF60[w->unk48][1], &d);
            }
            n = func_801250C8(&d, 0);
            if (n < 0x50)
            {
                done = 1;
            }
            else if (n < 0xA0)
            {
                s32 a;
                a = p->unk738->rot.vz - D_801E3930[w->unk48];
                D_801E3AC0[w->unk48] += ABS(a);
                if (D_801E3AC0[w->unk48] < 0x44)
                {
                    done = 1;
                }
            }
        }
    }
    if (done)
    {
        if (p->unk208.vy != 0)
        {
            v.vx = p->unk170 >> 1;
            v.vy = 0;
            v.vz = 0;
            mathMulTransVec(&p->unk1A4, &v, &out);
            if (p->unk208.vy > 0)
            {
                func_80125050((Vec3 *)&out, &w->pos, &D_801DFF60[w->unk48][0]);
                func_80124FC8((Vec3 *)&out, &w->pos, &D_801DFF60[w->unk48][1]);
            }
            else
            {
                func_80125050((Vec3 *)&out, &w->pos, &D_801DFF60[w->unk48][2]);
                func_80124FC8((Vec3 *)&out, &w->pos, &D_801DFF60[w->unk48][3]);
            }
            D_801E3930[w->unk48] = p->unk738->rot.vz;
        }
    }
    return done;
}

void func_8013E2D0(void *ot)
{
    Prim *spad = (Prim *)PSX_SPAD(0x1F800000);
    s16 last;
    s32 i, j, c;

    func_800F0318(spad, 3);
    func_800F0220(spad, 1);
    func_800F01E8(spad, 0, -2);
    last = -1;
    i = D_801C3854;
    while (1)
    {
        if (i == -1)
        {
            break;
        }
        D_801E37A0[i] += timerGetFrameTicks();
        if (D_801E37A0[i] > 480)
        {
            func_8016B574(D_801E24E0, i, &D_801C3854);
            func_8016B504(D_801E2E40, i, &D_801C3858);
        }
        else
        {
            if (D_801E3C50[i] != last)
            {
                last = D_801E3C50[i];
                switch (last)
                {
                case 0:
                case 2:
                case 4:
                case 6:
                case 7:
                case 8:
                case 9:
                default:
                    c = 0xF0F0F;
                    break;
                case 1:
                    switch (D_801C34EC->unk12688)
                    {
                    case 1:
                    default:
                        c = 0x11142A;
                        break;
                    case 6:
                    case 7:
                        c = 0xF0F40;
                        break;
                    case 2:
                        c = 0x152850;
                        break;
                    }
                    break;
                case 3:
                    c = 0x527C94;
                    break;
                case 5:
                    c = 0x527C94;
                    if (D_801C34EC->unk12688 == 10)
                    {
                        c = 0x264064;
                    }
                    break;
                case 10:
                    c = 0xAAAACC;
                    break;
                case 11:
                    c = 0x234D4F;
                    break;
                case 12:
                    c = 0x505050;
                    break;
                }
                func_800F012C(spad, c);
            }
            for (j = 0; j < 4; j++)
            {
                func_800F0154(spad, j, &D_801DFF60[i][j]);
            }
            func_8016679C(ot, spad);
        }
        i = D_801E24E0[i].unk8;
    }
}

void func_8013E560(void)
{
    s32 i;

    D_801C385E = 0;
    D_801C385C = 0;
    for (i = 0; i < 16; i++)
    {
        D_801E3F78[i].unk24 = 3;
        D_801E3F78[i].cs = 0;
    }
}

void func_8013E598(Obj *o)
{
    if (OBJ_TYPE(o) < 0x488)
    {
        D_801E3F78[OBJ_TYPE(o) - 0x474].obj = o;
        D_801C385C++;
    }
    else if (D_801C385E < 7)
    {
        D_801E3F78[D_801C385E++ + 9].obj = o;
    }
}

void func_8013E62C(void)
{
    s32 i;

    for (i = 0; i < 16; i++)
    {
        if (i < 7)
        {
            D_801E3F78[i].cs = dbInitCsForAModel(0);
            if (D_801E3F78[i].cs)
            {
                D_801E3F78[i].cs->unkD = 0;
                D_801E3F78[i].cs->unkC = 0;
            }
        }
        else
        {
            D_801E3F78[i].cs = D_801E3F78[i - 7].cs;
        }
    }
}

void func_8013E6C8(Rec28 *r)
{
    switch (r->unk24)
    {
    case 0:
        break;
    case 1:
        func_8011B994((Particle *)r->unk8);
        break;
    case 2:
        func_80112368((Player *)r->unk8);
        break;
    }
    if (r->cs)
    {
        func_8011BC6C(&r->cs->pos, 0, 10, 0x48, 0, 0);
        r->cs->unkC = 0;
        r->cs->obj = 0;
    }
    r->unk24 = 3;
}

void func_8013E77C(Vec3 *pos, MATRIX *m, s32 z, s32 row)
{
    s32 first, i, n, speed, spin, lift, x, y, most;
    Rec28 *r;
    DebrisDef *d;
    Car *car;
    Vec3 color;

    switch (row)
    {
    case 17:
        first = 1;
        break;
    case 16:
        first = 2;
        break;
    case 15:
        first = 9;
        break;
    default:
        first = 0;
        break;
    }
    r = &D_801E3F78[first];
    d = &D_801B439C[first];
    i = first;
    for (n = i + 7; i < n; i++, r++, d++)
    {
        if (r->cs == 0)
        {
            break;
        }
        if (r->cs->obj != 0)
        {
            func_8013E6C8(r);
        }
        car = r->cs;
        car->unkC = 1;
        car->obj = r->obj;
        r->unk20 = z;
        r->unk22 = d->weight;
        r->unk23 = d->spin;
        speed = 70 - r->unk22 * 4;
        spin = 1800 - (r->unk23 << 7);
        if (row == 15)
        {
            speed *= 2;
        }
        r->vel.vx = d->pos.vx * 16 + (rand() & 1023) - 512;
        r->vel.vy = d->pos.vy * 16 + (rand() & 1023) - 512;
        lift = d->pos.vz * 16 + 1500;
        x = r->vel.vx;
        y = r->vel.vy;
        if (ABS(x) >= ABS(y))
        {
            most = r->vel.vx;
        }
        else
        {
            most = r->vel.vy;
        }
        most = lift - ABS(most);
        r->vel.vz = most;
        func_8016FC78(&r->vel, &r->vel, speed);
        func_80125490((s32 *)&car->mat, (s32 *)m);
        mathMulTransVecShort(m, &d->pos, (VECTOR *)&car->pos);
        car->pos.vx += pos->vx;
        car->pos.vy += pos->vy;
        car->pos.vz += pos->vz;
        r->rot.vx = rand() % spin - (spin >> 1);
        r->rot.vy = rand() % spin - (spin >> 1);
        r->rot.vz = rand() % spin - (spin >> 1);
        switch (rand() & 3)
        {
        case 0:
            r->unk8 = func_8011D40C(0, 500, (s32)car, 0x44);
            r->unk8->unk2C = d->color[0];
            r->unk8->unk2D = d->color[1];
            r->unk8->unk2E = d->color[2];
            r->unk8->unk32 = 0;
            r->unk8->unk34 = 10;
            r->unk8->unk35 = 7;
            r->unk8->unk36 = 0;
            r->unk8->unk37 = 2;
            r->unk8->unk38 = 0;
            r->unk24 = 1;
            break;
        case 1:
            r->unk24 = 0;
            break;
        case 2:
            color.vx = d->color[0];
            color.vy = d->color[1];
            color.vz = d->color[2];
            r->unk8 = (Particle *)func_80112DE0(&r->cs->pos, &r->cs->mat, 0, &color, 8, 10, 4, 4, 500);
            r->unk24 = 2;
            break;
        default:
            r->unk8 = func_8011D40C(0, 500, (s32)car, 0x14);
            r->unk8->unk2C = d->color[0];
            r->unk8->unk2D = d->color[1];
            r->unk8->unk2E = d->color[2];
            r->unk8->unk32 = 0;
            r->unk8->vel.vx = 3;
            r->unk8->vel.vy = 3;
            r->unk8->vel.vz = 3;
            r->unk8->unk33 = 3;
            r->unk8->unk34 = 17;
            r->unk8->unk35 = 3;
            r->unk8->unk36 = 0;
            r->unk8->unk37 = 1;
            r->unk8->unk38 = 1;
            r->unk24 = 1;
            break;
        }
    }
}

static inline s32 rec28Live(Rec28 *r)
{
    return r->unk24 != 3 && r->cs != 0 && r->cs->obj != 0;
}
static inline s32 rec28Landed(Rec28 *r, Car *cs)
{
    return r->unk20 >= cs->pos.vz;
}
void func_8013ED18(void)
{
    MATRIX m;
    s32 t1;
    s32 t4;

    Rec28 *r = D_801E3F78;
    s32 n = D_801C385E == 0 ? D_801C385C : 16;
    while (--n != -1)
    {
        if (rec28Live(r))
        {
            Car *cs = r->cs;

            r->vel.vz -= r->vel.vz >> r->unk22;
            t1 = r->vel.vz;
            cs->pos.vz += t1;
            r->vel.vz -= 2;
            if (rec28Landed(r, cs))
            {
                func_8013E6C8(r);
            }
            else
            {
                s32 t2;

                r->vel.vx -= r->vel.vx >> r->unk22;
                t2 = r->vel.vx;
                cs->pos.vx += t2;
                r->vel.vy -= r->vel.vy >> r->unk22;
                t4 = r->vel.vy;
                cs->pos.vy += t4;
                r->rot.vx -= r->rot.vx >> r->unk23;
                r->rot.vy -= r->rot.vy >> r->unk23;
                r->rot.vz -= r->rot.vz >> r->unk23;
                RotMatrixYXZ(&r->rot, &m);
                MulMatrix(&cs->mat, &m);
            }
        }
        r++;
    }
}

} /* extern "C" */
