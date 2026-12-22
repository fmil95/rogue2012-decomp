#include "wheels.h"
#include "engine_interp.h"
#include "engine_math.h"
#include "game_a.h"
#include "world.h"

extern "C"
{

static Obj *D_801E41F8[18][4][2];
static s32 D_801E4438[18][4][2];
static s16 D_801E4678[20][2];
static s16 D_801E46C8[18][2];

void func_8013EEFC(void)
{
    s32 i;

    for (i = 0; i < 18; i++)
    {
        s32 j;

        for (j = 0; j < 4; j++)
        {
            s32 k;

            for (k = 0; k < 2; k++)
            {
                D_801E41F8[i][j][k] = 0;
                D_801E4438[i][j][k] = 0;
            }
        }
        D_801E4678[i][0] = 0;
        D_801E4678[i][1] = 0;
        D_801E46C8[i][0] = 0;
        D_801E46C8[i][1] = 0;
    }
}

void func_8013EF98(s32 a, Obj *o, s32 b)
{
    s32 n = o->hdr.f.unk2;

    if (n != 0)
    {
        n--;
    }
    if (OBJ_KIND(o) == 5)
    {
        D_801E4438[a][n][b] = o->unk20;
    }
    else if (OBJ_KIND(o) == 4)
    {
        D_801E4438[a][n][b] = o->unkC;
    }
    else
    {
        n = 0;
    }
    D_801E41F8[a][n][b] = o;
}

void func_8013F050(Player *p)
{
    SVECTOR rot;
    Obj *o, *body;
    s32 *out;
    Wheel *w;
    s32 i, kind, turn, step, v;

    if (p->unkF4 == 0)
    {
        if (p->unk7C0 == 272)
        {
            s32 rate = p->unk7D4 * 5;

            v = p->unkF8 * rate;
            v -= v * p->unk7A4 / p->unk25C;
            if (v > 341)
            {
                v = 341;
            }
            else if (v < 0)
            {
                v = 0;
            }
            p->unk704 = func_80176CBC(p->unk704, v, 5);
            p->unk6F0 = 0;
        }
    }
    else
    {
        func_8013F4DC(p);
        func_8013F810(p);
        kind = p->unk7C0 >> 4;
        if (D_801E41F8[kind][0][p->unk78])
        {
            for (i = 0; i < 4; i++)
            {
                o = D_801E41F8[kind][i][p->unk78];
                w = &p->wheels[i];
                if (OBJ_KIND(o) == 5)
                {
                    body = o;
                    turn = p->unk208.vy + p->unk260;
                    if (p->unk7C0 == 144)
                    {
                        if (p->unkD0 < ABS(turn))
                        {
                            if (turn > 0)
                            {
                                D_801E46C8[kind][p->unk78] += 443;
                            }
                            else
                            {
                                D_801E46C8[kind][p->unk78] -= 443;
                            }
                        }
                        else
                        {
                            D_801E46C8[kind][p->unk78] += turn * 443 / p->unkD0;
                        }
                        mathBoundSAngle(&D_801E46C8[kind][p->unk78]);
                        rot.vx = D_801E46C8[kind][p->unk78];
                    }
                    else
                    {
                        rot.vx = 0;
                    }
                    rot.vy = 0;
                    if (i < 2)
                    {
                        v = func_801254B0(p->unk214.vz * 568 / p->unkE0, 568);
                    }
                    else
                    {
                        v = 0;
                    }
                    D_801E4678[kind][p->unk78] = func_80176C1C(D_801E4678[kind][p->unk78], v, 5);
                    rot.vz = D_801E4678[kind][p->unk78];
                    if (turn < 0)
                    {
                        rot.vz = -rot.vz;
                    }
                    if (p->unk7C0 == 144)
                    {
                        if (i & 2)
                        {
                            rot.vz = -rot.vz;
                        }
                    }
                    RotMatrixYXZ(&rot, (MATRIX *)&body->state);
                    out = &body->unk20;
                }
                else
                {
                    out = &o->unkC;
                }
                step = w->unk44 + D_801E4438[kind][i][p->unk78];
                if (w->unk4C)
                {
                    *out = func_80176CBC(*out, step, 9);
                }
                else
                {
                    *out = step;
                }
            }
        }
        if (p->unk7C0 == 208)
        {
            func_800FE8EC((Player *)p);
        }
    }
}

void func_8013F4DC(Player *p)
{
    MATRIX m;
    VECTOR at;
    VECTOR out;
    SVECTOR rot;
    s32 i, on, v, least;
    Wheel *w;

    rot.vx = p->unk6F0 + p->unk704;
    rot.vy = p->unk6F2 + p->unk706;
    rot.vz = 0;
    RotMatrixYXZ(&rot, &m);
    for (i = 0; i < 4; i++)
    {
        w = &p->wheels[i];
        if (w->unk4C != 0)
        {
            if (w->unk34 > 60)
            {
                w->unk46 = 0;
                w->unk44 = p->unk6B8;
            }
            else
            {
                on = p->unk81 != 0 || w->unk34 > 20;
                if (on)
                {
                    w->unk46 = func_80176CBC(w->unk46, 0, 5);
                    w->unk44 = func_80176CBC(w->unk44, p->unk6B8, 9);
                }
            }
        }
        else
        {
            at.vx = w->unk24.vx;
            at.vy = w->unk24.vy;
            at.vz = w->unk24.vz;
            mathMulTransVec(&m, &at, &out);
            w->unk44 = (w->unk24.vz - out.vz) << 4;
            v = (w->pos.vz - w->unk30) / p->unk7D4 >> 1;
            if (w->unk42 < v)
            {
                w->unk42 = MIN(v, p->unk6B4);
                w->unk40 = -w->unk42;
                w->unk4D = 1;
            }
            if (w->unk42 != 0)
            {
                least = 64;
                v = ABS(w->unk42) >> 1;
                if (v >= least)
                {
                    least = v;
                }
                v = least;
                if (w->unk4D != 0)
                {
                    w->unk46 += v;
                    if (w->unk46 + w->unk44 > w->unk42)
                    {
                        w->unk46 = w->unk42 - w->unk44;
                        w->unk4D = 0;
                    }
                }
                else
                {
                    w->unk46 >>= 1;
                    w->unk42 = w->unk46;
                }
            }
            w->unk44 += w->unk46;
            if (w->unk44 > p->unk6B4)
            {
                w->unk44 = p->unk6B4;
            }
            else if (w->unk44 < p->unk6B8)
            {
                w->unk44 = p->unk6B8;
            }
        }
    }
}

void func_8013F810(Player *p)
{
    s32 v, a, b, f, spd, turn, want, rate, r;

    if (p->unk91 != 0)
    {
        if (p->unk706 != 0)
        {
            p->unk706 = func_80176C1C(p->unk706, 0, 3);
        }
        if (p->unk704 != 0)
        {
            p->unk704 = func_80176CBC(p->unk704, 0, 3);
        }
        if (p->unk6F0 != 0)
        {
            p->unk6F0 = func_80176CBC(p->unk6F0, 0, 3);
        }
        if (p->unk6F2 != 0)
        {
            p->unk6F2 = func_80176CBC(p->unk6F2, 0, 3);
        }
        return;
    }
    v = p->unk214.vz;
    if (v > p->unkE0)
    {
        v = p->unkE0;
    }
    else if (v < -p->unkE0)
    {
        v = -p->unkE0;
    }
    turn = p->unk7A4 * v * p->unk108 / (p->unkE0 * p->unk25C);
    p->unk706 = func_80176C1C(p->unk706, turn, 5);
    want = p->unkF8 * p->unk7D4;
    want -= want * p->unk7A4 / p->unk25C;
    if (want > p->unk150)
    {
        want = p->unk150;
    }
    else if (want < -p->unk150)
    {
        want = -p->unk150;
    }
    if (p->unk804 != 0)
    {
        p->unk704 -= p->unk150 - (p->unk150 - 11) * p->unk7A4 / p->unk25C;
    }
    else
    {
        rate = 5;
        if (p->unk7D != 0)
        {
            rate = 9;
        }
        p->unk704 = func_80176CBC(p->unk704, -want, rate);
    }
    if (p->unk6CC != 0)
    {
        p->unk6FC += p->unk702;
        if (p->unk6FC < 0x1000)
        {
            spd = p->unkD0 >> 3;
            ratan2(p->unk6B4 >> 4, p->unk176);
            if (p->unk7A4 > spd)
            {
                a = p->unk6E8;
                b = p->unk6EA;
            }
            else
            {
                a = p->unk6E8 * p->unk208.vy / spd;
                b = p->unk6EA * p->unk208.vy / spd;
            }
            p->unk6F0 = rsin(p->unk6FC) * a >> 12;
            p->unk6F2 = rsin(p->unk6FC) * b >> 12;
        }
        else
        {
            p->unk6FC -= 0x1000;
            f = 0;
            if (p->unk6F8 <= 0)
            {
                r = rand() & 5;
                f = r == 1;
            }
            else if (p->unk6FA <= 0)
            {
                f = 1;
            }
            if (f == 0)
            {
                p->unk6FA--;
                p->unk6E8 >>= 1;
                p->unk6EA >>= 1;
            }
            else
            {
                func_8013FD30(p, p->unk6C8, p->unk6D0, 0);
            }
        }
    }
    else if (p->unk6C8 != 0)
    {
        func_8013FD30(p, p->unk6C8, p->unk6D0, 0);
    }
}

void func_8013FD30(Player *p, s32 a, s32 b, s32 c)
{
    s32 on, amp, mask, k;

    if (p->unk6F8 <= 0)
    {
        p->unk6C8 = a;
        p->unk6D0 = b;
    }
    on = p->unk6CC >= a && p->unk6FA > 0;
    if (!on)
    {
        p->unk6CC = a;
        p->unk6F8 = c;
        p->unk6FA = c;
        p->unk6FC = 0;
        switch (a)
        {
        case 5:
            amp = 113;
            mask = 31;
            k = 0;
            break;
        case 4:
            amp = 68;
            mask = 31;
            k = 0;
            break;
        case 3:
            amp = 45;
            mask = 15;
            k = 1;
            break;
        case 2:
            amp = 22;
            mask = 7;
            k = 3;
            break;
        case 1:
        default:
            amp = 5;
            mask = 1;
            k = 5;
            break;
        }
        p->unk6FA = (rand() & k) + 1;
        if (b == 0 || b == 2)
        {
            if (rand() & 1)
            {
                amp = -amp;
            }
            p->unk6E0 = amp;
        }
        else
        {
            p->unk6E0 = 0;
        }
        if (b == 1 || b == 2)
        {
            if (rand() & 1)
            {
                amp = -amp;
            }
            p->unk6E2 = amp;
        }
        else
        {
            p->unk6E2 = 0;
        }
        p->unk700 = 342;
        p->unk702 = 342;
        if (p->unk6E0 > 0)
        {
            p->unk6E8 = p->unk6E0 - (rand() & mask);
        }
        else if (p->unk6E0 < 0)
        {
            p->unk6E8 = p->unk6E0 + (rand() & mask);
        }
        if (p->unk6E2 > 0)
        {
            p->unk6EA = p->unk6E2 - (rand() & mask);
        }
        else if (p->unk6E2 < 0)
        {
            p->unk6EA = p->unk6E2 + (rand() & mask);
        }
    }
}
}
