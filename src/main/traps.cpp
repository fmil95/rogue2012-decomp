#include "traps.h"
#include "camera.h"
#include "engine_a.h"
#include "engine_anim.h"
#include "engine_font.h"
#include "engine_hdp.h"
#include "engine_interp.h"
#include "engine_math.h"
#include "engine_render.h"
#include "game_a.h"
#include "game_b.h"
#include "game_c.h"
#include "game_main.h"
#include "game_mode.h"
#include "hud.h"
#include "overlay.h"
#include "particles.h"
#include "player.h"
#include "sdk.h"
#include "timer.h"
#include "trails.h"
#include "world.h"

extern "C"
{

s32 D_801B48D0[27] = {2, 0, 1, 0, 1, 1, 0, 1, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 1, 1, 1, 1, 0, 1, 0, 0, 0};
Vec3 D_801B493C = {0, -80, 24};
s32 D_801C35D8 = 0;
SVECTOR D_801C35DC = {0, 0, 10, 0};
SVECTOR D_801C35E4[1] = {{0, 0, 4096, 0}};
s16 D_801C35EC[2] = {-1, -1};
SVECTOR D_801C35F0[1] = {{0, 0, -15, 0}};
s32 D_801C35F8[2] = {0};
s32 D_801C3600 = 1;

s32 D_801C3604;
s32 D_801C3608;
s32 D_801C360C[2];

static SVECTOR D_801C3860;
static Vec3 D_801E4710;
static Vec3 D_801E4720;

static inline void soundSetIds(s32 id)
{
    D_801C31CC.id = id;
    D_801C31CC.idx = id;
}

void func_8014996C(U17DC *u)
{
    s32 i;
    Car *cs;

    func_8016B4CC(u->unk10B8, 40, &u->unk174C);
    func_8016B4CC(u->unk1298, 40, &u->unk1750);
    for (i = 0; i < 40; i++)
    {
        func_8016B504(u->unk1298, i, &u->unk1750);
        cs = csAlloc();
        csReset(cs);
        func_80164168(cs);
        cs->unkC = 0;
        cs->unkD = 0;
        func_80164274(cs, 0);
        u->slots[i].unk14 = cs;
        if (u->slots[i].unkC != 0)
        {
            ((U25A *)u->slots[i].unkC)->unk254 = 0x1000;
        }
        if (u->slots[i].unk10 != 0)
        {
            ((U25A *)u->slots[i].unk10)->unk254 = 0x1000;
        }
        u->slots[i].unk10 = 0;
        u->slots[i].unkC = u->slots[i].unk10;
    }
    cs = csAlloc();
    csReset(cs);
    func_80164168(cs);
    cs->unkC = 0;
    cs->unkD = 0;
    u->unk1064 = cs;
    u->unk1760 = 0;
    u->unk173C = csAlloc();
    csReset(u->unk173C);
    func_80164168(u->unk173C);
    u->unk173C->unkC = 1;
    u->unk173C->unkD = 0;
    for (i = 0; i < 28; i++)
    {
        u->unk1658[i][0] = 0;
        u->unk1658[i][1] = 0;
    }
    u->unk1738 = 0;
    switch (D_801C34EC->unk7D4)
    {
    case 0:
        u->unk1758 = 15;
        u->unk175C = 15;
        break;
    case 2:
        u->unk1758 = 3;
        u->unk175C = 3;
        break;
    default:
        u->unk1758 = 7;
        u->unk175C = 7;
        break;
    }
    for (i = 0; i < 2; i++)
    {
        u->unk17A0[i] = 0;
        u->unk17A8[i] = 0;
        u->unk17B8[i] = 0;
        u->unk17C0[i] = 0;
        u->unk17E0[i] = 0;
        u->unk17E8[i] = 0;
        u->unk1818[i] = 0;
        u->unk1820[0][i] = 0;
        u->unk1820[1][i] = 0;
        u->unk1820[2][i] = 0;
        u->unk1838[i] = 0;
        u->unk1854[i] = 0;
        u->unk185C[i] = 0;
        u->unk1864[i] = 0;
        u->unk1884[i] = 0;
        u->unk188C[i] = 0;
        u->unk1894[i] = 0;
        u->unk18A4[i] = 0;
        u->unk1768 = 0;
    }
    func_80149BA4(u);
}

void func_80149BA4(U17DC *u)
{
    s32 i;

    u->unk1764 = 0;
    u->unk176C = 0;
    for (i = 0; i < 2; i++)
    {
        Player *p;

        u->unk17A8[i] = 0;
        u->unk17B0[i] = 0;
        u->unk17B4[i] = 0;
        u->unk17B6[i] = 0;
        u->unk17C8[i] = 0;
        u->unk17D0[i] = 0;
        u->unk17D2[i] = 0;
        u->unk17D4[i] = 0;
        u->unk17D8[i] = 0;
        u->unk17DA[i] = 0;
        u->unk17DC[i] = 0;
        u->unk17F0[i] = 0;
        u->unk17F4[i] = 0;
        u->unk17F6[i] = 0;
        u->unk17F8[i] = 0;
        func_8016D6BC((AnimSteps *)u->unk16D8[0], 0);
        func_8016D6BC((AnimSteps *)u->unk16D8[1], 0);
        if (u->unk17E8[i] != 0)
        {
            u->unk17E8[i]->unkC = 0;
            if (u->unk17E0[i] != 0)
            {
                p = func_80124584(D_801C34EC, 80, i);
                if (p != 0 && p->unk8C == 0)
                {
                    u->unk17E0[i]->unkC = 1;
                }
            }
        }
        u->unk17FC[i] = 0;
        u->unk1840[i] = 0;
        u->unk1850[i] = 0;
        if (u->unk1820[0][i] != 0)
        {
            u->unk1820[0][i]->unkC = 0;
            u->unk1820[1][i]->unkC = 0;
            u->unk1820[2][i]->unkC = 0;
        }
        u->unk185C[i] = 0;
        u->unk1864[i] = 0;
        u->unk186C[i] = 0;
        u->unk1872[i] = 0;
        u->unk188C[i] = 0;
        u->unk1894[i] = 0;
        u->unk189C[i] = 0;
        u->unk18A0[i] = 0;
        u->unk18A4[i] = 0;
        u->unk18AC[i] = 0;
        u->unk18B0[i] = 0;
        u->unk18B2[i] = 0;
    }
}

void func_80149D40(U17DC *p, s32 i, s32 v, s32 j)
{
    if (i == 8)
    {
        if (j == 2)
        {
            p->unk1738 = v;
        }
        else
        {
            p->unk1658[i][j] = v;
        }
    }
    else
    {
        p->unk1658[i][j] = v;
    }
}

u8 func_80149D84(U17DC *u, s32 kind, Player *p, Vec3 *pos, s32 target, s32 alt)
{
    u8 ok = 0;
    s32 ticks;
    s32 i;
    FocusTarget *t;
    s32 flat;
    Vec3 w;
    VECTOR out;

    if (D_801C34EC->unk11D2C != 0)
    {
        if (kind == 7)
        {
            return 0;
        }
    }
    ticks = (s16)timerGetFrameTicks();
    i = u->unk1750;
    if (i != -1)
    {
        func_8016B574(u->unk1298, i, &u->unk1750);
        func_8016B504(u->unk10B8, i, &u->unk174C);
        t = (FocusTarget *)(u->pad0 + 0x10 + i * 0x68);
        t->unk20 = kind;
        t->unk1C = p;
        t->unk18 = (Car *)target;
        t->unk2C = -1;
        t->unk5E = 0;
        t->unk64 = 0;
        t->unk0.vx = 0;
        t->unk0.vy = 0;
        t->unk0.vz = 0;
        t->unk61 = alt;
        if (t->unk18 != 0)
        {
            func_8014D1F8(u, (U5E *)t);
        }
        t->unk4C = 0;
        t->unk5C = 0;
        flat = t->unk20 == 3 || t->unk20 == 14 || t->unk20 == 11;
        if (flat)
        {
            t->unk32 = 0;
        }
        else
        {
            t->unk32 = 20;
        }
        t->unk58 = i;
        t->unk5A = D_801C35D8++;
        func_80124FC8(&p->unk1E4, &p->unk244, &t->unk14->pos);
        func_80125464(&t->unk14->rot, &p->unk738->rot);
        if (p->unkF4 != 0)
        {
            t->unk14->rot.vx -= p->unk6F0 + p->unk704;
        }
        if (p->unkBA != 0)
        {
            t->unk14->rot.vx = -t->unk14->rot.vx;
            t->unk14->rot.vz = t->unk14->rot.vz + 2048;
        }
        RotMatrixYXZ(&t->unk14->rot, &t->unk14->mat);
        if (p != 0)
        {
            if (t->unk20 == 15)
            {
                func_801253C8(&w, pos);
                if (u->unk1760 != 0)
                {
                    w.vx = -24;
                }
                else
                {
                    w.vx = 24;
                }
                w.vz += 16;
                mathMulTransVec(&t->unk14->mat, (VECTOR *)&w, &out);
                func_80124FC8(&t->unk14->pos, (Vec3 *)&out, &t->unk14->pos);
                func_8011BC6C(&t->unk14->pos, 0, 7, 35, 0, 0);
            }
            else
            {
                Vec3 *from;
                if (t->unk20 == 11)
                {
                    func_801254DC(&w, 0, -120, -16);
                    from = &w;
                }
                else
                {
                    from = pos;
                }
                mathMulTransVec(&t->unk14->mat, (VECTOR *)from, &out);
                func_80124FC8(&t->unk14->pos, (Vec3 *)&out, &t->unk14->pos);
            }
            t->unk50 = p->unk7C0;
            t->unk52 = p->unk7C4;
        }
        t->unk5F = 0;
        t->unk60 = 0;
        if (t->unk5E != 0)
        {
            if (t->unk61 == 0 && p != 0 && p->unk7B8 == 2)
            {
                if (p->unk82D != 0)
                {
                    t->unk60 = 1;
                    t->unk5F = 1;
                }
            }
        }
        ok = func_8014A5F8(u, t);
        if (p != 0)
        {
            if (t->unk20 != 11)
            {
                if (p->unk208.vy > 0)
                {
                    t->unk32 += p->unk208.vy / ticks >> 6;
                }
            }
        }
        if (ok)
        {
            if (t->unk20 != 3 && t->unk20 != 14)
            {
                if (t->unk20 == 8 && t->unk61 == 2)
                {
                    func_80164274(t->unk14, (Obj *)u->unk1738);
                }
                else
                {
                    func_80164274(t->unk14, (Obj *)u->unk1658[t->unk20][t->unk61]);
                }
                if (t->unk14->obj != 0)
                {
                    t->unk14->unkC = 1;
                }
            }
            if (t->unk20 == 6)
            {
                func_8011BC6C(&t->unk14->pos, 0, (u16)(t->unk1C->weapons.unk1C >> 1), 13, 0, 0);
            }
            func_8014D260(u, (U5E *)t);
        }
        else
        {
            func_8016B574(u->unk10B8, i, &u->unk174C);
            func_8016B504(u->unk1298, i, &u->unk1750);
            if (p != 0)
            {
                func_801493A0(p, (U5C *)t);
                if (t->unk1C != 0 && t->unk20 == 7 && t->unk1C->unk7B8 == 1)
                {
                    func_80130A58(t->unk1C);
                }
            }
        }
    }
    return ok;
}

u8 func_8014A344(U17DC *u, s32 kind, Vec3 *pos, SVECTOR *rot, Car *on, s32 id, s32 who, s32 alt)
{
    u8 ok = 0;
    s32 i;
    FocusTarget *t;
    s32 flat;

    timerGetFrameTicks();
    i = u->unk1750;
    if (i != -1)
    {
        func_8016B574(u->unk1298, i, &u->unk1750);
        func_8016B504(u->unk10B8, i, &u->unk174C);
        t = (FocusTarget *)(u->pad0 + 0x10 + i * 0x68);
        t->unk20 = kind;
        if (id >= 0x10 && id < 0x120)
        {
            t->unk1C = func_801244FC(D_801C34EC, func_801233B4(D_801C34EC, who));
        }
        else
        {
            t->unk1C = 0;
        }
        t->unk18 = on;
        t->unk2C = -1;
        t->unk5E = 0;
        t->unk64 = 0;
        t->unk50 = id;
        t->unk52 = who;
        t->unk0.vx = 0;
        t->unk0.vy = 0;
        t->unk0.vz = 0;
        if (alt)
        {
            t->unk61 = 1;
        }
        else
        {
            t->unk61 = 0;
        }
        if (t->unk18 != 0)
        {
            func_8014D1F8(u, (U5E *)t);
        }
        t->unk4C = 0;
        t->unk5C = 0;
        flat = t->unk20 == 3 || t->unk20 == 14 || t->unk20 == 11;
        if (flat)
        {
            t->unk32 = 0;
        }
        else
        {
            t->unk32 = 20;
        }
        t->unk58 = i;
        t->unk5A = D_801C35D8++;
        func_801253C8(&t->unk14->pos, pos);
        func_80125464(&t->unk14->rot, rot);
        RotMatrixYXZ(&t->unk14->rot, &t->unk14->mat);
        t->unk5F = 0;
        t->unk60 = 0;
        ok = func_8014A5F8(u, t);
        if (ok)
        {
            func_80164274(t->unk14, (Obj *)u->unk1658[t->unk20][t->unk61]);
            if (t->unk14->obj != 0)
            {
                t->unk14->unkC = 1;
            }
            func_8014D260(u, (U5E *)t);
        }
        else
        {
            func_8016B574(u->unk10B8, i, &u->unk174C);
            func_8016B504(u->unk1298, i, &u->unk1750);
        }
    }
    return ok;
}

static inline void aimUp(FocusTarget *t, s32 far)
{
    t->unk14->rot.vx -= (far / 8 >> 4) * 4096 / 360;
}
s32 func_8014A5F8(U17DC *u, FocusTarget *t)
{
    s16 charge = t->unk1C->weapons.unk1C;
    s32 ok;
    s32 n, turn;

    t->unk28 = 0;
    t->unk24 = func_8014B7BC(u, t->unk20);
    t->unk46 = 240;
    t->unk4A = 80;
    t->unk3A = 5;
    t->unk34 = 0;
    t->unk3C = 0;
    t->unk3E = 0;
    t->unk14->unk48 = 0;
    t->unk54 = 0;
    t->unk62 = 0;
    t->unk63 = 0;
    ok = 1;
    switch (t->unk20)
    {
    case 0:
        t->unk48 = 4;
        t->unk38 = 53;
        t->unk44 = t->unk61 * 20 + 100;
        if (t->unk1C != 0 && t->unk1C->weapons.unk3F != 0)
        {
            t->unk38 <<= 1;
            t->unk44 += 10;
            t->unk54 = 250;
        }
        else
        {
            t->unk54 = 150;
        }
        t->unk14->pos.vz += 40;
        if (t->unk5E != 0)
        {
            if (func_801250C8(&t->unk14->pos, &t->unk18->pos) > 1600)
            {
                t->unk14->rot.vx -= 227;
            }
        }
        RotMatrixYXZ(&t->unk14->rot, &t->unk14->mat);
        break;
    case 1:
        t->unk28 = 3;
        t->unk4E = 70;
        t->unk48 = 20;
        t->unk38 = 72;
        t->unk44 = 0;
        if (t->unk1C->unk7C0 == 0xE0)
        {
            t->unk44 = 30;
            t->unk24 = 1;
        }
        break;
    case 2:
        t->unk28 = 2;
        t->unk4E = t->unk61 != 0 ? 43 : 3;
        func_80125518(&D_80180D1C.unk0, 67, -80, 19);
        D_80180D1C.unk10 = 1;
        t->unk10 = (s32)func_801129F4(&t->unk14->pos, &t->unk14->mat, 0, (s16)t->unk4E);
        func_80125518(&D_80180D1C.unk0, -67, -80, 19);
        D_80180D1C.unk10 = 1;
        t->unk48 = 10;
        t->unk38 = 60;
        t->unk44 = 30 << t->unk61;
        if (t->unk5E != 0)
        {
            s32 far = func_801250C8(&t->unk14->pos, &t->unk18->pos);
            if (far > 3200)
            {
                t->unk14->rot.vx -= 284;
            }
            else if (far > 1200)
            {
                aimUp(t, far);
            }
            RotMatrixYXZ(&t->unk14->rot, &t->unk14->mat);
        }
        break;
    case 3:
        t->unk28 = 2;
        t->unk4E = t->unk61 != 0 ? 65 : 64;
        if (t->unk1C->unkBA != 0)
        {
            func_80125518(&D_80180D1C.unk0, 0, -96, 0);
            D_80180D1C.unk10 = 1;
            D_80180D1C.unk8 = t->unk61 != 0 ? 200 : 100;
            D_80180D1C.unk10 = 1;
        }
        else
        {
            func_80125518(&D_80180D1C.unk0, 0, 80, 0);
            D_80180D1C.unk10 = 1;
            D_80180D1C.unk8 = t->unk61 != 0 ? -200 : -100;
            D_80180D1C.unk10 = 1;
        }
        D_80180D1C.unkE = 2;
        D_80180D1C.unk10 = 1;
        D_80180D1C.unkC = 8;
        D_80180D1C.unk10 = 1;
        D_80180D1C.unkF = 5;
        t->unk46 = 180;
        t->unk48 = 1;
        t->unk38 = 0;
        t->unk44 = 0;
        t->unk4A = 160;
        break;
    case 4:
        t->unk28 = 2;
        t->unk4E = 0;
        D_80180D1C.unkE = 2;
        D_80180D1C.unk10 = 1;
        D_80180D1C.unkC = 24;
        func_80125518(&D_80180D1C.unk0, 0, -40, 0);
        D_80180D1C.unk10 = 1;
        if (D_801C34EC->unk11D2C != 0)
        {
            t->unk48 = 1;
        }
        else
        {
            t->unk48 = 5;
        }
        t->unk38 = t->unk61 * 800 / 60 + 46;
        t->unk44 = 50 << t->unk61;
        t->unk14->rot.vz += ((rand() & 31) - 15) * 4096 / 360;
        break;
    case 5:
        t->unk28 = 3;
        t->unk4E = t->unk61 != 0 ? 22 : 23;
        t->unk48 = 6;
        t->unk38 = 66;
        t->unk44 = t->unk61 * 100;
        break;
    case 6:
        t->unk46 = 3600;
        t->unk48 = 25;
        t->unk3A = 1;
        t->unk38 = 16;
        t->unk44 = 20;
        t->unk14->rot.vx -= 284;
        if (charge != 0)
        {
            t->unk32 = charge + 16;
        }
        t->unk34 = 16;
        if (func_8016B6DC(16, t->unk1C->unk750))
        {
            t->unk14->rot.vz += 2048;
            mathBoundSAngle(&t->unk14->rot.vz);
        }
        RotMatrixYXZ(&t->unk14->rot, &t->unk14->mat);
        t->unk14->unk48 = 1;
        func_80125518(&t->unk14->unk4C, 0, 0, -32);
        break;
    case 7:
        t->unk28 = 3;
        t->unk4E = 11;
        t->unk48 = 40;
        t->unk38 = t->unk61 * 400 / 60 + 53;
        t->unk44 = 50;
        if (t->unk1C != 0)
        {
            if (t->unk1C->unk7B8 == 1)
            {
                Player *p;

                t->unk14->rot.vx -= 56;
                t->unk24 = 3;
                t->unk46 = 1800;
                p = t->unk1C;
                func_80130984(p, (s32 *)t);
                if (t->unk61 != 0)
                {
                    func_800FE250(t->unk1C, 1);
                    t->unk1C->unk8B = 1;
                    t->unk1C->unk192 = 1800;
                }
            }
        }
        else
        {
            t->unk32 = 10;
            t->unk48 = 10;
        }
        t->unk14->unk48 = 2;
        func_80125518(&t->unk14->unk4C, 0, 80, 0);
        func_80125518(&t->unk14->unk54, 0, -80, 0);
        break;
    case 8:
        t->unk46 = 180;
        t->unk48 = 2;
        t->unk38 = 93;
        t->unk44 = 0;
        if (t->unk1C == 0)
        {
            t->unk48 = 1;
        }
        break;
    case 9:
        if (t->unk1C != 0)
        {
            if (t->unk18 != 0 && t->unk18->obj->hdr.f.type < 0x120 &&
                func_801244FC(D_801C34EC, func_8012340C(D_801C34EC, (s32)t->unk18))->unk8B == 0)
            {
                Player *p = func_801244FC(D_801C34EC, func_8012340C(D_801C34EC, (s32)t->unk18));

                p->unk82E = 0;
                if (p->score > 1000)
                    if (t->unk1C->unk7B8 == 1)
                    {
                        s32 mask;
                        u8 luck;

                        switch (D_801C34EC->unk12688)
                        {
                        case 0:
                        case 1:
                        case 2:
                            mask = 15;
                            break;
                        case 3:
                        case 5:
                        case 6:
                            mask = 7;
                            break;
                        default:
                            mask = 3;
                            break;
                        }
                        luck = rand() & mask;
                        if (luck == 1)
                        {
                            t->unk1C->unk82E = luck;
                        }
                    }
                func_80153E34(u, t->unk1C, t->unk18, 9);
            }
            else
            {
                func_80153E34(u, t->unk1C, 0, 9);
            }
        }
        t->unk46 = 0;
        break;
    case 10:
        t->unk48 = 5;
        t->unk38 = (ABS(t->unk1C->unk208.vy) / (s16)timerGetFrameTicks() >> 6) + 40;
        t->unk44 = 20;
        break;
    case 11:
        t->unk48 = 12;
        t->unk38 = 0;
        t->unk44 = 0;
        t->unk14->unk48 = 1;
        func_80125518(&t->unk14->unk4C, 0, 0, -8);
        t->unk46 = 1200;
        break;
    case 12:
        t->unk46 = 0;
        t->unk48 = 3;
        t->unk38 = 0;
        t->unk44 = 0;
        break;
    case 14:
        t->unk28 = 2;
        t->unk4E = 50;
        D_80180D1C.unkE = 4;
        D_80180D1C.unk10 = 1;
        func_80125518(&D_80180D1C.unk0, 0, 120, 0);
        D_80180D1C.unk8 = -150;
        D_80180D1C.unkC = 8;
        D_80180D1C.unk10 = 1;
        D_80180D1C.unkF = 5;
        t->unk46 = 180;
        t->unk48 = 15;
        t->unk38 = 0;
        t->unk44 = 0;
        t->unk4A = 160;
        u->unk17D8[t->unk1C->unk78] = 1;
        break;
    case 15:
        t->unk28 = 2;
        func_80125518(&D_80180D1C.unk0, 0, -16, 0);
        D_80180D1C.unk10 = 1;
        {
            Player *p = t->unk1C;

            t->unk4E = 37;
            t->unk48 = 3;
            t->unk38 = 53;
            t->unk44 = 0;
            if (u->unk17DC[p->unk78] == 0)
            {
                func_80150E7C(u, p->unk78);
            }
        }
        if (u->unk1760 != 0)
        {
            t->unk3C = 0;
            t->unk40 = -11;
            t->unk3E = 22;
            t->unk42 = 11;
            t->unk14->rot.vx += 45;
            t->unk14->rot.vz -= 34;
        }
        else
        {
            t->unk3C = 0;
            t->unk40 = 11;
            t->unk3E = 22;
            t->unk42 = -11;
            t->unk14->rot.vx -= 51;
            t->unk14->rot.vz += 34;
        }
        RotMatrixYXZ(&t->unk14->rot, &t->unk14->mat);
        break;
    case 19:
        t->unk28 = 2;
        D_80180D1C.unkC = 80;
        D_80180D1C.unk10 = 1;
        t->unk4E = 32;
        t->unk48 = 15;
        t->unk38 = 72;
        t->unk44 = 60;
        if (t->unk5E != 0)
        {
            if (func_801250C8(&t->unk14->pos, &t->unk18->pos) > 1600)
            {
                t->unk14->rot.vx -= 227;
                RotMatrixYXZ(&t->unk14->rot, &t->unk14->mat);
            }
        }
        break;
    case 21:
        t->unk48 = 16;
        t->unk38 = 66;
        t->unk44 = 30;
        if (t->unk5E != 0)
        {
            s32 far = func_801250C8(&t->unk14->pos, &t->unk18->pos);
            if (far > 3200)
            {
                t->unk14->rot.vx -= 284;
            }
            else
            {
                aimUp(t, far);
            }
            RotMatrixYXZ(&t->unk14->rot, &t->unk14->mat);
            if (t->unk18->obj->hdr.f.type == 0x212)
            {
                t->unk44 *= 3;
            }
        }
        break;
    case 22:
        t->unk28 = 2;
        t->unk4E = 45;
        t->unk48 = 25;
        t->unk38 = 80;
        t->unk44 = 0;
        break;
    case 23:
        t->unk28 = 2;
        t->unk4E = 43;
        t->unk48 = 20;
        t->unk38 = 53;
        t->unk44 = 100;
        t->unk14->rot.vx -= 113;
        RotMatrixYXZ(&t->unk14->rot, &t->unk14->mat);
        break;
    case 24:
        t->unk46 = 180;
        if (t->unk1C != 0)
        {
            t->unk48 = 20;
            t->unk44 = 50;
            t->unk24 = 2;
            if (t->unk1C->unk7B8 == 1)
                if (t->unk1C->unk7C0 == 0xF0)
                    if (t->unk18 != 0)
                    {
                        t->unk14->rot.vx += 113;
                        RotMatrixYXZ(&t->unk14->rot, &t->unk14->mat);
                    }
        }
        else
        {
            t->unk48 = 1;
            t->unk44 = 0;
        }
        t->unk38 = 93;
        break;
    case 25:
    {
        Particle *q;

        t->unk46 = 180;
        t->unk48 = 1;
        t->unk38 = 13;
        t->unk44 = 0;
        q = func_8011D40C(0, 20, (s32)t->unk14, 68);
        q->vel.vx = 0;
        q->vel.vy = 0;
        q->vel.vz = 4;
        q->unk33 = 3;
        q->unk34 = 10;
        q->unk35 = 0;
        q->unk36 = 0;
        q->unk37 = 2;
        q->unk38 = 0;
        break;
    }
    case 26:
        t->unk48 = 5;
        n = D_801C34EC->unk110EC;
        turn = (rand() & 127) * 8 / 60 + 10;
        t->unk38 = n + turn;
        t->unk4A = 240;
        t->unk14->rot.vx -= ((rand() & 31) + 10) * 4096 / 360;
        if (rand() & 1)
        {
            t->unk14->rot.vz += (rand() & 31) * 4096 / 360;
        }
        else
        {
            t->unk14->rot.vz -= (rand() & 31) * 4096 / 360;
        }
        t->unk34 = 5;
        RotMatrixYXZ(&t->unk14->rot, &t->unk14->mat);
        t->unk14->unk48 = 1;
        func_80125518(&t->unk14->unk4C, 0, 0, 0);
        break;
    case 13:
        break;
    default:
        ok = 0;
        break;
    }
    if (t->unk61 != 0)
    {
        if (t->unk20 != 8)
        {
            t->unk48 += t->unk48 >> 1;
        }
        else
        {
            t->unk48 += t->unk61;
        }
    }
    if (t->unk28 == 2)
    {
        if (t->unk20 == 3 || t->unk20 == 14)
        {
            if (t->unk1C != 0)
            {
                t->unkC = (s32)func_801129F4(&t->unk1C->unk1E4, &t->unk1C->unk738->mat, (s32)&t->unk1C->unk208, (s16)t->unk4E);
            }
        }
        else
        {
            t->unkC = (s32)func_801129F4(&t->unk14->pos, &t->unk14->mat, 0, (s16)t->unk4E);
        }
    }
    if (t->unk1C != 0)
    {
        Player *p = t->unk1C;

        if (p->unk1A0 != 0)
        {
            t->unk48 = 500;
        }
        else if (p->unk1A3 != 0)
        {
            t->unk48 <<= 2;
        }
    }
    return ok;
}

s32 func_8014B7BC(void *p, s32 i)
{
    return D_801B48D0[i];
}

void func_8014B7D8(void *a, s32 b, s32 *range)
{
    range[1] = 8000;
    range[0] = 3000;
    switch (b)
    {
    case 1:
    case 3:
    case 6:
        range[1] = 2400;
        range[0] = 1000;
        break;
    case 7:
        range[1] = 16000;
        range[0] = 2048;
        break;
    case 0:
    case 2:
    case 4:
    case 5:
        break;
    }
}

static inline s32 outOfPlay(Player *p)
{
    return p->unk87 != 0 || p->unk8C != 0;
}
static inline void dropTrails(FocusTarget *t)
{
    func_80112368((Player *)t->unkC);
    func_80112368((Player *)t->unk10);
    t->unk10 = 0;
    t->unkC = t->unk10;
}
void func_8014B840(U17DC *u)
{
    s32 ticks = (s16)timerGetFrameTicks();
    FocusTarget *t;
    s32 i, j, next, step;
    u8 done;
    Player *p;
    Rec12 *link;

    u->unk1754 = 0;
    for (i = u->unk174C; i != -1; i = next)
    {
        done = 0;
        link = &u->unk10B8[i];
        next = link->unk8;
        t = &u->slots[i];
        if (t->unk20 != 8)
        {
            u->unk1754++;
        }
        if (t->unk4C != 0)
        {
            if (t->unk1C->unk820 != 0)
            {
                func_8013C824((s32 *)D_801C34F4, t->unk20, &t->unk14->pos, 2);
            }
            else
            {
                func_8013C824((s32 *)D_801C34F4, t->unk20, &t->unk14->pos, 0);
            }
        }
        else
        {
            if (t->unk1C->unk820 != 0)
            {
                func_8013C61C((s32 *)D_801C34F4, t->unk20, &t->unk14->pos, 2);
            }
            else
            {
                func_8013C61C((s32 *)D_801C34F4, t->unk20, &t->unk14->pos, 0);
            }
        }
        if (t->unk20 == 3)
        {
            p = t->unk1C;
            if (p->weapons.unk3B == 0)
                if (p->unk7B8 == 1)
                {
                    t->unk4C = t->unk46;
                }
            if (outOfPlay(t->unk1C))
            {
                t->unk4C = t->unk46;
            }
        }
        if (t->unk20 == 14)
        {
            p = t->unk1C;
            if (u->unk17D8[p->unk78] == 0)
                if (p->unk7B8 == 1)
                {
                    t->unk4C = t->unk46;
                }
            if (outOfPlay(t->unk1C))
            {
                t->unk4C = t->unk46;
            }
        }
        t->unk4C += ticks;
        if (t->unk4C > t->unk46)
        {
            done = 1;
            if (t->unk20 != 8 && t->unk20 != 3 && t->unk20 != 9 && t->unk20 != 10 && t->unk20 != 14 && t->unk20 != 17)
            {
                func_8011BC6C(&t->unk14->pos, 0, 8, 0x48, 0, 0);
            }
            if ((u32)t->unk20 < 3 || t->unk20 == 7)
            {
                func_8013CAE0((SoundBank *)D_801C34F4, func_8013C918((void *)D_801C34F4, t->unk20), &t->unk14->pos);
            }
        }
        else
        {
            if (t->unk20 == 6)
            {
                if (t->unk63 < 3)
                {
                    goto plain;
                }
                t->unk32 = func_80176CBC(t->unk32, 0, 5);
                if (t->unk32 == 0)
                {
                    t->unk62 = 1;
                }
                if (t->unk1C->unk7B8 == 2)
                {
                    func_8014EAA8(u, t);
                }
            }
            else
            {
            plain:
                t->unk32 = func_80176CBC(t->unk32, t->unk38, t->unk3A);
            }
            switch (t->unk24)
            {
            case 0:
                break;
            case 2:
                func_8014C81C(u, t);
                break;
            case 1:
                func_8014C2C4(u, t);
                break;
            case 3:
            {
                Player *by = t->unk1C;

                if (by != 0)
                    if (by->unk7B8 == 1)
                    {
                        func_8014CB30(u, t);
                    }
                break;
            }
            }
            func_8014D260(u, (U5E *)t);
            if (t->unk32 != 0)
            {
                VECTOR v;
                Vec3 *pos;

                v.vx = 0;
                v.vy = t->unk32 * ticks;
                v.vz = 0;
                if (t->unk20 == 6 || t->unk20 == 26)
                    if (t->unk32 > 0)
                    {
                        t->unk34 -= 2;
                    }
                pos = &t->unk14->pos;
                mathMulTransVec(&t->unk14->mat, &v, (VECTOR *)t);
                t->unk0.vz += t->unk34 * ticks;
                func_80124FC8(&t->unk0, pos, pos);
            }
            if (t->unk20 == 15)
            {
                t->unk3C += t->unk40;
                if (ABS(t->unk3C) > 22)
                {
                    t->unk40 = -t->unk40;
                }
                t->unk3E += t->unk42;
                if (ABS(t->unk3E) > 22)
                {
                    t->unk42 = -t->unk42;
                }
                t->unk14->rot.vx += t->unk3C;
                t->unk14->rot.vz += t->unk3E;
                func_8014F1BC(u, t);
            }
            if (t->unk20 == 19)
            {
                t->unk14->rot.vy -= 170;
                RotMatrixYXZ(&t->unk14->rot, &t->unk14->mat);
            }
            func_8014D2E0(u, (U5C *)t);
            if (t->unk20 == 3)
            {
                if (t->unk1C->unk89 != 0)
                {
                    func_801548C8(u, t->unk1C);
                }
                done = 0;
                for (j = 2; j < 10; step = j + 2, j = step - t->unk61)
                {
                    if (func_80112ECC((Trail *)t->unkC, j, &t->unk14->pos) == 0)
                    {
                        break;
                    }
                    if (func_8014D388(u, &u->slots[i]))
                    {
                        break;
                    }
                }
            }
            else if (t->unk20 == 14)
            {
                for (j = 2; j < 10; j += 2)
                {
                    if (func_80112ECC((Trail *)t->unkC, j, &t->unk14->pos) == 0)
                    {
                        break;
                    }
                    if (func_8014D388(u, &u->slots[i]))
                    {
                        break;
                    }
                }
            }
            else
            {
                done = func_8014D388(u, &u->slots[i]);
            }
        }
        if (done)
        {
            t->unk14->unkC = 0;
            dropTrails(t);
            func_8016B574(u->unk10B8, i, &u->unk174C);
            func_8016B504(u->unk1298, i, &u->unk1750);
            if (t->unk1C != 0)
            {
                func_801493A0(t->unk1C, (U5C *)t);
                if (t->unk1C != 0 && t->unk20 == 7 && t->unk1C->unk7B8 == 1)
                {
                    Player *by = t->unk1C;

                    if ((FocusTarget *)by->unk890 == t)
                    {
                        func_80130A58(by);
                        if (t->unk61 != 0)
                        {
                            t->unk1C->unk192 = 0;
                        }
                    }
                }
            }
            if (t->unk24 == 3)
            {
                Player *by = t->unk1C;

                if (by != 0)
                    if (by->unk7B8 == 1)
                    {
                        func_80130A58(t->unk1C);
                    }
            }
            else if (t->unk20 == 6)
            {
                if (t->unk1C != 0)
                {
                    func_8012CDF4(&t->unk1C->weapons, 7);
                    t->unk1C->weapons.unk30 = 0;
                }
            }
            func_8014D250(u, (U5E *)t);
        }
    }
    for (j = 0; j < 2; j++)
    {
        if (u->unk17B6[j] != 0)
        {
            func_8014F35C(u, j);
        }
        if (u->unk17D0[j] != 0)
        {
            func_801507E0(u, j);
        }
        if (u->unk17DC[j] != 0)
        {
            func_80150E98(u, j);
        }
        if (u->unk17F8[j] != 0)
        {
            func_8015112C(u, j);
        }
        if (u->unk1850[j] != 0)
        {
            func_80151B60(u, j);
        }
        if (u->unk1872[j] != 0)
        {
            func_801526E4(u, j);
        }
        if (u->unk18A0[j] != 0)
        {
            func_80152EB0(u, j);
        }
        if (u->unk18B0[j] != 0)
        {
            func_801532DC(u, j);
        }
    }
    func_80153F38(u);
    func_801537C0(u);
    if (u->unk176C != 0)
    {
        func_8015454C(u);
    }
}

void func_8014C2C4(U17DC *u, FocusTarget *t)
{
    Vec3 d;
    VECTOR up;
    VECTOR out;

    if (t->unk18 != 0)
    {
        func_80125050(&t->unk14->pos, &t->unk18->pos, &d);
        if (t->unk5F != 0)
        {
            up.vx = 0;
            up.vy = 320;
            up.vz = 0;
            mathMulTransVec(&t->unk18->mat, &up, &out);
            func_80124FC8((Vec3 *)&out, &d, &d);
        }
        if (t->unk60 != 0)
        {
            d.vz += 96;
        }
        func_8014C57C(u, t, &d);
    }
    else if (t->unk20 != 19)
    {
        t->unk14->rot.vy = func_80176CBC(t->unk14->rot.vy, 0, 3);
    }
    if (t->unk54 > 0)
    {
        if (t->unk18 != 0)
        {
            if (rand() & 1)
            {
                t->unk14->rot.vx += rand() % (t->unk54 >> 1);
            }
            else
            {
                t->unk14->rot.vx -= rand() % (t->unk54 >> 1);
            }
            if (rand() & 1)
            {
                t->unk14->rot.vz += rand() % t->unk54;
            }
            else
            {
                t->unk14->rot.vz -= rand() % t->unk54;
            }
        }
    }
    func_8014F1BC(u, t);
}

void func_8014C57C(U17DC *u, FocusTarget *t, Vec3 *d)
{
    VECTOR a;
    SVECTOR *rot;
    s32 far;

    func_80125130((VECTOR *)d, &a);
    d->vz = a.vz - t->unk14->rot.vz;
    mathBoundAngle(&d->vz);
    d->vx = a.vx - t->unk14->rot.vx;
    mathBoundAngle(&d->vx);
    rot = &t->unk14->rot;
    far = ABS(d->vz) >= 1366 || ABS(d->vx) >= 1366;
    if (far)
    {
        func_8014D250(u, (U5E *)t);
        t->unk3C = 0;
        t->unk3E = 0;
        return;
    }
    t->unk3C = func_80176CBC(t->unk3C, t->unk44, 5);
    t->unk3E = func_80176CBC(t->unk3E, t->unk44, 9);
    if (t->unk20 != 21)
    {
        if (d->vz > t->unk3C)
        {
            rot->vz += t->unk3C;
            if (t->unk20 == 2)
            {
                rot->vy = func_80176CBC(rot->vy, -512, 3);
            }
        }
        else if (d->vz < -t->unk3C)
        {
            rot->vz -= t->unk3C;
            if (t->unk20 == 2)
            {
                rot->vy = func_80176CBC(rot->vy, 512, 3);
            }
        }
        else
        {
            rot->vz += d->vz;
            if (t->unk20 == 2)
            {
                rot->vy = func_80176CBC(rot->vy, 0, 3);
            }
        }
    }
    if (d->vx > t->unk3E)
    {
        rot->vx += t->unk3E;
    }
    else if (d->vx < -t->unk3E)
    {
        rot->vx -= t->unk3E;
    }
    else
    {
        rot->vx += d->vx;
    }
}

void func_8014C81C(U17DC *u, FocusTarget *t)
{
    Vec3 d;
    Vec3 at;
    VECTOR up;
    VECTOR out;

    if (t->unk18 != 0)
    {
        s32 speed = t->unk38 * 2;

        func_801241AC(&t->unk14->pos, speed, t->unk18, &at);
        func_80125050(&t->unk14->pos, &at, &d);
        if (t->unk5F != 0)
        {
            up.vx = 0;
            up.vy = 320;
            up.vz = 0;
            mathMulTransVec(&t->unk18->mat, &up, &out);
            func_80124FC8((Vec3 *)&out, &d, &d);
        }
        if (t->unk60 != 0)
        {
            d.vz += 96;
        }
        func_8014C57C(u, t, &d);
        if (t->unk14->rot.vy != 0)
        {
            t->unk14->rot.vy = func_80176CBC(t->unk14->rot.vy, 0, 5);
        }
    }
    else if (t->unk20 == 7)
    {
        func_8014EAA8(u, t);
    }
    if (t->unk54 > 0)
    {
        if (t->unk18 != 0)
        {
            if (func_801250C8(&t->unk14->pos, &t->unk18->pos) > 800)
            {
                if (rand() & 1)
                {
                    t->unk14->rot.vx += rand() % (t->unk54 >> 2);
                }
                else
                {
                    t->unk14->rot.vx -= rand() % (t->unk54 >> 2);
                }
                if (rand() & 1)
                {
                    t->unk14->rot.vz += rand() % t->unk54;
                }
                else
                {
                    t->unk14->rot.vz -= rand() % t->unk54;
                }
            }
        }
    }
    func_8014F1BC(u, t);
}

#ifdef PLATFORM_PC
/* The Prowler flown with the mouse, its nose going where the mouse goes: one
 * step of the mouse is one of the 4096 of a turn. Returns how it banks. */
static s32 mouseFly(FocusTarget *t, s32 ticks, s32 bank)
{
    SVECTOR *rot = &t->unk14->rot;
    int x, y;

    if (!psx_mouse_steer(func_8016BE60(t->unk1C->unk750), &x, &y))
    {
        return bank;
    }
    x = MAX(-341, MIN(341, x)); /* 30 degrees a frame */
    y = MAX(-341, MIN(341, y));
    /* not over the top, where left and right change places */
    if (y < 0 && rot->vx + y < -910)
    {
        y = rot->vx < -910 ? 0 : -910 - rot->vx;
    }
    else if (y > 0 && rot->vx + y > 910)
    {
        y = rot->vx > 910 ? 0 : 910 - rot->vx;
    }
    rot->vx += y;
    rot->vz += ABS(rot->vx) < 1024 ? x : -x;
    if (x != 0 && ticks > 0)
    {
        bank -= x * 682 / (ticks * 11);
        bank = MAX(-682, MIN(682, bank));
    }
    return bank;
}
#endif

void func_8014CB30(U17DC *u, FocusTarget *t)
{
    s32 kind = t->unk1C->unk7B4;
    s32 z, ticks, turn, bank, v, fire;

    if (t->unk64 != 0)
    {
        func_8014C81C(u, t);
        return;
    }
    z = func_80120EB4(D_801C34EC, &t->unk14->pos);
    if (D_801C34EC->unk12688 == 3)
    {
        if (t->unk14->pos.vz > 8000)
        {
            z = 14400;
        }
    }
    if (t->unk14->pos.vz > z)
    {
        t->unk14->pos.vz = z;
        s32 rate = 1820;
        if (t->unk14->rot.vx >= -1023)
        {
            rate = 227;
        }
        t->unk14->rot.vx = func_80176C1C(t->unk14->rot.vx, rate, 5);
    }
    ticks = timerGetFrameTicks();
    if (kind == 5 || kind == 7)
    {
        turn = ticks * 11;
        v = ((s32 (*)(s32, s32))func_80124DAC)(2, t->unk1C->unk750);
        if (ABS(v) > 110)
        {
            turn *= 2;
        }
        if (v > 0)
        {
            turn = -turn;
        }
        else if (v == 0)
        {
            turn = 0;
        }
        t->unk14->rot.vz += turn;
        bank = -(turn * 682) / 120;
        if (bank > 682)
        {
            bank = 682;
        }
        else if (bank < -682)
        {
            bank = -682;
        }
        turn = ticks * 11;
        v = ((s32 (*)(s32, s32))func_80124DAC)(3, t->unk1C->unk750);
        if (ABS(v) > 110)
        {
            turn *= 2;
        }
        if (v < 0)
        {
            turn = -turn;
        }
        else if (v == 0)
        {
            turn = 0;
        }
        t->unk14->rot.vx += turn;
    }
    else
    {
        turn = ticks * 11;
        if (func_8016B6DC(0x40, t->unk1C->unk750))
        {
            turn *= 2;
        }
        if (func_8016B6DC(0x2000, t->unk1C->unk750))
        {
            if (ABS(t->unk14->rot.vx) < 1024)
            {
                t->unk14->rot.vz += turn;
            }
            else
            {
                t->unk14->rot.vz -= turn;
            }
            bank = -682;
        }
        else if (func_8016B6DC(0x8000, t->unk1C->unk750))
        {
            if (ABS(t->unk14->rot.vx) < 1024)
            {
                t->unk14->rot.vz -= turn;
            }
            else
            {
                t->unk14->rot.vz += turn;
            }
            bank = 682;
        }
        else
        {
            bank = 0;
        }
        if (func_8016B6DC(0x1000, t->unk1C->unk750))
        {
            t->unk14->rot.vx += turn;
        }
        else if (func_8016B6DC(0x4000, t->unk1C->unk750))
        {
            t->unk14->rot.vx -= turn;
        }
    }
#ifdef PLATFORM_PC
    bank = mouseFly(t, ticks, bank);
#endif
    t->unk14->rot.vy = func_80176CBC(t->unk14->rot.vy, bank, 5);
    if (func_801302A4(t->unk1C))
    {
        t->unk38 = 43;
    }
    else if (kind == 5 || kind == 7)
    {
        s32 push = ((s32 (*)(s32, s32))func_80124DAC)(1, t->unk1C->unk750);

        if (push > 0)
        {
            t->unk38 = (push - 32) * 20 / 128 + 20;
        }
        else if (push < 0)
        {
            t->unk38 = func_80176CBC(t->unk38, 10, 1);
        }
        else
        {
            t->unk38 = 20;
        }
    }
    else if (func_8016B6DC(0x80, t->unk1C->unk750))
    {
        t->unk38 = 30;
    }
    else if (func_8016B6DC(0x20, t->unk1C->unk750))
    {
        t->unk38 = 10;
    }
    else
    {
        t->unk38 = 20;
    }
    if (t->unk1C->weapons.unk33 != 0)
    {
        fire = 0;
        if (func_8016B6DC(1, t->unk1C->unk750))
        {
            if (t->unk1C->weapons.unk4 >= 15)
            {
                goto shoot;
            }
        }
        if (t->unk1C->unk8C != 0)
        {
        shoot:
            fire = 1;
        }
        if (fire)
        {
            t->unk18 = (Car *)func_80123940(D_801C34EC, t->unk1C, 7, &t->unk14->pos, &t->unk14->rot);
            t->unk48 = 20;
            if (t->unk18 == 0)
            {
                func_8014EAA8(u, t);
            }
            else
            {
                func_8014D1F8(u, (U5E *)t);
                t->unk24 = 1;
                t->unk38 = 53;
                t->unk44 = 100;
                t->unk46 = 240;
                t->unk4C = 0;
                if (t->unk1C->unk7B8 == 1)
                {
                    func_80130A58(t->unk1C);
                }
            }
            t->unk1C->weapons.unk33 = 0;
        }
    }
    else if (!func_8016B6DC(1, t->unk1C->unk750))
    {
        func_8012CCFC((U33 *)&t->unk1C->weapons, 1);
    }
    func_8014F1BC(u, t);
    if (t->unk61 != 0)
    {
        func_800FE250(t->unk1C, 1);
        t->unk1C->unk8B = 1;
        t->unk1C->unk192 = 2;
    }
}

void func_8014D1F8(void *unused, U5E *p)
{
    if (func_80124A30(D_801C34EC, p->unk18, &p->unk2C))
    {
        p->unk5E = 1;
    }
    else
    {
        p->unk2C = -1;
        p->unk5E = 0;
    }
}

void func_8014D250(void *p, U5E *q)
{
    q->unk5E = 0;
    q->unk18 = 0;
}

void func_8014D260(void *unused, U5E *p)
{
    SVECTOR *rot;

    if (p->unk24 != 3)
    {
        rot = &((FocusTarget *)p)->unk14->rot;
        if (__builtin_abs(rot->vx) > 1024)
        {
            rot->vx = 2048 - rot->vx;
            rot->vz += 2048;
            func_8014F1BC(unused, (FocusTarget *)p);
        }
    }
}

void func_8014D2E0(void *a, U5C *q)
{
    if (q->unk1C)
    {
        if (q->unk28 == 3)
        {
            s32 n;

            switch (q->unk20)
            {
            case 1:
                n = 10;
                break;
            case 7:
                n = 15;
                break;
            case 5:
                n = 40;
                break;
            default:
                n = 30;
                break;
            }
            func_8011BC6C(&q->cs->pos, (Vec3 *)q, n, q->unk4E, 0, 0);
        }
    }
}

/* only the store of 15 to unk48 is scheduled differently (before the arguments of the call after it) */
#ifdef NON_MATCHING
u8 func_8014D388(U17DC *u, FocusTarget *t)
{
    Vec3 from;
    Vec3 vel;
    MATRIX mat;
    U14B hit;
    struct
    {
        s32 unk0;
        HdpPoint pts[12];
    } hp;
    SVECTOR rot;
    u8 moved = 0;
    u8 done = 0;
    Player *o = 0;
    U15C *heli = (U15C *)D_801C34EC->unk10FF4;
    Car *cs = t->unk14;
    Focus *f;
    s32 i, n, me;

    if (t->unk20 == 6 || t->unk20 == 7)
    {
        if (t->unk4C < 7)
        {
            return 0;
        }
    }
    if ((t->unk20 == 6 && t->unk62 == 0) || (t->unk20 == 11 && t->unk62 == 0) || t->unk20 == 7)
    {
        from.vx = cs->pos.vx - t->unk0.vx;
        from.vy = cs->pos.vy - t->unk0.vy;
        from.vz = cs->pos.vz - t->unk0.vz;
        RotMatrixYXZ(&cs->rot, &mat);
        func_801683EC(cs, (HdpPoints *)&hp, 1, (s32)&mat, (s32)&from);
        hit.unk0 = 0;
        for (i = 0; i < cs->unk48; i++)
        {
            if (hp.pts[i].hit != 0 && hp.pts[i].unk1E >= 400 && hp.pts[i].unk1E < 419)
            {
                hp.pts[i].hit = 0;
            }
            if (hp.pts[i].hit != 0)
            {
                if (hp.pts[i].unk18 == 8 && t->unk24 == 3)
                {
                    cs->pos.vx += -hp.pts[i].nx * (hp.pts[i].depth + 5) >> 12;
                    cs->pos.vy += -hp.pts[i].ny * (hp.pts[i].depth + 5) >> 12;
                    cs->pos.vz += -hp.pts[i].nz * (hp.pts[i].depth + 5) >> 12;
                    func_801256B0((HdpPoints *)&hp, 0, &rot, &from, (VECTOR *)t, 120);
                    func_801251C0(&rot, &cs->rot);
                    hit.unk0 = 0;
                    hp.pts[i].hit = 0;
                }
                else
                {
                    hit.unk0 = 1;
                    hit.unk2 = hp.pts[i].unk1E;
                    hit.unk1 = hp.pts[i].unk1C;
                    func_801253C8(&hit.normal, (Vec3 *)&hp.pts[i].nx);
                    if (i == 0)
                    {
                        if (t->unk20 == 11)
                        {
                            if (hp.pts[0].unk1E != t->unk1C->unk7C0 && t->unk62 == 0)
                            {
                                func_8014F214(u, &from, (Plane20 *)&hp, 0);
                                cs->pos.vx += from.vx;
                                cs->pos.vy += from.vy;
                                cs->pos.vz += from.vz;
                                t->unk62 = 1;
                            }
                        }
                        else
                        {
                            func_8014F214(u, &from, (Plane20 *)&hp, 0);
                            cs->pos.vx += from.vx;
                            cs->pos.vy += from.vy;
                            cs->pos.vz += from.vz;
                        }
                    }
                }
            }
        }
        if (t->unk20 == 6 && hit.unk0 != 0 && hit.unk2 >= 16 && hit.unk2 < 288)
        {
            func_8014EAA8(u, t);
            hit.unk0 = 0;
        }
        if (hit.unk0 != 0)
        {
            if (t->unk20 == 11)
            {
                if (IS_GROUND(hit.unk2))
                {
                    hit.unk0 = 0;
                }
                else if (t->unk4C < 60)
                {
                    if (hit.unk1 == t->unk1C->unk7C4)
                    {
                        hit.unk0 = 0;
                    }
                }
                soundSetId(35);
                D_801C31CC.idx = t->unk63;
                soundSetPos(&cs->pos);
                func_8013BDCC((s32 *)D_801C34F4, 0, 0);
            }
        }
        else if (t->unk20 == 11)
        {
            if (t->unk62 == 0)
            {
                cs->pos.vz -= 24;
            }
        }
    }
    else if (t->unk20 == 11 || t->unk20 == 6)
    {
        func_8016A274(0, 0, (s32 *)&cs->pos, t->unk4A, &hit);
        if (t->unk20 == 6 && hit.unk0 != 0 && hit.unk2 >= 16 && hit.unk2 < 288)
        {
            func_8014EAA8(u, t);
            hit.unk0 = 0;
        }
        if (t->unk4C < 60 || hit.unk2 == 1)
        {
            if (hit.unk1 == t->unk1C->unk7C4)
            {
                hit.unk0 = 0;
            }
            if (hit.unk2 == 1)
            {
                hit.unk0 = 0;
            }
        }
    }
    else
    {
        from.vx = cs->pos.vx - t->unk0.vx;
        from.vy = cs->pos.vy - t->unk0.vy;
        from.vz = cs->pos.vz - t->unk0.vz;
        func_8016A274(t->unk50, t->unk52, (s32 *)&from, t->unk4A, &hit);
        if (hit.unk0 != 0)
        {
            func_801253C8(&cs->pos, &from);
            moved = 1;
        }
    }
    if (hit.unk0 != 0)
    {
        if (t->unk60 != 0 || t->unk5F != 0)
        {
            if (hit.unk2 >= 16 && hit.unk2 < 288)
            {
                o = func_801244FC(D_801C34EC, func_801233B4(D_801C34EC, hit.unk1));
                if (o->unk7B8 == 1)
                {
                    hit.unk0 = 0;
                }
            }
        }
        if (hit.unk0 != 0 && hit.unk2 >= 400 && hit.unk2 < 419)
        {
            hit.unk0 = 0;
            done = 0;
        }
    }
    if (t->unk20 == 14 && hit.unk0 != 0)
    {
        if (hit.unk1 == t->unk1C->unk7C4)
        {
            hit.unk0 = 0;
            done = 0;
        }
    }
    if (t->unk20 == 3 && hit.unk0 != 0)
    {
        if (rand() & 3)
        {
            hit.unk0 = 0;
        }
    }
    if (hit.unk0 != 0)
    {
        t->unk5C = hit.unk2;
        if (hit.unk2 == 1120)
        {
            me = -1;
            if (t->unk1C != 0)
            {
                me = t->unk1C->unk7C8;
            }
            n = D_801C34EC->unk1270C;
            for (i = 0; i < n; i++)
            {
                if (i != me)
                {
                    o = func_801244FC(D_801C34EC, i);
                    if (o->unk542 != 0)
                    {
                        hit.unk2 = o->unk7C0;
                        hit.unk1 = o->unk7C4;
                    }
                }
            }
        }
        if (hit.unk2 == 625)
        {
            func_801F71E8(D_801C34EC->unk11C24, t->unk1C);
        }
        if (IS_GROUND(hit.unk2))
        {
            if (t->unk20 == 4)
            {
                done = 1;
                cs->pos.vz += 80;
                func_8011BC6C(&cs->pos, 0, (rand() & 31) + 20, 0x49, 0, 0);
            }
            else if (t->unk20 == 6)
            {
                hit.unk1 = 0;
                func_801256B0((HdpPoints *)&hp, 0, &rot, &hit.normal, (VECTOR *)t, 120);
                func_801251C0(&rot, &cs->rot);
                RotMatrixYXZ(&cs->rot, &cs->mat);
                done = 0;
                if (hit.normal.vz < -2048)
                {
                    if (t->unk32 > 0)
                    {
                        t->unk34 = 16 >> t->unk63;
                    }
                }
                else
                {
                    t->unk34 = -t->unk34;
                }
                if (t->unk61 != 0)
                {
                    soundSetId(9);
                    D_801C31CC.unk18 = 70;
                }
                else
                {
                    soundSetId(35);
                }
                D_801C31CC.idx = t->unk63;
                soundSetPos(&cs->pos);
                func_8013BDCC((s32 *)D_801C34F4, 0, 0);
                t->unk63++;
            }
            else
            {
                done = 1;
            }
        }
        if (hit.unk2 >= 16 && hit.unk1 != 0)
        {
            if (t->unk20 != 3 && t->unk20 != 14)
            {
                done = 1;
            }
            f = func_80124CBC(D_801C34EC);
            f->pos = &cs->pos;
            if (hit.unk2 < 288)
            {
                o = func_801244FC(D_801C34EC, func_801233B4(D_801C34EC, hit.unk1));
                if (o->unk89 != 0 && t->unk20 != 14)
                {
                    func_801548C8(u, o);
                }
            }
            else
            {
                o = 0;
                if (hit.unk2 == 530)
                {
                    if (heli->unk88 == 1)
                    {
                        t->unk48 = 15;
                        func_80154918(u, heli);
                    }
                }
            }
            if (o != 0)
            {
                switch (t->unk20)
                {
                case 1:
                    if (t->unk61 != 0)
                    {
                        func_801547DC(u, o);
                    }
                    break;
                case 3:
                case 4:
                    func_801547DC(u, o);
                    if (t->unk20 == 4)
                    {
                        func_80148A00(o, 3);
                        if (o->unk820 == 0)
                        {
                            func_8011BC6C(&cs->pos, 0, (rand() & 15) + 20, 0x49, 0, 0);
                        }
                    }
                    break;
                case 11:
                    func_8013CAE0((SoundBank *)D_801C34F4, 14, &o->unk1E4);
                    func_80148A00(o, 4);
                    break;
                case 14:
                    if (o->unk89 == 0 && o->unk8B == 0)
                    {
                        o->unk89 = 1;
                        o->unk184 = 0;
                        o->unk74C = (s32)&u->slots[40];
                        memcpy(&u->slots[40], t, sizeof(FocusTarget));
                        t->unk48 = 2;
                        o->unk740 = func_8011D40C(&o->unk244, 100, (s32)o->unk738, 0x34);
                        o->unk740->vel.vx = 0;
                        o->unk740->vel.vy = 0;
                        o->unk740->vel.vz = 4;
                        o->unk740->unk33 = 3;
                        o->unk740->unk34 = 5;
                        o->unk740->unk35 = 0;
                        o->unk740->unk36 = 0;
                        o->unk740->unk37 = 3;
                        o->unk740->unk38 = 0;
                    }
                    else
                    {
                        t->unk48 = 0;
                    }
                    break;
                default:
                    f->unk14 = 0;
                    break;
                }
            }
            else
            {
                if (t->unk48 > 250)
                {
                    t->unk48 = 250;
                }
                if (t->unk20 == 10 && hit.unk2 != 530)
                {
                    t->unk48 = 100;
                }
                if (t->unk20 == 14 && hit.unk2 == 530)
                {
                    if (heli->unk88 == 0)
                    {
                        heli->unk88 = 1;
                        heli->unkB0 = 0;
                        t->unk48 = 2;
                        heli->unk158 = func_8011D40C(0, 100, (s32)heli->cs, 0x34);
                        heli->unk158->vel.vx = 0;
                        heli->unk158->vel.vy = 0;
                        heli->unk158->vel.vz = 4;
                        heli->unk158->unk33 = 3;
                        heli->unk158->unk34 = 7;
                        heli->unk158->unk35 = 0;
                        heli->unk158->unk36 = 0;
                        heli->unk158->unk37 = 3;
                        heli->unk158->unk38 = 0;
                    }
                    else
                    {
                        t->unk48 = 0;
                    }
                }
            }
            if (t->unk1C != 0)
            {
                f->unk18 = t->unk1C->unk7C4;
            }
            else
            {
                f->unk18 = 0;
            }
            func_801253F4(&rot, (VECTOR *)t);
            f->unk10 = t;
            f->unk20 = 0;
            f->unk21 = 0;
            func_8012A154(D_801C34F0, (Vec3 *)&rot, t->unk48, 29, hit.unk1, 0);
            if (f->unk20 != 0)
            {
                func_8014E81C(u, t, (VECTOR *)f, o);
                done = 0;
            }
            else if (o != 0)
            {
                if (t->unk20 == 21)
                {
                    func_80152BE4(u, o, o->unk738, &cs->rot, t->unk1C->unk78);
                }
                if (t->unk20 == 22)
                {
                    func_80153260(u, o->unk738, t->unk1C->unk78);
                    func_80148A00(o, 3);
                }
                if (t->unk20 == 5)
                {
                    if (o->unk82A != 0)
                    {
                        func_8014245C(&D_801C34EC->camera);
                        func_80149950(o, (s32)t->unk1C->unk738);
                    }
                }
            }
            else if (hit.unk2 == 530)
            {
                if (t->unk20 == 21)
                {
                    func_80152BE4(u, 0, heli->cs, &cs->rot, t->unk1C->unk78);
                }
                if (t->unk20 == 22)
                {
                    func_80153260(u, heli->cs, t->unk1C->unk78);
                }
            }
        }
        if (done)
        {
            func_801253C8(&from, &cs->pos);
            n = MIN(30, t->unk48);
            switch (t->unk20)
            {
            case 8:
                if ((rand() & 15) == 0)
                {
                    soundSetIds(41);
                    soundSetPos(&from);
                    D_801C31CC.unk4 |= 8;
                    func_8013BDCC((s32 *)D_801C34F4, 0, 0);
                }
                n = (n >> 4) + 7;
                func_8011BC6C(&from, 0, (u16)n, 40, 0, 0);
                break;
            case 19:
                soundSetId(66);
                soundSetPos(&cs->pos);
                func_8013BDCC((s32 *)D_801C34F4, 0, 0);
                if (o != 0)
                {
                    func_8011BC6C(&cs->pos, 0, 15, 6, 0, 0);
                    s32 a;

                    o->unk86 = 1;
                    n = rand();
                    a = o->unk1F8 + 511;
                    o->unk450 = a - (n & 1023);
                    mathBoundAngle(&o->unk450);
                    o->unk537 = 1;
                    o->unk50C = 60;
                    func_80148A00(o, 3);
                }
                for (i = 0; i < 3; i++)
                {
                    func_80124CF4(&from, &cs->pos, 127, 127, 0);
                    vel.vx = 31 - (rand() & 63);
                    vel.vy = 31 - (rand() & 63);
                    vel.vz = 20;
                    func_8011BC6C(&from, &vel, 40, 31, 0, 0);
                }
                break;
            case 26:
                soundSetId(80);
                D_801C31CC.idx = cycleNext(&((SoundBank *)D_801C34F4)->unk288[3]);
                D_801C31CC.unk4 |= 8;
                func_8013BDCC((s32 *)D_801C34F4, 0, 0);
                func_8011BC6C(&cs->pos, 0, 10, 14, 0, 0);
                func_8011BC6C(&cs->pos, 0, 10, 40, 0, 0);
                func_8011BC6C(&cs->pos, 0, 35, 26, 0, 0);
                break;
            case 3:
            case 14:
                break;
            default:
                if (hit.unk2 >= 16 && hit.unk2 < 288)
                {
                    func_8011BC6C(&o->unk1E4, &o->unk244, 12, 6, 0, 0);
                    func_8011BC6C(&o->unk1E4, &o->unk244, (u16)((n >> 1) + 3), 14, 0, 0);
                    from.vx = (from.vx + o->unk1E4.vx) >> 1;
                    from.vy = (from.vy + o->unk1E4.vy) >> 1;
                    from.vz = (from.vz + o->unk1E4.vz) >> 1;
                    func_8011BC6C(&from, 0, (u16)((n >> 3) + 1), 0x49, 0, 0);
                }
                else
                {
                    func_8011BC6C(&from, 0, (u16)n, 5, 0, 0);
                }
                func_8013CAE0((SoundBank *)D_801C34F4, func_8013C918((void *)D_801C34F4, t->unk20), &from);
                break;
            }
        }
    }
    if (moved && !done)
    {
        func_80124FC8(&cs->pos, (Vec3 *)t, &cs->pos);
    }
    return done;
}
#else
INCLUDE_ASM("asm/main/nonmatchings/traps", func_8014D388);
#endif

void func_8014E81C(void *p, FocusTarget *t, VECTOR *v, Player *o)
{
    Focus *f = &D_801C34EC->focus;
    s32 held;

    t->unk46 = MAX(t->unk46, 300);
    t->unk48 += t->unk48 >> 1;
    held = f->unk21 != 0 && t->unk1C != 0;
    if (held)
    {
        if (t->unk24 == 3)
        {
            func_80130A58(t->unk1C);
            if (o->unk7B8 == 1)
            {
                func_80130984(o, (s32 *)t);
                t->unk46 = 1800;
            }
            else
            {
                t->unk24 = 2;
                t->unk46 = 240;
            }
        }
        t->unk18 = t->unk1C->unk738;
        t->unk2C = t->unk1C->unk7C8;
    }
    else
    {
        s32 is = t->unk1C != 0 && t->unk1C->unk7B8 == 1;

        if (is)
        {
            Player *q = t->unk1C;

            if (q->unk890 == (s32 *)t)
            {
                func_80130A58(q);
            }
        }
        t->unk24 = 0;
        t->unk46 = 240;
        func_8014D250(p, (U5E *)t);
    }
    func_801253F4(&t->unk14->rot, v);
    RotMatrixYXZ(&t->unk14->rot, &t->unk14->mat);
    t->unk1C = o;
    t->unk50 = o->unk7C0;
    t->unk52 = o->unk7C4;
    t->unk4C = 0;
}

void func_8014E9F4(U17DC *u, s32 who)
{
    s32 i, next;
    FocusTarget *t;
    Rec12 *r;

    i = u->unk174C;
    while (i != -1)
    {
        r = &u->unk10B8[i];
        t = (FocusTarget *)(u->pad0 + 0x10 + i * 0x68);
        next = r->unk8;
        if (t->unk20 == 6)
        {
            if (t->unk1C == (Player *)who)
            {
                func_8014EAA8(u, t);
            }
        }
        i = next;
    }
}

void func_8014EAA8(U17DC *u, FocusTarget *t)
{
    Vec3 pos;
    s32 power = 3;
    Player *p = 0;
    s32 i, d, same, own, bare, lit, turn, yaw;
    Focus *f;

    func_80112368((Player *)t->unkC);
    func_80112368((Player *)t->unk10);
    t->unk10 = 0;
    t->unkC = t->unk10;
    func_8013CAE0((SoundBank *)D_801C34F4, func_8013C918((void *)D_801C34F4, t->unk20), &t->unk14->pos);
    func_801253C8(&pos, &t->unk14->pos);
    if (t->unk20 == 6)
    {
        t->unk4A = 1000 << t->unk61;
        if (t->unk61 != 0)
        {
            func_8013CAE0((SoundBank *)D_801C34F4, 17, 0);
            power = 4;
            pos.vz += 32;
            func_8011D704(&pos);
            if (D_801C34EC->unk12688 == 3)
            {
                Vec3 c = {-8000, -3040, 352};

                if (func_801250C8(&t->unk14->pos, &c) < 800)
                {
                    if (t->unk1C->unk1E4.vz > 1000)
                    {
                        func_801F7728((u8 *)D_801C34EC + 0x11D28);
                    }
                }
            }
        }
        else
        {
            pos.vz += 80;
            func_8011BC6C(&pos, 0, 5, 7, 0, 0);
            func_8011BC6C(&pos, 0, 30, 14, 0, 0);
            func_8011BC6C(&pos, 0, 50, 73, 0, 0);
        }
    }
    if (t->unk20 == 14)
    {
        pos.vz += 40;
        func_8011BC6C(&pos, 0, 5, 7, 0, 0);
        func_8011BC6C(&pos, 0, 15, 14, 0, 0);
        func_8011BC6C(&pos, 0, 30, 73, 0, 0);
    }
    if (t->unk20 == 7)
    {
        t->unk4A <<= 1;
        t->unk48 >>= 1;
    }
    for (i = 2; i < ((U7D0 *)D_801C34F0)->unk7D0; i++)
    {
        d = func_801250C8(&t->unk14->pos, *(Vec3 **)((U7D0 *)D_801C34F0)->unk0[i]);
        if (d < t->unk4A)
        {
            if (((U7D0 *)D_801C34F0)->unk3E8[i] == 1)
            {
                p = func_801244FC(D_801C34EC, func_801233B4(D_801C34EC, i));
                same = 0;
                if (t->unk20 == 14)
                {
                    if (t->unk1C != 0)
                    {
                        same = p->unk7C4 == t->unk1C->unk7C4;
                    }
                }
                if (same)
                {
                    continue;
                }
                own = 0;
                if (t->unk20 == 13)
                {
                    if (t->unk1C != 0)
                    {
                        own = p->unk7C4 == t->unk1C->unk7C4;
                    }
                }
                if (own)
                {
                    continue;
                }
                if (p->unk8C == 0)
                {
                    bare = 0;
                    if (p->unk88 == 0)
                    {
                        if (p->unk8B == 0)
                        {
                            bare = p->unk7D == 0;
                        }
                    }
                    if (bare)
                    {
                        if (p->unk89 != 0)
                        {
                            func_8011B994((Particle *)p->unk740);
                            p->unk74C = 0;
                            p->unk89 = 0;
                            func_8011BC6C(&p->unk738->pos, 0, 5, 7, 0, 0);
                            func_8011BC6C(&p->unk738->pos, 0, 15, 14, 0, 0);
                            func_8011BC6C(&p->unk738->pos, 0, 30, 73, 0, 0);
                        }
                        if (t->unk20 != 14)
                        {
                            func_801547DC(u, p);
                        }
                    }
                    else
                    {
                        func_8011B994((Particle *)p->unk740);
                        p->unk74C = 0;
                        p->unk89 = 0;
                    }
                    p->unk1FC.vx = -682;
                    p->unk208.vy = p->unkCC;
                    p->unk508 = 0;
                    p->unk50A = t->unk1C->unk7C0;
                    p->unk4FC = t->unk14;
                    p->unk86 = 1;
                    turn = rand() & 0x1FF;
                    yaw = p->unk1F8 + 255;
                    p->unk450 = yaw - turn;
                    mathBoundAngle(&p->unk450);
                    p->unk537 = 1;
                    p->unk50C = 60;
                    func_80148A00(p, power);
                }
            }
            f = func_80124CBC(D_801C34EC);
            f->unk14 = 0;
            f->pos = &t->unk14->pos;
            if (t->unk1C != 0)
            {
                f->unk18 = t->unk1C->unk7C4;
            }
            else
            {
                f->unk18 = 0;
            }
            if (t->unk20 != 13)
            {
                t->unk48 = ((t->unk4A - d) * 64 / t->unk4A) * t->unk48 >> 6;
                if (t->unk61 != 0)
                {
                    if (t->unk48 < 15)
                    {
                        t->unk48 = 15;
                    }
                }
                else
                {
                    if (t->unk48 < 10)
                    {
                        t->unk48 = 10;
                    }
                }
            }
            lit = 0;
            if (t->unk20 != 14)
            {
                lit = p->unk89 != 0;
            }
            if (lit)
            {
                t->unk48 += 15;
                p->unk89 = 0;
            }
            f->unk10 = t;
            f->unk20 = 0;
            f->unk21 = 0;
            func_8012A154(D_801C34F0, (Vec3 *)&D_801C35DC, t->unk48, 29, i, 0);
        }
    }
    t->unk4C = t->unk46;
    func_8014D250(u, (U5E *)t);
}

void func_8014F1BC(void *unused, FocusTarget *p)
{
    SVECTOR *rot = &p->unk14->rot;
    MATRIX *mat = &p->unk14->mat;

    mathBoundSAngle(&rot->vx);
    mathBoundSAngle(&rot->vz);
    RotMatrixYXZ(rot, mat);
}

/* the point of plane i nearest to the origin */
void func_8014F214(void *unused, Vec3 *out, Plane20 *planes, s16 i)
{
    Plane20 *p = &planes[i];

    out->vx = (p->d * -p->n.vx) >> 12;
    out->vy = (p->d * -p->n.vy) >> 12;
    out->vz = (p->d * -p->n.vz) >> 12;
}

void func_8014F27C(U17DC *p, Car *cs, s32 i)
{
    p->unk17A0[i] = cs;
    p->unk17A0[i]->unkC = 0;
    p->unk17A0[i]->unkD = 0;
    p->unk1770[i].unk0 = 0;
    p->unk1770[i].unk4 = 160;
    p->unk1770[i].unk8 = 24;
}

void func_8014F2CC(U17DC *p, s32 i)
{
    p->unk17B6[i] = 1;
    p->unk17B0[i] = 0;
    p->unk17B2[i] = -1;
    p->unk17B4[i] = 0;
    soundSetId(54);
    D_801C31CC.idx = i;
    soundSetPos(&p->unk17A0[i]->pos);
    func_8013BDCC((s32 *)D_801C34F4, 0, 0);
}

static inline void clubEnd(U17DC *u, s32 side)
{
    u->unk17B6[side] = 0;
    func_801254DC(&D_801B493C, 0, -80, 24);
    u->unk17B0[side] = 0;
    if (u->unk17A8[side] != 0)
    {
        ((u8 *)u->unk17A8[side])[8] = 128;
        ((u8 *)u->unk17A8[side])[9] = 128;
        ((u8 *)u->unk17A8[side])[10] = 128;
    }
    u->unk17A8[side] = 0;
}
void func_8014F35C(U17DC *u, s32 side)
{
    Vec3 at;
    Vec3 off;
    Car *cs = u->unk17A0[side];
    Player *p = func_80124584(D_801C34EC, 16, side);

    if (p->unk8C != 0)
    {
        clubEnd(u, side);
        soundSetId(55);
        D_801C31CC.idx = u->unk17B0[side];
        func_8013BEA8(D_801C34F4);
    }
    if (p->unk87 != 0)
    {
        u->unk17B0[side] = 6;
    }
    if (u->unk17B2[side] == 0)
    {
        soundSetId(55);
        D_801C31CC.idx = u->unk17B0[side];
        soundSetPos(&cs->pos);
        func_8013BDCC((s32 *)D_801C34F4, 0, 0);
        u->unk17B2[side]--;
    }
    else if (u->unk17B2[side] > 0)
    {
        u->unk17B2[side]--;
    }
    switch (u->unk17B0[side])
    {
    case 0:
        CLUB_HOLD(0, 72, -10);
        cs->rot.vx = func_80176CBC(cs->rot.vx, p->unk738->rot.vx - 853, 5);
        cs->rot.vy = p->unk738->rot.vy;
        cs->rot.vz = p->unk738->rot.vz;
        CLUB_HEAD();
        if (cs->rot.vx <= p->unk738->rot.vx - 739)
        {
            if (p->unkB8 == 0)
            {
                u->unk17B0[side] = 1;
                u->unk17B2[side] = 2;
            }
        }
        break;
    case 1:
        CLUB_HOLD(0, 72, 0);
        cs->rot.vx = func_80176CBC(cs->rot.vx, p->unk738->rot.vx + 227, 20);
        cs->rot.vy = p->unk738->rot.vy;
        cs->rot.vz = p->unk738->rot.vz;
        CLUB_HEAD();
        func_8015027C(u, side);
        if (cs->rot.vx >= p->unk738->rot.vx + 113)
        {
            u->unk17B0[side] = 2;
            p->unk208.vz = 500;
        }
        break;
    case 2:
        CLUB_HOLD(0, 72, 0);
        cs->rot.vx = func_80176CBC(cs->rot.vx, p->unk738->rot.vx - 682, 20);
        cs->rot.vy = p->unk738->rot.vy;
        cs->rot.vz = p->unk738->rot.vz;
        CLUB_HEAD();
        func_8015027C(u, side);
        if (cs->rot.vx <= p->unk738->rot.vx - 568)
        {
            u->unk17B0[side] = 3;
            p->unk214.vz = -500;
            u->unk17B2[side] = 1;
        }
        break;
    case 3:
        CLUB_HOLD(0, 72, 0);
        cs->rot.vx = func_80176CBC(cs->rot.vx, p->unk738->rot.vx + 113, 13);
        cs->rot.vy = func_80176CBC(cs->rot.vy, 1024, 20);
        cs->rot.vz = func_80176CBC(cs->rot.vz, p->unk738->rot.vz - 796, 13);
        CLUB_HEAD();
        func_8015027C(u, side);
        if (cs->rot.vz <= p->unk738->rot.vz - 682)
        {
            u->unk17B0[side] = 4;
            p->unk214.vz = 500;
            u->unk17B2[side] = 2;
        }
        break;
    case 4:
        CLUB_HOLD(0, 72, 0);
        cs->rot.vx = func_80176CBC(cs->rot.vx, p->unk738->rot.vx, 13);
        cs->rot.vy = func_80176CBC(cs->rot.vy, -1024, 20);
        cs->rot.vz = func_80176CBC(cs->rot.vz, p->unk738->rot.vz + 796, 13);
        CLUB_HEAD();
        func_8015027C(u, side);
        if (cs->rot.vz >= p->unk738->rot.vz + 682)
        {
            u->unk17B0[side] = 5;
            p->unk214.vz = -500;
            u->unk17B2[side] = 3;
        }
        break;
    case 5:
        CLUB_HOLD(0, 72, 0);
        cs->rot.vx = func_80176CBC(cs->rot.vx, p->unk738->rot.vx + 113, 13);
        cs->rot.vy = func_80176CBC(cs->rot.vy, 1024, 20);
        cs->rot.vz = func_80176CBC(cs->rot.vz, p->unk738->rot.vz - 796, 13);
        CLUB_HEAD();
        func_8015027C(u, side);
        if (cs->rot.vz <= p->unk738->rot.vz - 682)
        {
            u->unk17B0[side] = 6;
            p->unk208.vx = 2000;
            p->unk214.vz = 500;
        }
        break;
    case 6:
        CLUB_HOLD(0, -80, 24);
        cs->rot.vx = func_80176CBC(cs->rot.vx, p->unk738->rot.vx, 13);
        cs->rot.vy = p->unk738->rot.vy;
        cs->rot.vz = p->unk738->rot.vz;
        CLUB_HEAD();
        if (at.vy == -80)
        {
            clubEnd(u, side);
        }
        break;
    }
    if (u->unk17A8[side] != 0)
    {
        ((u8 *)u->unk17A8[side])[8] = func_80176CBC(((u8 *)u->unk17A8[side])[8], 128, 3);
        ((u8 *)u->unk17A8[side])[9] = func_80176CBC(((u8 *)u->unk17A8[side])[9], 128, 3);
        ((u8 *)u->unk17A8[side])[10] = func_80176CBC(((u8 *)u->unk17A8[side])[10], 128, 3);
    }
}

void func_8015027C(U17DC *u, s32 i)
{
    U14B hit;
    Vec3 v;
    VECTOR d;
    Player *p, *q;
    Focus *f;
    Vec3 *pos;
    s32 dmg = 3;
    s32 on;

    p = func_80124584(D_801C34EC, 16, i);
    func_8016A274(16, p->unk7C4, (s32 *)&u->unk1770[2 + i], 160, &hit);
    if (hit.unk0 != 0 && (u16)hit.unk2 >= 0x10 && hit.unk1 != 0)
    {
        f = func_80124CBC(D_801C34EC);
        f->pos = &p->unk1E4;
        if ((u16)hit.unk2 < 0x120)
        {
            u->unk17B4[i] += dmg;
            if ((s8)u->unk17B4[i] > 30)
            {
                dmg = 0;
            }
            q = func_801244FC(D_801C34EC, func_801233B4(D_801C34EC, hit.unk1));
            switch ((s8)(u->unk17B0[i] - 1))
            {
            case 0:
            case 1:
                if (u->unk17A8[i] == 0)
                {
                    u->unk17A8[i] = (s32)q->unk738;
                    if (q->unk8B == 0)
                    {
                        q->unk738->unk8 = 0xFF;
                        q->unk738->unk9 = 0xFF;
                        q->unk738->unkA = 25;
                    }
                }
                func_80148A00(q, 3);
                break;
            case 2:
            case 4:
                func_801254DC(&v, -100, 0, 0);
                mathMulTransVec(&p->unk738->mat, (VECTOR *)&v, &d);
                q->unk86 = 1;
                func_80125130(&d, (VECTOR *)&q->unk1FC);
                q->unk208.vy = q->unk208.vy < q->unkD0 ? q->unkD0 : q->unk208.vy;
                break;
            case 3:
                func_801254DC(&v, 100, 0, 0);
                mathMulTransVec(&p->unk738->mat, (VECTOR *)&v, &d);
                q->unk86 = 1;
                func_80125130(&d, (VECTOR *)&q->unk1FC);
                q->unk208.vy = q->unk208.vy < q->unkD0 ? q->unkD0 : q->unk208.vy;
                break;
            }
            on = 0;
            if ((s8)u->unk17B0[i] != 2)
            {
                on = (s8)u->unk17B0[i] != 6;
            }
            if (on)
            {
                soundSetId(10);
                D_801C31CC.idx = (s8)u->unk17B0[i];
                soundSetPos(&q->unk1E4);
                func_8013BDCC((s32 *)D_801C34F4, 0, 0);
            }
        }
        if ((u16)hit.unk2 == 0x212)
        {
            if (D_801C34EC->unk1106F != 0)
            {
                D_801C34EC->unk110A2 = 100;
            }
        }
        pos = (Vec3 *)&u->unk1770[2 + i];
        f->unk14 = 0;
        f->pos = pos;
        f->unk18 = p->unk7C4;
        f->unk10 = 0;
        f->unk20 = 0;
        f->unk21 = 0;
        func_8012A154(D_801C34F0, 0, dmg, 29, hit.unk1, 0);
        if (rand() & 1)
        {
            func_8011BC6C(pos, 0, 15, 14, 0, 0);
        }
    }
}

void func_8015069C(U17DC *p, Car *cs, s32 i)
{
    p->unk17B8[i] = cs;
    p->unk17B8[i]->unkC = 0;
    p->unk17B8[i]->unkD = 0;
    p->unk17B8[i]->unk48 = 2;
    func_80125518(&p->unk17B8[i]->unk4C, 0, 0, -56);
    func_80125518(&p->unk17B8[i]->unk54, 0, 0, -24);
}

void func_80150710(U17DC *g, Player *p, s32 i)
{
    Car *cs;

    cs = g->unk17B8[i];
    g->unk17D0[i] = 1;
    g->unk17C8[i] = 0;
    g->unk17D4[i] = 0;
    g->unk17D6[i] = 0;
    cs->unkC = 1;
    g->unk17C0[i] = p;
    func_801253C8(&cs->pos, &p->unk738->pos);
    func_80125464(&cs->rot, &p->unk738->rot);
    if (p->unkBA != 0)
    {
        cs->rot.vx = 0;
        cs->rot.vz += 0x800;
    }
    cs->rot.vx -= p->unk6F0 + p->unk704;
    cs->rot.vy = 0;
    RotMatrixYXZ(&cs->rot, &cs->mat);
}

static inline void trapBurst(s32 id, Vec3 *pos)
{
    D_801C31CC.id = id;
    D_801C31CC.idx = cycleNext(&((SoundBank *)D_801C34F4)->unk288[3]);
    soundSetPos(pos);
    D_801C31CC.unk4 |= 8;
    func_8013BDCC((s32 *)D_801C34F4, 0, 0);
}
static inline void giveBack(U17DC *t, s32 i)
{
    if (t->unk17D6[i] == 0)
    {
        func_8012CDF4(&t->unk17C0[i]->weapons, 0);
        t->unk17D6[i] = 1;
    }
}
void func_801507E0(U17DC *t, s32 i)
{
    Player *p = t->unk17C0[i];
    Car *c = t->unk17B8[i];
    Vec3 in;
    VECTOR off;
    Vec3 at;
    MATRIX mat;
    Vec3 pos;

    if (p->unk8C != 0)
    {
        c->unkC = 0;
        t->unk17D0[i] = 0;
        t->unk17D2[i] = 0;
        t->unk17D4[i] = 0;
        return;
    }
    if (p->unk87 != 0)
    {
        return;
    }
    if (t->unk17C8[i]++ > 200)
    {
        t->unk17D0[i] = 0;
        c->unkC = 0;
        giveBack(t, i);
    }
    else if (t->unk17D2[i] != 0)
    {
        c->unkC = 0;
        if (rand() & 1)
        {
            func_80124CF4(&at, &c->pos, 511, 511, 0);
            trapBurst(57, &c->pos);
            func_8011BC6C(&at, 0, 20, 14, 0, 0);
            func_8011BC6C(&at, 0, 20, 40, 0, 0);
            func_8011BC6C(&at, 0, 50, 26, 0, 0);
        }
        if (t->unk17C8[i] > 20)
        {
            t->unk17D0[i] = 0;
            t->unk17D2[i] = 0;
            t->unk17D4[i] = 0;
            giveBack(t, i);
            t->unk17C0[i]->weapons.unk33 = 0;
        }
    }
    else
    {
        s32 hit;

        memcpy(&mat, &c->mat, sizeof(MATRIX));
        memcpy(&pos, &c->pos, sizeof(Vec3));
        pos.vz += 40;
        func_801254DC(&in, 0, 93, 0);
        mathMulTransVec(&c->mat, (VECTOR *)&in, &off);
        func_80124FC8(&c->pos, (Vec3 *)&off, &c->pos);
        func_80150BB8(t, i, (s32)&mat, (s32)&pos);
        func_8013C824((s32 *)D_801C34F4, 13, &c->pos, 0);
        hit = t->unk17C0[i]->unkB8 != 0 && t->unk17D4[i] != 0;
        if (hit)
        {
            t->unk17D4[i] = 0;
            t->unk17D2[i] = 1;
            t->unk17C8[i] = 0;
            func_801253C8(&t->unk1064->pos, &c->pos);
            t->unk106C = t->unk17C0[i];
            t->unk1070 = 13;
            t->unk1098 = 20;
            t->unk109A = 600;
            t->unk10AA = 0;
            c->pos.vz -= 56;
            func_8014EAA8(t, (FocusTarget *)((u8 *)t + 0x1050));
        }
        else if (t->unk17C0[i]->unkB8 == 0)
        {
            t->unk17D4[i] = 1;
        }
    }
}

static inline void grabCar(U17DC *u, Car *cs, s32 side)
{
    func_801253C8(&u->unk1064->pos, &cs->pos);
    *(Player **)((u8 *)u + 0x106C) = u->unk17C0[side];
    *(s32 *)((u8 *)u + 0x1070) = 13;
    *(s16 *)((u8 *)u + 0x1098) = 20;
    *(s16 *)((u8 *)u + 0x109A) = 600;
    *(s16 *)((u8 *)u + 0x10AA) = 0;
    cs->pos.vz -= 56;
    func_8014EAA8(u, (FocusTarget *)((u8 *)u + 0x1050));
    u->unk17D2[side] = 1;
    u->unk17C8[side] = 0;
}

void func_80150BB8(U17DC *u, s32 side, s32 b, s32 c)
{
    Vec3 push;
    HdpHits h;
    Car *cs = u->unk17B8[side];

    func_801683EC(cs, (HdpPoints *)&h, 1, b, c);
    if (h.pts[1].hit != 0 && h.pts[1].unk1E >= 400 && h.pts[1].unk1E < 419)
    {
        h.pts[0].hit = 0;
        h.pts[1].hit = 0;
    }
    if (h.pts[0].hit != 0 && h.pts[0].unk1C != u->unk17C0[side]->unk738->obj->hdr.f.unk2)
    {
        func_8014F214(u, &push, (Plane20 *)&h, 0);
        cs->pos.vx += push.vx;
        cs->pos.vy += push.vy;
        cs->pos.vz += push.vz;
        if (h.pts[0].nz >= -2047 || (h.pts[0].unk1C != 0 && h.pts[0].unk1E != 0x284 && h.pts[0].unk1E != 0x285))
        {
            grabCar(u, cs, side);
        }
    }
    else
    {
        cs->pos.vz -= 2;
    }
    if (h.pts[1].hit != 0)
        if (h.pts[1].unk1C != u->unk17C0[side]->unk738->obj->hdr.f.unk2)
            if (u->unk17D2[side] == 0)
                if (h.pts[1].unk1C != 0)
                    if (h.pts[1].unk1E != 0x284)
                        if (h.pts[1].unk1E != 0x285)
                        {
                            grabCar(u, cs, side);
                            if (u->unk17D6[side] == 0)
                            {
                                func_8012CDF4((Weapons *)((u8 *)u->unk17C0[side] + 0x264), 0);
                                u->unk17D6[side] = 1;
                            }
                        }
}

void func_80150E7C(U17DC *p, s32 i)
{
    p->unk17DC[i] = 1;
    p->unk17DA[i] = 0;
    p->unk1760 = 0;
}

void func_80150E98(U17DC *u, s32 i)
{
    Player *p = func_80124584(D_801C34EC, 64, i);

    if (p->unk8C != 0)
    {
        u->unk17DC[i] = 0;
        u->unk1760 = 0;
        return;
    }
    if (p->unk87 == 0)
    {
        p->weapons.unk4 = 0;
        p->weapons.unk33 = 0;
        if (u->unk17DA[i]++ > 25)
        {
            u->unk17DC[i] = 0;
            u->unk1760 = 0;
        }
        if ((s8)(u->unk17DA[i] % 5) == 0)
        {
            if (u->unk1760 != 0)
            {
                u->unk1760 = 0;
            }
            else
            {
                u->unk1760 = 1;
            }
            if (func_8016B6DC(0x10, p->unk750))
            {
                p->unkBA = 1;
            }
            func_80149D84(u, 15, p, &p->unk714, 0, 0);
        }
    }
}

void func_80150FE0(U17DC *p, Car *cs, s32 i)
{
    p->unk17E8[i] = cs;
    p->unk17E8[i]->unkC = 0;
    p->unk17E8[i]->unkD = 0;
}

void func_8015100C(U17DC *p, Car *cs, s32 i)
{
    Car *own = p->unk17E8[i];
    s32 id = 60;

    p->unk17F8[i] = 1;
    p->unk17F0[i] = 0;
    p->unk17F6[i] = 1;
    p->unk17F4[i] = 0;
    p->unk17E0[i] = cs;
    p->unk17E0[i]->unkC = 0;
    own->unkC = 1;
    own->unkD = 1;
    own->obj->hdr.f.unk2 = p->unk17E0[i]->obj->hdr.f.unk2;
    func_801253C8(&own->pos, &p->unk17E0[i]->pos);
    func_80125464(&own->rot, &p->unk17E0[i]->rot);
    RotMatrixYXZ(&own->rot, &own->mat);
    func_8016D6BC((AnimSteps *)p->unk16D8[i], 1);
    D_801C31CC.id = id;
    D_801C31CC.idx = id;
    soundSetPos(&p->unk17E0[i]->pos);
    func_8013BDCC((s32 *)D_801C34F4, 0, 0);
}

void func_8015112C(U17DC *u, s32 side)
{
    Vec3 vel = {0, 0, 15};
    Vec3 pos = {0, 80, -24};
    Vec3 ofs = {-40, 120, 0};
    VECTOR w;
    U14B hit;
    Vec3 d;
    SVECTOR zero;
    Car *own, *arm;
    Player *p;
    s32 i;

    zero = D_801C35E4[0];
    own = u->unk17E0[side];
    arm = u->unk17E8[side];
    p = func_80124584(D_801C34EC, 80, side);
    u->unk17F0[side]++;
    if (p->unk8C == 0 && u->unk17F0[side] < 55)
    {
        if (p->unk87 != 0)
        {
            return;
        }
        own->unkC = 0;
        d.vx = own->pos.vx - arm->pos.vx;
        d.vy = own->pos.vy - arm->pos.vy;
        d.vz = own->pos.vz - arm->pos.vz;
        func_801253C8(&arm->pos, &own->pos);
        if (u->unk17F6[side] != 0)
        {
            arm->rot.vx = func_80176CBC(arm->rot.vx, -910, 5);
            if (arm->rot.vx < -739)
            {
                arm->rot.vx = -739;
                if (p->unkB8 == 0 || (s8)u->unk17F4[side] > 0)
                {
                    u->unk17F6[side] = 0;
                    u->unk17F4[side]++;
                    D_801C35EC[side] = -1;
                }
                else
                {
                    u->unk17F0[side] = 0;
                }
            }
            arm->pos.vz = func_80176CBC(arm->pos.vz, own->pos.vz + 80, 5);
        }
        else
        {
            arm->rot.vx = func_80176CBC(arm->rot.vx, own->rot.vx, 13);
            if ((arm->rot.vx - own->rot.vx >= 0 ? arm->rot.vx - own->rot.vx : own->rot.vx - arm->rot.vx) < 113)
            {
                soundSetIds(61);
                soundSetPos(&own->pos);
                func_8013BDCC((s32 *)D_801C34F4, 0, 0);
                mathMulTransVec(&arm->mat, (VECTOR *)&pos, &w);
                w.vx += arm->pos.vx;
                w.vy += arm->pos.vy;
                w.vz += arm->pos.vz;
                if (p->unk90 == 0)
                {
                    for (i = 0; i < 7; i++)
                    {
                        func_80124CF4(&pos, (Vec3 *)&w, 63, 63, 15);
                        func_8011BC6C(&pos, &vel, 12, 20, 0, 0);
                    }
                }
                if ((arm->rot.vx - own->rot.vx >= 0 ? arm->rot.vx - own->rot.vx : own->rot.vx - arm->rot.vx) < 22)
                {
                    u->unk17F6[side] = 1;
                    if ((s8)u->unk17F4[side] == 3)
                    {
                        u->unk17F0[side] = 55;
                    }
                }
            }
            arm->pos.vz = func_80176CBC(arm->pos.vz, own->pos.vz, 9);
        }
        arm->rot.vy = own->rot.vy;
        arm->rot.vz = own->rot.vz;
        RotMatrixYXZ(&arm->rot, &arm->mat);
        if (u->unk17F0[side] == 3)
        {
            func_8016D6BC((AnimSteps *)u->unk16D8[side], 2);
        }
        if (u->unk17F0[side] == 5)
        {
            func_8016D6BC((AnimSteps *)u->unk16D8[side], 3);
        }
        if (u->unk17F0[side] == 7)
        {
            func_8016D6BC((AnimSteps *)u->unk16D8[side], 4);
        }
        if (u->unk17F0[side] == 55)
        {
            func_8016D6BC((AnimSteps *)u->unk16D8[side], 3);
        }
        if (u->unk17F0[side] == 57)
        {
            func_8016D6BC((AnimSteps *)u->unk16D8[side], 2);
        }
        if (u->unk17F0[side] == 59)
        {
            func_8016D6BC((AnimSteps *)u->unk16D8[side], 1);
        }
        mathMulTransVec(&arm->mat, (VECTOR *)&ofs, (VECTOR *)&pos);
        func_80124FC8(&arm->pos, &pos, &pos);
        func_8016A274(arm->obj->hdr.f.type, arm->obj->hdr.f.unk2, (s32 *)&pos, 120, &hit);
        if (hit.unk0 == 0)
        {
            ofs.vx = 0;
            mathMulTransVec(&arm->mat, (VECTOR *)&ofs, (VECTOR *)&pos);
            func_80124FC8(&arm->pos, &pos, &pos);
            func_8016A274(arm->obj->hdr.f.type, arm->obj->hdr.f.unk2, (s32 *)&pos, 120, &hit);
            if (hit.unk0 == 0)
            {
                return;
            }
        }
        {
            Focus *f = func_80124CBC(D_801C34EC);
            f->unk18 = p->unk7C4;
            f->unk14 = 0;
            f->pos = &arm->pos;
        }
        if (hit.unk1 != D_801C35EC[side] && !((u16)hit.unk2 >= 400 && (u16)hit.unk2 < 419))
        {
            D_801C35EC[side] = hit.unk1;
            func_8012A154(D_801C34F0, (Vec3 *)&zero, 15, 29, hit.unk1, (s32)&arm->pos);
        }
    }
    else
    {
        u->unk17F8[side] = 0;
        soundSetIds(60);
        func_8013BEA8(D_801C34F4);
        if (p->unk8C == 0)
        {
            own->unkC = 1;
        }
        arm->unkC = 0;
        arm->unkD = 0;
        func_8016D6BC((AnimSteps *)u->unk16D8[side], 0);
    }
}

void func_80151864(U17DC *p, s32 id, s32 on, s32 i)
{
    p->unk17FC[i] = 1;
    p->unk17FA[i] = 0;
    if (on)
    {
        func_80153E34(p, func_801244FC(D_801C34EC, func_8012340C(D_801C34EC, id)), (Car *)on, 17);
    }
    else
    {
        func_80153E34(p, func_801244FC(D_801C34EC, func_8012340C(D_801C34EC, id)), 0, 17);
    }
}

void func_8015190C(U17DC *p, Car *cs, s32 i, s32 j)
{
    p->unk1820[i][j] = cs;
    p->unk1820[i][j]->unkC = 0;
    p->unk1820[i][j]->unkD = 0;
    p->unk1840[j] = 0;
}

void func_80151944(U17DC *u, Car *cs, s32 a, s32 i)
{
    VECTOR v, w;
    s32 j;
    Car *c;
    Player *p = func_801244FC(D_801C34EC, func_8012340C(D_801C34EC, (s32)cs));

    u->unk1850[i] = 1;
    u->unk1838[i] = (Car *)a;
    u->unk1840[i] = 0;
    u->unk1818[i] = cs;
    if (p->unk208.vy > 0)
    {
        u->unk1800[i].vy += p->unk208.vy / (s16)timerGetFrameTicks() >> 6;
    }
    for (j = 0; j < 3; j++)
    {
        c = u->unk1820[j][i];
        c->unkC = 1;
        func_801253C8(&c->pos, &cs->pos);
        func_80125464(&c->rot, &cs->rot);
        c->rot.vx = 0;
        if (p->unkBA != 0)
        {
            c->rot.vz += 0x800;
        }
        RotMatrixYXZ(&c->rot, &c->mat);
        if (j == 0)
        {
            v.vx = -40;
            v.vy = 80;
            v.vz = 0;
        }
        else if (j == 1)
        {
            v.vx = 0;
            v.vy = 120;
            v.vz = 0;
        }
        else
        {
            v.vx = 40;
            v.vy = 80;
            v.vz = 0;
        }
        mathMulTransVec(&c->mat, &v, &w);
        func_80124FC8(&c->pos, (Vec3 *)&w, &c->pos);
        c->unk48 = 2;
        c->unk4C.vx = 0;
        c->unk4C.vy = 0;
        c->unk4C.vz = -32;
        c->unk54.vx = 0;
        c->unk54.vy = 0;
        c->unk54.vz = 0;
    }
}

void func_80151B60(U17DC *u, s32 side)
{
    s32 best = -1;
    s32 who = -1;
    s32 i, d, on;
    Car *cs;
    SVECTOR *rot;
    Vec3 *pos;
    VECTOR v;
    VECTOR to;
    VECTOR ang;
    MATRIX m;
    Vec3 old;

    if (u->unk1840[side]++ < 150)
    {
        for (i = 0; i < 3; i++)
        {
            cs = u->unk1820[i][side];
            if (cs->unkC == 1)
            {
                old.vx = cs->pos.vx;
                old.vy = cs->pos.vy;
                old.vz = cs->pos.vz;
                u->unk1800[side].vy = func_80176CBC(u->unk1800[side].vy, 66, 5);
                mathMulTransVec(&cs->mat, (VECTOR *)&u->unk1800[side], &v);
                func_80124FC8(&cs->pos, (Vec3 *)&v, &cs->pos);
                rot = &cs->rot;
                if (u->unk1838[side])
                {
                    func_80125050(&cs->pos, &u->unk1838[side]->pos, (Vec3 *)&to);
                    func_80125130(&to, &ang);
                    to.vz = ang.vz - rot->vz;
                    mathBoundAngle((int *)&to.vz);
                    u->unk1844[i][side] = func_80176CBC(u->unk1844[i][side], 100, 5);
                    if (to.vz > u->unk1844[i][side])
                    {
                        rot->vz = rot->vz + u->unk1844[i][side];
                    }
                    else if (to.vz < -u->unk1844[i][side])
                    {
                        rot->vz = rot->vz - u->unk1844[i][side];
                    }
                    else
                    {
                        rot->vz = rot->vz + to.vz;
                    }
                }
                if (u->unk1838[side])
                {
                    if (func_801250C8(&cs->pos, &u->unk1838[side]->pos) > 800)
                    {
                        if (rand() & 1)
                        {
                            rot->vz += rand() % 250;
                        }
                        else
                        {
                            rot->vz -= rand() % 250;
                        }
                    }
                }
                else
                {
                    if (rand() & 1)
                    {
                        rot->vz += rand() % 250;
                    }
                    else
                    {
                        rot->vz -= rand() % 250;
                    }
                }
                func_80125490((s32 *)&m, (s32 *)&cs->mat);
                RotMatrixYXZ(rot, &cs->mat);
                func_801520B4(u, i, side, &m, &old);
            }
            d = func_8013C568(D_801C34F4, &cs->pos);
            if (d < best || best == -1)
            {
                best = d;
                who = i;
            }
        }
        soundSetIds(64);
        soundSetPos(&u->unk1820[who][side]->pos);
        func_8013BDCC((s32 *)D_801C34F4, 0, 0);
        on = 0;
        if (u->unk1820[0][side]->unkC == 0)
        {
            if (u->unk1820[1][side]->unkC == 0)
            {
                on = u->unk1820[2][side]->unkC == 0;
            }
        }
        if (on)
        {
            u->unk1850[side] = 0;
            u->unk1840[side] = 0;
            soundSetIds(64);
            func_8013BEA8((s32)D_801C34F4);
        }
    }
    else
    {
        u->unk1850[side] = 0;
        u->unk1840[side] = 0;
        soundSetIds(64);
        func_8013BEA8((s32)D_801C34F4);
        for (i = 0; i < 3; i++)
        {
            cs = u->unk1820[i][side];
            if (cs->unkC)
            {
                pos = &cs->pos;
                func_8013CAE0((SoundBank *)D_801C34F4, 14, pos);
                func_8011BC6C(pos, 0, 15, 5, 0, 0);
                cs->unkC = 0;
            }
        }
    }
}

static inline void wreck(Car *cs)
{
    Vec3 *at = &cs->pos;

    func_8013CAE0((SoundBank *)D_801C34F4, 14, at);
    func_8011BC6C(at, 0, 15, 5, 0, 0);
    cs->unkC = 0;
}
void func_801520B4(U17DC *u, s32 kind, s32 side, MATRIX *m, Vec3 *old)
{
    Vec3 push;
    union
    {
        HdpPoints h;
        s32 room[98];
    } hp;
    SVECTOR ofs;
    Car *cs;
    Player *q;
    Focus *f;
    Vec3 *at;
    s32 i, n;

    ofs = D_801C35E4[0];
    cs = u->unk1820[kind][side];
    func_801683EC(cs, &hp.h, 1, (s32)m, (s32)old);
    if (hp.h.pts[0].hit)
    {
        func_8014F214(u, &push, (Plane20 *)&hp.h, 0);
        cs->pos.vx += push.vx;
        cs->pos.vy += push.vy;
        cs->pos.vz += push.vz;
    }
    else
    {
        cs->pos.vz -= 24;
    }
    if (hp.h.pts[1].hit)
    {
        if (hp.h.pts[1].unk1E == 1120)
        {
            kind = -1;
            if (u->unk1818[side])
            {
                kind = func_8012340C(D_801C34EC, (s32)u->unk1818[side]);
            }
            n = D_801C34EC->unk1270C;
            for (i = 0; i < n; i++)
            {
                if (i != kind)
                {
                    q = func_801244FC(D_801C34EC, i);

                    if (q->unk542)
                    {
                        hp.h.pts[1].unk1E = q->unk7C0;
                        hp.h.pts[1].unk1C = q->unk7C4;
                    }
                }
            }
        }
        if (hp.h.pts[1].unk1E == 625)
        {
            func_801F71E8(D_801C34EC->unk11C24, func_80124584(D_801C34EC, 112, side));
        }
        if (hp.h.pts[1].unk1E >= 16 && hp.h.pts[1].unk1C && hp.h.pts[1].unk1C != u->unk1818[side]->obj->hdr.f.unk2)
        {
            f = func_80124CBC(D_801C34EC);

            if (hp.h.pts[1].unk1E < 288)
            {
                q = func_801244FC(D_801C34EC, func_801233B4(D_801C34EC, hp.h.pts[1].unk1C));

                if (q->unk89)
                {
                    func_801548C8(u, q);
                }
            }
            q = func_80124584(D_801C34EC, 112, side);
            f->unk18 = q->unk7C4;
            f->unk14 = 0;
            f->pos = &cs->pos;
            f->unk10 = 0;
            f->unk20 = 0;
            f->unk21 = 0;
            func_8012A154((s32)D_801C34F0, (Vec3 *)&ofs, 10, 29, hp.h.pts[1].unk1C, 0);
            wreck(cs);
        }
        else
        {
            wreck(cs);
        }
    }
}

void func_80152404(U17DC *p, Car *cs, s32 i)
{
    p->unk1854[i] = cs;
    p->unk1854[i]->unkC = 0;
    p->unk1854[i]->unkD = 0;
    p->unk186C[i] = 0;
}

void func_80152434(U17DC *u, Car *cs, Obj **o, s32 side)
{
    Vec3 vel;
    SVECTOR ofs;
    s32 i;
    SVECTOR *rot;
    Player *p = func_801244FC(D_801C34EC, func_8012340C(D_801C34EC, (s32)cs));
    Car *beam = u->unk1854[side];
    s32 on, ready;

    ofs = D_801C35F0[0];
    on = p->weapons.unk41 == 0 && p->weapons.unk43[0] != 0;
    if (on)
    {
        ready = ((U17DC *)D_801C34EC->unk496C)->unk1872[side] == 0 && p->unk208.vy > ((s16)timerGetFrameTicks() * 3900 / 1000 << 6);
        if (ready)
        {
            u->unk1872[side] = 1;
            u->unk186C[side] = 0;
            u->unk1864[side] = (s32)o;
            u->unk1870[side] = 15;
            if (func_80124A30(D_801C34EC, (s32)o, &i) != 0)
            {
                Focus *h;

                u->unk185C[side] = (s32)func_801244FC(D_801C34EC, i);
                h = (Focus *)func_80124CBC(D_801C34EC);
                h->unk18 = p->unk7C4;
                h->pos = &p->unk1E4;
                h->unk14 = 0;
                func_8012A154(D_801C34F0, (Vec3 *)&ofs, 15, 1, (*(Obj **)u->unk1864[side])->hdr.f.unk2, 0);
            }
            else
            {
                u->unk185C[side] = 0;
            }
            beam->unkC = 1;
            func_801253C8(&beam->pos, &cs->pos);
            rot = &beam->rot;
            func_80125464(rot, &cs->rot);
            RotMatrixYXZ(rot, &beam->mat);
            for (i = 0; i < 10; i++)
            {
                vel.vx = 15 - (rand() & 0x1F);
                vel.vy = 15 - (rand() & 0x1F);
                vel.vz = (rand() & 0x3F) + 15;
                func_8011BC6C(&((Car *)o)->pos, &vel, 2, 44, 0, 0);
            }
        }
    }
}

static inline void setArmed(s32 i, s32 v) { D_801C35F8[i] = v; }
void func_801526E4(U17DC *u, s32 side)
{
    Car *beam;
    U15C *h;
    Player *p;
    s32 step;
    s32 i, on;
    SVECTOR ofs;
    Focus *f;

    ofs = D_801C35F0[0];
    beam = u->unk1854[side];
    h = (U15C *)D_801C34EC->unk10FF4;
    p = func_80124584(D_801C34EC, 144, side);
    step = 2;
    if (p->unk8C)
    {
        u->unk1872[side] = 0;
        beam->unkC = 0;
    }
    u->unk186C[side] += timerGetFrameTicks();
    if (u->unk186C[side] < 120)
    {
        soundSetIds(67);
        soundSetPos(&((Car *)u->unk1864[side])->pos);
        func_8013BDCC((s32 *)D_801C34F4, 0, 0);
        beam->pos.vx = func_80176CBC(beam->pos.vx, ((Car *)u->unk1864[side])->pos.vx, 9);
        beam->pos.vy = func_80176CBC(beam->pos.vy, ((Car *)u->unk1864[side])->pos.vy, 9);
        beam->pos.vz = func_80176CBC(beam->pos.vz, ((Car *)u->unk1864[side])->pos.vz, 9);
        if (u->unk1864[side])
        {
            if (p->unkB8 == 0)
            {
                setArmed(side, 1);
            }
            if (p->unk7B8 == 2)
            {
                if ((rand() & 7) == 0)
                {
                    p->unkB8 = 1;
                    D_801C35F8[side] = 1;
                }
            }
            on = 0;
            if (p->unkB8 != 0)
            {
                s32 k = side;
                if (D_801C35F8[k] != 0)
                {
                    on = p->unk87 == 0;
                }
            }
            if (on)
            {
                if (u->unk185C[side])
                {
                    if (((Player *)u->unk185C[side])->unk89)
                    {
                        func_801548C8(u, (Player *)u->unk185C[side]);
                    }
                    ((Player *)u->unk185C[side])->unk86 = 1;
                    ((Player *)u->unk185C[side])->unk450 = ((Player *)u->unk185C[side])->unk1F8 + (511 - (rand() & 0x3FF));
                    mathBoundAngle((int *)&((Player *)u->unk185C[side])->unk450);
                    *((u8 *)u->unk185C[side] + 0x537) = 1;
                    *(s16 *)((u8 *)u->unk185C[side] + 0x50C) = 60;
                    func_80148A00((Player *)u->unk185C[side], 3);
                }
                else if ((Car *)u->unk1864[side] == h->cs)
                {
                    if (h->unk88 == 1)
                    {
                        step += 15;
                        func_80154918(u, h);
                    }
                }
                u->unk1870[side] += step;
                if ((s8)u->unk1870[side] > 30)
                {
                    step = 0;
                }
                f = func_80124CBC(D_801C34EC);
                f->unk18 = p->unk7C4;
                f->unk14 = 0;
                f->pos = &((Car *)u->unk1864[side])->pos;
                func_8012A154(D_801C34F0, (Vec3 *)&ofs, step, 1, ((u8 *)((Car *)u->unk1864[side])->obj)[2], 0);
                for (i = 0; i < 3; i++)
                {
                    D_801E4710.vx = 15 - (rand() & 0x1F);
                    D_801E4710.vy = 15 - (rand() & 0x1F);
                    D_801E4710.vz = (rand() & 0x3F) + 15;
                    if (u->unk185C[side])
                    {
                        func_8011BC6C(&((Car *)u->unk1864[side])->pos, &D_801E4710, 2, 44, func_80133AE0(((Player *)u->unk185C[side])->unk7C0, ((Player *)u->unk185C[side])->unk78), 0);
                    }
                    else
                    {
                        func_8011BC6C(&((Car *)u->unk1864[side])->pos, &D_801E4710, 2, 44, 160, 0);
                    }
                }
                func_8011BC6C(&((Car *)u->unk1864[side])->pos, 0, 15, 14, 0, 0);
                D_801C35F8[side] = 0;
            }
        }
    }
    else
    {
        soundSetIds(67);
        func_8013BEA8((s32)D_801C34F4);
        u->unk1872[side] = 0;
        func_8012CDF4(&p->weapons, 0);
        beam->unkC = 0;
    }
}

void func_80152BB4(U17DC *p, Car *cs, s32 i)
{
    p->unk1884[i] = cs;
    p->unk1884[i]->unkC = 0;
    p->unk1884[i]->unkD = 0;
    p->unk189C[i] = 0;
}

static inline s32 iabs_p(s32 *p)
{
    s32 a;

    a = *p;
    if (a < 0)
    {
        a = -a;
    }
    return a;
}

static inline void turn_a(Player *car, u16 ang, s32 d)
{
    car->unk18E = ang;
    if (d < 0)
    {
        car->unk214.vy = -1;
        car->unk190 = car->unk18E - 1024;
    }
    else
    {
        car->unk214.vy = 1;
        car->unk190 = car->unk18E + 1024;
    }
}

void func_80152BE4(U17DC *w, Player *car, Car *obj, SVECTOR *a3, s32 idx)
{
    s32 d;
    s32 a;
    s32 f;
    u16 t;
    s16 *r;
    Vec3 *v;

    a = 69;
    D_801C31CC.id = a;
    D_801C31CC.idx = rand();
    v = &w->unk1884[idx]->pos;
    D_801C3100.vx = v->vx;
    D_801C3100.vy = v->vy;
    D_801C3100.vz = v->vz;
    D_801C31CC.pos = &D_801C3100;
    func_8013BDCC((s32 *)D_801C34F4, 0, 0);
    w->unk18A0[idx] = 1;
    w->unk189C[idx] = 0;
    w->unk188C[idx] = (s32)car;
    w->unk1894[idx] = (s32)obj;
    w->unk1884[idx]->unkC = 1;
    func_80125464(&w->unk1884[idx]->rot, a3);
    RotMatrixYXZ(&w->unk1884[idx]->rot, &w->unk1884[idx]->mat);
    w->unk1874[idx].vx = obj->rot.vx - w->unk1884[idx]->rot.vx - 170;
    w->unk1874[idx].vy = w->unk1884[idx]->rot.vy - obj->rot.vy;
    w->unk1874[idx].vz = w->unk1884[idx]->rot.vz - obj->rot.vz;
    r = &w->unk1874[idx].vx;
    mathBoundSAngle(&r[0]);
    mathBoundSAngle(&r[1]);
    mathBoundSAngle(&r[2]);
    d = obj->rot.vz - w->unk1884[idx]->rot.vz;
    mathBoundAngle(&d);
    if (car != 0)
    {
        a = d;
        if (a < 0)
        {
            a = -a;
        }
        if (a > 512 && a < 1536)
        {
            car->unk9A = 1;
            turn_a(car, w->unk1884[idx]->rot.vz, d);
        }
        else
        {
            if (car->unk820 == 0 && func_8013A06C() == 0)
            {
                car->unk9B = 1;
                t = w->unk1884[idx]->rot.vz;
                a = iabs_p(&d) < 1024;
                car->unk18E = t;
                if (a)
                {
                    car->unk214.vy = 1;
                    car->unk190 = car->unk18E;
                }
                else
                {
                    car->unk214.vy = -1;
                    car->unk190 = car->unk1F8;
                }
            }
        }
        mathBoundSAngle(&car->unk190);
        car->unk18C = 0;
        car->unk194 = 0;
        car->unk98 = 0;
    }
    func_8011BC6C(&obj->pos, 0, 15, 14, 0, 0);
}

void func_80152EB0(U17DC *u, s32 side)
{
    U15C *h = (U15C *)D_801C34EC->unk10FF4;
    s32 power = 7;
    VECTOR t;
    VECTOR v;
    Focus *f;

    u->unk189C[side] += timerGetFrameTicks();
    if (u->unk189C[side]++ < 120)
    {
        if (u->unk188C[side])
        {
            if (((Player *)u->unk188C[side])->unk8C)
            {
                u->unk189C[side] = 120;
            }
        }
        func_801253C8(&u->unk1884[side]->pos, &((Car *)u->unk1894[side])->pos);
        func_8012538C(&u->unk1874[side], &t);
        mathMulTransVec(&((Car *)u->unk1894[side])->mat, &t, &v);
        func_80125130(&v, &t);
        func_801253F4(&u->unk1884[side]->rot, &t);
        mathBoundSAngle(&u->unk1884[side]->rot.vx);
        mathBoundSAngle(&u->unk1884[side]->rot.vy);
        mathBoundSAngle(&u->unk1884[side]->rot.vz);
        RotMatrixYXZ(&u->unk1884[side]->rot, &u->unk1884[side]->mat);
    }
    else
    {
        if (u->unk188C[side])
        {
            if (((Player *)u->unk188C[side])->unk89)
            {
                func_801548C8(u, (Player *)u->unk188C[side]);
            }
        }
        else if ((*(s32 *)((Car *)u->unk1894[side])->obj & 0xFFF0) == 0x2120)
        {
            if (h->unk88)
            {
                power = 22;
                func_80154918(u, h);
            }
        }
        f = func_80124CBC(D_801C34EC);
        f->unk14 = 0;
        f->pos = &u->unk1884[side]->pos;
        f->unk18 = func_80124584(D_801C34EC, 160, side)->unk7C4;
        f->unk10 = (FocusTarget *)((u8 *)u + 0x1050);
        f->unk20 = 0;
        f->unk21 = 0;
        if (u->unk188C[side])
        {
            if (((Player *)u->unk188C[side])->unk8B)
            {
                ((Player *)u->unk188C[side])->unk8B = 0;
            }
        }
        func_8012A154(D_801C34F0, 0, power, 29, ((u8 *)((Car *)u->unk1894[side])->obj)[2], 0);
        if (u->unk188C[side])
        {
            if (((Player *)u->unk188C[side])->unk192 > 0)
            {
                ((Player *)u->unk188C[side])->unk8B = 1;
            }
        }
        func_8013CAE0((SoundBank *)D_801C34F4, 15, &u->unk1884[side]->pos);
        func_8011BC6C(&u->unk1884[side]->pos, 0, 15, 14, 0, 0);
        func_8011BC6C(&u->unk1884[side]->pos, 0, 20, 5, 0, 0);
        u->unk18A0[side] = 0;
        u->unk1884[side]->unkC = 0;
    }
    if (u->unk188C[side])
    {
        if (((Player *)u->unk188C[side])->unk8C)
        {
            u->unk18A0[side] = 0;
            u->unk1884[side]->unkC = 0;
        }
    }
    else if ((*(s32 *)((Car *)u->unk1894[side])->obj & 0xFFF0) == 0x2120)
    {
        if (((u8 *)h)[0x7A])
        {
            u->unk18A0[side] = 0;
            u->unk1884[side]->unkC = 0;
        }
    }
}

void func_80153260(U17DC *p, Car *cs, s32 i)
{
    if (p->unk18B0[i])
    {
        if (p->unk18A4[i])
        {
            p->unk18A4[i]->unk8 = 0x80;
            p->unk18A4[i]->unk9 = 0x80;
            p->unk18A4[i]->unkA = 0x80;
        }
    }
    p->unk18B0[i] = 1;
    p->unk18AC[i] = 0;
    p->unk18B2[i] = 0;
    p->unk18A4[i] = cs;
}

static inline void trapLoop6(U17DC *t, s32 i, s32 id)
{
    D_801C31CC.id = id;
    D_801C31CC.idx = id;
    soundSetPos(&t->unk18A4[i]->pos);
    func_8013BDCC((s32 *)D_801C34F4, 0, 0);
}
static inline void trapEnd6(s32 id)
{
    D_801C31CC.id = id;
    D_801C31CC.idx = id;
    func_8013BEA8((s32)D_801C34F4);
}
void func_801532DC(U17DC *t, s32 i)
{
    t->unk18AC[i] += timerGetFrameTicks();
    if (t->unk18AC[i]++ < 180)
    {
        if (t->unk18A4[i] != 0)
        {
            s32 dead = t->unk18A4[i]->obj->hdr.f.type != 0x212 && func_801244FC(D_801C34EC, func_8012340C(D_801C34EC, (s32)t->unk18A4[i]))->unk8C != 0;

            if (dead)
            {
                t->unk18AC[i] = 180;
            }
            trapLoop6(t, i, 71);
            if (D_801C3600 < 0)
            {
                t->unk18A4[i]->unk8 = func_80176CBC(t->unk18A4[i]->unk8, 0, 13);
                if (t->unk18A4[i]->unk8 < 91)
                {
                    D_801C3600 = 1;
                    func_8011BC6C(&t->unk18A4[i]->pos, 0, 10, 15, 0, 0);
                }
            }
            else
            {
                t->unk18A4[i]->unk8 = func_80176CBC(t->unk18A4[i]->unk8, 255, 13);
                if (t->unk18A4[i]->unk8 > 163)
                {
                    D_801C3600 = -1;
                }
            }
            if (D_801C3604 < 0)
            {
                t->unk18A4[i]->unk9 = func_80176CBC(t->unk18A4[i]->unk9, 0, 5);
                if (t->unk18A4[i]->unk9 < 91)
                {
                    D_801C3604 = 1;
                }
            }
            else
            {
                t->unk18A4[i]->unk9 = func_80176CBC(t->unk18A4[i]->unk9, 255, 5);
                if (t->unk18A4[i]->unk9 > 163)
                {
                    D_801C3604 = -1;
                }
            }
            if (D_801C3608 < 0)
            {
                t->unk18A4[i]->unkA = func_80176CBC(t->unk18A4[i]->unkA, 0, 9);
                if (t->unk18A4[i]->unkA < 91)
                {
                    D_801C3608 = 1;
                }
            }
            else
            {
                t->unk18A4[i]->unkA = func_80176CBC(t->unk18A4[i]->unkA, 255, 9);
                if (t->unk18A4[i]->unkA > 163)
                {
                    D_801C3608 = -1;
                }
            }
        }
    }
    else
    {
        t->unk18B0[i] = 0;
        t->unk18AC[i] = 0;
        trapEnd6(71);
        if (t->unk18A4[i] != 0)
        {
            t->unk18A4[i]->unk8 = 128;
            t->unk18A4[i]->unk9 = 128;
            t->unk18A4[i]->unkA = 128;
        }
    }
}

void func_8015367C(U17DC *p, Vec3 *pos)
{
    Vec3 v;
    s32 i;

    pos->vz -= 80;
    for (i = 0; i < 2; i++)
    {
        func_80124CF4(&v, pos, 255, 255, 0);
        func_8011BC6C(&v, 0, (rand() & 15) + 25, 24, (rand() & 31) + 40, 1);
    }
    pos->vz += 80;
    i = func_8015378C(p);
    if (i < 30)
    {
        p->unk1478[i].unk0 = 1;
        p->unk1478[i].unk2 = 0;
        p->unk1478[i].pos.vx = pos->vx;
        p->unk1478[i].pos.vy = pos->vy;
        p->unk1478[i].pos.vz = pos->vz;
    }
}

s32 func_8015378C(U17DC *p)
{
    s32 n;

    for (n = 0; p->unk1478[n].unk0; n++)
    {
        if (n >= 30)
        {
            break;
        }
    }
    return n;
}

static inline void trapSound(Vec3 *pos) { func_8013CEBC((SfxDue *)&((SoundBank *)D_801C34F4)->unk8C[0], pos, 0); }

void func_801537C0(U17DC *u)
{
    Decoy *d = (Decoy *)D_801C34EC->unk10FF4;
    s32 n = D_801C34EC->unk1270C;
    s32 i, j, on, gone;

    i = 0;
    while (1)
    {
        Player *p;

        if (!(i < 30))
        {
            break;
        }
        if (u->unk1478[i].unk0 != 0)
        {
            if (u->unk1478[i].unk2++ >= 60)
            {
                u->unk1478[i].unk0 = 0;
            }
            else
            {
                trapSound(&u->unk1478[i].pos);
                for (j = 0; j < n; j++)
                {
                    p = func_801244FC(D_801C34EC, j);
                    if (p->unk8C == 0)
                        if (func_801250C8(&u->unk1478[i].pos, &p->unk1E4) < 280)
                        {
                            if (p->unk89 != 0)
                            {
                                func_801548C8(u, p);
                            }
                            func_801547DC(u, p);
                        }
                }
            }
        }
        i++;
    }
    j = 0;
    while (1)
    {
        Player *p;

        if (!(j < n))
        {
            break;
        }
        p = func_801244FC(D_801C34EC, j);
        if (p->unk88 != 0)
        {
            func_8013CEBC((SfxDue *)&((SoundBank *)D_801C34F4)->unk8C[0], &p->unk1E4, 0);
            if (p->unk89 != 0)
            {
                func_801548C8(u, p);
            }
            on = (rand() & 15) == 15 && p->unk10C >= 6;
            if (on)
            {
                func_80124CBC(D_801C34EC)->pos = &p->unk1E4;
                func_8012A154(D_801C34F0, 0, 1, 29, p->unk7C4, 0);
            }
            gone = p->unk182++ >= 200 || p->unk8B != 0 || p->unk7D != 0;
            if (gone)
            {
                p->unk88 = 0;
                func_8011BC6C(&p->unk1E4, 0, 10, 8, 0, 0);
                func_8011B994(p->unk740);
            }
            if (p->unk8C != 0)
            {
                p->unk88 = 0;
                func_8011B994(p->unk740);
            }
        }
        if (p->unk89 != 0)
        {
            if (p->unk184++ >= 100)
            {
                p->unk89 = 0;
                p->unk184 = 0;
                func_8011B994(p->unk740);
            }
        }
        if (d->unk88 != 0)
        {
            if (d->unkB0++ >= 100)
            {
                d->unk88 = 0;
                d->unkB0 = 0;
                func_8011B994(d->unk158);
            }
        }
        j++;
    }
}

void func_80153B20(U17DC *p, Vec3 *pos, SVECTOR *rot, s32 i)
{
    func_80164274(p->unk173C, (Obj *)p->unk1658[i][0]);
    p->unk173C->unkC = 1;
    p->unk1740 = pos->vz + 112;
    p->unk1744 = 16;
    func_801253C8(&p->unk173C->pos, pos);
    func_80125464(&p->unk173C->rot, rot);
    RotMatrixYXZ(&p->unk173C->rot, &p->unk173C->mat);
    if (NOT_NULL(D_801C34EC->unk12408) D_801C34EC->unk12408->unk820 != 0)
    {
        func_8010B62C(&D_801C34EC->unk6220, i + 27, 1);
    }
    s32 id = 33;

    D_801C31CC.id = id;
    D_801C31CC.idx = cycleNext(&((U2A8 *)D_801C34F4)->unk2A8);
    soundSetPos(&p->unk173C->pos);
    D_801C31CC.unk4 |= 8;
    func_8013BDCC((s32 *)D_801C34F4, 0, 0);
}

void func_80153CA0(U17DC *p, s32 i)
{
    if (p->unk173C->unkC != 0)
    {
        p->unk173C->pos.vz += p->unk1744;
        if (p->unk173C->pos.vz > p->unk1740)
        {
            if (p->unk1658[i][1] != 0)
            {
                func_80164274(p->unk173C, (Obj *)p->unk1658[i][1]);
            }
            p->unk1744 = -24;
            func_8011BC6C(&p->unk173C->pos, 0, 5, 14, 0, 0);
            func_8011BC6C(&p->unk173C->pos, 0, 9, 14, 0, 0);
        }
        if (p->unk1740 - p->unk173C->pos.vz > 112)
        {
            p->unk173C->unkC = 0;
#ifdef PLATFORM_PC
            if (D_801C34EC->unk12408 != 0)
#endif
            D_801C34EC->unk12408->unk210 = 1024;
        }
    }
}

void func_80153DC8(U17DC *p, UnkB4 *q)
{
    if (q->unkAF == 0x11)
    {
        p->unk17FC[q->unk0->unk78] = 0;
    }
    else
    {
        p->unk1768->unkC = 0;
    }
    q->unk0->weapons.unk4 = 0;
    q->unkAC = 0;
    q->unkAF = 0;
    q->unkAE = 0;
    q->unk0 = 0;
    q->unk4 = 0;
    q->unk8 = 0;
    q->unkC = 0;
}

s32 func_80153E34(U17DC *p, Player *pl, Car *on, s32 v)
{
    UnkB4 *s = func_8013FFD0();
    s32 id;
    s16 t;

    if (s != 0)
    {
        s->unkAF = v;
        t = 180;
        if (v == 9)
        {
            t = 120;
        }
        s->unkAC = t;
        s->unk0 = pl;
        s->unk4 = pl->unk738;
        if (on == 0 || func_80125094(&pl->unk1E4, &on->pos) > 1600)
        {
            s->unk8 = 0;
            s->unkAC >>= 2;
        }
        else
        {
            if (func_80124A30(D_801C34EC, (s32)on, &id))
            {
                s->unk8 = func_801244FC(D_801C34EC, id);
            }
            else
            {
                s->unk8 = 0;
            }
            s->unkC = on;
        }
        func_80140500(s);
        return 1;
    }
    return 0;
}

void func_80153F38(U17DC *u)
{
    s32 size;
    UnkB4 *b;
    s32 i;

    size = 3;
    b = func_80140008(0);
    for (i = 0; i < 5; i++, b++)
    {
        if (b->unkAF != 0)
        {
            Player *p = b->unk0;
            Player *q = b->unk8;
            Car *from = b->unk4;
            Car *to = b->unkC;

            if (b->unkAF != 0 && to != 0 && func_80125094(&from->pos, &to->pos) > 1600)
            {
                func_80153DC8(u, b);
            }
            if (p->unk8C != 0)
            {
                func_80153DC8(u, b);
            }
            if (b->unkAF == 9)
            {
                b->unkAC -= timerGetFrameTicks();
                if (b->unkAC > 0)
                {
                    if (q != 0)
                    {
                        if (rand() & 1)
                        {
                            func_8011BC6C(&to->pos, 0, 15, 22, 0, 0);
                        }
                        if (q->score >= 500 && b->unkAC % 20 == 0)
                        {
                            p->score += 500;
                            q->score -= 500;
                            b->unkAE = 1;
                            if (q->score < 500)
                            {
                                func_80153DC8(u, b);
                            }
                            func_801544FC(u, &to->pos, (s32)&from->pos);
                        }
                        else if (q->unk7B8 == 2)
                        {
                            ((UDEC *)q)->unk954 = 1;
                        }
                    }
                    D_801C31CC.id = 26;
                    D_801C31CC.idx = i;
                    soundSetPos(&from->pos);
                    ((SoundBank *)D_801C34F4)->unk2B0[0] = 1;
                    func_8013BDCC((s32 *)D_801C34F4, 0, 0);
                }
                else
                {
                    func_80153DC8(u, b);
                }
            }
            else if (b->unkAF == 0x11)
            {
                if (p->unk87 != 0)
                {
                    return;
                }
                b->unkAC -= timerGetFrameTicks();
                if (b->unkAC > 0)
                {
                    soundSetIds(63);
                    soundSetPos(&from->pos);
                    ((SoundBank *)D_801C34F4)->unk2B0[1] = 1;
                    func_8013BDCC((s32 *)D_801C34F4, 0, 0);
                    if (to != 0)
                    {
                        if (q != 0)
                        {
                            if (q->unk89 != 0)
                            {
                                func_801548C8(u, q);
                            }
                        }
                        if (rand() & 1)
                        {
                            func_8011BC6C(&to->pos, 0, 15, 23, 0, 0);
                        }
                        if (p->unkB8 == 0)
                        {
                            D_801C360C[p->unk78] = 1;
                        }
                        if (p->unk7B8 == 2)
                        {
                            if ((rand() & 7) == 0)
                            {
                                p->unkB8 = 1;
                                D_801C360C[p->unk78] = 1;
                            }
                        }
                        if (p->unkB8 != 0 && D_801C360C[p->unk78] != 0)
                        {
                            Vec3 *pos;
                            Focus *f;

                            b->unkAE = 1;
                            u->unk17FA[p->unk78] += 3;
                            if ((s8)u->unk17FA[p->unk78] > 30)
                            {
                                size = 0;
                            }
                            D_801C31CC.id = 62;
                            D_801C31CC.idx = p->unk78;
                            soundSetPos(&p->unk1E4);
                            func_8013BDCC((s32 *)D_801C34F4, 0, 0);
                            if (q != 0)
                            {
                                func_80148A00(q, 3);
                            }
                            pos = &to->pos;
                            func_8011BC6C(pos, 0, 7, 14, 0, 0);
                            func_8011BC6C(pos, 0, 15, 14, 0, 0);
                            f = func_80124CBC(D_801C34EC);
                            f->unk14 = 0;
                            f->pos = pos;
                            f->unk18 = p->unk7C4;
                            f->unk10 = 0;
                            f->unk20 = 0;
                            f->unk21 = 0;
                            func_8012A154(D_801C34F0, 0, size, 29, to->obj->hdr.f.unk2, 0);
                            D_801C360C[p->unk78] = 0;
                        }
                    }
                }
                else
                {
                    func_80153DC8(u, b);
                }
            }
        }
    }
}

void func_801544D8(U17DC *p, Car *cs)
{
    p->unk1768 = cs;
    p->unk1768->unkC = 0;
    p->unk1768->unkD = 0;
}

void func_801544FC(U17DC *p, Vec3 *pos, s32 v)
{
    p->unk176C = 1;
    p->unk1768->unkC = 1;
    func_801253C8(&p->unk1768->pos, pos);
    p->unk1764 = v;
}

void func_8015454C(U17DC *p)
{
    p->unk1768->pos.vx = func_80176CBC(p->unk1768->pos.vx, ((Vec3 *)p->unk1764)->vx, 3);
    p->unk1768->pos.vy = func_80176CBC(p->unk1768->pos.vy, ((Vec3 *)p->unk1764)->vy, 3);
    p->unk1768->pos.vz = func_80176CBC(p->unk1768->pos.vz, ((Vec3 *)p->unk1764)->vz, 3);
    if (func_80125094(&p->unk1768->pos, (Vec3 *)p->unk1764) < 200)
    {
        s32 id = 30;

        p->unk176C = 0;
        p->unk1768->unkC = 0;
        D_801C31CC.id = id;
        soundSetPos(&p->unk1768->pos);
        func_8013BDCC((s32 *)D_801C34F4, 0, 0);
    }
}

void func_8015464C(s32 unused, Vec3 *pos)
{
    s32 n = rand() % 3;
    Truck *t = &D_801C34EC->unk1191C[n];

    if (t->unk4 > 0)
    {
        if (rand() < 1000)
        {
            SVECTOR d;
            s32 y, id, who;

            D_801E4720.vx = t->unk1C;
            y = t->unk20;
            D_801E4720.vz = 1240;
            D_801E4720.vy = y;
            d.vx = pos->vx - D_801E4720.vx;
            d.vy = pos->vy - D_801E4720.vy;
            d.vz = pos->vz - D_801E4720.vz;
            func_801251C0(&d, &D_801C3860);
            id = t->unk8;
            who = t->unkA;
            func_8014A344((U17DC *)D_801C34EC->unk496C, 25, &D_801E4720, &D_801C3860, 0, id, who, 0);
            func_8011BC6C(&D_801E4720, 0, (rand() & 31) + 25, 24, (rand() & 31) + 20, 1);
        }
    }
}

void func_801547DC(void *unused, Player *p)
{
    if (p->unk88 == 0 && p->unk8B == 0 && p->unk7D == 0)
    {
        p->unk88 = 1;
        p->unk182 = 0;
        func_8011B994(p->unk740);
        p->unk740 = func_8011D40C(&p->unk244, 200, (s32)p->unk738, 0x44);
        p->unk740->vel.vx = 0;
        p->unk740->vel.vy = 0;
        p->unk740->vel.vz = 4;
        p->unk740->unk33 = 3;
        p->unk740->unk34 = 10;
        p->unk740->unk35 = 0;
        p->unk740->unk36 = 0;
        p->unk740->unk37 = 2;
        p->unk740->unk38 = 0;
    }
}

void func_801548C8(U17DC *p, Player *pl)
{
    func_801253C8(&p->unk1064->pos, &pl->unk1E4);
    func_8014EAA8(p, (FocusTarget *)pl->unk74C);
    pl->unk74C = 0;
    pl->unk89 = 0;
}

void func_80154918(void *unused, U15C *p)
{
    func_8011BC6C(&p->cs->pos, 0, 5, 7, 0, 0);
    func_8011BC6C(&p->cs->pos, 0, 15, 14, 0, 0);
    func_8011BC6C(&p->cs->pos, 0, 30, 0x49, 0, 0);
    func_8011B994(p->unk158);
    p->unk88 = 0;
}
}
