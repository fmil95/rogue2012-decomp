#include "engine_sfx.h"
#include "engine_math.h"

extern "C"
{

Vec3 D_801C3100;
SfxSlot D_801C310C[24];
SoundReq D_801C31CC;

void func_8017D4E8(void *unused)
{
    s32 i;

    func_8017DDC8();
    for (i = 0; i < 24; i++)
    {
        func_8017DD9C(i);
    }
    func_80171998(D_801C34E8, -1);
}

s32 func_8017D534(void)
{
    s32 found = -1;
    s32 i;

    for (i = 0; i < 24; i++)
    {
        if (D_801C310C[i].id == -1)
        {
            found = i;
            i = 24;
        }
    }
    return found;
}

s32 func_8017D580(s32 id)
{
    s32 i;
    s32 n = 0;

    for (i = 0; i < 24; i++)
    {
        if (D_801C310C[i].id == id)
        {
            n++;
        }
    }
    return n;
}

void func_8017D5BC(void)
{
    U47C *v;
    SoundReq r;
    s32 i;

    for (i = 0; i < 24; i++)
    {
        if (D_801C31CC.id == D_801C310C[i].id && D_801C31CC.idx == D_801C310C[i].unk4)
        {
            D_801C31CC.unk20 = i;
            v = D_801C34E8;
            r = D_801C31CC;
            func_80171058(v, r);
            break;
        }
    }
    func_8017DDC8();
}

void func_8017D6E4(void)
{
    U47C *v;
    SoundReq r;
    s32 i, slot;

    if (D_801C31CC.unk4 & 4)
    {
        D_801C31CC.unk14 = rand() % 100;
    }
    if (D_801C31CC.idx != -1)
    {
        for (i = 0; i < 24; i++)
        {
            if (D_801C31CC.id == D_801C310C[i].id && D_801C31CC.idx == D_801C310C[i].unk4)
            {
                if (D_801C31CC.unk4 & 8)
                {
                    v = D_801C34E8;
                    r = D_801C31CC;
                    func_80171580(v, r);
                    v = D_801C34E8;
                    r = D_801C31CC;
                    if (func_80170704(v, r))
                    {
                        D_801C31CC.unk20 = i;
                        D_801C310C[i].id = D_801C31CC.id;
                        D_801C310C[i].unk4 = D_801C31CC.idx;
                    }
                    return;
                }
                else
                {
                    v = D_801C34E8;
                    D_801C31CC.unk20 = i;
                    r = D_801C31CC;
                    func_80171058(v, r);
                    func_8017DDC8();
                    return;
                }
            }
        }
    }
    if (func_8017D580(D_801C31CC.id) < D_801C31CC.unk1C)
    {
        slot = func_8017D534();
        if (slot != -1)
        {
            v = D_801C34E8;
            D_801C31CC.unk20 = slot;
            r = D_801C31CC;
            if (func_80170704(v, r))
            {
                D_801C310C[slot].id = D_801C31CC.id;
                D_801C310C[slot].unk4 = D_801C31CC.idx;
            }
        }
    }
    func_8017DDC8();
}

void func_8017DB4C(void)
{
    U47C *v;
    SoundReq r;
    s32 i = 0;

    if (D_801C31CC.idx == -1)
    {
        for (i = 0; i < 24; i++)
        {
            if (D_801C310C[i].id == D_801C31CC.id)
            {
                v = D_801C34E8;
                r = D_801C31CC;
                func_80171580(v, r);
                func_8017DD9C(i);
            }
        }
    }
    else
    {
        for (i = 0; i < 24; i++)
        {
            if (D_801C310C[i].id == D_801C31CC.id && D_801C310C[i].unk4 == D_801C31CC.idx)
            {
                v = D_801C34E8;
                r = D_801C31CC;
                func_80171580(v, r);
                func_8017DD9C(i);
                break;
            }
        }
    }
    func_8017DDC8();
}

void func_8017DD9C(s32 i)
{
    if (i < 24)
    {
        D_801C310C[i].id = -1;
        D_801C310C[i].unk4 = -1;
    }
}

void func_8017DDC8(void)
{
    D_801C31CC.id = -1;
    D_801C31CC.idx = -1;
    D_801C31CC.unk10 = -1;
    D_801C31CC.unk14 = -1;
    D_801C31CC.unk30 = 0;
    D_801C31CC.unk18 = -1;
    D_801C31CC.unk1C = -1;
    D_801C31CC.unk20 = -1;
    D_801C31CC.unk34 = -1;
    D_801C31CC.unk36 = -1;
    D_801C31CC.pos = 0;
    D_801C31CC.unk2C = 0;
    D_801C31CC.unk4 = 0;
}

void func_8017DE0C(void)
{
    s32 i;

    func_80171790(D_801C34E8);
    for (i = 0; i < 24; i++)
    {
        if (D_801C310C[i].id != -1)
        {
            if (!func_801716DC(D_801C34E8, i))
            {
                func_8017DD9C(i);
            }
        }
    }
}

void func_8017DE94(s32 unused)
{
    s32 i;

    func_80171658(D_801C34E8);
    for (i = 0; i < 24; i++)
    {
        func_8017DD9C(i);
    }
    func_80171998(D_801C34E8, -1);
}

} /* extern "C" */
