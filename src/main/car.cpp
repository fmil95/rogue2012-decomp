#include "car.h"
#include "engine_b.h"
#include "engine_c.h"
#include "engine_font.h"
#include "engine_interp.h"
#include "engine_math.h"
#include "engine_render.h"
#include "game_b.h"
#include "game_c.h"
#include "game_main.h"
#include "game_mode.h"
#include "hud.h"
#include "particles.h"
#include "path.h"
#include "player.h"
#include "timer.h"
#include "traps.h"
#include "wheels.h"
#include "world.h"

extern "C"
{

static inline void soundSetIds(s32 id)
{
    D_801C31CC.id = id;
    D_801C31CC.idx = id;
}

void func_8010B7C8(Player *p)
{
    SVECTOR *c0;
    SVECTOR *c1;
    SVECTOR *c2;
    SVECTOR *c3;

    c0 = &p->unk47C[0];
    func_80125518(c0, -p->unk16E, p->unk172, p->unk16C);
    c1 = &p->unk47C[1];
    func_80125518(c1, p->unk16E, p->unk172, p->unk16C);
    c2 = &p->unk47C[2];
    func_80125518(c2, p->unk16E, p->unk174, p->unk16C);
    c3 = &p->unk47C[3];
    func_80125518(c3, -p->unk16E, p->unk174, p->unk16C);
    func_80125518(&p->unk47C[4], -p->unk164 / 2, p->unk166, p->unk16C + 32);
    func_80125464(&p->unk47C[5], &p->unk47C[4]);
    p->unk47C[5].vx += p->unk164 / 3;
    func_80125464(&p->unk47C[6], &p->unk47C[4]);
    p->unk47C[6].vx += p->unk164 * 2 / 3;
    func_80125464(&p->unk47C[7], &p->unk47C[4]);
    p->unk47C[7].vx = p->unk164 / 2;
    func_80125464(&p->unk47C[8], &p->unk47C[7]);
    p->unk47C[8].vy -= (p->unk166 - p->unk168) / 3;
    func_80125464(&p->unk47C[9], &p->unk47C[7]);
    p->unk47C[9].vy -= (p->unk166 - p->unk168) * 2 / 3;
    func_80125464(&p->unk47C[10], &p->unk47C[7]);
    p->unk47C[10].vy = p->unk168;
    func_80125464(&p->unk47C[11], &p->unk47C[10]);
    p->unk47C[11].vx -= p->unk164 / 3;
    func_80125464(&p->unk47C[12], &p->unk47C[10]);
    p->unk47C[12].vx -= p->unk164 * 2 / 3;
    func_80125464(&p->unk47C[13], &p->unk47C[10]);
    p->unk47C[13].vx = -p->unk164 / 2;
    func_80125464(&p->unk47C[14], &p->unk47C[13]);
    p->unk47C[14].vy += (p->unk166 - p->unk168) / 3;
    func_80125464(&p->unk47C[15], &p->unk47C[13]);
    p->unk47C[15].vy += (p->unk166 - p->unk168) * 2 / 3;
    func_80125464(&p->unk738->unk4C, c0);
    func_80125464(&p->unk738->unk54, c1);
    func_80125464(&p->unk738->unk5C, c2);
    func_80125464(&p->unk738->unk64, c3);
    if (p->unk7C0 == 0xE0)
    {
        func_80125518(&p->unk738->unk8C, 0, p->unk166 + 24, p->unk16C + 48);
        func_80125518(&p->unk738->unk94, 0, p->unk168 - 24, p->unk16C + 48);
    }
    func_80125420((VECTOR *)&p->wheels[0].unk24, c0);
    func_80125420((VECTOR *)&p->wheels[1].unk24, c1);
    func_80125420((VECTOR *)&p->wheels[2].unk24, c2);
    func_80125420((VECTOR *)&p->wheels[3].unk24, c3);
    p->unk478 = 9;
}

void func_8010BCB0(Player *p)
{
    Car *car = p->unk738;
    s32 side = p->unk478;
    Wheel *w;
    s32 a, i, fast, ang;

    if (p->unk19C != 0)
    {
        if (p->unk829 == 0)
        {
            if (side != 8)
            {
                func_80125518(&car->unk4C, 0, 0, p->unk16C);
                func_80125518(&car->unk54, 0, 0, p->unk16C + 32);
                side = 8;
                car->unk48 = 2;
            }
        }
        else
        {
            if (side == 8)
            {
                func_80125464(&car->unk4C, &p->unk47C[0]);
                func_80125464(&car->unk54, &p->unk47C[1]);
            }
            ang = p->unk1F8 - p->unk1FC.vz;
            if (p->unk208.vy + p->unk260 < 0)
            {
                ang += 2048;
            }
            mathBoundAngle(&ang);
            a = ABS(ang);
            if (a < 261)
            {
                if (side != 0)
                {
                    func_80125464(&car->unk6C, &p->unk47C[4]);
                    func_80125464(&car->unk74, &p->unk47C[5]);
                    func_80125464(&car->unk7C, &p->unk47C[6]);
                    func_80125464(&car->unk84, &p->unk47C[7]);
                    side = 0;
                }
            }
            else if (a < 762)
            {
                if (ang > 0)
                {
                    if (side != 7)
                    {
                        func_80125464(&car->unk6C, &p->unk47C[13]);
                        func_80125464(&car->unk74, &p->unk47C[15]);
                        func_80125464(&car->unk7C, &p->unk47C[4]);
                        func_80125464(&car->unk84, &p->unk47C[7]);
                        side = 7;
                    }
                }
                else
                {
                    if (side != 1)
                    {
                        func_80125464(&car->unk6C, &p->unk47C[4]);
                        func_80125464(&car->unk74, &p->unk47C[7]);
                        func_80125464(&car->unk7C, &p->unk47C[8]);
                        func_80125464(&car->unk84, &p->unk47C[10]);
                        side = 1;
                    }
                }
            }
            else if (a < 1285)
            {
                if (ang > 0)
                {
                    if (side != 6)
                    {
                        func_80125464(&car->unk6C, &p->unk47C[13]);
                        func_80125464(&car->unk74, &p->unk47C[14]);
                        func_80125464(&car->unk7C, &p->unk47C[15]);
                        func_80125464(&car->unk84, &p->unk47C[4]);
                        side = 6;
                    }
                }
                else
                {
                    if (side != 2)
                    {
                        func_80125464(&car->unk6C, &p->unk47C[7]);
                        func_80125464(&car->unk74, &p->unk47C[8]);
                        func_80125464(&car->unk7C, &p->unk47C[9]);
                        func_80125464(&car->unk84, &p->unk47C[10]);
                        side = 2;
                    }
                }
            }
            else if (a < 1797)
            {
                if (ang > 0)
                {
                    if (side != 5)
                    {
                        func_80125464(&car->unk6C, &p->unk47C[10]);
                        func_80125464(&car->unk74, &p->unk47C[13]);
                        func_80125464(&car->unk7C, &p->unk47C[14]);
                        func_80125464(&car->unk84, &p->unk47C[4]);
                        side = 5;
                    }
                }
                else
                {
                    if (side != 3)
                    {
                        func_80125464(&car->unk6C, &p->unk47C[7]);
                        func_80125464(&car->unk74, &p->unk47C[9]);
                        func_80125464(&car->unk7C, &p->unk47C[10]);
                        func_80125464(&car->unk84, &p->unk47C[13]);
                        side = 3;
                    }
                }
            }
            else
            {
                if (side != 4)
                {
                    func_80125464(&car->unk6C, &p->unk47C[10]);
                    func_80125464(&car->unk74, &p->unk47C[11]);
                    func_80125464(&car->unk7C, &p->unk47C[12]);
                    func_80125464(&car->unk84, &p->unk47C[13]);
                    side = 4;
                }
            }
            fast = p->unk7C0 == 224 && p->unk7A4 > p->unkC4;
            car->unk48 = !fast ? 8 : 10;
        }
    }
    else
    {
        car->unk48 = 4;
    }
    for (i = 0; i < 4; i++)
    {
        w = &p->wheels[i];
        func_801253C8(&w->unkC, &w->pos);
        mathMulTransVec(&car->mat, (VECTOR *)&w->unk24, (VECTOR *)&w->pos);
        func_80124FC8(&p->unk1E4, &w->pos, &w->pos);
        w->unk30 = w->pos.vz;
    }
    func_801253C8((Vec3 *)&p->unk250, &p->unk1E4);
    car->pos.vz -= 8;
    p->unk478 = side;
}

static inline void sfxVolume(s32 v)
{
    D_801C36CC = v < D_801C36D8 ? v : D_801C36D8;
    D_801C36CC = v < D_801C36DC ? D_801C36DC : v;
}
static inline void musicVolume(s32 v)
{
    D_801C36C0 = v < D_801C36D8 ? v : D_801C36D8;
    D_801C36C0 = v < D_801C36DC ? D_801C36DC : v;
    ((void (*)(s32, s32, s32))SsSetSerialVol)(0, (s16)D_801C36C0, (s16)D_801C36C0);
}
static inline s32 onClub(Player *p)
{
    return p->unk7C0 == 80 && ((U17DC *)D_801C34EC->unk496C)->unk17F8[p->unk78] != 0;
}
static inline void soundSetVol(s32 vol)
{
    D_801C31CC.unk10 = -1;
    D_801C31CC.unk14 = vol;
}
static inline void soundWind(Player *p, s32 floor)
{
    soundSetIds(90);
    soundSetPos(&p->unk1E4);
    soundSetVol((p->unk1E4.vz - floor) * 127 / 800);
    func_8013BDCC((s32 *)D_801C34F4, 0, 0);
}
static inline void soundWindOff(void)
{
    soundSetIds(90);
    func_8013BEA8((s32)D_801C34F4);
}
static inline s32 canMend(Player *p)
{
    return p->score >= 1000 && p->unk10C < p->unk110;
}
static inline void mend(Game *g, Player *p, s32 level)
{
    if (canMend(p))
    {
        if (p->unkA3 == 0)
        {
            s32 step;

            func_801298E0(g, p, level);
            step = p->unk110 >> 3;
            while (p->score > 0 && p->unk10C < p->unk110)
            {
                p->score -= 1000;
                if (p->score < 0)
                {
                    p->score = 0;
                }
                p->unk10C += step;
            }
            if (p->unk7B8 == 2)
            {
                if (p->unk58 == 8)
                {
                    p->unk58 = 0;
                }
            }
            if (p->unk820 != 0)
            {
                func_8010B62C(&D_801C34EC->unk6220, 35, 10);
            }
        }
    }
}
static inline void carLight(Game *g, s32 n, s32 i)
{
    Car *c = g->unk610C[n];

    c->light = func_8016F210(i);
}
static inline void hudFollow(Hud *h, s32 i)
{
    func_80102E88(h, i, &h->unk390[i]->pos, 1);
}
static inline void veer(Player *p, s32 mid, s32 mask)
{
    s32 turn = rand() & mask;
    s32 yaw = p->unk1FC.vz + mid;

    p->unk1FC.vz = yaw - turn;
}
static inline Hud *gameHud(Game *g) { return (Hud *)&g->unk6220; }
void func_8010C098(Player *p)
{
    VECTOR near;
    VECTOR at;
    Vec3 vel;
    struct
    {
        s32 count;
        struct
        {
            s16 type;
            s16 unk2;
            s32 unk4;
        } hits[10];
    } list;
    Vec3 pos;
    s32 i, j;
    Hud *h;

    if (p->unk506 < 1200)
    {
        p->unk506 += p->unk7D4;
    }
    func_8010BCB0(p);
    if (onClub(p))
    {
        U17DC *u = (U17DC *)D_801C34EC->unk496C;

        u->unk17E8[p->unk78]->unkD = 0;
    }
    func_801683EC(p->unk738, (HdpPoints *)p->unk2C4, 1, (s32)&p->unk1C4, (s32)&p->unk220);
    if (onClub(p))
    {
        U17DC *u = (U17DC *)D_801C34EC->unk496C;

        u->unk17E8[p->unk78]->unkD = 1;
    }
    else if (p->unk7C0 == 224)
    {
        if (p->unk738->unk48 == 10)
        {
            for (i = 8; i < 10; i++)
            {
                if (p->unk7A4 > p->unkC8)
                {
                    HdpPoint *h = &p->unk2C8[i];

                    if (h->hit != 0)
                    {
                        if (h->unk1E < 399 || (h->unk1E >= 500 && h->unk1E < 700))
                        {
                            func_80125420(&at, &(&p->unk738->unk4C)[i]);
                            mathMulTransVec(&p->unk738->mat, &at, &near);
                            near.vx += p->unk738->pos.vx;
                            near.vy += p->unk738->pos.vy;
                            near.vz += p->unk738->pos.vz;
                            for (j = 0; j < 7; j++)
                            {
                                func_80124CF4((Vec3 *)&at, (Vec3 *)&near, 63, 63, 15);
                                func_801254DC(&vel, 0, 0, 15);
                                func_8011BC6C((Vec3 *)&at, &vel, 12, 20, 0, 0);
                            }
                        }
                    }
                }
                p->unk2C8[i].hit = 0;
            }
        }
    }
    p->unk542 = 0;
    func_801787D8((s32)&p->unk738->pos, (s32 *)&list);
    for (i = 0; i < list.count; i++)
    {
        s32 type = list.hits[i].type;
        s16 level = list.hits[i].unk2;

        if (type == 1102)
        {
            mend(D_801C34EC, p, level);
        }
        else if (type == 1131 && D_801C34EC->unk12408 == 0)
        {
            D_801C34EC->unk123F8 = 1;
            D_801C34EC->unk12408 = (U210 *)p;
            p->unk50E--;
            if (p->unk50E < 0)
            {
                p->unk50E = 0;
            }
            if (p->unk7C != 0)
            {
                p->unk50E = 0;
            }
        }
        else if (type == 2000)
        {
            if (p->unk7C0 == 16)
            {
                carLight(D_801C34EC, p->unk78, 1);
            }
            p->unk738->light = func_8016F210(1);
            if (p->unk8A == 0)
            {
                pos.vx = p->unk1E4.vx;
                pos.vy = p->unk1E4.vy;
                pos.vz = 616;
                func_8011B7D4(&pos, 4, 46);
                func_8011B994(p->unk740);
                p->unk740 = func_8011D40C(&p->unk244, 30, (s32)p->unk738, 61);
                p->unk740->unk2C = 0;
                p->unk740->unk2D = 0;
                p->unk740->unk2E = -32;
                p->unk740->unk32 = 7;
                p->unk740->vel.vx = 0;
                p->unk740->vel.vy = 0;
                p->unk740->vel.vz = -2;
                p->unk740->unk33 = 15;
                p->unk740->unk34 = 3;
                p->unk740->unk35 = 1;
                p->unk740->unk36 = 0;
                p->unk740->unk37 = 1;
                p->unk740->unk38 = 0;
                p->unk740->unk28 = 616;
                p->unk740->unk2A = 200;
                p->unk8A = 1;
            }
        }
        else if (type == 2003 && p->unk82F == 0)
        {
            p->unk510 += p->unk7D4;
            if (p->unk510 > 60)
            {
                soundWind(p, 0);
                func_8011B918(1, 0);
            }
            if (p->unk510 > 120)
            {
                if (p->unk1E4.vz > 800)
                {
                    soundWindOff();
                    func_8011B918(0, 0);
                    func_80147778(p);
                    p->unkA1 = 0;
                    if (p->unk820 != 0)
                    {
                        func_80102E88((Hud *)&D_801C34EC->unk6220, p->unk7CC, &p->unk1E4, 0);
                    }
                    p->unk510 = 0;
                    p->unk1E4.vx = 1023 - (rand() & 2047);
                    p->unk1E4.vy = 1023 - (rand() & 2047);
                    while (ABS(p->unk1E4.vx) < 600)
                    {
                        if (p->unk1E4.vx == 0)
                        {
                            p->unk1E4.vx = 127 - (rand() & 255);
                        }
                        p->unk1E4.vx <<= 1;
                    }
                    while (ABS(p->unk1E4.vy) < 600)
                    {
                        if (p->unk1E4.vy == 0)
                        {
                            p->unk1E4.vy = 127 - (rand() & 255);
                        }
                        p->unk1E4.vy <<= 1;
                    }
                    p->unk1E4.vz = 14400;
                    if (p->unkF4 != 0)
                    {
                        p->unkF4 = 40;
                        func_80144150(p);
                    }
                    if (p->unk7B8 == 2)
                    {
                        func_80147A6C((UDEC *)p, 2400);
                        func_80147DD0((UDEC *)p);
                        p->unk82C = 0;
                    }
                    else if (func_80133040() == 0)
                    {
                        sfxVolume(func_8013B584() * func_8013C958((s32)D_801C34F4, 12) / 127);
                        musicVolume(func_8013B594() * func_8013C98C((s32)D_801C34F4, 12) / 127);
                        D_801C34F8->play(14);
                    }
                }
                else
                {
                    if (p->unkA1 == 0)
                    {
                        p->unkA1 = 1;
                        func_80147764(p, 180);
                        if (p->unk820 != 0)
                        {
                            h = gameHud(D_801C34EC);
                            hudFollow(h, p->unk7CC);
                        }
                    }
                    p->unk1E4.vx = func_80176CBC(p->unk1E4.vx, 0, 5);
                    p->unk1E4.vy = func_80176CBC(p->unk1E4.vy, 0, 5);
                    p->unk1E4.vz = p->unk510 + p->unk1E4.vz - 104;
                    soundWind(p, 0);
                }
            }
        }
        else if (type == 2004 && p->unk82F == 0)
        {
            p->unk510 += p->unk7D4;
            if (p->unk510 > 60)
            {
                func_8011B918(1, 1);
                soundWind(p, 13480);
            }
            if (p->unk510 > 120)
            {
                if (p->unk1E4.vz > 14280)
                {
                    soundWindOff();
                    func_8011B918(0, 1);
                    func_80147778(p);
                    p->unkA1 = 0;
                    if (p->unk820 != 0)
                    {
                        func_80102E88((Hud *)&D_801C34EC->unk6220, p->unk7CC, &p->unk1E4, 0);
                    }
                    p->unk510 = 0;
                    p->unk1E4.vx = 1023 - (rand() & 2047);
                    p->unk1E4.vy = 1023 - (rand() & 2047);
                    while (ABS(p->unk1E4.vx) < 600)
                    {
                        if (p->unk1E4.vx == 0)
                        {
                            p->unk1E4.vx = 127 - (rand() & 255);
                        }
                        p->unk1E4.vx <<= 1;
                    }
                    while (ABS(p->unk1E4.vy) < 600)
                    {
                        if (p->unk1E4.vy == 0)
                        {
                            p->unk1E4.vy = 127 - (rand() & 255);
                        }
                        p->unk1E4.vy <<= 1;
                    }
                    p->unk1E4.vz = 1600;
                    if (p->unkF4 != 0)
                    {
                        p->unkF4 = 100;
                        func_80144150(p);
                    }
                    if (p->unk7B8 == 2)
                    {
                        func_80147A6C((UDEC *)p, 2400);
                        func_80147DD0((UDEC *)p);
                        p->unk82C = 0;
                    }
                    else if (func_80133040() == 0)
                    {
                        sfxVolume(func_8013B584() * func_8013C958((s32)D_801C34F4, D_801C34EC->unk12688) / 127);
                        musicVolume(func_8013B594() * func_8013C98C((s32)D_801C34F4, D_801C34EC->unk12688) / 127);
                        D_801C34F8->play(5);
                    }
                }
                else
                {
                    if (p->unkA1 == 0)
                    {
                        p->unkA1 = 1;
                        func_80147764(p, 180);
                        if (p->unk820 != 0)
                        {
                            h = gameHud(D_801C34EC);
                            hudFollow(h, p->unk7CC);
                        }
                    }
                    p->unk1E4.vx = func_80176CBC(p->unk1E4.vx, -72, 5);
                    p->unk1E4.vy = func_80176CBC(p->unk1E4.vy, 288, 5);
                    p->unk1E4.vz = p->unk510 + p->unk1E4.vz - 104;
                    soundWind(p, 13480);
                }
            }
        }
        else if (type == 646)
        {
            if (p->unk7A4 > p->unkCC)
            {
                func_80148A00(p, 5);
                veer(p, 64, 127);
            }
            else
            {
                func_80148A00(p, 6);
                veer(p, 255, 511);
            }
            func_8013FD30(p, 3, 2, 2);
            p->unk86 = 1;
        }
        else if (type == 647)
        {
            if (p->unk7A4 > p->unkCC)
            {
                func_80148A00(p, 7);
                veer(p, 128, 255);
            }
            else
            {
                func_80148A00(p, 8);
                veer(p, 255, 511);
            }
            func_8013FD30(p, 3, 2, 2);
            p->unk86 = 1;
            p->unkA5 = 1;
        }
        else if (type == 2005)
        {
            if (p->unk820 != 0)
            {
                s32 *mode = &gameHud(D_801C34EC)->mode[p->unk7CC];

                if (*mode == 2 || *mode == 3)
                {
                    p->unk7BC = *mode;
                    p->unkA2 = 1;
                    func_801011E4((Hud *)&D_801C34EC->unk6220, p->unk7CC, 1, 0);
                }
            }
        }
        else if (type == 2002)
        {
            if (p->unkF4 == 0)
            {
                p->unk1F0 = func_80176C1C(p->unk1F0, -341, 5);
                p->unk1E4.vz += 8;
            }
            else if (p->unkA0 == 0)
            {
                switch (D_801C34EC->unk12688)
                {
                case 8:
                case 10:
                case 11:
                    p->unkA0 = 1;
                    break;
                }
                if (p->unkA0 != 0)
                {
                    if (p->unk820 != 0)
                    {
                        func_80102E88((Hud *)&D_801C34EC->unk6220, p->unk7CC, 0, 1);
                    }
                }
                else
                {
                    p->unk62 = func_80120FE0((u8 *)D_801C34EC);
                    func_800FF8B8(p != 0 ? (UDEC2 *)&p->unk4 : 0, p->unk62);
                    func_80125420((VECTOR *)&p->unk1F0, &p->unk738->rot);
                    func_801253C8(&p->unk1E4, &p->unk738->pos);
                    p->unk208.vy = 0;
                    p->unk214.vz = 0;
                    p->unk260 = 0;
                    p->unk86 = 0;
                    p->unk1E4.vz += 800;
                    p->unk738->pos.vz += 800;
                }
            }
        }
        else if (type == 2007)
        {
            func_8015464C((s32)D_801C34EC->unk496C, &p->unk1E4);
        }
    }
    if (list.hits[0].type != 1102 && list.hits[1].type != 1102 && list.hits[0].type != 1131 && list.hits[1].type != 1131)
    {
        p->unk50E = 10;
    }
    if (list.hits[0].type != 1131 && list.hits[1].type != 1131)
    {
        if (D_801C34EC->unk123F8 != 0)
        {
            if (NOT_NULL(D_801C34EC->unk12408) D_801C34EC->unk12408->unk7C4 == p->unk7C4)
            {
                U17DC *u;

                D_801C34EC->unk123F8 = 0;
                D_801C34EC->unk12408 = 0;
                u = (U17DC *)D_801C34EC->unk496C;
                u->unk173C->unkC = 0;
            }
        }
    }
    if (list.hits[0].type != 2005 && list.hits[1].type != 2005 && p->unkA2 != 0)
    {
        if (p->unk820 != 0)
        {
            func_801011E4((Hud *)&D_801C34EC->unk6220, p->unk7CC, p->unk7BC, 0);
        }
        p->unkA2 = 0;
    }
    if (list.count == 0)
    {
        if (p->unk820 != 0 && p->unk510 != 0)
        {
            func_80102E88((Hud *)&D_801C34EC->unk6220, p->unk7CC, &p->unk1E4, 0);
        }
        if (p->unk510 != 0)
        {
            p->unk510 = 0;
            if (p->unk1E4.vz > 8000)
            {
                func_8011B918(0, 1);
            }
            else
            {
                func_8011B918(0, 0);
            }
        }
        p->unkA1 = 0;
        if (p->unk8A == 1)
        {
            p->unk8A = 0;
            func_8011B994(p->unk740);
        }
        if ((*(s32 *)p->unk738->obj & 0xFFF0) == 0x17C0)
        {
            p->unk738->light = func_8016F210(2);
        }
        else
        {
            p->unk738->light = func_8016F210(0);
        }
        if (p->unk7C0 == 16)
        {
            carLight(D_801C34EC, p->unk78, 0);
        }
    }
}

static inline void setTimer(s32 n) { D_801C34EC->unk1275C = n; }
void func_8010D5FC(Player *p)
{
    Vec3 v;
    s32 ang, pct, d;

    p->unk539 = 0;
    func_801254DC((Vec3 *)p->unk46C, 0, 0, 0);
    func_8010DBC4(p, &v);
    if (p->unk53A != 0)
    {
        if (p->unk6BC == 0)
        {
            func_8010FDC4(p, (VECTOR *)&p->unk1F0, 0);
        }
        if (p->unk539 != 0)
        {
            func_8010F828(p, &p->unk460, (Vec3 *)&v);
        }
        p->unk8D = 1;
        if (p->unk7B8 == 2)
        {
            p->unk533++;
        }
        if (p->unkA0 != 0)
        {
            if (p->unk8C == 0)
            {
                p->unk10C = -1;
                p->unk8C = 1;
                setTimer(180);
                ((void (*)(Player *, s32))func_80144BC8)(p, 0);
            }
        }
        pct = p->unk7A4 * 100 / p->unk25C;
        ang = p->unk1F8 - p->unk1FC.vz;
        mathBoundAngle(&ang);
        d = ABS(ang);
        if (d < 512)
        {
            d = pct * d / 512;
            func_8013C9C0((U298 *)D_801C34F4, 9, &p->unk1E4, d);
        }
        else
        {
            func_8013C9C0((U298 *)D_801C34F4, 10, &p->unk1E4, pct);
        }
    }
}

void func_8010D7D0(Player *p)
{
    SVECTOR v;
    s32 i, n;
    Player *o;

    if (p->unk508 < 1200)
    {
        p->unk508 += p->unk7D4;
    }
    if (p->unk53B != 0)
    {
        func_8010EB6C(p);
    }
    if (p->unk500 != 0)
    {
        Focus *h = func_80124CBC(D_801C34EC);
        Vec3 *at = &p->unk1E4;
        s32 amount;

        h->unk18 = p->unk7C4;
        h->unk14 = 1;
        h->pos = at;
        amount = ABS(p->unk23C) * 10 / p->unkD0;
        func_801253F4(&v, (VECTOR *)&p->unk244);
        func_8012A154(D_801C34F0, (Vec3 *)&v, amount, 1, p->unk500, (s32)at);
        if (h->unk22 != 0)
        {
            func_8010FDC4(p, (VECTOR *)h, 32);
        }
        p->unk500 = 0;
    }
    if (p->unk542 != 0)
    {
        n = D_801C34EC->unk1270C;
        for (i = 0; i < n; i++)
        {
            if (i != p->unk7C8)
            {
                o = func_801244FC(D_801C34EC, i);

                if (o->unk542 != 0)
                {
                    func_8010ED2C(p, o);
                }
            }
        }
    }
    func_8010D9B0(p);
}

void func_8010D9B0(Player *p)
{
    s32 n, m;

    if (p->unk537 != 0)
    {
        p->unk537 = func_8010F3CC(p, &p->unk450, &p->unk1F8);
    }
    if (p->unk504 != 0)
    {
        n = p->unk504 >> 2;
        if (n > 80)
        {
            n = 80;
        }
        p->unk1E4.vx += p->unk454.vx * n >> 12;
        p->unk1E4.vy += p->unk454.vy * n >> 12;
        m = p->unk504 >> 2;
        if (m != 0)
        {
            p->unk504 -= m;
        }
        else
        {
            p->unk504 = 0;
        }
    }
    if (p->unkA4 != 0)
    {
        p->unk53E = 1;
        if (p->unk508 < 180)
        {
            p->unk536 = 0;
            p->unk541 = 1;
            func_80147764(p, 180);
        }
        else
        {
            p->unkA4 = 0;
            p->unk738->unkD = 1;
            p->unk541 = 0;
            p->unk536 = 128;
            func_80147778(p);
        }
    }
    if (p->unk53C != 0)
    {
        p->unk53C = func_8010F52C(p, &p->unk534, &p->unk738->unk8, &p->unk53F);
    }
    if (p->unk53D != 0)
    {
        p->unk53D = func_8010F52C(p, &p->unk535, &p->unk738->unk9, &p->unk540);
    }
    if (p->unk53E != 0)
    {
        p->unk53E = func_8010F52C(p, &p->unk536, &p->unk738->unkA, &p->unk541);
    }
    if (p->unk80 != 0)
    {
        if (p->unk506 >= 16)
        {
            p->unk538 = 0;
            p->unk537 = p->unk538;
        }
        else
        {
            p->unk214.vx = 0;
            p->unk214.vz = 0;
        }
    }
}

static inline GameSub *game_sub(Game *g)
{
    return (GameSub *)g->unk10FF4;
}

static inline void add_score(Player *p, s32 n)
{
    p->score += n;
}

static inline void sound_call2(s32 r, s32 bank)
{
    D_801C31CC.idx = r;
    ((void (*)(s32, s32, s32))func_8013BDCC)(bank, 0, 0);
}

static inline void explodeCar(Game *g, Car *c, Obj **o, s32 n)
{
    func_80152434((U17DC *)g->unk496C, c, o, n);
}

void func_8010DBC4(Player *p, Vec3 *push)
{
    Vec3 v = {0, 400, 80};
    Vec3 tv;
    s32 r38[4];
    s32 r48[2];
    s32 r50[2];
    s32 ang;
    s32 on;
    s32 nhit;
    s32 picked;
    s32 hit_sent;
    s32 dmg;
    s32 start;
    s32 end;
    s32 i;
    s32 j;
    s32 weapon;
    HdpPoint *c;
    s32 *pos;
    Vec3 *vp;
    HdpPoint *d;
    s32 same;
    s32 a;
    s32 b;
    Focus *obj;
    s32 kind;
    s32 id;
    s32 ammo;
    s32 t;
    Game *g;
    Stats *h;
    s32 spec;
    s32 bonus;
    s32 f;
    s32 sink;
    s32 got;

    nhit = 0;
    picked = 0;
    hit_sent = 0;
    dmg = 0;
    p->unk85 = 0;
    weapon = 0;
    if (p->unk829)
    {
        start = 4;
        end = p->unk738->unk48;
    }
    else
    {
        start = 1;
        end = 2;
    }
    for (i = start; i < end; i++)
    {
        c = (p->unk2C8 + i);
        if (!c->hit)
        {
            continue;
        }
        if (c->nz < -2400)
        {
            c->hit = 0;
            continue;
        }
        p->unk85 = 1;
        for (j = start; j < end; j++)
        {
            if (i == j || !p->unk2C8[j].hit)
            {
                continue;
            }
            d = (p->unk2C8 + j);
            same = c->nx == d->nx && c->ny == d->ny && c->nz == d->nz;
            if (!same)
            {
                continue;
            }
            a = __builtin_abs(c->depth);
            b = __builtin_abs(d->depth);
            if (b < a)
            {
                d->hit = 0;
            }
            else
            {
                c->hit = 0;
                c = d;
            }
        }
    }
    if (p->unk19C)
    {
        for (i = 0; i < start; i++)
        {
            {
                f = p->unk6BC && p->wheels[i].unk52;
                if (f)
                {
                    start--;
                    ((void (*)(void *, void *, s32))memCopyWords)((p->unk2C8 + start), (u8 *)p + 0x694, 8);
                    p->unk85 = 1;
                    func_8013FD30(p, 3, 2, 2);
                }
            }
        }
    }
    p->unk53A = 0;
    p->unk53B = 0;
    if (!p->unk85)
    {
        return;
    }
    func_801254DC(&p->unk460, 0, 0, 0);
    func_801254DC(push, 0, 0, 0);
    i = start;
    pos = &p->unk1E4.vx;
    vp = &v;
    for (; i < end; i++)
    {
        if (!p->unk2C8[i].hit)
        {
            continue;
        }
        c = (p->unk2C8 + i);
        kind = (s16)c->unk1E;
        id = (s16)c->unk1C;
        if ((u32)(kind - 16) < 272)
        {
            p->unk53B = 1;
            continue;
        }
        p->unk53A = 1;
        obj = func_80124CBC(D_801C34EC);
        obj->pos = (Vec3 *)pos;
        if (kind >= 300 && id != 0)
        {
            obj->unk18 = p->unk7C4;
            obj->unk14 = 1;
            dmg = __builtin_abs(p->unk23C) * 10 / p->unkD0;
            if (p->unk197)
            {
                dmg <<= 1;
            }
            if ((u32)(kind - 400) >= 19 && !hit_sent)
            {
                ((void (*)(void *, void *))func_801253F4)(r50, &p->unk244);
                ((void (*)(s32, void *, s32, s32, s32, void *))func_8012A154)(D_801C34F0, r50, dmg, 1, id, &p->unk738->pos);
                hit_sent = 1;
                if (id == p->unk500)
                {
                    p->unk500 = 0;
                }
                if (p->unk7C0 < 208 && kind == 530)
                {
                    if (!D_801C34EC->unk1106F)
                    {
                        if (!p->unk90)
                        {
                            p->unk738->unkA = 0;
                        }
                    }
                    sink = p->unk7C0 == 144 && timerGetFrameTicks() * 3900 / 1000 * 64 < p->unk208.vy;
                    if (sink)
                    {
                        explodeCar(D_801C34EC, p->unk738, (Obj **)game_sub(D_801C34EC)->unk13C, p->unk78);
                    }
                }
            }
        }
        if ((u32)(kind - 400) < 19)
        {
            p->unk85 = 0;
            ammo = 2;
            if (p->unk198)
            {
                ammo = 4;
            }
            if (kind < 404)
            {
                D_801C31CC.id = 30;
                D_801C31CC.idx = p->unk7C4;
                D_801C3100.vx = p->unk1E4.vx;
                D_801C3100.vy = pos[1];
                D_801C3100.vz = pos[2];
                D_801C31CC.pos = &D_801C3100;
                func_8013BDCC((s32 *)D_801C34F4, 0, 0);
            }
            else if (kind >= 410 && func_8012BD30(&p->weapons) + ammo < 25)
            {
                D_801C31CC.id = 31;
                D_801C31CC.idx = p->unk7C4;
                D_801C3100.vx = p->unk1E4.vx;
                D_801C3100.vy = pos[1];
                D_801C3100.vz = pos[2];
                D_801C31CC.pos = &D_801C3100;
                func_8013BDCC((s32 *)D_801C34F4, 0, 0);
            }
            p->unk53A = 0;
            if (!picked)
            {
                switch (kind)
                {
                case 400:
                    p->score += 250;
                    if (p->unk820)
                    {
                        func_8010B62C(&D_801C34EC->unk6220, 13, 10);
                    }
                    break;
                case 401:
                    p->score += 500;
                    if (p->unk820)
                    {
                        func_8010B62C(&D_801C34EC->unk6220, 14, 10);
                    }
                    break;
                case 402:
                    p->score += 1250;
                    if (p->unk820)
                    {
                        func_8010B62C(&D_801C34EC->unk6220, 15, 10);
                    }
                    break;
                case 403:
                    p->score += 2500;
                    if (p->unk820)
                    {
                        func_8010B62C(&D_801C34EC->unk6220, 16, 10);
                    }
                    break;
                case 410:
                    weapon = 1;
                    if (p->unk820)
                    {
                        func_8010B62C(&D_801C34EC->unk6220, 17, 10);
                    }
                    break;
                case 411:
                    weapon = 2;
                    if (p->unk820)
                    {
                        func_8010B62C(&D_801C34EC->unk6220, 18, 10);
                    }
                    break;
                case 412:
                    weapon = 3;
                    if (p->unk820)
                    {
                        func_8010B62C(&D_801C34EC->unk6220, 19, 10);
                    }
                    break;
                case 413:
                    weapon = 4;
                    if (p->unk820)
                    {
                        func_8010B62C(&D_801C34EC->unk6220, 20, 10);
                    }
                    break;
                case 414:
                    weapon = 5;
                    if (p->unk820)
                    {
                        func_8010B62C(&D_801C34EC->unk6220, 21, 10);
                    }
                    break;
                case 415:
                    weapon = 6;
                    if (p->unk820)
                    {
                        func_8010B62C(&D_801C34EC->unk6220, 22, 10);
                    }
                    break;
                case 416:
                    weapon = 7;
                    if (p->unk820)
                    {
                        func_8010B62C(&D_801C34EC->unk6220, 23, 10);
                    }
                    break;
                case 417:
                    weapon = 8;
                    if (p->unk820)
                    {
                        func_8010B62C(&D_801C34EC->unk6220, 24, 10);
                    }
                    break;
                case 418:
                    p->weapons.unk40++;
                    p->weapons.unk10 = 20;
                    if (p->weapons.unk40 >= 3)
                    {
                        p->weapons.unk40 = 2;
                    }
                    if (p->unk820)
                    {
                        func_8010B62C(&D_801C34EC->unk6220, 25, 10);
                    }
                    break;
                }
                if (weapon)
                {
                    if (func_8012BD30(&p->weapons) + ammo < 25)
                    {
                        if (p->unk829 || func_8013A06C())
                        {
                            func_8012A154(D_801C34F0, 0, dmg, 1, id, (s32)&p->unk738->pos);
                            func_8012AF9C(&p->weapons, weapon, ammo);
                        }
                        else
                        {
                            weapon = func_8012C3BC(&p->weapons, ammo);
                        }
                        if (p->unk7B8 == 2)
                        {
                            p->unk821 = 0;
                        }
                    }
                    else if (p->unk820)
                    {
                        func_8010B62C(&D_801C34EC->unk6220, 26, 0);
                        func_8010B62C(&D_801C34EC->unk6220, 26, 0);
                        D_801C31CC.id = 29;
                        D_801C31CC.unk14 = 52;
                        D_801C31CC.unk10 = -1;
                        func_8013BDCC((s32 *)D_801C34F4, 0, 0);
                    }
                }
                else
                {
                    func_8012A154(D_801C34F0, 0, dmg, 1, id, (s32)&p->unk738->pos);
                }
            }
            picked = 1;
            c->hit = 0;
        }
        else if (kind == 1120)
        {
            p->unk85 = 0;
            p->unk542 = 1;
            if (p->unk82A)
            {
                D_801C34EC->unk12356 = 1;
                on = 1;
                D_801C34EC->unk127E0 = on;
                ang = p->unk1F8 - D_801C34EC->unk122C8->rot.vz;
                mathBoundAngle(&ang);
                if (__builtin_abs(ang) < 512)
                {
                    D_801C34EC->unk122D0 += timerGetFrameTicks();
                    func_8016D6BC((AnimSteps *)D_801C34EC->unk122CC, on);
                    if (D_801C34EC->unk122D0 >= 71)
                    {
                        g = D_801C34EC;
                        g->unk122D0 = 0;
                        bonus = g->unk12318;
                        p->score += bonus;
                        p->unk80C += on;
                        if (g->unk12357)
                        {
                            p->score += 2500;
                        }
                        ((void (*)(void *, void *, void *))mathMulTransVec)(&p->unk738->mat, &v, &tv);
                        func_80124FC8(&D_801C34EC->unk122C8->pos, &tv, &v);
                        ((void (*)(void *, void *, void *))func_801544FC)(D_801C34EC->unk496C, vp, &p->unk1E4);
                        func_8010B62C(&D_801C34EC->unk6220, 104 - D_801C34EC->unk12320, 0);
                        v.vx = D_801C34EC->unk122C8->pos.vx;
                        v.vy = D_801C34EC->unk122C8->pos.vy;
                        v.vz = D_801C34EC->unk122C8->pos.vz + 80;
                        func_8011BC6C(vp, 0, 6, 14, 0, 0);
                        func_8011BC6C(vp, 0, 12, 14, 0, 0);
                        D_801C34EC->unk12344[D_801C34EC->unk12355] = on;
                        func_80125DA4(D_801C34EC);
                        if (p->unk820)
                        {
                            if (rand() & 1)
                            {
                                D_801C31CC.id = 50;
                            }
                            else
                            {
                                D_801C31CC.id = 51;
                            }
                            sound_call2(D_801C34EC->unk12794++, D_801C34F4);
                            {
                                Hud *hud = (Hud *)&D_801C34EC->unk6220;
                                hud->unk3E0[p->unk7CC] = 20;
                            }
                        }
                    }
                }
                else
                {
                    D_801C34EC->unk122D0 = 0;
                    func_8016D6BC((AnimSteps *)D_801C34EC->unk122CC, 2);
                }
            }
            c->hit = 0;
            p->unk53A = 0;
        }
        else
        {
            func_8010F5B8(p, i, 3);
            if ((u32)(kind - 300) < 100 && !obj->unk22)
            {
                c->hit = 0;
                p->unk208.vy >>= 1;
                continue;
            }
            spec = 0;
            if ((s16)c->unk1E == 501)
            {
                spec = 1;
            }
            else if ((s16)c->unk1E == 507)
            {
                spec = 1;
            }
            f = 0;
            if (!spec)
            {
                if (p->unkF4 == 100)
                {
                    f = 110;
                }
                else
                {
                    f = 200 - p->unkF4 * 90 / 100;
                }
            }
            ((void (*)(void *, s32, void *, void *, void *, s32))func_801256B0)(p->unk2C4, i, r48, r38, &p->unk244, f);
            p->unk539 = 1;
            ((void (*)(void *, void *, void *))func_80124F78)(r48, &p->unk460, &p->unk460);
            nhit++;
            ((void (*)(void *, void *, void *))func_80124FC8)(r38, push, push);
            p->unk506 = 0;
        }
    }
    if (nhit >= 2)
    {
        p->unk460.vx /= nhit;
        p->unk460.vy /= nhit;
        p->unk460.vz /= nhit;
        push->vx /= nhit;
        push->vy /= nhit;
        push->vz /= nhit;
    }
}

void func_8010EB6C(Player *p)
{
    Focus *h;
    SVECTOR v;
    s32 i, n, from;
    Player *o;
    s32 kind, id;

    if (p->unk829 != 0)
    {
        from = 4;
        n = p->unk738->unk48;
    }
    else
    {
        from = 1;
        n = 2;
    }
    for (i = from; i < n; i++)
    {
        if (p->unk2C8[i].hit != 0 && p->unkA4 == 0)
        {
            kind = p->unk2C8[i].unk1E;
            id = p->unk2C8[i].unk1C;
            if (kind >= 16 && kind < 288)
            {
                if (p->unk829 == 0)
                {
                    p->unk2C8[i].hit = 0;
                }
                else
                {
                    h = func_80124CBC(D_801C34EC);
                    h->pos = &p->unk1E4;
                    h->unk18 = p->unk7C4;
                    h->unk14 = 1;
                    if (p->unk53A != 0)
                    {
                        func_801253F4(&v, (VECTOR *)&p->unk460);
                    }
                    else
                    {
                        o = func_801244FC(D_801C34EC, func_801233B4(D_801C34EC, id));
                        if (func_8010ED2C(p, o) == 0)
                        {
                            continue;
                        }
                        func_8010F6C0(p, i, o);
                    }
                    p->unk508 = 0;
                    p->unk50A = kind;
                    func_8012A154(D_801C34F0, (Vec3 *)&v, 1, 1, p->unk2C8[i].unk1C, 0);
                }
            }
        }
    }
}

static inline s32 shk1(Player *a, Player *b, s32 full)
{
    return (a->unk7A4 < b->unk7A4 ? b->unk7A4 : a->unk7A4) * 255 / full;
}
s32 func_8010ED2C(Player *a, Player *b)
{
    Crasher ca;
    Crasher cb;
    s32 hit;
    s32 v;

    func_801253C8(&ca.rot, &a->unk1FC);
    ca.unk18 = &a->unk220;
    ca.unk1C = &a->unk244;
    ca.car = a->unk738;
    ca.last = a->unk4FC;
    ca.unk28 = a->unk23C;
    ca.mass = a->unkD0;
    ca.unk40 = a->unk160;
    ca.unk44 = a->unk508;
    ca.spun = 0;
    ca.unk4A = a->unkA4;
    func_801253C8(&cb.rot, &b->unk1FC);
    cb.unk18 = &b->unk220;
    cb.unk1C = &b->unk244;
    cb.car = b->unk738;
    cb.last = b->unk4FC;
    cb.unk28 = b->unk23C;
    cb.mass = b->unkD0;
    cb.unk40 = b->unk160;
    cb.unk44 = b->unk508;
    cb.spun = 0;
    cb.unk4A = b->unkA4;
    hit = func_8010FF5C(&ca, &cb);
    if (hit)
    {
        s32 full = a->unk25C;
        s32 shake = shk1(a, b, full);
        if (a->unk7B8 == 1)
        {
            if (a->unk508 > 60)
            {
                func_8012EEE8(a, 0, shake, 60);
            }
        }
        if (b->unk7B8 == 1)
        {
            if (b->unk508 > 60)
            {
                func_8012EEE8(b, 0, shake, 60);
            }
        }
        func_801253C8(&a->unk1FC, &ca.rot);
        a->unk208.vy = ca.speed;
        v = a->unk208.vy;
        a->unk7A4 = ABS(v);
        a->unk86 = 1;
        if (ca.unk4A != 0 && a->unkA4 == 0)
        {
            func_8013FD30(b, 5, 2, 3);
            func_80147764(a, 180);
            a->unk738->unkD = 0;
        }
        if (a->unk8B == 0)
        {
            a->unkA4 = ca.unk4A;
        }
        if (ca.turn != 0)
        {
            a->unk450 = a->unk738->rot.vz + ca.turn;
            mathBoundAngle(&a->unk450);
            a->unk537 = 1;
            a->unk50C = b->unk7A4 * 120 / b->unkD0;
            a->unk50C -= 30;
            if (a->unk50C < 0)
            {
                a->unk50C = 0;
            }
        }
        if (ca.spun && !ca.unk4A && !a->unk87 && !a->unk8B)
        {
            a->unk9A = 1;
            a->unk18E = ca.unk3C;
            if (ca.unk49)
            {
                a->unk214.vy = 1;
                a->unk190 = a->unk18E - 1024;
            }
            else
            {
                a->unk214.vy = -1;
                a->unk190 = a->unk18E + 1024;
            }
            mathBoundSAngle(&a->unk190);
            a->unk18C = 0;
            a->unk194 = 0;
            a->unk98 = 0;
        }
        func_801253C8(&b->unk1FC, &cb.rot);
        b->unk208.vy = cb.speed;
        v = b->unk208.vy;
        b->unk7A4 = ABS(v);
        b->unk86 = 1;
        b->unk85 = 1;
        if (cb.unk4A != 0 && b->unkA4 == 0)
        {
            func_8013FD30(a, 5, 2, 3);
            func_80147764(b, 180);
            b->unk738->unkD = 0;
        }
        if (b->unk8B == 0)
        {
            b->unkA4 = cb.unk4A;
        }
        if (cb.turn != 0)
        {
            b->unk450 = b->unk738->rot.vz + cb.turn;
            mathBoundAngle(&b->unk450);
            b->unk537 = 1;
            b->unk50C = a->unk7A4 * 120 / a->unkD0;
            b->unk50C -= 30;
            if (b->unk50C < 0)
            {
                b->unk50C = 0;
            }
        }
        if (cb.spun && !cb.unk4A && !b->unk87 && !b->unk8B)
        {
            b->unk9A = 1;
            b->unk18E = cb.unk3C;
            if (cb.unk49)
            {
                b->unk214.vy = -1;
                b->unk190 = b->unk18E - 1024;
            }
            else
            {
                b->unk214.vy = 1;
                b->unk190 = b->unk18E + 1024;
            }
            mathBoundSAngle(&b->unk190);
            b->unk18C = 0;
            b->unk194 = 0;
            b->unk98 = 0;
        }
        func_80110FC8((HdpPoints *)&a->unk2C4, (HdpPoints *)&b->unk2C4, a->unk738->unk48, b->unk738->unk48, a->unk7C0, b->unk7C0);
    }
    func_8010FDC4(a, (VECTOR *)&ca.push, ca.pushed);
    func_8010FDC4(b, (VECTOR *)&cb.push, cb.pushed);
    a->unk506 = 0;
    a->unk508 = 0;
    a->unk50A = b->unk7C0;
    a->unk4FC = b->unk738;
    b->unk508 = 0;
    b->unk50A = a->unk7C0;
    b->unk4FC = a->unk738;
    b->unk506 = 0;
    return hit;
}

s32 func_8010F3CC(Player *p, s32 *want, s32 *cur)
{
    s32 d, n, r;

    d = *want - *cur;
    mathBoundAngle(&d);
    if (p->unk6BC == 0)
    {
        if (ABS(d) < 22)
        {
            *cur = *want;
            r = 0;
        }
        else
        {
            n = func_80176C1C(*cur, *want, 5);
            if (p->unk50C != 0)
            {
                d = n - *cur;
                mathBoundAngle(&d);
                *want += d * 70 / 100;
                mathBoundAngle(want);
                p->unk50C -= p->unk7D4;
                if (p->unk50C < 0)
                {
                    p->unk50C = 0;
                }
            }
            *cur = n;
            r = 1;
        }
    }
    else
    {
        r = 0;
    }
    return r;
}

s32 func_8010F52C(void *unused, u8 *to, u8 *cur, u8 *on)
{
    s32 t;

    if (*on)
    {
        t = *to;
    }
    else
    {
        t = 0x80;
    }
    *cur = func_80176CBC(*cur, t, 5);
    if (*cur == t && t != 0x80)
    {
        *on = 0;
    }
    return *cur != 0x80;
}

void func_8010F5B8(Player *p, s32 i, s32 v)
{
    s32 d, t;
    HdpPoint *h = &((HdpPoints *)p->unk2C4)->pts[i];

    t = h->depth + v;
    d = -h->nx * t >> 12;
    func_8010F7A4(p, &d, &p->unk46C[0]);
    p->unk1E4.vx += d;
    d = -h->ny * t >> 12;
    func_8010F7A4(p, &d, &p->unk46C[1]);
    p->unk1E4.vy += d;
    d = -h->nz * t >> 12;
    func_8010F7A4(p, &d, &p->unk46C[2]);
    p->unk1E4.vz += d;
}

void func_8010F6C0(Player *a, s32 i, Player *b)
{
    Vec3 d;
    HdpPoint *p = &((HdpPoints *)a->unk2C4)->pts[i];
    s32 n = p->depth + 2;

    d.vx = -p->nx * n >> 13;
    d.vy = -p->ny * n >> 13;
    d.vz = -p->nz * n >> 13;
    a->unk1E4.vx += d.vx;
    a->unk1E4.vy += d.vy;
    a->unk1E4.vz += d.vz;
    b->unk1E4.vx -= d.vx;
    b->unk1E4.vy -= d.vy;
    b->unk1E4.vz -= d.vz;
}

/* move what a has into b, at most as much as cancels it */
void func_8010F7A4(void *unused, s32 *a, s32 *b)
{
    if (*b * *a >= 0)
    {
        if (__builtin_abs(*a) > __builtin_abs(*b))
        {
            *a = *a - *b;
        }
        else
        {
            *a = 0;
        }
    }
    *b = *b + *a;
}

void func_8010F828(Player *p, Vec3 *v, Vec3 *w)
{
    VECTOR back;
    VECTOR dir;
    s32 turn;
    s32 speed;
    s32 a;
    s32 i;
    s32 n;
    s32 off;
    s32 x;
    s32 old;
    Wheel *wl;

    back.vx = -w->vx;
    back.vy = -w->vy;
    back.vz = -w->vz;
    if (p->unk7B8 == 2)
    {
        func_8010FCFC((UDEC *)p, w);
    }
    if (back.vz < -2000)
    {
        for (i = 0; i < 4; i++)
        {
            wl = &p->wheels[i];
            if (wl->unk4C != 0)
            {
                if (wl->unk36 > -10)
                {
                    wl->unk36 = -10;
                }
            }
        }
    }
    old = p->unk1FC.vz;
    func_80125130((VECTOR *)v, &dir);
    p->unk1FC.vz = dir.vz;
    turn = p->unk1FC.vz - p->unk1F8;
    if (p->unk208.vy < 0)
    {
        turn += 2048;
    }
    mathBoundAngle(&turn);
    speed = p->unk7A4 * 40 / (p->unkD0 >> 2);
    a = ABS(turn);
    if (a > 1024)
    {
        if (turn > 0)
        {
            turn -= 1024;
            p->unk1FC.vz -= 1024;
        }
        else
        {
            turn += 1024;
            p->unk1FC.vz += 1024;
        }
        mathBoundAngle(&turn);
        mathBoundAngle(&p->unk1FC.vz);
        p->unk208.vy = 0;
    }
    else
    {
        speed = speed * a / 2048;
    }
    if (w->vz < -2400 && (back.vx != 0 || back.vy != 0))
    {
        func_8010FDC4(p, &back, speed);
    }
    else
    {
        back.vz = 0;
        func_8010FDC4(p, &back, 40);
    }
    off = ABS(turn);
    if ((p->unkAF != 0 && turn < 0) || (p->unkAE != 0 && turn > 0))
    {
        func_8010FDC4(p, &back, 32);
        turn = 0;
        p->unk208.vy -= p->unk208.vy >> 2;
    }
    speed = 100;
    if (p->unk7A4 < p->unkD0 >> 2)
    {
        speed = p->unk7A4 * speed / (p->unkD0 >> 2);
    }
    turn = turn * speed / 100;
    if (turn != 0)
    {
        p->unk537 = 1;
        p->unk50C = 0;
        p->unk450 = p->unk1F8 + turn;
    }
    if (p->unkF4 == 100)
    {
        p->unk532 = 110;
    }
    else
    {
        p->unk532 = -56 - p->unkF4 * 90 / 100;
    }
    n = (200 - (s8)p->unk532) * p->unk208.vy / 100;
    x = off;
    if (x > 2048)
    {
        x = n;
    }
    else
    {
        x = x * n / 2048;
    }
    p->unk208.vy -= x;
    p->unk260 = 0;
    p->unk86 = 1;
    if (p->unk508 > 60 && p->unk7B8 == 1)
    {
        x = p->unk23C - p->unk208.vy;
        func_8012EEE8(p, 0, ABS(x) * 255 / p->unk25C, 60);
    }
}

void func_8010FCF0(Player *p, s32 v)
{
    p->unk500 = v;
}

void func_8010FCFC(UDEC *a, Vec3 *v)
{
    Vec3 d, w;
    Focus *f;

    func_80125050(&a->unk1E4, a->unk38, &d);
    func_801253C8(&w, v);
    if (d.vx * w.vx + d.vy * w.vy + d.vz * w.vz > 0)
    {
        f = &D_801C34EC->focus;
        if (f->unk1C >= 0)
        {
            a->unk914 = f->unk1C;
            func_80147A6C(a, -800);
        }
    }
}

void func_8010FDC4(Player *p, VECTOR *v, s32 speed)
{
    while (v->vx > 16383 || v->vx < -16383 || v->vy > 16383 || v->vy < -16383 || v->vz > 16383 || v->vz < -16383)
    {
        v->vx >>= 2;
        v->vy >>= 2;
        v->vz >>= 2;
    }
    VectorNormal(v, (VECTOR *)&p->unk454);
    if (speed < 0)
    {
        speed = 0;
    }
    p->unk504 = speed;
}

void func_8010FEB8(Player *p, Player *q)
{
    Vec3 dir;

    func_8013FD30(p, 3, 2, 2);
    func_8013FD30(q, 4, 2, 2);
    if (q->unk7A4 < p->unkCC)
    {
        q->unk86 = 1;
        q->unk208.vy = q->unkCC;
        func_80125130((VECTOR *)func_80123488((Vec3(*)[8])D_801C34EC, q->unk7C8, p->unk7C8), (VECTOR *)&dir);
        q->unk1FC.vz = dir.vz;
    }
}

static inline void soundAt(Vec3 *pos)
{
    D_801C3100.vx = pos->vx;
    D_801C3100.vy = pos->vy;
    D_801C3100.vz = pos->vz;
    D_801C31CC.pos = &D_801C3100;
}
s32 func_8010FF5C(Crasher *a, Crasher *b)
{
    VECTOR sum;
    VECTOR va;
    VECTOR vb;
    s32 toB, toA, apart, n;
    s32 ret;
    s32 headA, headB, ticks, shareA, shareB, speed, mass, vol;
    u8 aHits;
    Player *p;

    if (a->unk4A != 0 || b->unk4A != 0)
    {
        ret = 0;
    }
    else
    {
        s32 atB, atA;

        ret = 1;
        func_80125050(b->unk18, a->unk18, &a->push);
        func_80125050(a->unk18, b->unk18, &b->push);
        ticks = PER_TICK(390);
        if (ABS(a->unk28) > ticks)
        {
            headA = a->rot.vz;
        }
        else
        {
            headA = a->car->rot.vz;
        }
        if (ABS(b->unk28) > ticks)
        {
            headB = b->rot.vz;
        }
        else
        {
            headB = b->car->rot.vz;
        }
        atB = ratan2(b->push.vx, b->push.vy);
        atA = ratan2(a->push.vx, a->push.vy);
        toB = atB - headA;
        mathBoundAngle(&toB);
        toA = atA - headB;
        mathBoundAngle(&toA);
        if (ABS(a->unk28) > ABS(b->unk28) * 2)
        {
            aHits = 1;
        }
        else if (ABS(b->unk28) > ABS(a->unk28) * 2)
        {
            aHits = 0;
        }
        else
        {
            aHits = ABS(toB) < ABS(toA);
        }
        if (aHits)
        {
            if (a->car->obj->hdr.f.type == 0xD0 && ABS(toB) < 341)
            {
                if (ABS(a->unk28) > PER_TICK(2925))
                {
                    b->unk4A = 1;
                    b->turn = 0;
                    b->pushed = 1;
                    soundSetIds(72);
                    soundAt(&b->car->pos);
                    func_8013BDCC((s32 *)D_801C34F4, 0, 0);
                }
            }
        }
        else
        {
            if (b->car->obj->hdr.f.type == 0xD0 && ABS(toA) < 341)
            {
                if (ABS(b->unk28) > PER_TICK(2925))
                {
                    a->unk4A = 1;
                    a->turn = 0;
                    a->pushed = 1;
                    soundSetIds(72);
                    soundAt(&b->car->pos);
                    func_8013BDCC((s32 *)D_801C34F4, 0, 0);
                }
            }
        }
        shareA = a->unk40 * 100 / (a->unk40 + b->unk40);
        shareB = 100 - shareA;
        if (shareB < shareA)
        {
            shareB = shareB * 100 / shareA;
            shareA = 100;
        }
        else
        {
            shareA = shareA * 100 / shareB;
            shareB = 100;
        }
        va.vx = a->unk1C->vx * shareA;
        va.vy = a->unk1C->vy * shareA;
        va.vz = a->unk1C->vz * shareA;
        vb.vx = b->unk1C->vx * shareB;
        vb.vy = b->unk1C->vy * shareB;
        vb.vz = b->unk1C->vz * shareB;
        sum.vx = (va.vx + vb.vx) / 200;
        sum.vy = (va.vy + vb.vy) / 200;
        sum.vz = (va.vz + vb.vz) / 200;
        func_80125130(&sum, (VECTOR *)&a->rot);
        func_801253C8(&b->rot, &a->rot);
        speed = func_80125094((Vec3 *)&sum, 0);
        if (speed < (s16)timerGetFrameTicks() * 1950 / 1000)
        {
            speed = (s16)timerGetFrameTicks() * 1950 / 1000;
        }
        speed <<= 6;
        a->speed = speed;
        b->speed = speed;
        mass = a->mass < b->mass ? b->mass : a->mass;
        a->speed = func_801254B0(a->speed, mass);
        b->speed = func_801254B0(b->speed, mass);
        a->pushed = speed * 120 / mass;
        if (aHits)
        {
            apart = b->car->rot.vz - a->car->rot.vz;
        }
        else
        {
            apart = a->car->rot.vz - b->car->rot.vz;
        }
        mathBoundAngle(&apart);
        if (ABS(apart) < 1024)
        {
            a->pushed = a->pushed * ABS(apart) / 1024;
        }
        b->pushed = a->pushed;
        a->turn = 0;
        b->turn = 0;
        if (aHits)
        {
            s32 power, off, gap, least;

            if (a->car->obj->hdr.f.type == 0x90)
            {
                if (func_80124A94(D_801C34EC, a->car->obj->hdr.f.unk2, &n))
                {
                    p = func_801244FC(D_801C34EC, n);
                    func_80152434((U17DC *)D_801C34EC->unk496C, a->car, (Obj **)b->car, p->unk78);
                }
            }
            if (a->speed > a->unk28)
            {
                a->speed = a->unk28;
            }
            b->turn = b->rot.vz - b->car->rot.vz;
            mathBoundAngle(&b->turn);
            if (toB * b->turn < 0)
            {
                if (ABS(b->turn) < 512)
                {
                    if (b->turn < 0)
                    {
                        b->turn += 1024;
                    }
                    else
                    {
                        b->turn -= 1024;
                    }
                }
                else
                {
                    b->turn += 2048;
                }
                mathBoundAngle(&b->turn);
            }
            power = 100;
            if (a->mass != 0)
            {
                power = ABS(a->unk28) * (shareA << 1) / a->mass;
                if (power > 100)
                {
                    power = 100;
                    b->pushed *= 2;
                }
            }
            b->turn = b->turn * power / 100;
            off = ABS(toB);
            if (off < 227)
            {
                b->turn = b->turn * off / 227;
                b->speed += b->speed >> 1;
                if (a->mass != 0)
                {
                    gap = ABS(apart);
                    if (gap > 682 && gap < 1365)
                    {
                        if (shareA != 0)
                        {
                            least = (a->mass * 3 >> 2) * shareB / shareA;
                        }
                        else
                        {
                            least = a->mass * 8;
                        }
                        if (least < a->unk28)
                        {
                            b->spun = 1;
                            b->unk3C = a->rot.vz;
                            if (apart < 0)
                            {
                                b->unk49 = 1;
                            }
                            else
                            {
                                b->unk49 = 0;
                            }
                        }
                    }
                }
            }
            else
            {
                b->speed -= b->speed >> 2;
                a->speed += a->speed >> 2;
            }
            if (shareB < 50)
            {
                b->speed += b->speed >> 1;
            }
            vol = a->speed * 127 / a->mass;
            if (vol > 127)
            {
                vol = 127;
            }
        }
        else
        {
            s32 power, off, gap, least;

            if (b->car->obj->hdr.f.type == 0x90)
            {
                if (func_80124A94(D_801C34EC, b->car->obj->hdr.f.unk2, &n))
                {
                    p = func_801244FC(D_801C34EC, n);
                    func_80152434((U17DC *)D_801C34EC->unk496C, b->car, (Obj **)a->car, p->unk78);
                }
            }
            if (b->speed > b->unk28)
            {
                b->speed = b->unk28;
            }
            a->turn = a->rot.vz - a->car->rot.vz;
            mathBoundAngle(&a->turn);
            if (toA * a->turn < 0)
            {
                if (ABS(a->turn) < 512)
                {
                    if (a->turn < 0)
                    {
                        a->turn += 1024;
                    }
                    else
                    {
                        a->turn -= 1024;
                    }
                }
                else
                {
                    a->turn += 2048;
                }
                mathBoundAngle(&a->turn);
            }
            power = 100;
            if (b->mass != 0)
            {
                power = ABS(b->unk28) * (shareB << 1) / b->mass;
                if (power > 100)
                {
                    power = 100;
                    a->pushed *= 2;
                }
            }
            a->turn = a->turn * power / 100;
            off = ABS(toA);
            if (off < 227)
            {
                a->turn = a->turn * off / 227;
                a->speed += a->speed >> 1;
                if (b->mass != 0)
                {
                    gap = ABS(apart);
                    if (gap > 682 && gap < 1365)
                    {
                        if (shareB != 0)
                        {
                            least = (b->mass * 3 >> 2) * shareA / shareB;
                        }
                        else
                        {
                            least = b->mass * 8;
                        }
                        if (least < b->unk28)
                        {
                            a->spun = 1;
                            a->unk3C = b->rot.vz;
                            if (apart < 0)
                            {
                                a->unk49 = 1;
                            }
                            else
                            {
                                a->unk49 = 0;
                            }
                        }
                    }
                }
            }
            else
            {
                a->speed -= a->speed >> 2;
                b->speed += b->speed >> 2;
            }
            if (shareA < 50)
            {
                a->speed += a->speed >> 1;
            }
            vol = b->speed * 100 / b->mass;
            if (vol > 100)
            {
                vol = 100;
            }
        }
        if (a->unk4A != 0 || b->unk4A != 0)
        {
            a->speed >>= 2;
            b->speed >>= 2;
            vol = 100;
            a->pushed = 1;
            b->pushed = 1;
        }
        soundSetId(8);
        D_801C31CC.idx = a->car->obj->hdr.f.unk2;
        D_801C31CC.unk18 = vol;
        soundAt(&a->car->pos);
        func_8013BDCC((s32 *)D_801C34F4, 0, 0);
    }
    return ret;
}

void func_80110FC8(HdpPoints *a, HdpPoints *b, s32 na, s32 nb, s32 ida, s32 idb)
{
    s32 i;

    for (i = 0; i < na; i++)
    {
        if (a->pts[i].hit != 0)
        {
            if (b->pts[i].unk1E == idb)
            {
                a->pts[i].hit = 0;
            }
        }
    }
    for (i = 0; i < nb; i++)
    {
        if (b->pts[i].hit != 0)
        {
            if (b->pts[i].unk1E == ida)
            {
                b->pts[i].hit = 0;
            }
        }
    }
}

} /* extern "C" */
