#include "trails.h"
#include "engine_anim.h"
#include "engine_draw.h"
#include "engine_math.h"
#include "funcs_a.h"
#include "hud.h"
#include "main_b.h"
#include "particles.h"
#include "timer.h"
#include "world.h"

extern "C"
{

Rec12 D_80180B3C[20];
Rec12 D_80180C2C[20];
U12 D_80180D1C;
s32 D_801C32A8;
s32 D_801C32AC;

static U25A D_801C3FC0[20];

void func_80111068(U1122D0 *p, s32 v)
{
    p->unk10 = v;
    p->unk4B = 0;
    func_801122A0(p);
    func_801122D0(p);
    func_80112308(p);
    func_80112338(p);
}

void func_801110B0(U1122D0 *a)
{
    s32 up, down, left, right;
    s32 kind = func_8016BDC0(a->unk10);
    s32 one;

    if (kind == 5 || kind == 7)
    {
        s32 v;

        right = 0;
        down = 0;
        left = 0;
        up = 0;
        v = ((s32 (*)(s32, s32))func_80124DAC)(2, a->unk10);
        if (v >= 126)
        {
            up = 1;
        }
        else if (v < -125)
        {
            left = 1;
        }
        v = ((s32 (*)(s32, s32))func_80124DAC)(3, a->unk10);
        if (v >= 126)
        {
            down = 1;
        }
        else if (v < -125)
        {
            right = 1;
        }
    }
    else
    {
        if (func_8016B6DC(0x10, a->unk10))
        {
            up = func_8016B6DC(0x8000, a->unk10);
            left = func_8016B6DC(0x2000, a->unk10);
            down = func_8016B6DC(0x1000, a->unk10);
            right = func_8016B6DC(0x4000, a->unk10);
        }
        else
        {
            right = 0;
            down = 0;
            left = 0;
            up = 0;
            func_801122A0(a);
        }
    }
    if (a->unk2D[4] != 0 || a->unk36[4] != 0 || a->unk3E[4] != 0)
    {
        func_801122A0(a);
    }
    else if (a->unk24[0] == 0 && a->unk24[2] == 0 && a->unk24[4] == 0)
    {
        a->unk24[0] = up;
        a->unk24[2] = left;
        a->unk24[4] = down;
        a->unk14 = 0;
    }
    else if (a->unk24[0] != 0)
    {
        a->unk24[2] = a->unk24[4] = 0;
        if (a->unk24[1] == 0)
        {
            if (left)
            {
                a->unk24[1] = 1;
                a->unk14 = 0;
            }
            else if (down)
            {
                a->unk24[0] = 0;
                a->unk24[4] = 1;
            }
        }
        else if (a->unk2C == 0)
        {
            if (down)
            {
                a->unk0 = 1;
            }
            else if (right)
            {
                a->unk0 = 4;
            }
            if (a->unk0 != -1)
            {
                a->unk2C = 1;
                a->unk14 = 0;
                func_801122D0(a);
                func_80112308(a);
                func_80112338(a);
            }
        }
    }
    else if (a->unk24[2] != 0)
    {
        if (a->unk24[3] == 0)
        {
            if (up)
            {
                a->unk24[3] = 1;
                a->unk14 = 0;
            }
            else if (down)
            {
                a->unk24[2] = 0;
                a->unk24[4] = 1;
            }
        }
        else if (a->unk2C == 0)
        {
            if (down)
            {
                a->unk0 = 2;
            }
            else if (right)
            {
                a->unk0 = 3;
            }
            if (a->unk0 != -1)
            {
                a->unk2C = 1;
                a->unk14 = 0;
                func_801122D0(a);
                func_80112308(a);
                func_80112338(a);
            }
        }
    }
    else if (a->unk24[4] != 0)
    {
        if (a->unk24[5] == 0)
        {
            if (right)
            {
                a->unk24[5] = 1;
                a->unk2B = 0;
                a->unk14 = 0;
            }
            else if (left)
            {
                a->unk24[5] = 1;
                a->unk2B = 1;
                a->unk14 = 0;
            }
        }
        else if (a->unk24[6] == 0)
        {
            if (a->unk2B != 0)
            {
                if (a->unk2C == 0 && right)
                {
                    a->unk0 = 0;
                    a->unk14 = 0;
                }
            }
            else
            {
                one = 0;
                if (!func_8016B6DC(8, a->unk10))
                {
                    one = 1;
                }
                else if (!func_8016B6DC(4, a->unk10))
                {
                    one = 1;
                }
                if (one)
                {
                    if (up)
                    {
                        a->unk0 = 5;
                    }
                    if (left)
                    {
                        a->unk0 = 6;
                    }
                }
            }
        }
    }
    if (a->unk0 != -1)
    {
        a->unk2C = 1;
        a->unk14 = 0;
        func_801122D0(a);
        func_80112308(a);
        func_80112338(a);
    }
    a->unk14 += timerGetFrameTicks();
    if (a->unk14 >= 31)
    {
        func_801122A0(a);
    }
}

void func_80111528(U1122D0 *a)
{
    s32 held, any, on, show;

    if (a->unk4B != 0)
    {
        held = func_8016B6DC(4, a->unk10) && func_8016B6DC(8, a->unk10);
        if (held)
        {
            if (a->unk2D[4] == 0)
            {
                if (func_8016B6DC(0x1000, a->unk10))
                {
                    a->unk46 = 1;
                }
                else if (func_8016B6DC(0x4000, a->unk10))
                {
                    a->unk47 = 1;
                }
                else if (func_8016B6DC(0x8000, a->unk10))
                {
                    a->unk48 = 1;
                }
                else if (func_8016B6DC(0x2000, a->unk10))
                {
                    a->unk49 = 1;
                }
                any = 0;
                if (a->unk46 != 0)
                {
                    any = 1;
                }
                else if (a->unk47 != 0)
                {
                    any = 1;
                }
                else if (a->unk48 != 0)
                {
                    any = 1;
                }
                else if (a->unk49 != 0)
                {
                    any = 1;
                }
                if (any)
                {
                    a->unk2D[4] = 1;
                    a->unk18 = 0;
                    if (func_8016B6DC(2, a->unk10))
                    {
                        a->unk4A = 1;
                    }
                }
            }
            else if (a->unk2D[8] == 0)
            {
                if (a->unk46 != 0)
                {
                    if (a->unk2D[5] == 0)
                    {
                        if (func_8016B6DC(0x4000, a->unk10))
                        {
                            a->unk2D[5] = 1;
                            a->unk18 = 0;
                        }
                    }
                    else if (a->unk2D[6] == 0)
                    {
                        if (func_8016B6DC(0x8000, a->unk10))
                        {
                            a->unk2D[6] = 1;
                            a->unk18 = 0;
                            a->unk2D[7] = 1;
                        }
                        else if (func_8016B6DC(0x1000, a->unk10))
                        {
                            a->unk2D[6] = 1;
                            a->unk18 = 0;
                            a->unk2D[7] = 0;
                        }
                    }
                    else if (a->unk2D[7] != 0)
                    {
                        if (func_8016B6DC(0x2000, a->unk10))
                        {
                            a->unk4 = 0;
                        }
                    }
                    else if (func_8016B6DC(2, a->unk10))
                    {
                        a->unk4 = 1;
                    }
                }
                else if (a->unk48 != 0)
                {
                    if (a->unk2D[5] == 0)
                    {
                        if (func_8016B6DC(0x2000, a->unk10))
                        {
                            a->unk2D[5] = 1;
                            a->unk18 = 0;
                        }
                    }
                    else if (a->unk2D[6] == 0)
                    {
                        if (func_8016B6DC(0x8000, a->unk10))
                        {
                            a->unk2D[6] = 1;
                            a->unk18 = 0;
                        }
                    }
                    else if (func_8016B6DC(0x2000, a->unk10))
                    {
                        a->unk4 = 2;
                    }
                }
                if (a->unk4 != -1)
                {
                    if (a->unk4A != 0)
                    {
                        if (func_8016B6DC(2, a->unk10))
                        {
                            a->unk4 = 3;
                        }
                    }
                    a->unk2D[8] = 1;
                    a->unk18 = 0;
                }
            }
        }
        on = func_8016B6DC(4, a->unk10) && func_8016B6DC(8, a->unk10) && func_8016B6DC(1, a->unk10) && func_8016B6DC(0x100, a->unk10) && !func_8016B6DC(2, a->unk10) && !func_8016B6DC(0x10, a->unk10) && !func_8016B6DC(0x40, a->unk10);
        if (on)
        {
            a->unk4B = 0;
            func_8010B62C(&D_801C34EC->unk6220, 95, 1);
            func_80120064(D_801C34EC, a->unk10, 0x40);
        }
    }
    else
    {
        on = func_8016B6DC(4, a->unk10) && func_8016B6DC(8, a->unk10) && func_8016B6DC(2, a->unk10) && func_8016B6DC(0x100, a->unk10) && !func_8016B6DC(1, a->unk10) && !func_8016B6DC(0x10, a->unk10) && !func_8016B6DC(0x40, a->unk10);
        if (on)
        {
            a->unk4B = 1;
            func_8010B62C(&D_801C34EC->unk6220, 94, 0);
        }
    }
    show = a->unk2D[4] != 0 && a->unk18 != 0;
    if (show)
    {
        func_801122A0(a);
        func_80112308(a);
        func_80112338(a);
    }
    a->unk18 += (s16)timerGetFrameTicks();
    if ((s32)a->unk18 > 30)
    {
        if (a->unk2D[4] != 0)
        {
            a->unk46 = 0;
            a->unk47 = 0;
            a->unk48 = 0;
            a->unk49 = 0;
        }
        func_801122D0(a);
    }
}

void func_80111AC4(U1122D0 *a)
{
    s32 on;

    if (a->unk4B == 0)
    {
        return;
    }
    on = 0;
    if (a->unk2D[4] != 0)
    {
        on = 1;
    }
    else if (a->unk3E[4] != 0)
    {
        on = 1;
    }
    if (on)
    {
        func_80112308(a);
    }
    else if (a->unk36[0] == 0)
    {
        a->unk36[0] = func_8016B6DC(4, a->unk10);
        a->unk1C = 0;
    }
    else if (a->unk36[1] == 0)
    {
        if (func_8016B6DC(2, a->unk10))
        {
            a->unk36[1] = 1;
            a->unk1C = 0;
        }
    }
    else if (a->unk36[2] == 0)
    {
        if (func_8016B6DC(8, a->unk10))
        {
            a->unk36[2] = 1;
            a->unk1C = 0;
        }
    }
    else if (a->unk36[3] == 0)
    {
        if (func_8016B6DC(2, a->unk10))
        {
            a->unk36[3] = 1;
            a->unk1C = 0;
            a->unk46 = 0;
            a->unk47 = 0;
            a->unk48 = 0;
            a->unk49 = 0;
        }
    }
    else if (a->unk36[4] == 0)
    {
        if (func_8016B6DC(0x1000, a->unk10))
        {
            a->unk46 = 1;
        }
        else if (func_8016B6DC(0x4000, a->unk10))
        {
            a->unk47 = 1;
        }
        else if (func_8016B6DC(0x8000, a->unk10))
        {
            a->unk48 = 1;
        }
        else if (func_8016B6DC(0x2000, a->unk10))
        {
            a->unk49 = 1;
        }
        on = 0;
        if (a->unk46 != 0)
        {
            on = 1;
        }
        else if (a->unk47 != 0)
        {
            on = 1;
        }
        else if (a->unk48 != 0)
        {
            on = 1;
        }
        else if (a->unk49 != 0)
        {
            on = 1;
        }
        if (on)
        {
            a->unk36[4] = 1;
            a->unk1C = 0;
        }
    }
    else if (a->unk36[7] == 0)
    {
        if (a->unk48 != 0)
        {
            if (a->unk36[5] == 0)
            {
                if (func_8016B6DC(0x2000, a->unk10))
                {
                    a->unk36[5] = 1;
                    a->unk1C = 0;
                }
            }
            else if (a->unk36[6] == 0)
            {
                if (func_8016B6DC(0x4000, a->unk10))
                {
                    a->unk36[6] = 1;
                    a->unk1C = 0;
                }
            }
            else if (func_8016B6DC(0x1000, a->unk10))
            {
                a->unk8 = 0;
            }
        }
        else if (a->unk46 != 0)
        {
            if (a->unk36[5] == 0)
            {
                if (func_8016B6DC(0x4000, a->unk10))
                {
                    a->unk36[5] = 1;
                    a->unk1C = 0;
                }
            }
            else if (a->unk36[6] == 0)
            {
                if (func_8016B6DC(0x1000, a->unk10))
                {
                    a->unk36[6] = 1;
                    a->unk1C = 0;
                }
            }
            else if (func_8016B6DC(0x4000, a->unk10))
            {
                a->unk8 = 1;
            }
        }
        if (a->unk8 != -1)
        {
            a->unk36[7] = 1;
            a->unk1C = 0;
        }
    }
    on = a->unk36[4] != 0 && a->unk1C != 0;
    if (on)
    {
        func_801122A0(a);
        func_801122D0(a);
        func_80112338(a);
    }
    a->unk1C += (s16)timerGetFrameTicks();
    if ((s32)a->unk1C > 30)
    {
        if (a->unk36[4] != 0)
        {
            a->unk46 = 0;
            a->unk47 = 0;
            a->unk48 = 0;
            a->unk49 = 0;
        }
        func_80112308(a);
    }
}

void func_80111EC4(U1122D0 *a)
{
    s32 on;

    if (a->unk4B == 0)
    {
        return;
    }
    on = 0;
    if (a->unk2D[4] != 0)
    {
        on = 1;
    }
    else if (a->unk36[4] != 0)
    {
        on = 1;
    }
    if (on)
    {
        func_80112338(a);
    }
    else if (a->unk3E[0] == 0)
    {
        a->unk3E[0] = func_8016B6DC(4, a->unk10);
        a->unk20 = 0;
    }
    else if (a->unk3E[1] == 0)
    {
        if (func_8016B6DC(2, a->unk10))
        {
            a->unk3E[1] = 1;
            a->unk20 = 0;
        }
    }
    else if (a->unk3E[2] == 0)
    {
        if (func_8016B6DC(0x10, a->unk10))
        {
            a->unk3E[2] = 1;
            a->unk20 = 0;
        }
    }
    else if (a->unk3E[3] == 0)
    {
        if (func_8016B6DC(0x40, a->unk10))
        {
            a->unk3E[3] = 1;
            a->unk20 = 0;
        }
    }
    else if (a->unk3E[4] == 0)
    {
        if (func_8016B6DC(0x1000, a->unk10))
        {
            a->unk46 = 1;
        }
        else if (func_8016B6DC(0x4000, a->unk10))
        {
            a->unk47 = 1;
        }
        else if (func_8016B6DC(0x8000, a->unk10))
        {
            a->unk48 = 1;
        }
        else if (func_8016B6DC(0x2000, a->unk10))
        {
            a->unk49 = 1;
        }
        on = 0;
        if (a->unk46 != 0)
        {
            on = 1;
        }
        else if (a->unk47 != 0)
        {
            on = 1;
        }
        else if (a->unk48 != 0)
        {
            on = 1;
        }
        else if (a->unk49 != 0)
        {
            on = 1;
        }
        if (on)
        {
            a->unk3E[4] = 1;
            a->unk20 = 0;
        }
    }
    else if (a->unk3E[7] == 0)
    {
        if (a->unk46 != 0)
        {
            if (a->unk3E[5] == 0)
            {
                if (func_8016B6DC(0x4000, a->unk10))
                {
                    a->unk3E[5] = 1;
                    a->unk20 = 0;
                }
            }
            else if (a->unk3E[6] == 0)
            {
                if (func_8016B6DC(0x8000, a->unk10))
                {
                    a->unk3E[6] = 1;
                    a->unk20 = 0;
                }
            }
            else if (func_8016B6DC(2, a->unk10))
            {
                a->unkC = 1;
            }
        }
        else if (a->unk48 != 0)
        {
            if (a->unk3E[5] == 0)
            {
                if (func_8016B6DC(0x2000, a->unk10))
                {
                    a->unk3E[5] = 1;
                    a->unk20 = 0;
                }
            }
            else if (a->unk3E[6] == 0)
            {
                if (func_8016B6DC(0x8000, a->unk10))
                {
                    a->unk3E[6] = 1;
                    a->unk20 = 0;
                }
            }
            else if (func_8016B6DC(0x2000, a->unk10))
            {
                a->unkC = 0;
            }
        }
        if (a->unkC != -1)
        {
            a->unk3E[7] = 1;
            a->unk20 = 0;
        }
    }
    on = a->unk3E[4] != 0 && a->unk20 != 0;
    if (on)
    {
        func_801122A0(a);
        func_801122D0(a);
        func_80112308(a);
    }
    a->unk20 += (s16)timerGetFrameTicks();
    if ((s32)a->unk20 > 30)
    {
        if (a->unk3E[4] != 0)
        {
            a->unk46 = 0;
            a->unk47 = 0;
            a->unk48 = 0;
            a->unk49 = 0;
        }
        func_80112338(a);
    }
}

void func_801122A0(U1122D0 *p)
{
    p->unk24[0] = 0;
    p->unk24[1] = 0;
    p->unk24[2] = 0;
    p->unk24[3] = 0;
    p->unk24[4] = 0;
    p->unk24[5] = 0;
    p->unk24[6] = 0;
    p->unk2C = 0;
    p->unk0 = -1;
}

void func_801122D0(U1122D0 *p)
{
    p->unk2D[0] = 0;
    p->unk2D[1] = 0;
    p->unk2D[2] = 0;
    p->unk2D[3] = 0;
    p->unk2D[4] = 0;
    p->unk2D[5] = 0;
    p->unk2D[6] = 0;
    p->unk2D[7] = 0;
    p->unk2D[8] = 0;
    p->unk4 = -1;
    p->unk4A = 0;
}

void func_80112308(U1122D0 *p)
{
    p->unk36[0] = 0;
    p->unk36[1] = 0;
    p->unk36[2] = 0;
    p->unk36[3] = 0;
    p->unk36[4] = 0;
    p->unk36[5] = 0;
    p->unk36[6] = 0;
    p->unk36[7] = 0;
    p->unk8 = -1;
}

void func_80112338(U1122D0 *p)
{
    p->unk3E[0] = 0;
    p->unk3E[1] = 0;
    p->unk3E[2] = 0;
    p->unk3E[3] = 0;
    p->unk3E[4] = 0;
    p->unk3E[5] = 0;
    p->unk3E[6] = 0;
    p->unk3E[7] = 0;
    p->unkC = -1;
}

void func_80112368(Player *p)
{
    if (p)
    {
        p->unk254 |= 0x800;
    }
}

void func_80112388(void)
{
    if (D_80180D1C.unk10)
    {
        func_80125518(&D_80180D1C.unk0, 0, -16, 8);
        D_80180D1C.unk8 = 50;
        D_80180D1C.unkF = 3;
        D_80180D1C.unkC = 16;
        D_80180D1C.unkE = 0;
        D_80180D1C.unkA = 0;
        D_80180D1C.unk10 = 0;
        D_80180D1C.unk11 = 2;
    }
}

void func_801123F8(void)
{
    s32 i;

    func_8016B4CC(D_80180B3C, 20, &D_801C32A8);
    func_8016B4CC(D_80180C2C, 20, &D_801C32AC);
    D_80180D1C.unk10 = 1;
    func_80112388();
    for (i = 0; i < 20; i++)
    {
        func_8016B504(D_80180C2C, i, &D_801C32AC);
    }
}

void func_80112484(U25A *p, Vec3 *out)
{
    SVECTOR v;
    s32 h = (u16)p->unk25A >> 1;

    if (p->unk254 & 0x10000)
    {
        func_801254DC(out, ((Vec3 *)p)->vx << 5, (((Vec3 *)p)->vy << 5) + h, ((Vec3 *)p)->vz << 5);
    }
    else
    {
        func_80125518(&v, p->unk24C[0] << 5, p->unk24C[1] << 5, p->unk24C[2] << 5);
        if (p->unk254 & 0x80)
        {
            v.vy += h;
        }
        else
        {
            v.vz += h;
        }
        mathMulTransVecShort(p->unk8, &v, (VECTOR *)out);
        out->vx += p->unk0->vx << 5;
        out->vy += p->unk0->vy << 5;
        out->vz += p->unk0->vz << 5;
    }
}

void func_801125C4(U25A *p, Spray *out, s16 i)
{
    SVECTOR sv;
    VECTOR v;

    if (i != 0)
    {
        v.vx = (u16)p->unk25A;
    }
    else
    {
        v.vx = -(u16)p->unk25A;
    }
    func_80125518(&sv, v.vx >> 1, 0, -p->unk25A);
    if (p->unk254 & 0x80)
    {
        sv.vy = sv.vz;
        sv.vz = 0;
    }
    if (p->unk254 & 0x10000)
    {
        func_80125518(&out->unk10[i], sv.vx, sv.vy, sv.vz);
        func_801254DC((Vec3 *)&v, sv.vx, sv.vy, sv.vz);
    }
    else
    {
        mathMulTransVecShort(p->unk8, &sv, &v);
        func_80125518(&out->unk10[i], v.vx, v.vy, v.vz);
    }
    if (p->unk254 & 0x10)
    {
        func_80125518(&out->unk20[i], v.vx << p->unk263 >> 4, v.vy << p->unk263 >> 4, v.vz << p->unk263 >> 4);
    }
    if (p->unk254 & 4)
    {
        out->unk20[i].vx += 127 - (rand() & 0x7F) * 2;
        out->unk20[i].vy += 127 - (rand() & 0x7F) * 2;
        out->unk20[i].vz += 127 - (rand() & 0x7F) * 2;
    }
}

void func_801127C0(U25A *p, Spray *out)
{
    SVECTOR sv;
    VECTOR v;
    s16 n;
    s32 fuzzy;

    func_80112484(p, (Vec3 *)out);
    func_801125C4(p, out, 0);
    func_801125C4(p, out, 1);
    n = 0;
    if (p->unk263 != 0)
    {
        n = (u16)p->unk25A << p->unk263 >> 4;
    }
    if (p->unk254 & 0x80)
    {
        func_80125518(&sv, 0, n, p->unk258 * 32);
    }
    else
    {
        func_80125518(&sv, 0, -p->unk258 * 32, n);
    }
    if (p->unk254 & 0x10000)
    {
        func_80125518(&out->unk30, sv.vx, sv.vy, sv.vz);
    }
    else
    {
        if (p->unk4 != 0)
        {
            sv.vx += ((Vec3 *)p->unk4)->vx << 5 >> 6;
            sv.vy += ((Vec3 *)p->unk4)->vy << 5 >> 6;
            sv.vz += ((Vec3 *)p->unk4)->vz << 5 >> 6;
        }
        mathMulTransVecShort(p->unk8, &sv, &v);
        func_80125518(&out->unk30, v.vx, v.vy, v.vz);
    }
    fuzzy = p->unk254 & 8 || p->unk254 & 4;
    if (fuzzy)
    {
        out->unk38.vx = 127 - (rand() & 0xFE);
        out->unk38.vy = 127 - (rand() & 0xFE);
        out->unk38.vz = ((u16)p->unk25A >> 3) + (rand() & 0x7F);
        out->unk30.vx -= out->unk38.vx;
        out->unk30.vy -= out->unk38.vy;
        out->unk30.vz -= out->unk38.vz;
    }
}

U25A *func_801129F4(Vec3 *pos, MATRIX *mat, s32 c, s32 kind)
{
    s32 i = D_801C32AC;
    U25A *p;
    Spray *s;

    if (i != -1)
    {
        func_8016B574(D_80180C2C, i, &D_801C32AC);
        func_8016B504(D_80180B3C, i, &D_801C32A8);
        p = &D_801C3FC0[i];
        func_8011B7A4(kind, &p->unk267, &p->unk268);
        p->unk254 = 0x2009;
        p->unk0 = pos;
        p->unk8 = mat;
        p->unk4 = c;
        p->unk265 = 0;
        p->unk266 = D_801834D8[p->unk267].w - 1;
        p->unk258 = D_80180D1C.unk8;
        p->unk24C[0] = D_80180D1C.unk0.vx;
        p->unk24C[1] = D_80180D1C.unk0.vy;
        p->unk24C[2] = D_80180D1C.unk0.vz;
        p->unk25C = D_80180D1C.unkA;
        if (D_80180D1C.unkA != 0)
        {
            p->unk254 |= 0x8000;
        }
        if (D_80180D1C.unkE != 0)
        {
            p->unk263 = D_80180D1C.unkE;
            p->unk254 |= 0x30;
        }
        p->unk26A = 10;
        p->unk269 = D_80180D1C.unkF;
        p->unk25A = D_80180D1C.unkC << 5;
        if (D_80180D1C.unk11 != 2)
        {
            p->unk261 = D_80180D1C.unk11;
        }
        else
        {
            p->unk261 = 2;
        }
        p->unk262 = -31;
        p->unk26B = kind;
        switch (kind)
        {
        case 0:
            p->unk26A = 5;
            p->unk254 = 0x100;
            p->unk264 = (p->unk266 + 1) >> 2;
            break;
        case 45:
            p->unk26A = 0;
            p->unk254 = 0x200;
            break;
        case 32:
            p->unk26A = 3;
            p->unk254 = 0x2000;
            break;
        case 3:
        case 43:
            p->unk26A = 5;
            p->unk254 = 0x2000;
            break;
        case 37:
        case 38:
            p->unk26A = 5;
            p->unk254 = 0x100;
            break;
        case 50:
            p->unk254 &= ~8;
            p->unk254 |= 0x4106;
            p->unk26A = 0;
            p->unk261 = 0;
            p->unk264 = 0;
            break;
        case 64:
        case 65:
            p->unk261 = 0;
        case 67:
            p->unk254 &= ~8;
            p->unk254 |= 0x506;
            func_8011B7A4(kind == 65 ? 41 : 1, &p->unk267, &p->unk268);
            p->unk26A = 0;
            p->unk262 = -4;
            p->unk264 = 0;
            break;
        case 68:
            p->unk254 |= 0x106;
            p->unk26A = 0;
            p->unk261 = 1;
            func_8011B7A4(1, &p->unk267, &p->unk268);
            p->unk264 = 0;
            break;
        }
        p->unk25F = p->unk268;
        p->unk260 = p->unk268 << p->unk261;
        p->unk25E = p->unk260;
        s = &p->unkC[(s8)p->unk25F];
        if (p->unk26A == 0)
        {
            func_801127C0(p, s);
        }
        if (p->unk254 & 0x4000)
        {
            p->unkC[(s8)p->unk25F].unkC = ((Rec12 *)D_801834D8)[p->unk267].unk8;
        }
        else
        {
            p->unkC[(s8)p->unk25F].unkC = 0;
        }
        func_80112388();
        return p;
    }
    return 0;
}

#ifdef NON_MATCHING
static inline void sprayAim(U12 *p, s16 x, s16 y, s16 z)
{
    func_80125518(&p->unk0, x, y, z);
    p->unk10 = 1;
}
static inline void spraySet(s32 a, s32 b, s32 c, s32 d, s32 e)
{
    D_80180D1C.unk10 = 1;
    D_80180D1C.unk8 = a;
    D_80180D1C.unkA = b;
    D_80180D1C.unkC = c;
    D_80180D1C.unkE = d;
    D_80180D1C.unkF = e;
}
U25A *func_80112DE0(Vec3 *pos, MATRIX *mat, s32 c, Vec3 *v, s32 e, s32 f, s32 g, s32 h, s32 i)
{
    if (v == 0)
    {
        sprayAim(&D_80180D1C, 0, 0, 0);
    }
    else
    {
        sprayAim(&D_80180D1C, v->vx, v->vy, v->vz);
    }
    spraySet(e, i, f, g, h);
    return func_801129F4(pos, mat, c, 68);
}
#else
INCLUDE_ASM("asm/main/nonmatchings/trails", func_80112DE0);
#endif

static inline s32 trailWrap(Trail *t, s32 i)
{
    if (t->unk268 < i)
    {
        s32 j = i - 1;
        return j - t->unk268;
    }
    return i;
}

s32 func_80112ECC(Trail *t, s32 back, Vec3 *out)
{
    s32 odd = back & 1;
    s32 bad;
    s32 first, last;
    Vec3 *p;

    back >>= 1;
    bad = t == 0 || t->unk268 < back || t->unk254 == 0;
    if (bad)
    {
        return 0;
    }
    first = t->unk25E >> t->unk261;
    last = t->unk25F;
    back += first;
    if (last < first)
    {
        s32 k = last + 1;
        last = t->unk268 + k;
    }
    if (back < first || last < back)
    {
        return 0;
    }
    back = trailWrap(t, back);
    p = &t->rec[back].pos;
    out->vx = p->vx >> 5;
    out->vy = p->vy >> 5;
    out->vz = p->vz >> 5;
    if (odd)
    {
        back++;
        if (back < first || last < back)
        {
            return 0;
        }
        back = trailWrap(t, back);
        p = &t->rec[back].pos;
        out->vx = (out->vx + (p->vx >> 5)) >> 1;
        out->vy = (out->vy + (p->vy >> 5)) >> 1;
        out->vz = (out->vz + (p->vz >> 5)) >> 1;
    }
    return 1;
}

void func_8011305C(void)
{
    s32 i;
    s32 next;

    for (i = D_801C32A8; i != -1; i = next)
    {
        U25A *p;
        u16 flags;
        u8 mask;
        Spray *s;

        Rec12 *link = &D_80180B3C[i];

        next = link->unk8;
        p = &D_801C3FC0[i];
        if (p->unk26A != 0)
        {
            p->unk26A--;
            if (p->unk26A == 0)
            {
                func_801127C0(p, &p->unkC[(s8)p->unk25F]);
            }
            continue;
        }
        p->unk254 &= ~0x2000;
        flags = p->unk254;
        if (!(flags & 0x1000))
        {
            u16 stopped;

            if (flags & 0x8000)
            {
                p->unk25A -= (u16)p->unk25A >> 8;
                p->unk258 -= (s16)p->unk258 >> 6;
                p->unk25C--;
                if ((u16)p->unk25C == 0xFFFF)
                {
                    p->unk254 = (p->unk254 ^ 0x8000) | 0x800;
                    flags = p->unk254;
                }
            }
            mask = (1 << (s8)p->unk261) - 1;
            p->unk260--;
            if ((s8)p->unk260 == -1)
            {
                p->unk260 += (p->unk268 + 1) << p->unk261;
            }
            stopped = flags & 0x800;
            if (stopped == 0)
            {
                p->unk25E = p->unk260;
            }
            s = &p->unkC[(s8)p->unk25E >> p->unk261];
            if (((s8)p->unk260 & mask) == mask)
            {
                s16 d;
                s32 on;

                if ((s8)p->unk260 >> p->unk261 == (s8)p->unk25F)
                {
                    p->unk25F--;
                    if ((s8)p->unk25F == -1)
                    {
                        p->unk25F += (s8)(p->unk268 + 1);
                    }
                }
                d = (s8)p->unk25F - ((s8)p->unk25E >> p->unk261);

                if (d < 0)
                {
                    on = (s16)(d + (p->unk268 + 1)) < 2;
                }
                else if (d < 2)
                {
                    on = 1;
                }
                else
                {
                    on = 0;
                }
                if (on && (flags & 0x800))
                {
                    flags = 0x1000;
                }
                else
                {
                    p->unkC[(s8)p->unk25F].unkC = 0;
                    if (!(flags & 0x800))
                    {
                        func_801127C0(p, s);
                        s->unkC = ((Rec12 *)D_801834D8)[p->unk267].unk8;
                        if (flags & 0x400)
                        {
                            VECTOR vel, pos;

                            pos.vx = s->unk0 >> 5;
                            pos.vy = s->unk4 >> 5;
                            pos.vz = (s->unk8 - (u16)p->unk25A) >> 5;
                            vel.vx = s->unk30.vx >> 5;
                            vel.vy = s->unk30.vy >> 5;
                            vel.vz = s->unk30.vz >> 5;
                            if (p->unk26B == 64)
                            {
                                func_8011BC6C((Vec3 *)&pos, (Vec3 *)&vel, 13, 2, 0, 0);
                            }
                            else
                            {
                                func_8011BC6C((Vec3 *)&pos, (Vec3 *)&vel, 15, 0x42, 0, 0);
                            }
                        }
                    }
                }
            }
            else if (stopped == 0)
            {
                p->unk265 = p->unk266 & (p->unk265 + p->unk264);
                func_80112484(p, (Vec3 *)s);
            }
        }
        if (flags & 0x1000)
        {
            p->unk254 = 0;
            func_8016B574(D_80180B3C, i, &D_801C32A8);
            func_8016B504(D_80180C2C, i, &D_801C32AC);
        }
        else
        {
            s16 at, left, d;
            u16 frac;
            Rec12 *spr;

            TRAIL_SPRITE(spr, p, a - b)
            at = (s8)p->unk25E >> p->unk261;
            d = (s8)p->unk25F - at;
            left = TRAIL_WRAP(p, d) + 1;
            s = &p->unkC[at];
            if (flags & 0x800)
            {
                s->unkC = 0;
            }
            else
            {
                at++;
                left--;
                s++;
            }
            TRAIL_SPRITE(spr, p, mask + (a & ~mask) - (s16)(b - 1))
            frac = ((s8)p->unk260 & mask) << (12 - (s8)p->unk261);
            for (; left != 0; left--, at++, s++)
            {
                SVECTOR *a, *b;

                if (at > p->unk268)
                {
                    at = 0;
                    s = &p->unkC[0];
                }
                if (flags & 0x10)
                {
                    s16 k = 0;

                    do
                    {
                        a = &s->unk10[k];
                        b = &s->unk20[k];
                        if (flags & 0x20)
                        {
                            TRAIL_DRAG(p, b);
                        }
                        a->vx += b->vx;
                        a->vy += b->vy;
                        a->vz += b->vz;
                    } while (++k < 2);
                }
                if (flags & 1)
                {
                    a = &s->unk30;
                    if (flags & 2)
                    {
                        TRAIL_DRAG(p, a);
                    }
                    s->unk0 += a->vx;
                    s->unk4 += a->vy;
                    s->unk8 += a->vz;
                    if (flags & 0x40)
                    {
                        a->vz -= 6;
                    }
                }
                if (flags & 8)
                {
                    s->unk0 += s->unk38.vx;
                    s->unk4 += s->unk38.vy;
                    s->unk8 += s->unk38.vz;
                }
                if (at != p->unk25F)
                    if (at != p->unk25E >> p->unk261)
                    {
                        if (flags & 0x4000)
                        {
                            s->unkC = ((Rec12 *)D_801834D8)[p->unk267 + at].unk8;
                        }
                        else
                        {
                            s32 *a = &spr[0].unk8;
                            s32 *b = &spr[1].unk8;

                            if (frac != 0)
                            {
                                LoadAverageCol((u8 *)a, (u8 *)b, frac, 4096 - frac, (u8 *)&s->unkC);
                            }
                            else
                            {
                                s->unkC = *a;
                            }
                        }
                        spr++;
                    }
            }
        }
    }
}

void func_8011397C(void *seg, s32 *out, s32 flags)
{
    TrailSeg *s = (TrailSeg *)seg;
    SVECTOR *v = (SVECTOR *)out;

    v[0].vx = s->pos.vx >> 5;
    v[0].vy = s->pos.vy >> 5;
    v[0].vz = s->pos.vz >> 5;
    v[3].vx = s->unk10.vx >> 5;
    v[3].vy = s->unk10.vy >> 5;
    v[3].vz = s->unk10.vz >> 5;
    v[4].vx = s->unk18.vx >> 5;
    v[4].vy = s->unk18.vy >> 5;
    v[4].vz = s->unk18.vz >> 5;
    if (flags & 0x300)
    {
        if (flags & 0x100)
        {
            v[1].vx = v[0].vx - (v[4].vx >> 2);
            v[1].vy = v[0].vy - (v[4].vy >> 2);
            v[1].vz = v[0].vz - (v[4].vz >> 2);
            v[2].vx = v[0].vx - (v[3].vx >> 2);
            v[2].vy = v[0].vy - (v[3].vy >> 2);
            v[2].vz = v[0].vz - (v[3].vz >> 2);
        }
        else
        {
            v[1].vx = v[0].vx - v[4].vx;
            v[1].vy = v[0].vy - v[4].vy;
            v[1].vz = v[0].vz - v[4].vz;
            v[2].vx = v[0].vx - v[3].vx;
            v[2].vy = v[0].vy - v[3].vy;
            v[2].vz = v[0].vz - v[3].vz;
        }
        v[5].vx = v[1].vx + v[3].vx;
        v[5].vy = v[1].vy + v[3].vy;
        v[5].vz = v[1].vz + v[3].vz;
        v[6].vx = v[2].vx + v[4].vx;
        v[6].vy = v[2].vy + v[4].vy;
        v[6].vz = v[2].vz + v[4].vz;
        v[3].vx += v[0].vx;
        v[3].vy += v[0].vy;
        v[3].vz += v[0].vz;
        v[4].vx += v[0].vx;
        v[4].vy += v[0].vy;
        v[4].vz += v[0].vz;
    }
    else
    {
        memCopyWords((s32 *)&v[1], (s32 *)&v[0], 2);
        memCopyWords((s32 *)&v[2], (s32 *)&v[0], 2);
        v[3].vx = v[0].vx + v[3].vx;
        v[3].vy = v[0].vy + v[3].vy;
        v[3].vz = v[0].vz + v[3].vz;
        v[4].vx = v[0].vx + v[4].vx;
        v[4].vy = v[0].vy + v[4].vy;
        v[4].vz = v[0].vz + v[4].vz;
        memCopyWords((s32 *)&v[5], (s32 *)&v[3], 2);
        memCopyWords((s32 *)&v[6], (s32 *)&v[4], 2);
    }
}

/* only the sign test in trailRect differs: it reads d instead of its copy k */
#ifdef NON_MATCHING
static inline SpriteRect *trailRect(U25A *p)
{
    SpriteRect *s = &D_801834D8[p->unk267];
    s32 d = ((s8)p->unk25E >> p->unk261) - ((s8)p->unk260 >> p->unk261);
    s32 k = d;

    return k < 0 ? &s[d + (p->unk268 + 1)] : &s[k];
}
void func_80113D0C(void *ot)
{
    Prim *spad = (Prim *)PSX_SPAD(0x1F800000);
    s32 i = D_801C32A8;
    SVECTOR v[2][7];

    if (i != -1)
    {
        func_800F0318(spad, 9);
        func_800F0220(spad, 1);
        ((u8 *)spad)[3] |= 0x80;
        do
        {
            U25A *p = &D_801C3FC0[i];

            func_800F01E8(spad, 0, (s8)p->unk262);
            if ((p->unk254 & 0x2000) == 0)
            {
                SVECTOR *a = v[0];
                SVECTOR *b;
                s16 n;
                s16 flip;
                s32 d, r;
                Spray *seg;
                Spray *last;
                SpriteRect *s;

                n = d = (s8)p->unk25E >> p->unk261;
                seg = &p->unkC[d];
                func_8011397C(seg, (s32 *)a, (s16)p->unk254);
                s = trailRect(p);
                n++;
                flip = 1;
                for (; n != (s8)p->unk25F + 1; n++)
                {
                    last = seg;
                    seg++;
                    b = a;
                    a = v[flip];
                    if (n > p->unk268)
                    {
                        n = 0;
                        seg = p->unkC;
                    }
                    func_8011397C(seg, (s32 *)a, (s16)p->unk254);
                    flip ^= 1;
                    func_800F012C(spad, seg->unkC);
                    func_800F0144(spad, seg->unkC);
                    func_800F01C0(spad, s->tpage, s->clut);
                    func_800F023C(spad, s->u, s->v);
                    func_800F0248(spad, s->u + s->w, s->v);
                    func_800F0254(spad, s->u + s->w, s->v + s->h);
                    func_800F0260(spad, s->u, s->v + s->h);
                    s++;
                    func_800F013C(spad, last->unkC);
                    func_800F014C(spad, last->unkC);
                    func_800F0180(spad, a[3].vx, a[3].vy, a[3].vz);
                    func_800F0190(spad, b[3].vx, b[3].vy, b[3].vz);
                    func_800F01A0(spad, a[2].vx, a[2].vy, a[2].vz);
                    func_800F01B0(spad, b[2].vx, b[2].vy, b[2].vz);
                    func_8016679C(ot, spad);
                    func_800F0180(spad, a[1].vx, a[1].vy, a[1].vz);
                    func_800F0190(spad, b[1].vx, b[1].vy, b[1].vz);
                    func_800F01A0(spad, a[4].vx, a[4].vy, a[4].vz);
                    func_800F01B0(spad, b[4].vx, b[4].vy, b[4].vz);
                    func_8016679C(ot, spad);
                    func_800F0180(spad, a[6].vx, a[6].vy, a[6].vz);
                    func_800F0190(spad, b[6].vx, b[6].vy, b[6].vz);
                    func_800F01A0(spad, a[5].vx, a[5].vy, a[5].vz);
                    func_800F01B0(spad, b[5].vx, b[5].vy, b[5].vz);
                    func_8016679C(ot, spad);
                }
            }
            i = D_80180B3C[i].unk8;
        } while (i != -1);
    }
}
#else
INCLUDE_ASM("asm/main/nonmatchings/trails", func_80113D0C);
#endif

} /* extern "C" */
