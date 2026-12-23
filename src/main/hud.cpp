#include "hud.h"
#include "car.h"
#include "engine_anim.h"
#include "engine_font.h"
#include "engine_interp.h"
#include "engine_math.h"
#include "game_main.h"
#include "game_mode.h"
#include "sdk.h"
#include "timer.h"
#include "view.h"
#include "world.h"
#ifdef PLATFORM_PC
#include "rt_tween.h"
#endif

extern "C"
{

s32 D_801807B8[18] = {
    -336, -336, -352, -256, -264, -304, -272, -280, -280, -264, -264, -264, -384, -400, -560, -320, -320,
    0};

s32 D_80180800[18] = {104, 80, 112, 88, 80, 96, 80, 80, 88, 80, 80, 80, 112, 152, 240, 96, 96, 0};

s32 D_80180848[18] = {
    -312, -320, -312, -256, -248, -256, -264, -256, -264, -256, -272, -384, -304, -360, -400, -400, -400,
    0};

s32 D_80180890[18] = {56, 56, 72, 56, 48, 48, 48, 48, 56, 48, 48, 96, 56, 104, 240, 104, 104, 0};
s32 D_801808D8[18] = {480, 480, 560, 440, 400, 480, 400, 400, 320, 440, 400, 440, 480, 480, 8, 480, 480, 0};

s32 D_80180920[27] = {
    1120, 1360, 1440, 600, 560, 800, 560, 560, 480, 680, 560, 560, 560, 560, 8, 560, 560, 0,
    (s32) "SPECIAL", (s32) "STINGERS", (s32) "BLASTER", (s32) "STALKER", (s32) "SCORCHER", (s32) "METEOR",
    (s32) "EJECTOR", (s32) "REMOTE", (s32) "PROWLER"};

#ifdef PLATFORM_PC
char *D_8018098C[110] = {
#else
char *D_8018098C[108] = {
#endif
    " ",
    "1 Auto Merc Left",
    "2 Auto Mercs Left",
    "3 Auto Mercs Left",
    "4 Auto Mercs Left",
    "5 Auto Mercs Left",
    "6 Auto Mercs Left",
    "7 Auto Mercs Left",
    "8 Auto Mercs Left",
    "9 Auto Mercs Left",
    "10 Auto Mercs Left",
    "11 Auto Mercs Left",
    "12 Auto Mercs Left",
    "Picked up $250!",
    "Picked up $500!",
    "Picked up $1250!",
    "Picked up $2500!",
    "Stingers Loaded!",
    "Blasters Loaded!",
    "Stalkers Loaded!",
    "Scorchers Loaded!",
    "Meteors Loaded!",
    "Ejectors Loaded!",
    "RLBs Loaded!",
    "Prowlers Loaded!",
    "Machine Gun Upgrade!",
    "Weapon Bay Full!",
    "Stingers Upgraded!",
    "Blasters Upgraded!",
    "Stalkers Upgraded!",
    "Scorchers Upgraded!",
    "Meteors Upgraded!",
    "Ejectors Upgraded!",
    "RLBs Upgraded!",
    "Prowlers Upgraded!",
    "Health Recharged!",
    "Pickup Tourist!",
    "Tourist on the Loose!",
    "Head for a Photo Op!",
    "Meat Wagon has Tourist!",
    "Angel has Tourist!",
    "Pyro has Tourist!",
    "BioHazard has Tourist!",
    "Intruder has Tourist!",
    "Ozone has Tourist!",
    "Bunny has Tourist!",
    "Rock'n Rule has Tourist!",
    "Gator Bait has Tourist!",
    "Sidewinder has Tourist!",
    "Vermin has Tourist!",
    "Shield Combo!",
    "Stun Combo!",
    "Cash Suck Combo!",
    "Rear Fire Combo!",
    "Mine Combo!",
    "God Mode!",
    "Invulnerable Mode!",
    "Infinite Weapons Mode!",
    "Upgrade Weapons Mode!",
    "Quick Cash!",
    "God Mode Off!",
    "Invulnerable Mode Off!",
    "Infinite Weapons Off!",
    "Upgrades Off!",
    "Embarassing!",
    "Man You Suck!",
    "That the best you got?",
    "Get that crap outta here!",
    "Sad, really sad!",
    "Stings doesn't it?",
    "That's it, you're fired!",
    "Up Yours!",
    "Dead Meat!",
    "Last rites anyone?",
    "Nice little fire isn't it?",
    "Exterminated!",
    "Holy Explosion RatMan!",
    "Ozoned!",
    "Take yer humpin' dogs with ya!",
    "Elvis has Left the Building!",
    "Fried Chicken!",
    "Never did like snakes!",
    "He just didn't measure up!",
    "12th car dead",
    "Little flat?",
    "Spin on that for awhile!",
    "Hey Big Daddy!",
    "Secret char 1 dead",
    "Secret char 2 dead",
    "Machine Gun Upgrade Lost!",
    "End of Tour!",
    "Cash Kill $2500",
    "It was an accident right?",
    "Quit is your only option!",
    "Cheats Enabled",
    "Cheats Disabled",
    "No Money, No Play!",
    "Gambling is a Sin!",
    "No Photo Ops left.",
    "1 Photo Op Left.",
    "2 Photo Ops Left.",
    "3 Photo Ops Left.",
    "4 Photo Ops Left.",
    "5 Photo Ops Left.",
    "Goliath on the Loose!",
    "Mega Guns Mode!",
    "Hornet's Nest Mode!",
    "Fire and Brimstone Mode!"
#ifdef PLATFORM_PC
    ,
    "YOU NEED 1000 CASH.", /* 108 */
    "YOU NEED 2000 CASH."
#endif
};

static U14 D_801C3FA8;

/* the texts D_8018098C points to */
void func_80100EF0(s32 a0, s32 i, s32 a, s32 b, s32 c)
{
    Stats *st;

    if (func_80133040() != 0)
    {
        D_80180848[i] = a;
        D_80180890[i] = b;
    }
    else
    {
        D_801807B8[i] = a;
        D_80180800[i] = b;
    }
    D_801808D8[i] = c;
    st = &D_801C34EC->unk6220;
    func_801011E4((Hud *)st->vals, a0, st->vals[a0], 0);
}

void func_80100FBC(Hud *v)
{
    s32 i;

    for (i = 0; i < 2; i++)
    {
        v->unk390[i] = func_801793A4(i);
        v->players[i] = 0;
        if (v->unk390[i] != 0)
        {
            v->unk390[i]->unk48 = 3;
            func_80125518(&v->unk390[i]->unk4C, 0, -56, 0);
            func_80125518(&v->unk390[i]->unk54, 88, 0, 0);
            func_80125518(&v->unk390[i]->unk5C, -88, 0, 0);
            func_80125518(&v->unk390[i]->unk64, 0, 0, 40);
            func_80125518(&v->unk390[i]->unk6C, 0, 0, -40);
            v->unk8[i].unk190 = 0;
            v->unk380[i].vy = 0;
        }
        func_801011E4((Hud *)v, i, 1, 0);
        v->unk3D8[i] = 0;
        v->unk3E8[i] = 0;
        v->mode[i] = 1;
        v->unk3EC[i] = 0;
        v->unk3EE[i] = 1;
        v->unk3D0[i] = 0;
        v->unk3F0[i] = 0;
        v->unk3F2[i] = 0;
        v->unk3E0[i] = 0;
        v->unk3F4[i] = 1;
    }
    func_80103608(v);
    v->unk3CC = 1;
    v->unk3A8 = 2;
    v->unk1AE4 = 0;
}

void func_80101144(Hud *p, s32 v)
{
    p->unk3CC = v;
}

void func_80101150(Hud *p, u32 i, Player *pl)
{
    if (i < 2 && pl)
    {
        Player *o = p->players[i];

        if (o)
        {
            o->unk7CC = i;
            o->unk820 = 0;
        }
        p->players[i] = pl;
        o = p->players[i];
        o->unk7CC = i;
        o->unk820 = 1;
        func_801011E4((Hud *)p, i, p->mode[i], 0);
        p->unk3F4[i] = 1;
    }
}

void func_801011E4(Hud *h, s32 i, s32 mode, Car *obj)
{
    s32 dx = 0;
    s32 who;
    s32 big;

    if (i < 2)
    {
        if (i == 1)
        {
            dx = -40;
        }
        if (h->mode[i] == 5)
        {
            h->unk3F4[i] = 1;
        }
        h->mode[i] = mode;
        if (h->unk390[i] == 0 || h->players[i] == 0)
        {
            return;
        }
        {
            Player *p = h->players[i];
            h->unk398[i] = obj;
            big = p->unk7C0 == 256 || p->unk7C0 == 272 || (p->unk7C0 == 240 && p->unk10C < 250);
        }
        if (big)
        {
            if (h->mode[i] != 5)
            {
                h->mode[i] = 3;
            }
        }
        who = (h->players[i]->unk7C0 >> 4) - 1;
        switch (h->mode[i])
        {
        case 4:
            h->unk3AC[i] = D_80180848[who] + dx;
            h->unk3B4[i] = D_80180890[who];
            break;
        case 0:
            h->unk3AC[i] = D_801807B8[who] + 160;
            if (h->unk3AC[i] > -152)
            {
                h->unk3AC[i] = -152;
            }
            h->unk3B4[i] = D_80180800[who] - 32;
            if (h->unk3B4[i] < 64)
            {
                h->unk3B4[i] = 64;
            }
            break;
        case 2:
            h->unk3AC[i] = D_801807B8[who] - 128;
            h->unk3B4[i] = D_80180800[who] + 40;
            break;
        case 3:
        {
            Player *p = h->players[i];
            h->unk3AC[i] = -400;
            h->unk3B4[i] = 400;
            if (p->unk7C0 == 240)
            {
                if (p->unk10C > 250)
                {
                    h->unk3AC[i] -= 160;
                    h->unk3B4[i] += 280;
                }
            }
            else if (p->unk7C0 == 272 || p->unk7C0 == 256)
            {
                h->unk3AC[i] += 160;
                h->unk3B4[i] -= 320;
            }
            func_801254DC(&h->unk338[i], 0, h->unk3AC[i], h->unk3B4[i]);
            func_801254DC(&h->unk350[i], 0, h->unk3AC[i], h->unk3B4[i]);
            break;
        }
        case 6:
            switch (D_801C34EC->unk7D8)
            {
            case 3:
            case 4:
            case 5:
                h->unk3AC[i] = D_80180848[who] + dx;
                h->unk3B4[i] = D_80180890[who];
                h->mode[i] = 4;
                break;
            default:
                h->unk3AC[i] = D_801807B8[who];
                h->unk3B4[i] = D_80180800[who];
                h->mode[i] = 1;
                break;
            }
            func_801254DC(&h->unk350[i], 0, h->unk3AC[i], h->unk3B4[i]);
            func_801254DC(&h->unk338[i], 0, h->unk3AC[i], h->unk3B4[i]);
            func_80125518(&h->unk380[i], (s16)h->players[i]->unk1F0, 0, 0);
            break;
        case 1:
        case 5:
        default:
            h->unk3AC[i] = D_801807B8[who];
            h->unk3B4[i] = D_80180800[who];
            func_80125464(&h->unk380[i], &h->unk390[i]->rot);
            break;
        }
        {
            Player *p = h->players[i];
            if (p->unk7C0 == 240)
            {
                if (h->mode[i] != 3)
                {
                    if (p->unk10C > 125)
                    {
                        h->unk3B4[i] -= 360;
                    }
                }
            }
        }
        h->unk3BC[i] = D_801808D8[who];
        h->unk3C4[i] = D_80180920[who];
    }
}

void func_80101750(Hud *p, s32 i, u8 v)
{
    p->unk3EC[i] = v;
    p->unk8[i].unk190 = 1;
}

#ifdef NON_MATCHING
/* move the camera of every view, and keep it out of the walls */
void func_80101780(Hud *h)
{
    MATRIX m;
    VECTOR v;
    VECTOR w;
    VECTOR old;
    SVECTOR rot;
    s32 a;
    s32 dist;
    s32 step;
    s32 k;
    s32 n;
    s32 i;
    HdpPoint *pt;
    s32 d;

    h->buf ^= 1;
    for (i = 0; i < h->unk3CC; i++)
    {
        Car *cs = h->unk390[i];
        Player *p = h->players[i];

        if (h->unk3D0[i] > 0)
        {
            h->unk3D0[i] -= (s16)timerGetFrameTicks();
            if (h->unk3D0[i] < 0)
            {
                h->unk3D0[i] = 0;
            }
            continue;
        }
        if (h->unk3F0[i] != 0 || h->unk3F2[i] != 0)
        {
            if (h->unk3F2[i] != 0)
            {
                func_801032C8(h, i);
            }
            func_80102F48(h, i);
            continue;
        }
        if (h->mode[i] == 3)
        {
            s32 far;

            rot.vx = 0;
            rot.vy = 0;
            rot.vz = p->unk738->rot.vz;
            RotMatrixYXZ(&rot, &m);
            dist = func_801250C8(&p->unk738->pos, &cs->pos);
            if (dist > 800)
            {
                dist = 800;
            }
            v.vx = 0;
            v.vy = dist;
            v.vz = 0;
            mathMulTransVec(&m, &v, &w);
            func_80124FC8(&p->unk738->pos, (Vec3 *)&w, (Vec3 *)&w);
            func_801250FC(&cs->pos, (Vec3 *)&w, &w);
            if (h->unk8[i].unk190 < 60)
            {
                step = 10 - h->unk8[i].unk190 / 12;
            }
            else
            {
                step = 5;
            }
            cs->rot.vx = func_80176C1C(cs->rot.vx, w.vx, step);
            cs->rot.vz = func_80176C1C(cs->rot.vz, w.vz, step);
            cs->rot.vy = 0;
            RotMatrixYXZ(&cs->rot, &cs->mat);
            func_801254DC(&h->unk350[i], 0, h->unk3AC[i], h->unk3B4[i]);
            if (h->players[i]->unk208.vy < 0)
            {
                h->unk350[i].vy += h->players[i]->unk7A4 * h->unk3AC[i] / h->players[i]->unkCC;
            }
            if (h->unk3EC[i] != 0)
            {
                if (h->unk8[i].unk190 < 600)
                {
                    h->unk8[i].unk190++;
                }
                func_801253C8((Vec3 *)&old, &cs->pos);
                mathMulTransVec(&m, (VECTOR *)&h->unk350[i], &w);
                func_80124FC8(&p->unk738->pos, (Vec3 *)&w, &cs->pos);
                func_801683EC(cs, (HdpPoints *)&h->unk8[i], 1, (s32)&p->unk1C4, (s32)&p->unk1E4);
                func_801253C8(&cs->pos, (Vec3 *)&old);
                v.vx = 0;
                v.vy = 0;
                v.vz = 0;
                h->unk8[i].unk194 = 0;
                for (k = 0; k < 3; k++)
                {
                    pt = &h->unk8[i].pts[k];
                    if (pt->hit != 0)
                    {
                        if (func_80102710(h, i, k, pt))
                        {
                            pt->hit = 0;
                        }
                        else
                        {
                            h->unk8[i].unk190 = 0;
                            d = pt->depth;
                            if (h->unk8[i].unk194 == 0)
                            {
                                h->unk8[i].unk194 = 1;
                                v.vx = -pt->nx * d >> 12;
                                v.vy = -pt->ny * d >> 12;
                                v.vz = -pt->nz * d >> 12;
                            }
                            else
                            {
                                w.vx = -pt->nx * d >> 12;
                                w.vy = -pt->ny * d >> 12;
                                w.vz = -pt->nz * d >> 12;
                                JOIN_PUSH(v.vx, w.vx);
                                JOIN_PUSH(v.vy, w.vy);
                                JOIN_PUSH(v.vz, w.vz);
                            }
                        }
                    }
                }
                if (h->unk8[i].unk194 != 0)
                {
                    mathMulVec(&cs->mat, &v, &w);
                    h->unk350[i].vx += w.vx;
                    h->unk350[i].vy += w.vy;
                    h->unk350[i].vz += w.vz;
                }
            }
            mathMulTransVec(&m, (VECTOR *)&h->unk350[i], &w);
            func_80124FC8(&p->unk738->pos, (Vec3 *)&w, (Vec3 *)&w);
            if (h->unk3F4[i] != 0)
            {
                cs->pos.vx = w.vx;
                cs->pos.vy = w.vy;
                cs->pos.vz = w.vz;
                v.vx = 0;
                v.vy = dist;
                v.vz = 0;
                mathMulTransVec(&m, &v, &w);
                func_80124FC8(&p->unk738->pos, (Vec3 *)&w, (Vec3 *)&w);
                func_801250FC(&cs->pos, (Vec3 *)&w, &w);
                cs->rot.vx = w.vx;
                cs->rot.vy = 0;
                cs->rot.vz = w.vz;
                h->unk3F4[i] = 0;
            }
            else
            {
                cs->pos.vx = func_80176CBC(cs->pos.vx, w.vx, step);
                cs->pos.vy = func_80176CBC(cs->pos.vy, w.vy, step);
                a = cs->pos.vz - w.vz;
                if (ABS(a) > 320)
                {
                    step = 5;
                }
                else
                {
                    step = ABS(a) / 64;
                }
                cs->pos.vz = func_80176CBC(cs->pos.vz, w.vz, step);
            }
            func_80125050(&p->unk738->pos, &cs->pos, (Vec3 *)&v);
            mathMulVec(&cs->mat, &v, (VECTOR *)&h->unk338[i]);
            far = func_80120EB4(D_801C34EC, &h->players[i]->unk1E4);
            if (D_801C34EC->unk12688 == 3)
            {
                if (h->players[i]->unk1E4.vz > 8000)
                {
                    far = 14400;
                }
            }
            if (h->players[i]->unk1E4.vz > far)
            {
                h->players[i]->unk1E4.vz = far;
                h->players[i]->unk1F0 = func_80176CBC(h->players[i]->unk1F0, 227, 5);
            }
        }
        else if (h->mode[i] == 5)
        {
            a = cs->rot.vx - h->unk398[i]->rot.vx;
            mathBoundAngle(&a);
            if (ABS(a) > 1024)
            {
                cs->rot.vx += 2048;
                mathBoundSAngle(&cs->rot.vx);
                cs->rot.vz += 2048;
                mathBoundSAngle(&cs->rot.vz);
            }
            cs->rot.vx = func_80176C1C(cs->rot.vx, h->unk398[i]->rot.vx, 3);
            cs->rot.vz = func_80176C1C(cs->rot.vz, h->unk398[i]->rot.vz, 3);
            cs->rot.vy = 0;
            RotMatrixYXZ(&cs->rot, &cs->mat);
            v.vx = 0;
            v.vy = 0;
            v.vz = 120;
            mathMulTransVec(&h->unk398[i]->mat, &v, &w);
            func_80124FC8(&h->unk398[i]->pos, (Vec3 *)&w, (Vec3 *)&w);
            cs->pos.vx = func_80176CBC(cs->pos.vx, w.vx, 3);
            cs->pos.vy = func_80176CBC(cs->pos.vy, w.vy, 3);
            cs->pos.vz = func_80176CBC(cs->pos.vz, w.vz, 3);
        }
        else
        {
            timerGetFrameTicks();
            if (h->unk8[i].unk190 != 0)
            {
                if (p->unk86 != 0)
                {
                    s32 x = (p->unk214.vz >> 3) * h->unk3C4[i] / p->unkE0;
                    if (h->unk3A8 == 1 || p->unkA5 != 0)
                    {
                        x >>= 1;
                    }
                    h->unk350[i].vx = func_80176CBC(h->unk350[i].vx, x, 5);
                }
                else
                {
                    s32 half = 0;

                    h->unk350[i].vx = (p->unk214.vz >> 3) * h->unk3BC[i] / p->unkE0;
                    if (h->unk3A8 == 1)
                    {
                        half = 1;
                    }
                    else if (p->unkA5 != 0)
                    {
                        half = 1;
                    }
                    if (half)
                    {
                        h->unk350[i].vx >>= 1;
                    }
                }
                h->unk350[i].vy = h->unk3AC[i];
                if (h->unk350[i].vz != h->unk3B4[i])
                {
                    h->unk350[i].vz = func_80176CBC(h->unk350[i].vz, h->unk3B4[i], 5);
                }
            }
            func_801029F4(h, i);
            if (h->unk3EC[i] != 0)
            {
                if (h->unk8[i].unk190 < 600)
                {
                    h->unk8[i].unk190++;
                }
                mathMulTransVec(&cs->mat, (VECTOR *)&h->unk350[i], &w);
                func_80124FC8(&p->unk1E4, (Vec3 *)&w, &cs->pos);
                func_801683EC(cs, (HdpPoints *)&h->unk8[i], 1, (s32)&p->unk1C4, (s32)&p->unk1E4);
                v.vx = 0;
                v.vy = 0;
                v.vz = 0;
                h->unk8[i].unk194 = 0;
                for (n = 0; n < 3; n++)
                {
                    pt = &h->unk8[i].pts[n];
                    if (pt->hit != 0)
                    {
                        if (func_80102710(h, i, n, pt))
                        {
                            pt->hit = 0;
                        }
                        else
                        {
                            h->unk8[i].unk190 = 0;
                            if (n < 3)
                            {
                                if (p->unk85 == 0)
                                {
                                    w.vx = -pt->nx;
                                    w.vy = -pt->ny;
                                    w.vz = -pt->nz;
                                    func_8010FDC4(p, &w, 40);
                                }
                            }
                            if (p->unk7A4 < p->unkC8)
                            {
                                d = pt->depth + 2;
                                if (h->unk8[i].unk194 == 0)
                                {
                                    h->unk8[i].unk194 = 1;
                                    v.vx = -pt->nx * d >> 12;
                                    v.vy = -pt->ny * d >> 12;
                                    v.vz = -pt->nz * d >> 12;
                                }
                                else
                                {
                                    w.vx = -pt->nx * d >> 12;
                                    w.vy = -pt->ny * d >> 12;
                                    w.vz = -pt->nz * d >> 12;
                                    JOIN_PUSH(v.vx, w.vx);
                                    JOIN_PUSH(v.vy, w.vy);
                                    JOIN_PUSH(v.vz, w.vz);
                                }
                            }
                        }
                    }
                }
                if (h->unk8[i].unk194 != 0)
                {
                    mathMulVec(&cs->mat, &v, &w);
                    h->unk350[i].vx += w.vx;
                    h->unk350[i].vy += w.vy;
                    h->unk350[i].vz += w.vz;
                }
            }
            func_80102B34(h, i, &h->unk350[i]);
        }
        func_801794E4(&cs->pos, i);
    }
}
#else
INCLUDE_ASM("asm/main/nonmatchings/hud", func_80101780);
#endif

s32 func_80102710(Hud *v, s32 i, s32 kind, HdpPoint *h)
{
    VECTOR in, out;
    s32 done = 0;
    s32 id = h->unk1E;
    s32 turn;

    if ((id >= 16 && !(id >= 500 && id <= 700)) || ABS(h->nz) > 3500)
    {
        done = 1;
    }
    if (!done)
    {
        in.vx = -h->nx;
        in.vy = -h->ny;
        in.vz = -h->nz;
        mathMulVec(&v->players[i]->unk738->mat, &in, &out);
        turn = v->unk350[i].vz != v->unk3B4[i] && ABS(h->nz) > 2048;
        if (turn)
        {
            done = 1;
            v->unk350[i].vz = func_80176CBC(v->unk350[i].vz, v->unk3B4[i], 5);
        }
        else if (kind == 0)
        {
            if (out.vy < 2048)
            {
                in.vx = 0;
                in.vy = -4096;
                in.vz = 0;
                mathMulTransVec(&v->players[i]->unk738->mat, &in, (VECTOR *)&h->nx);
                h->depth = func_801250C8(&v->players[i]->unk244, 0);
                if (h->depth < 8)
                {
                    h->depth = 8;
                }
            }
        }
        else if (kind == 1)
        {
            if (out.vx >= -2047)
            {
                if (v->unk8[i].pts[0].hit != 0)
                {
                    done = 1;
                }
                else
                {
                    in.vx = 4096;
                    in.vy = 0;
                    in.vz = 0;
                    mathMulTransVec(&v->players[i]->unk738->mat, &in, (VECTOR *)&h->nx);
                    h->depth = 8;
                }
            }
            else if (h->nz != 0)
            {
                h->nz >>= 2;
            }
        }
        else if (kind == 2)
        {
            if (out.vx < 2048)
            {
                if (v->unk8[i].pts[0].hit != 0)
                {
                    done = 1;
                }
                else
                {
                    in.vx = -4096;
                    in.vy = 0;
                    in.vz = 0;
                    mathMulTransVec(&v->players[i]->unk738->mat, &in, (VECTOR *)&h->nx);
                    h->depth = func_801250C8(&v->players[i]->unk244, 0);
                    h->depth = 8;
                }
            }
            else if (h->nz != 0)
            {
                h->nz >>= 2;
            }
        }
    }
    return done;
}

void func_801029F4(Hud *v, s32 i)
{
    Car *cs = v->unk390[i];
    s32 pitch, d;

    if (cs != 0 && v->players[i] != 0)
    {
        pitch = v->players[i]->unk1F0;
        if (func_80133040() != 0)
        {
            if (i == 0)
            {
                pitch += 56;
            }
            else
            {
                pitch += 91;
            }
        }
        d = v->unk380[i].vx - pitch;
        mathBoundAngle(&d);
        v->unk380[i].vx = func_80176C1C(v->unk380[i].vx, pitch, 9);
        v->unk380[i].vz = v->players[i]->unk1F8;
        v->unk380[i].vy = 0;
        func_80125464(&cs->rot, &v->unk380[i]);
        cs->rot.vz += v->unk3E8[i];
        mathBoundSAngle(&cs->rot.vz);
        RotMatrixYXZ(&cs->rot, &cs->mat);
    }
}

#ifdef NON_MATCHING
static inline s32 inAir(Player *p)
{
    s32 air = 0;

    if (p->unk98 != 0)
    {
        air = 1;
    }
    else if (p->unk97 != 0)
    {
        air = 1;
    }
    else if (p->unkF4 == 0)
    {
        air = 1;
    }
    return air;
}
static inline s32 rollLift0(Player *p, s32 d)
{
    if (ABS(p->unk1F4) < 342)
    {
        return ABS(p->unk1F4) * d / 341;
    }
    return d;
}
void func_80102B34(Hud *h, s32 i, Vec3 *to)
{
    VECTOR v;
    s32 shown = h->unk390[i] != 0 && h->players[i] != 0;

    if (shown)
    {
        s32 ground;

        h->unk338[i].vz = func_80176CBC(h->unk338[i].vz, to->vz, 5);
        h->unk338[i].vx = func_80176CBC(h->unk338[i].vx, to->vx, 5);
        h->unk338[i].vy = func_80176CBC(h->unk338[i].vy, to->vy, 5);
        mathMulTransVec(&h->unk390[i]->mat, (VECTOR *)&h->unk338[i], &v);
        func_80124FC8(&h->players[i]->unk1E4, (Vec3 *)&v, &h->unk390[i]->pos);
        if (func_80133040() == 0)
        {
            s32 up = 0;
            s32 side, air;
            s32 d = ABS(h->unk3AC[i]) >> 2;
            Player *p = h->players[i];

            if (p->unkF4 != 0)
            {
                if (p->unk1F0 > 0)
                {
                    if (p->unk1F0 < 342)
                    {
                        up = p->unk1F0 * d / 341;
                    }
                    else
                    {
                        up = d;
                    }
                }
            }
            air = inAir(h->players[i]);
            side = air ? 0 : rollLift0(h->players[i], d);
            if (side <= up)
            {
                side = up;
            }
            h->unk3D8[i] = func_80176CBC(h->unk3D8[i], side, 5);
            h->unk390[i]->pos.vz += h->unk3D8[i];
        }
        ground = func_80120EB4(D_801C34EC, &h->players[i]->unk1E4);
        if (D_801C34EC->unk12688 == 3)
        {
            if (h->unk390[i]->pos.vz > 8000)
            {
                ground = 14400;
            }
        }
        if (ground < h->players[i]->unk1E4.vz)
        {
            s32 fly = D_801C34EC->unk12688 == 9 && h->players[i]->unkF4 != 0;

            if (!fly)
            {
                h->players[i]->unk1E4.vz = ground;
                h->players[i]->unk1F0 = func_80176CBC(h->players[i]->unk1F0, 227, 5);
            }
        }
    }
}
#else
INCLUDE_ASM("asm/main/nonmatchings/hud", func_80102B34);
#endif

void func_80102E88(Hud *v, s32 i, Vec3 *pos, u8 on)
{
    v->unk3F0[i] = on;
    if (v->unk3F0[i] != 0)
    {
        if (pos != 0)
        {
            func_801253C8(&v->unk368[i], pos);
            func_801253C8(&v->unk390[i]->pos, pos);
        }
        else
        {
            func_801253C8(&v->unk368[i], &v->unk390[i]->pos);
        }
        v->unk3F2[i] = 0;
    }
    else
    {
        v->unk3F2[i] = 0;
    }
}

void func_80102F48(Hud *h, s32 i)
{
    Car *car = h->unk390[i];
    Player *p = h->players[i];
    Vec3 v;
    Vec3 w;
    VECTOR rot;
    s32 d, step;

    v.vx = 0;
    v.vy = 80;
    v.vz = 0;
    mathMulTransVec(&p->unk738->mat, (VECTOR *)&v, (VECTOR *)&w);
    func_80124FC8(&p->unk738->pos, &w, &w);
    func_80125050(&car->pos, &w, &v);
    func_80125130((VECTOR *)&v, &rot);
    v.vx = (p->unk214.vz >> 3) * h->unk3BC[i] / p->unkE0;
    v.vy = h->unk3AC[i];
    v.vz = h->unk3B4[i];
    d = func_80125094(&h->unk338[i], &v);
    if (h->unk3F2[i] != 0)
    {
        if (d > 400)
        {
            step = 1;
        }
        else
        {
            step = 6 - d / 80;
        }
        if (D_801C34EC->unk7D8 == 0)
        {
            func_801253F4(&h->unk380[i], &rot);
        }
        else
        {
            h->unk380[i].vx = func_80176C1C(h->unk380[i].vx, p->unk738->rot.vx, step);
            h->unk380[i].vz = func_80176C1C(h->unk380[i].vz, p->unk738->rot.vz, step);
            h->unk380[i].vy = func_80176C1C(h->unk380[i].vy, 0, step);
        }
        step += 2;
        h->unk338[i].vx = func_80176CBC(h->unk338[i].vx, v.vx, step);
        h->unk338[i].vy = func_80176CBC(h->unk338[i].vy, v.vy, step);
        h->unk338[i].vz = func_80176CBC(h->unk338[i].vz, v.vz, step);
        mathMulTransVec(&p->unk738->mat, (VECTOR *)&h->unk338[i], (VECTOR *)&w);
        func_80124FC8(&p->unk738->pos, &w, &car->pos);
        if (d < 16)
        {
            h->unk3F2[i] = 0;
        }
    }
    else
    {
        func_801253F4(&h->unk380[i], &rot);
        func_80125050(&p->unk738->pos, &car->pos, &v);
        mathMulVec(&p->unk738->mat, (VECTOR *)&v, (VECTOR *)&h->unk338[i]);
    }
    if (p->unkA0 != 0)
    {
        if (car->pos.vz < h->unk368[i].vz + 1200)
        {
            car->pos.vz += 24;
        }
    }
    func_80125464(&car->rot, &h->unk380[i]);
    RotMatrixYXZ(&car->rot, &car->mat);
}

void func_801032C8(Hud *v, s32 i)
{
    Car *cs = v->unk390[i];

    if (v->unk3F2[i] != 0)
    {
        v->unk368[i].vx = (v->players[i]->unk214.vz >> 3) * v->unk3BC[i] / v->players[i]->unkE0;
        v->unk368[i].vy = v->unk3AC[i];
        v->unk368[i].vz = v->unk3B4[i];
    }
    cs->pos.vx = func_80176CBC(cs->pos.vx, v->unk368[i].vx, 1);
    cs->pos.vy = func_80176CBC(cs->pos.vy, v->unk368[i].vy, 1);
    cs->pos.vz = func_80176CBC(cs->pos.vz, v->unk368[i].vz, 1);
}

void func_801033D8(Hud *t, s32 i)
{
    s32 *p;

    if (i < 2)
    {
        p = &t->mode[i];
        if (*p == 0)
        {
            *p = 1;
        }
        else if (*p == 1)
        {
            *p = 2;
        }
        else if (*p == 2)
        {
            if (t->unk3F4[i] != 0)
            {
                s16 id = ((Player **)p)[232]->unk7D0;

                if (func_8016BDA8(id) && func_8016B6DC(4, id) && func_8016B6DC(2, id) != 0)
                {
                    t->mode[i] = 3;
                    t->unk3F4[i] = 0;
                }
                else
                {
                    t->mode[i] = 0;
                }
            }
            else
            {
                *p = 3;
            }
        }
        else
        {
            *p = 0;
        }
        func_801011E4((Hud *)t, i, t->mode[i], 0);
    }
}

void func_80103528(Hud *v, s32 i, s32 up)
{
    if (i < 2)
    {
        if (up != 0)
        {
            v->unk3E8[i] += (s16)timerGetFrameTicks() * 22;
        }
        else
        {
            v->unk3E8[i] -= (s16)timerGetFrameTicks() * 22;
        }
        mathBoundSAngle(&v->unk3E8[i]);
    }
}

void func_801035E4(Hud *p, s32 i)
{
    if (i < 2)
    {
        p->unk3EE[i] ^= 1;
    }
}

void func_80103608(Hud *h)
{
    s32 view;
    s32 b, i;
    s32 y = 0;

    h->buf = 0;
    for (view = 0; view < 2; view++)
    {
        if (view == 1)
        {
            y = -12;
        }
        for (b = 0; b < 2; b++)
        {
            setPolyF4(&h->frame[b][view]);
            SetSemiTrans(&h->frame[b][view], 1);
            setRGB0(&h->frame[b][view], 37, 49, 23);
            setXY4(&h->frame[b][view], 12, y + 21, 85, y + 21, 12, y + 67, 85, y + 67);
            for (i = 0; i < 48; i++)
            {
                setLineF2((LINE_F2 *)&h->unk458[i][b][view]);
                SetSemiTrans(&h->unk458[i][b][view], 0);
            }
            setLineF2(&h->cross[b][view][0]);
            setLineF2(&h->cross[b][view][1]);
            setRGB0(&h->cross[b][view][0], 36, 150, 36);
            setRGB0(&h->cross[b][view][1], 36, 150, 36);
            setXY2(&h->cross[b][view][0], 47, y + 44, 51, y + 44);
            setXY2(&h->cross[b][view][1], 49, y + 43, 49, y + 45);
        }
        h->unk1458 = 8000;
        h->unk145C = (h->unk1458 << 12) / 24;
        if (h->unk145C <= 0)
        {
            h->unk145C = 1;
        }
        h->unk1460[view] = 0;
        for (b = 0; b < 2; b++)
        {
            setPolyF4(&((POLY_F4(*)[2])h->unk1FEC)[b][view]);
            SetSemiTrans(&((POLY_F4(*)[2])h->unk1FEC)[b][view], 1);
            setRGB0(&((POLY_F4(*)[2])h->unk1FEC)[b][view], 37, 49, 23);
            setXY4(&((POLY_F4(*)[2])h->unk1FEC)[b][view], 277, 149, 298, 149, 277, 215, 298, 215);
        }
        for (b = 0; b < 2; b++)
        {
            for (i = 0; i < 16; i++)
            {
                setPolyF4(&h->health[i][b][view]);
                setXY4(&h->health[i][b][view], 300, 193 - i * 2, 308, 193 - i * 2, 300, 194 - i * 2, 308, 194 - i * 2);
                setRGB0(&h->health[i][b][view], 36, 150, 36);
                SetSemiTrans(&h->health[i][b][view], 0);
            }
        }
        for (b = 0; b < 2; b++)
        {
            for (i = 0; i < 16; i++)
            {
                setPolyF4(&h->bar[i][b][view]);
                setXY4(&h->bar[i][b][view], 92, 63 - i * 2, 97, 63 - i * 2, 92, 64 - i * 2, 97, 64 - i * 2);
                setRGB0(&h->bar[i][b][view], 150, 36, 36);
                SetSemiTrans(&h->bar[i][b][view], 0);
            }
        }
        for (b = 0; b < 2; b++)
        {
            setPolyF4(&h->unk4C8C[b][view]);
            setXY4(&h->unk4C8C[b][view], 299, 215, 308, 215, 299, 222, 308, 222);
        }
        for (b = 0; b < 2; b++)
        {
            setPolyF4(&h->turbo[b][view]);
            setXY4(&h->turbo[b][view], 244, 209, 292, 209, 244, 212, 292, 212);
            SetSemiTrans(&h->turbo[b][view], 0);
        }
        for (b = 0; b < 2; b++)
        {
            setPolyF4(&h->divider[b][view]);
            SetSemiTrans(&h->divider[b][view], 0);
            setRGB0(&h->divider[b][view], 20, 20, 20);
            setXY4(&h->divider[b][view], 0, 0, 320, 0, 0, 2, 320, 2);
        }
        for (b = 0; b < 2; b++)
        {
            setPolyF3(&h->arrow[b][view]);
            SetSemiTrans(&h->arrow[b][view], 0);
            setRGB0(&h->arrow[b][view], 60, 255, 60);
        }
    }
    D_801C3FA8.unk0 = 0;
    D_801C3FA8.unk8 = 50;
    D_801C3FA8.unk4 = 0;
    D_801C3FA8.unkC = 50;
}

void func_80103CE4(Hud *h, s32 view)
{
    POLY_F4 *p2;
    VECTOR scr;
    VECTOR pos;
    char buf[32];
    s16 ang;
    TextPrims *db;
    u_long *ot;
    s32 bi;
    s16 sel;
    s32 i;
    s16 n;
    s32 m;
    SPRT *spr;
    SPRT *d1;
    SPRT *q;
    Player *k;
    s32 f;
    Player *a;

    bi = (s16)h->buf;
    if (view == 0)
    {
        db = (TextPrims *)func_80132F10();
    }
    else
    {
        db = (TextPrims *)func_80132F28();
    }
    ot = db->ot;
    HUD_BEGIN(db, view)
    if (h->unk3EE[view])
    {
        func_80106E38(h, ot, view, bi, 0);
    }
    if (h->unk3E0[view] > 0)
    {
        POLY_FT4 *p = (POLY_FT4 *)db->prim;
        setPolyFT4(p);
        setRGB0(p, 255, 255, 255);
        p->u0 = 64;
        p->v0 = 97;
        p->u1 = 255;
        p->v1 = 97;
        p->u2 = 64;
        p->v2 = 240;
        p->u3 = 255;
        p->v3 = 240;
        setXY0(p, 12, 21);
        p->x1 = 85;
        p->y1 = 21;
        p->x2 = 12;
        p->y2 = 67;
        p->x3 = 85;
        p->y3 = 67;
        if (bi)
        {
            p->tpage = GetTPage(2, 0, 320, 0);
        }
        else
        {
            p->tpage = GetTPage(2, 0, 0, 0);
        }
#ifdef PLATFORM_PC
        if (rt_wide_extra != 0)
        { /* the middle of the wide picture */
            s32 x, y;

            psx_wide_buffer(bi != 0, &x, &y);
            x += SCREEN_W / 2 - 96;
            y += 97;
            p->tpage = GetTPage(2, 0, x & ~63, y & ~255);
            p->u0 = p->u2 = x & 63;
            p->u1 = p->u3 = (x & 63) + 191;
            p->v0 = p->v1 = y & 255;
            p->v2 = p->v3 = (y & 255) + 143;
        }
#endif
        AddPrim(ot, p);
        db->prim += 160;
        h->unk3E0[view]--;
    }
    if (h->unk3EE[view] && func_8013A06C() == 0)
    {
        func_80108650(h, ot, view, bi, db, 0);
    }
    if (h->unk1AE4 && h->unk1AE4->unk7C0 < 177)
    {
        if (h->unk3EE[view] && func_8013A06C() == 0)
        {
            AddPrim(ot, &h->unk1AE8[(h->unk1AE4->unk7C0 >> 4) - 1][bi]);
            AddPrim(ot, &h->unk1CC8[(h->unk1AE4->unk7C0 >> 4) - 1][bi]);
        }
    }
    if (h->unk3EE[view] && func_8013A06C() == 0)
    {
        func_8010B684(h);
        HUD_SIDE(db, HUD_TOP)
        func_80167620(1, 202, 17, D_8018098C[D_801C3FA8.unk0], db);
        AddPrim(ot, &h->unk1DEC[0].sprt[bi][view]);
        AddPrim(ot, &h->unk1DEC[0].mode[bi][view]);
        AddPrim(ot, &h->unk1DEC[1].sprt[bi][view]);
        AddPrim(ot, &h->unk1DEC[1].mode[bi][view]);
        AddPrim(ot, &h->unk1DEC[2].sprt[bi][view]);
        AddPrim(ot, &h->unk1DEC[2].mode[bi][view]);
        AddPrim(ot, &h->unk1DEC[3].sprt[bi][view]);
        AddPrim(ot, &h->unk1DEC[3].mode[bi][view]);
    }
    HUD_SIDE(db, HUD_RIGHT)
    sel = h->players[view]->weapons.unk41;
    if (h->unk3EE[view])
    {
        if (h->players[view]->weapons.unk30)
        {
            h->blinkCount[view]++;
            if (h->blinkCount[view] > 10)
            {
                h->blink[view] ^= 1;
                h->blinkCount[view] = 0;
            }
        }
        else
        {
            h->blink[view] = 1;
            h->blinkCount[view] = 0;
        }
        for (i = 0; i < 9; i++)
        {
            spr = &h->unk214C[i][bi][view];
            n = h->players[view]->weapons.unk43[i];
            if (n < 0)
            {
                n = 99;
            }
            if (n > 0)
            {
                f = 0;
                a = h->players[view];
                if (a->weapons.unk4C[i])
                {
                    f = 1;
                }
                else if (a->unk1A1)
                {
                    f = 1;
                }
                if (f)
                {
                    if (sel == i)
                    {
                        setRGB0(spr, 255, 0, 0);
                    }
                    else
                    {
                        setRGB0(spr, 100, 7, 7);
                    }
                }
                else
                {
                    if (sel == i)
                    {
                        setRGB0(spr, 35, 255, 35);
                    }
                    else
                    {
                        setRGB0(spr, 7, 100, 7);
                    }
                }
                setXY0(spr, 280, i * 7 + 151);
                if (sel == i)
                {
                    setXY0(&h->unk4CEC.sprt[bi][view], 276, i * 7 + 149);
                    AddPrim(ot, &h->unk4CEC.sprt[bi][view]);
                    AddPrim(ot, &h->unk4CEC.mode[bi][view]);
                }
                if (i == 7)
                {
                    k = h->players[view];
                    if (k->weapons.unk30)
                    {
                        if (h->blink[view])
                        {
                            if (k->weapons.unk4C[i] || k->unk1A1)
                            {
                                setRGB0(spr, 255, 0, 0);
                            }
                            else
                            {
                                setRGB0(spr, 35, 255, 35);
                            }
                        }
                        else
                        {
                            setRGB0(spr, 0, 0, 0);
                        }
                    }
                }
                AddPrim(ot, spr);
                AddPrim(ot, &h->unk278C[i][bi][view]);
                spr = &h->unk35CC[i][bi][view][0];
                d1 = spr + 1;
                if (h->players[view]->weapons.unk4C[i] || h->players[view]->unk1A1)
                {
                    if (sel == i)
                    {
                        setRGB0(spr, 255, 0, 0);
                        setRGB0(d1, 255, 0, 0);
                    }
                    else
                    {
                        setRGB0(spr, 100, 7, 7);
                        setRGB0(d1, 100, 7, 7);
                    }
                }
                else
                {
                    if (sel == i)
                    {
                        setRGB0(spr, 35, 255, 35);
                        setRGB0(d1, 35, 255, 35);
                    }
                    else
                    {
                        setRGB0(spr, 7, 100, 7);
                        setRGB0(d1, 7, 100, 7);
                    }
                }
                if (i == 7)
                {
                    k = h->players[view];
                    if (k->weapons.unk30)
                    {
                        if (h->blink[view])
                        {
                            if (k->weapons.unk4C[i] || k->unk1A1)
                            {
                                setRGB0(spr, 255, 0, 0);
                                setRGB0(d1, 255, 0, 0);
                            }
                            else
                            {
                                setRGB0(spr, 35, 255, 35);
                                setRGB0(d1, 35, 255, 35);
                            }
                        }
                        else
                        {
                            setRGB0(spr, 0, 0, 0);
                            setRGB0(d1, 0, 0, 0);
                        }
                    }
                }
                if (n != 99)
                {
                    if (n < 10)
                    {
                        q = d1;
                        setXY0(q, 294, i * 7 + 151);
                        func_80167F30(n, q, h->unk3D1C, ot);
                    }
                    else
                    {
                        q = spr;
                        setXY0(q, 290, i * 7 + 151);
                        setXY0(d1, 294, i * 7 + 151);
                        func_80167F30(n, q, h->unk3D1C, ot);
                    }
                    AddPrim(ot, &h->unk3B6C[i][bi][view]);
                }
            }
        }
    }
    if (h->unk3EE[view])
    {
        setXY0(&h->unk2BCC[sel][bi][view], 246, 215);
        if (h->players[view]->weapons.unk4C[sel] || h->players[view]->unk1A1)
        {
            setRGB0(&h->unk2BCC[sel][bi][view], 255, 0, 0);
            setRGB0(&(*(h->unk3D94 + sel))[bi][view][0], 255, 0, 0);
            setRGB0(&(*(h->unk3D94 + sel))[bi][view][1], 255, 0, 0);
        }
        else
        {
            setRGB0(&h->unk2BCC[sel][bi][view], 35, 255, 35);
            setRGB0(&(*(h->unk3D94 + sel))[bi][view][0], 35, 255, 35);
            setRGB0(&(*(h->unk3D94 + sel))[bi][view][1], 35, 255, 35);
        }
        AddPrim(ot, &h->unk2BCC[sel][bi][view]);
        AddPrim(ot, &h->unk320C[sel][bi][view]);
        n = h->players[view]->weapons.unk43[sel];
        if (n < 0)
        {
            n = 1;
        }
        if (n < 10)
        {
            setXY0(&h->unk3D94[sel][bi][view][1], 292, 215);
            func_80167F30(n, &h->unk3D94[sel][bi][view][1], h->unk44E4, ot);
        }
        else
        {
            setXY0(h->unk3D94[sel][bi][view], 286, 215);
            setXY0(&h->unk3D94[sel][bi][view][1], 294, 215);
            func_80167F30(n, h->unk3D94[sel][bi][view], h->unk44E4, ot);
        }
        AddPrim(ot, &h->unk4334[sel][bi][view]);
    }
    {
        Player *c = h->players[view];
        if (c->weapons.unk43[sel])
        {
            if (sel == 7)
            {
                if (c->weapons.unk4C[sel] || c->unk1A1)
                {
                    sel = 9;
                }
            }
            if (h->unk3EE[view])
            {
                setXY0(&h->unk4D74[sel][bi][view], 243, 172);
            }
            else
            {
                setXY0(&h->unk4D74[sel][bi][view], 280, 194);
            }
            AddPrim(ot, &h->unk4D74[sel][bi][view]);
            AddPrim(ot, &h->unk5094[sel][bi][view]);
        }
    }
    if (h->unk3EE[view])
    {
        s32 m = func_8013A9F0(h->players[view]->unk7D0) - 1;
        if (m >= 10)
        {
            sprintf(buf, "%d", m);
        }
        else
        {
            buf[0] = m + '0';
            buf[1] = 0;
        }
        func_801675F4(1, 301, 152, buf, db);
    }
    if (h->unk3EE[view])
    {
        Player *c = h->players[view];
        m = c->unk10C * 16 / c->unk110;
        if (m > 16)
        {
            m = 16;
        }
        if (m == 0)
        {
            m = 1;
        }
        if (m < 5)
        {
            h->healthBlinkCount[view]++;
            if (h->healthBlinkCount[view] > 5)
            {
                h->healthBlink[view] ^= 1;
                h->healthBlinkCount[view] = 0;
            }
        }
        else
        {
            h->healthBlink[view] = 1;
            h->healthBlinkCount[view] = 0;
        }
        for (i = 0; i < m; i++)
        {
            p2 = &h->health[i][bi][view];
            func_80108A94((s32)h, m, (FontSprite *)p2);
            if (h->healthBlink[view])
            {
                AddPrim(ot, p2);
            }
        }
    }
    if (h->unk3EE[view])
    {
        if (h->players[view]->weapons.unk40)
        {
            AddPrim(ot, &h->unk4BBC[0][bi][view]);
            if (h->players[view]->weapons.unk40 >= 2)
            {
                AddPrim(ot, &h->unk4BBC[1][bi][view]);
            }
            AddPrim(ot, &h->unk4C5C[bi][view]);
        }
    }
    if (h->unk3EE[view])
    {
        m = h->players[view]->weapons.unk28 * 16 / 1000;
        if (m > 16)
        {
            m = 16;
        }
        setXY0(&h->turbo[bi][view], (16 - m) * 2 + 244, 209);
        (*(h->turbo + bi))[view].x1 = (16 - m) * 2 + 244 + m * 2;
        (*(h->turbo + bi))[view].y1 = 209;
        (*(h->turbo + bi))[view].x2 = (16 - m) * 2 + 244;
        (*(h->turbo + bi))[view].y2 = 213;
        (*(h->turbo + bi))[view].x3 = (16 - m) * 2 + 244 + m * 2;
        (*(h->turbo + bi))[view].y3 = 213;
        func_80108A94((s32)h, m, (FontSprite *)&h->turbo[bi][view]);
        AddPrim(ot, &h->turbo[bi][view]);
    }
    if (h->unk3EE[view])
    {
        AddPrim(ot, &h->unk204C[0].sprt[bi][view]);
        AddPrim(ot, &h->unk204C[0].mode[bi][view]);
        AddPrim(ot, &h->unk204C[1].sprt[bi][view]);
        AddPrim(ot, &h->unk204C[1].mode[bi][view]);
        AddPrim(ot, &h->unk2B4C.sprt[bi][view]);
        AddPrim(ot, &h->unk2B4C.mode[bi][view]);
        AddPrim(ot, h->unk1FEC[bi][view]);
    }
    if (h->unk3EE[view])
    {
        func_80108A94((s32)h, (500 - h->players[view]->weapons.unk8) * 16 / 500, (FontSprite *)&h->unk4C8C[bi][view]);
        AddPrim(ot, &h->unk4C8C[bi][view]);
    }
    if (h->unk3EE[view])
    {
        Player *c = h->players[view];
        s32 m = (c->unk208.vy >> 6) * 1000 / (timerGetFrameTicks() * 195);
        if (m < 0)
        {
            m = -m;
        }
        sprintf(buf, "%d", m);
        fontSetColor(0, 30, 200, 30);
        func_801675F4(0, 204, 211, buf, db);
        func_80167154(0);
    }
    HUD_SIDE(db, HUD_LEFT)
    if (h->players[view]->unk82A)
    {
        AddPrim(ot, &h->unk5374.sprt[bi][view]);
        AddPrim(ot, &h->unk5374.mode[bi][view]);
        if (h->unk3EE[view])
        {
            AddPrim(ot, &h->unk53F4.sprt[bi][view]);
            AddPrim(ot, &h->unk53F4.mode[bi][view]);
        }
        if (D_801C34EC->unk12688 == 0)
        {
            if (func_80178A70() < 3000)
            {
                Player *c = h->players[view];
                if (c->unk82A && D_801C34EC->unk12355 >= 0)
                {
                    s32 a;
                    ang = ratan2(D_801C34EC->unk12208[D_801C34EC->unk12355].vx - c->unk1E4.vx, D_801C34EC->unk12208[D_801C34EC->unk12355].vy - c->unk1E4.vy);
                    ang = ang - h->players[view]->unk1F8;
                    mathBoundSAngle(&ang);
                    a = ang;
                    if (a < 0)
                    {
                        a = -a;
                    }
                    if (a < 512)
                    {
                        func_8012552C(&D_801C34EC->unk12208[D_801C34EC->unk12355], (Vec3 *)&scr, view);
                        if (scr.vz > 800)
                        {
#ifdef PLATFORM_PC
                            u8 *text = db->prim;
#endif
                            func_80167620(1, scr.vx, scr.vy - 21, "Photo Op", db);
#ifdef PLATFORM_PC
                            rtTweenLabel(LABEL_PHOTO, view, &D_801C34EC->unk12208[D_801C34EC->unk12355], (Vec3 *)&scr, text, db->prim - text);
#endif
                        }
                    }
                }
            }
        }
    }
    else
    {
        if (D_801C34EC->unk127E5 && D_801C34EC->unk11D2C == 0)
        {
            Player *c;
            s32 a;
            Camera *t = &D_801C34EC->camera;
            func_801253C8((Vec3 *)&pos, &t->unk38->pos);
            pos.vz += 80;
            c = h->players[view];
            ang = ratan2(pos.vx - c->unk1E4.vx, pos.vy - c->unk1E4.vy);
            ang = ang - h->players[view]->unk1F8;
            mathBoundSAngle(&ang);
            a = ang;
            if (a < 0)
            {
                a = -a;
            }
            if (a < 512)
            {
                func_8012552C((Vec3 *)&pos, (Vec3 *)&scr, view);
                setXY0(&h->arrow[bi][view], scr.vx, scr.vy);
                (*(h->arrow + bi))[view].x1 = scr.vx - 5;
                (*(h->arrow + bi))[view].y1 = scr.vy - 10;
                (*(h->arrow + bi))[view].x2 = scr.vx + 5;
                (*(h->arrow + bi))[view].y2 = scr.vy - 10;
                if (scr.vz > 80)
                {
                    AddPrim(ot, &h->arrow[bi][view]);
#ifdef PLATFORM_PC
                    rtTweenLabel(LABEL_TOURIST_ARROW, view, (Vec3 *)&pos, (Vec3 *)&scr, &h->arrow[bi][view], sizeof(h->arrow[bi][view]));
#endif
                }
                if (D_801C34EC->unk12688 == 0)
                {
                    if (func_80178A70() < 3000 && scr.vz > 800)
                    {
#ifdef PLATFORM_PC
                        u8 *text = db->prim;
#endif
                        func_80167620(1, scr.vx, scr.vy - 21, "Tourist", db);
#ifdef PLATFORM_PC
                        rtTweenLabel(LABEL_TOURIST, view, (Vec3 *)&pos, (Vec3 *)&scr, text, db->prim - text);
#endif
                    }
                }
            }
        }
    }
    {
        s32 m = h->players[view]->score;
        if (m > 99999)
        {
            m = 99999;
        }
        sprintf(buf, "%c%5d", m > 0 ? '$' : ' ', m);
        func_801675F4(1, 16, 207, buf, db);
    }
    if (h->unk3EE[view])
    {
        s32 r;
        AddPrim(ot, &h->unk5274[0].sprt[bi][view]);
        AddPrim(ot, &h->unk5274[0].mode[bi][view]);
        AddPrim(ot, &h->unk5274[1].sprt[bi][view]);
        AddPrim(ot, &h->unk5274[1].mode[bi][view]);
        r = 0;
        if (D_801C34EC->unk7D8 == 1)
        {
            r = D_801C34EC->unk12688 == 4;
        }
        if (r && D_801C34EC->unk12680 / 60 > 0)
        {
            sprintf(buf, "SECONDS LEFT: %d", D_801C34EC->unk12680 / 60);
            fontSetColor(0, 200, 200, 50);
            HUD_SIDE(db, HUD_TOP)
            func_80167620(0, 200, 30, buf, db);
            HUD_SIDE(db, HUD_LEFT)
        }
    }
}

void func_801057B8(Hud *h, s32 view)
{
    Vec3 out;
    Vec3 pos;
    char text[32];
    s16 ang;
    s32 buf;
    RenderFrame *prim;
    s16 sel;
    u_long *ot;
    s32 yoff;
    s32 i;
    s32 n;
    s16 m;
    SPRT *p;
    SPRT *q;
    POLY_F4 *p2;
    s16 y;
    s32 f;
    Player *a;
    Player *k;

    buf = h->buf;
    if (view == 0)
    {
        prim = func_80132F10();
        yoff = 0;
    }
    else
    {
        prim = func_80132F28();
        yoff = -12;
    }
    ot = (u_long *)prim->ot;
    HUD_BEGIN(prim, view)
    if (view == 1)
    {
        (&h->divider[buf][view])->x0 = 0;
        (&h->divider[buf][view])->y0 = 0;
        (&h->divider[buf][view])->x1 = SCREEN_W;
        (&h->divider[buf][view])->y1 = 0;
        (&h->divider[buf][view])->x2 = 0;
        (&h->divider[buf][view])->y2 = 2;
        (&h->divider[buf][view])->x3 = SCREEN_W;
        (&h->divider[buf][view])->y3 = 2;
        AddPrim(ot, &h->divider[buf][view]);
    }
    if (h->unk3EE[view] != 0)
    {
        func_80106E38(h, ot, view, buf, yoff);
    }
    if (h->unk3EE[view] != 0 && func_8013A06C() == 0 && D_801C34EC->unk7D8 == 3)
    {
        func_80108650(h, ot, view, buf, (TextPrims *)prim, yoff);
    }
    HUD_SIDE(prim, HUD_RIGHT)
    sel = h->players[view]->weapons.unk41;
    if (h->unk3EE[view] != 0)
    {
        if (h->players[view]->weapons.unk30 != 0)
        {
            h->blinkCount[view]++;
            if (h->blinkCount[view] >= 11)
            {
                h->blink[view] ^= 1;
                h->blinkCount[view] = 0;
            }
        }
        else
        {
            h->blink[view] = 1;
            h->blinkCount[view] = 0;
        }
        for (i = 0; i < 9; i++)
        {
            p = &h->unk214C[i][buf][view];
            m = h->players[view]->weapons.unk43[i];
            if (m < 0)
            {
                m = 99;
            }
            if (m > 0)
            {
                f = 0;
                a = h->players[view];
                if (a->weapons.unk4C[i] != 0)
                {
                    f = 1;
                }
                else if (a->unk1A1 != 0)
                {
                    f = 1;
                }
                if (f)
                {
                    if (sel == i)
                    {
                        setRGB0(p, 255, 0, 0);
                    }
                    else
                    {
                        setRGB0(p, 100, 7, 7);
                    }
                }
                else if (sel == i)
                {
                    setRGB0(p, 35, 255, 35);
                }
                else
                {
                    setRGB0(p, 7, 100, 7);
                }
                setXY0(p, 280, i * 7 + (s16)(yoff + 46));
                if (sel == i)
                {
                    (h->unk4CEC.sprt[buf] + view)->x0 = 276;
                    (h->unk4CEC.sprt[buf] + view)->y0 = i * 7 + (s16)(yoff + 44);
                    AddPrim(ot, &h->unk4CEC.sprt[buf][view]);
                    AddPrim(ot, &h->unk4CEC.mode[buf][view]);
                }
                if (i == 7 && (k = h->players[view])->weapons.unk30 != 0)
                {
                    if (h->blink[view] != 0)
                    {
                        if (k->weapons.unk4C[i] != 0 || k->unk1A1 != 0)
                        {
                            setRGB0(p, 255, 0, 0);
                        }
                        else
                        {
                            setRGB0(p, 35, 255, 35);
                        }
                    }
                    else
                    {
                        setRGB0(p, 0, 0, 0);
                    }
                }
                AddPrim(ot, p);
                AddPrim(ot, &h->unk278C[i][buf][view]);
                p = &h->unk35CC[i][buf][view][0];
                q = p + 1;
                if (h->players[view]->weapons.unk4C[i] != 0 || h->players[view]->unk1A1 != 0)
                {
                    if (sel == i)
                    {
                        setRGB0(p, 255, 0, 0);
                        setRGB0(q, 255, 0, 0);
                    }
                    else
                    {
                        setRGB0(p, 100, 7, 7);
                        setRGB0(q, 100, 7, 7);
                    }
                }
                else if (sel == i)
                {
                    setRGB0(p, 35, 255, 35);
                    setRGB0(q, 35, 255, 35);
                }
                else
                {
                    setRGB0(p, 7, 100, 7);
                    setRGB0(q, 7, 100, 7);
                }
                if (i == 7 && (k = h->players[view])->weapons.unk30 != 0)
                {
                    if (h->blink[view] != 0)
                    {
                        if (k->weapons.unk4C[i] != 0 || k->unk1A1 != 0)
                        {
                            setRGB0(p, 255, 0, 0);
                            setRGB0(q, 255, 0, 0);
                        }
                        else
                        {
                            setRGB0(p, 35, 255, 35);
                            setRGB0(q, 35, 255, 35);
                        }
                    }
                    else
                    {
                        setRGB0(p, 0, 0, 0);
                        setRGB0(q, 0, 0, 0);
                    }
                }
                if (m != 99)
                {
                    if (m < 10)
                    {
                        setXY0(q, 294, i * 7 + (s16)(yoff + 46));
                        func_80167F30(m, q, h->unk3D1C, ot);
                    }
                    else
                    {
                        p->x0 = 290;
                        y = i * 7 + (s16)(yoff + 46);
                        p->y0 = y;
                        setXY0(q, 294, y);
                        func_80167F30(m, p, h->unk3D1C, ot);
                    }
                    AddPrim(ot, &h->unk3B6C[i][buf][view]);
                }
            }
        }
    }
    if (h->unk3EE[view] != 0)
    {
        p = &h->unk2BCC[sel][buf][view];
        setXY0(p, 246, yoff + 111);
        q = &h->unk3D94[sel][buf][view][0];
        if (h->players[view]->weapons.unk4C[sel] != 0 || h->players[view]->unk1A1 != 0)
        {
            setRGB0(p, 255, 0, 0);
            setRGB0(q, 255, 0, 0);
            setRGB0(&(*(h->unk3D94[sel][buf] + view))[1], 255, 0, 0);
        }
        else
        {
            setRGB0(p, 35, 255, 35);
            setRGB0(q, 35, 255, 35);
            setRGB0(&(*(h->unk3D94[sel][buf] + view))[1], 35, 255, 35);
        }
        AddPrim(ot, p);
        AddPrim(ot, &h->unk320C[sel][buf][view]);
        p = &h->unk3D94[sel][buf][view][1];
        m = h->players[view]->weapons.unk43[sel];
        if (m < 0)
        {
            m = 99;
        }
        if (m != 99)
        {
            if (m < 10)
            {
                setXY0(p, 292, yoff + 111);
                func_80167F30(m, p, h->unk44E4, ot);
            }
            else
            {
                s16 y;
                q->x0 = 286;
                y = yoff + 111;
                q->y0 = y;
                setXY0(p, 294, y);
                func_80167F30(m, q, h->unk44E4, ot);
            }
        }
        AddPrim(ot, &h->unk4334[sel][buf][view]);
    }
    {
        Player *c = h->players[view];
        if (c->weapons.unk43[sel] != 0)
        {
            if (sel == 7 && (c->weapons.unk4C[sel] != 0 || c->unk1A1 != 0))
            {
                sel = 9;
            }
            if (h->unk3EE[view] != 0)
            {
                setXY0(&h->unk4D74[sel][buf][view], 243, yoff + 68);
            }
            else
            {
                setXY0(&h->unk4D74[sel][buf][view], 280, yoff + 79);
            }
            AddPrim(ot, &h->unk4D74[sel][buf][view]);
            AddPrim(ot, &h->unk5094[sel][buf][view]);
        }
    }
    if (h->unk3EE[view] != 0)
    {
        s32 k2 = func_8013A9F0(h->players[view]->unk7D0) & 0xFF;
        if (k2 - 1 >= 10)
        {
            sprintf(text, "%d", k2 - 1);
        }
        else
        {
            text[0] = k2 + 47;
            text[1] = 0;
        }
        func_801675F4(1, 301, yoff + 47, text, (TextPrims *)prim);
    }
    if (h->unk3EE[view] != 0)
    {
        Player *c = h->players[view];
        n = c->unk10C * 16 / c->unk110;
        if (n > 16)
        {
            n = 16;
        }
        if (n == 0)
        {
            n = 1;
        }
        if (n < 5)
        {
            h->healthBlinkCount[view]++;
            if (h->healthBlinkCount[view] >= 6)
            {
                h->healthBlink[view] ^= 1;
                h->healthBlinkCount[view] = 0;
            }
        }
        else
        {
            h->healthBlink[view] = 1;
            h->healthBlinkCount[view] = 0;
        }
        for (i = 0; i < n; i++)
        {
            p2 = &h->health[i][buf][view];
            func_80108A94((s32)h, n, (FontSprite *)p2);
            if (h->healthBlink[view] != 0)
            {
                (h->health[i][buf] + view)->x0 = 300;
                y = (s16)(yoff + 88) - i * 2;
                (h->health[i][buf] + view)->y0 = y;
                (h->health[i][buf] + view)->x1 = 308;
                (h->health[i][buf] + view)->y1 = y;
                y++;
                (h->health[i][buf] + view)->x2 = 300;
                (h->health[i][buf] + view)->y2 = y;
                (h->health[i][buf] + view)->x3 = 308;
                (h->health[i][buf] + view)->y3 = y;
                AddPrim(ot, p2);
            }
        }
    }
    if (h->unk3EE[view] != 0)
    {
        if (h->players[view]->weapons.unk40 != 0)
        {
            s16 y;
            (h->unk4BBC[0][buf] + view)->x0 = 299;
            y = yoff + 96;
            (h->unk4BBC[0][buf] + view)->y0 = y;
            AddPrim(ot, &h->unk4BBC[0][buf][view]);
            if (h->players[view]->weapons.unk40 >= 2)
            {
                (h->unk4BBC[1][buf] + view)->x0 = 304;
                (h->unk4BBC[1][buf] + view)->y0 = y;
                AddPrim(ot, &h->unk4BBC[1][buf][view]);
            }
            AddPrim(ot, &h->unk4C5C[buf][view]);
        }
    }
    if (h->unk3EE[view] != 0)
    {
        POLY_F4 *p2;
        s16 x0;
        s16 x1;
        s16 y0;
        s16 y1;
        n = h->players[view]->weapons.unk28 * 16 / 1000;
        if (n > 16)
        {
            n = 16;
        }
        p2 = &h->turbo[buf][view];
        (h->turbo[buf] + view)->x0 = (x0 = (16 - n) * 2 + 244);
        x1 = (16 - n) * 2 + (s16)(n * 2 + 244);
        y0 = yoff + 104;
        y1 = yoff + 108;
        (h->turbo[buf] + view)->y0 = y0;
        (h->turbo[buf] + view)->x1 = x1;
        (h->turbo[buf] + view)->y1 = y0;
        (h->turbo[buf] + view)->x2 = x0;
        (h->turbo[buf] + view)->y2 = y1;
        (h->turbo[buf] + view)->x3 = x1;
        (h->turbo[buf] + view)->y3 = y1;
        func_80108A94((s32)h, n, (FontSprite *)p2);
        AddPrim(ot, p2);
    }
    if (h->unk3EE[view] != 0)
    {
        func_80107094(h, ot, buf, view, yoff);
    }
    if (h->unk3EE[view] != 0)
    {
        POLY_F4 *p2 = &h->unk4C8C[buf][view];
        s16 y;
        n = (500 - h->players[view]->weapons.unk8) * 16 / 500;
        func_80108A94((s32)h, n, (FontSprite *)p2);
        (h->unk4C8C[buf] + view)->x0 = 299;
        y = yoff + 110;
        (h->unk4C8C[buf] + view)->y0 = y;
        (h->unk4C8C[buf] + view)->x1 = 308;
        (h->unk4C8C[buf] + view)->y1 = y;
        y = yoff + 117;
        (h->unk4C8C[buf] + view)->x2 = 299;
        (h->unk4C8C[buf] + view)->y2 = y;
        (h->unk4C8C[buf] + view)->x3 = 308;
        (h->unk4C8C[buf] + view)->y3 = y;
        AddPrim(ot, p2);
    }
    if (h->unk3EE[view] != 0)
    {
        Player *c = h->players[view];
        s32 v = (c->unk208.vy >> 6) * 1000 / (timerGetFrameTicks() * 195);
        if (v < 0)
        {
            v = -v;
        }
        sprintf(text, "%d", v);
        fontSetColor(0, 30, 200, 30);
        func_801675F4(0, 204, yoff + 105, text, (TextPrims *)prim);
        func_80167154(0);
    }
    HUD_SIDE(prim, HUD_LEFT)
    if (h->players[view]->unk82A != 0)
    {
        (h->unk5374.sprt[buf] + view)->x0 = 54;
        (h->unk5374.sprt[buf] + view)->y0 = yoff + 101;
        AddPrim(ot, &h->unk5374.sprt[buf][view]);
        AddPrim(ot, &h->unk5374.mode[buf][view]);
        if (h->unk3EE[view] != 0)
        {
            AddPrim(ot, &h->unk53F4.sprt[buf][view]);
            AddPrim(ot, &h->unk53F4.mode[buf][view]);
        }
    }
    else if (D_801C34EC->unk127E5 != 0)
    {
        Camera *t = &D_801C34EC->camera;
        s32 a2;
        func_801253C8(&pos, &t->unk38->pos);
        pos.vz += 80;
        {
            Player *c = h->players[view];
            ang = ratan2(pos.vx - c->unk1E4.vx, pos.vy - c->unk1E4.vy);
        }
        ang -= h->players[view]->unk1F8;
        mathBoundSAngle(&ang);
        a2 = ang;
        if (a2 < 0)
        {
            a2 = -a2;
        }
        if (a2 < 512)
        {
            func_8012552C(&pos, &out, view);
            out.vy += yoff;
            (h->arrow[buf] + view)->x0 = out.vx;
            (h->arrow[buf] + view)->y0 = out.vy;
            (h->arrow[buf] + view)->x1 = out.vx - 5;
            (h->arrow[buf] + view)->y1 = out.vy - 10;
            (h->arrow[buf] + view)->x2 = out.vx + 5;
            (h->arrow[buf] + view)->y2 = out.vy - 10;
            if (out.vz > 80)
            {
                AddPrim(ot, &h->arrow[buf][view]);
            }
        }
    }
    {
        s32 m2 = h->players[view]->score;
        if (m2 > 99999)
        {
            m2 = 99999;
        }
        sprintf(text, "%c%5d", m2 > 0 ? '$' : ' ', m2);
        func_801675F4(1, 16, yoff + 106, text, (TextPrims *)prim);
    }
    if (h->unk3EE[view] != 0)
    {
        (h->unk5274[0].sprt[buf] + view)->x0 = -4;
        (h->unk5274[0].sprt[buf] + view)->y0 = yoff + 101;
        AddPrim(ot, &h->unk5274[0].sprt[buf][view]);
        AddPrim(ot, &h->unk5274[0].mode[buf][view]);
        (h->unk5274[1].sprt[buf] + view)->x0 = 51;
        (h->unk5274[1].sprt[buf] + view)->y0 = yoff + 99;
        AddPrim(ot, &h->unk5274[1].sprt[buf][view]);
        AddPrim(ot, &h->unk5274[1].mode[buf][view]);
        if (D_801C34EC->unk7D8 == 3 && D_801C34EC->unk12688 == 4)
        {
            sprintf(text, "%d", D_801C34EC->unk12680 / 60);
            fontSetColor(0, 200, 200, 50);
            func_80167620(0, AT_MIDDLE(160), yoff + 25, text, (TextPrims *)prim);
        }
    }
}

void func_80106E38(Hud *p, u_long *ot, s32 i, s32 buf, s32 y)
{
    func_80108B84(p, ot, i, buf, y);
    if (func_80133040() != 0)
    {
        setXY0(&p->unk10D8[0].sprt[buf][i], 3, y - 8);
        setXY0(&p->unk10D8[1].sprt[buf][i], 9, y - 7);
        setXY0(&p->unk10D8[2].sprt[buf][i], 28, y + 18);
        setXY0(&p->unk10D8[3].sprt[buf][i], 68, y - 7);
        setXY0(&p->unk10D8[4].sprt[buf][i], 9, y + 21);
        setXY0(&p->unk10D8[5].sprt[buf][i], 12, y + 67);
        setXY0(&p->unk10D8[6].sprt[buf][i], 85, y + 21);
    }
    AddPrim(ot, &p->unk10D8[0].sprt[buf][i]);
    AddPrim(ot, &p->unk10D8[0].mode[buf][i]);
    AddPrim(ot, &p->unk10D8[1].sprt[buf][i]);
    AddPrim(ot, &p->unk10D8[1].mode[buf][i]);
    AddPrim(ot, &p->unk10D8[2].sprt[buf][i]);
    AddPrim(ot, &p->unk10D8[2].mode[buf][i]);
    AddPrim(ot, &p->unk10D8[3].sprt[buf][i]);
    AddPrim(ot, &p->unk10D8[3].mode[buf][i]);
    AddPrim(ot, &p->unk10D8[4].sprt[buf][i]);
    AddPrim(ot, &p->unk10D8[4].mode[buf][i]);
    AddPrim(ot, &p->unk10D8[5].sprt[buf][i]);
    AddPrim(ot, &p->unk10D8[5].mode[buf][i]);
    AddPrim(ot, &p->unk10D8[6].sprt[buf][i]);
    AddPrim(ot, &p->unk10D8[6].mode[buf][i]);
}

void func_80107094(Hud *h, u_long *ot, s32 buf, s32 view, s32 y)
{
    if (func_80133040())
    {
        if (h->unk3A8 == 2)
        {
            setXY0(&h->unk204C[0].sprt[buf][view], 278, y + 44);
            setXY0(&h->unk204C[1].sprt[buf][view], 318, y + 70);
            setXY0(&h->unk2B4C.sprt[buf][view], 240, y + 102);
            setXY4(&((POLY_F4(*)[2])h->unk1FEC)[buf][view], 277, 44, 298, 44, 277, 110, 298, 110);
            AddPrim(ot, &((POLY_F4(*)[2])h->unk1FEC)[buf][view]);
        }
        else
        {
            setXY0(&h->unk204C[0].sprt[buf][view], 118, 149);
            setXY0(&h->unk204C[1].sprt[buf][view], 158, 200);
            setXY0(&h->unk2B4C.sprt[buf][view], 80, 207);
        }
    }
    AddPrim(ot, &h->unk204C[0].sprt[buf][view]);
    AddPrim(ot, &h->unk204C[0].mode[buf][view]);
    AddPrim(ot, &h->unk204C[1].sprt[buf][view]);
    AddPrim(ot, &h->unk204C[1].mode[buf][view]);
    AddPrim(ot, &h->unk2B4C.sprt[buf][view]);
    AddPrim(ot, &h->unk2B4C.mode[buf][view]);
}

static inline void set_divider(POLY_F4 *d)
{
    d->x0 = 0;
    d->y0 = 0;
    d->x1 = 3;
    d->y1 = 0;
    d->x2 = 0;
    d->y2 = 240;
    d->x3 = 3;
    d->y3 = 240;
}

static inline void putRgb0(SPRT *p, s32 r, s32 g, s32 b)
{
    p->r0 = r;
    p->g0 = g;
    p->b0 = b;
}

static inline void putXy4(POLY_F4 *p, s32 x0, s32 y0, s32 x1, s32 y1, s32 x2, s32 y2, s32 x3, s32 y3)
{
    p->x0 = x0;
    p->y0 = y0;
    p->x1 = x1;
    p->y1 = y1;
    p->x2 = x2;
    p->y2 = y2;
    p->x3 = x3;
    p->y3 = y3;
}

void func_801072E0(Hud *h, s32 view)
{
    s32 scr[3];
    s32 pos[3];
    char buf[32];
    s16 a;
    s32 db = (s16)h->buf;
    RenderFrame *otp;
    s16 sel;
    s32 flag;
    u_long *ot;
    SPRT *s;
    s32 t1;
    s16 n;
    s32 i;
    s32 f;
    Player *q;
    Player *p;
    POLY_F4 *b;

    if (view == 0)
    {
        otp = func_80132F10();
    }
    else
    {
        otp = func_80132F28();
    }
    ot = (u_long *)otp->ot;
    if (view == 1)
    {
        set_divider(&h->divider[db][view]);
        AddPrim(ot, &h->divider[db][view]);
    }
    if (h->unk3EE[view] != 0)
    {
        func_80106E38(h, ot, view, db, 0);
    }
    if (h->unk3EE[view] != 0 && func_8013A06C() == 0 && D_801C34EC->unk7D8 == 3)
    {
        func_80108650(h, ot, view, db, (TextPrims *)otp, 0);
    }
    sel = h->players[view]->weapons.unk41;
    if (h->unk3EE[view] != 0)
    {
        if (h->players[view]->weapons.unk30 != 0)
        {
            h->blinkCount[view]++;
            if (h->blinkCount[view] >= 11)
            {
                h->blink[view] ^= 1;
                h->blinkCount[view] = 0;
            }
        }
        else
        {
            h->blink[view] = 1;
            h->blinkCount[view] = 0;
        }
        for (i = 0; i < 9; i++)
        {
            s = &h->unk214C[i][db][view];
            n = h->players[view]->weapons.unk43[i];
            if (n < 0)
            {
                n = 99;
            }
            if (n <= 0)
            {
                continue;
            }
            f = 0;
            q = h->players[view];
            if (q->weapons.unk4C[i] != 0)
            {
                f = 1;
            }
            else if (q->unk1A1 != 0)
            {
                f = 1;
            }
            if (f)
            {
                if (sel == i)
                {
                    setRGB0(s, 255, 0, 0);
                }
                else
                {
                    setRGB0(s, 100, 7, 7);
                }
            }
            else if (sel == i)
            {
                setRGB0(s, 35, 255, 35);
            }
            else
            {
                setRGB0(s, 7, 100, 7);
            }
            setXY0(s, 120, i * 7 + 151);
            if (sel == i)
            {
                setXY0(h->unk4CEC.sprt[db] + view, 116, i * 7 + 149);
                AddPrim(ot, &h->unk4CEC.sprt[db][view]);
                AddPrim(ot, &h->unk4CEC.mode[db][view]);
            }
            if (i == 7 && (p = h->players[view])->weapons.unk30 != 0)
            {
                if (h->blink[view] != 0)
                {
                    if (p->weapons.unk4C[i] != 0 || p->unk1A1 != 0)
                    {
                        setRGB0(s, 255, 0, 0);
                    }
                    else
                    {
                        setRGB0(s, 35, 255, 35);
                    }
                }
                else
                {
                    setRGB0(s, 0, 0, 0);
                }
            }
            AddPrim(ot, s);
            AddPrim(ot, &h->unk278C[i][db][view]);
            s = &h->unk35CC[i][db][view][0];
            t1 = (s32)(s + 1);
            if (h->players[view]->weapons.unk4C[i] != 0 || h->players[view]->unk1A1 != 0)
            {
                if (sel == i)
                {
                    setRGB0(s, 255, 0, 0);
                    setRGB0(((SPRT *)t1), 255, 0, 0);
                }
                else
                {
                    setRGB0(s, 100, 7, 7);
                    setRGB0(((SPRT *)t1), 100, 7, 7);
                }
            }
            else if (sel == i)
            {
                setRGB0(s, 35, 255, 35);
                setRGB0(((SPRT *)t1), 35, 255, 35);
            }
            else
            {
                setRGB0(s, 7, 100, 7);
                setRGB0(((SPRT *)t1), 7, 100, 7);
            }
            if (i == 7 && (p = h->players[view])->weapons.unk30 != 0)
            {
                if (h->blink[view] != 0)
                {
                    if (p->weapons.unk4C[i] != 0 || p->unk1A1 != 0)
                    {
                        setRGB0(s, 255, 0, 0);
                        setRGB0(((SPRT *)t1), 255, 0, 0);
                    }
                    else
                    {
                        setRGB0(s, 35, 255, 35);
                        setRGB0(((SPRT *)t1), 35, 255, 35);
                    }
                }
                else
                {
                    setRGB0(s, 0, 0, 0);
                    setRGB0(((SPRT *)t1), 0, 0, 0);
                }
            }
            if (n != 99)
            {
                if (n < 10)
                {
                    setXY0(((SPRT *)t1), 134, i * 7 + 151);
                    func_80167F30(n, ((SPRT *)t1), h->unk3D1C, ot);
                }
                else
                {
                    setXY0(s, 130, i * 7 + 151);
                    setXY0(((SPRT *)t1), 134, i * 7 + 151);
                    func_80167F30(n, s, h->unk3D1C, ot);
                }
                AddPrim(ot, &h->unk3B6C[i][db][view]);
            }
        }
    }
    if (h->unk3EE[view] != 0)
    {
        SPRT *first;
        s = &h->unk2BCC[sel][db][view];
        setXY0(s, 86, 215);
        t1 = (s32)(h->unk3D94[sel][db][view]);
        if (h->players[view]->weapons.unk4C[sel] != 0 || h->players[view]->unk1A1 != 0)
        {
            setRGB0(s, 255, 0, 0);
            setRGB0(((SPRT *)t1), 255, 0, 0);
            setRGB0(&h->unk3D94[sel][db][view][1], 255, 0, 0);
        }
        else
        {
            setRGB0(s, 35, 255, 35);
            setRGB0(((SPRT *)t1), 35, 255, 35);
            setRGB0(&h->unk3D94[sel][db][view][1], 35, 255, 35);
        }
        AddPrim(ot, s);
        AddPrim(ot, &h->unk320C[sel][db][view]);
        s = &h->unk3D94[sel][db][view][1];
        n = h->players[view]->weapons.unk43[sel];
        if (n < 0)
        {
            n = 1;
        }
        if (n < 10)
        {
            setXY0(s, 132, 215);
            func_80167F30(n, s, h->unk44E4, ot);
        }
        else
        {
            setXY0(((SPRT *)t1), 126, 215);
            setXY0(s, 134, 215);
            func_80167F30(n, ((SPRT *)t1), h->unk44E4, ot);
        }
        AddPrim(ot, &h->unk4334[sel][db][view]);
    }
    else
    {
        Player *p = h->players[view];
        if (p->weapons.unk43[sel] != 0)
        {
            if (sel == 7 && (p->weapons.unk4C[sel] != 0 || p->unk1A1 != 0))
            {
                sel = 9;
            }
            setXY0(h->unk4D74[sel][db] + view, 120, 194);
            AddPrim(ot, &h->unk4D74[sel][db][view]);
            AddPrim(ot, &h->unk5094[sel][db][view]);
        }
    }
    if (h->unk3EE[view] != 0)
    {
        s32 k = func_8013A9F0(h->players[view]->unk7D0) & 0xFF;
        s32 m = k - 1;
        if (m >= 10)
        {
            sprintf(buf, "%d", m);
        }
        else
        {
            buf[0] = k + 47;
            buf[1] = 0;
        }
        func_801675F4(1, 141, 152, buf, (TextPrims *)otp);
    }
    if (h->unk3EE[view] != 0)
    {
        Player *p = h->players[view];
        t1 = p->unk10C * 16 / p->unk110;
        if (t1 > 16)
        {
            t1 = 16;
        }
        if (t1 == 0)
        {
            t1 = 1;
        }
        if (t1 < 5)
        {
            h->healthBlinkCount[view]++;
            if (h->healthBlinkCount[view] >= 6)
            {
                h->healthBlink[view] ^= 1;
                h->healthBlinkCount[view] = 0;
            }
        }
        else
        {
            h->healthBlink[view] = 1;
            h->healthBlinkCount[view] = 0;
        }
        for (i = 0; i < t1; i++)
        {
            b = &h->health[i][db][view];
            func_80108A94((s32)h, t1, (FontSprite *)b);
            if (h->healthBlink[view] != 0)
            {
                setXY4(&h->health[i][db][view], 140, 193 - i * 2, 148, 193 - i * 2, 140, 194 - i * 2, 148, 194 - i * 2);
                AddPrim(ot, b);
            }
        }
    }
    if (h->unk3EE[view] != 0)
    {
        if (h->players[view]->weapons.unk40 != 0)
        {
            (h->unk4BBC[0][db] + view)->x0 = 139;
            (h->unk4BBC[0][db] + view)->y0 = 201;
            AddPrim(ot, &h->unk4BBC[0][db][view]);
            if (h->players[view]->weapons.unk40 >= 2)
            {
                (h->unk4BBC[1][db] + view)->x0 = 144;
                (h->unk4BBC[1][db] + view)->y0 = 201;
                AddPrim(ot, &h->unk4BBC[1][db][view]);
            }
            AddPrim(ot, &h->unk4C5C[db][view]);
        }
    }
    if (h->unk3EE[view] != 0)
    {
        s32 w;
        s32 x;
        t1 = h->players[view]->weapons.unk28 * 16 / 1000;
        if (t1 > 16)
        {
            t1 = 16;
        }
        (h->turbo[db] + view)->x0 = (w = (16 - t1) * 2) + 84;
        (h->turbo[db] + view)->y0 = 209;
        (h->turbo[db] + view)->x1 = w + (x = t1 * 2 + 84);
        (h->turbo[db] + view)->y1 = 209;
        (h->turbo[db] + view)->x2 = w + 84;
        (h->turbo[db] + view)->y2 = 213;
        (h->turbo[db] + view)->x3 = w + x;
        (h->turbo[db] + view)->y3 = 213;
        func_80108A94((s32)h, t1, (FontSprite *)&h->turbo[db][view]);
        AddPrim(ot, &h->turbo[db][view]);
    }
    if (h->unk3EE[view] != 0)
    {
        func_80107094(h, ot, db, view, 0);
    }
    if (h->unk3EE[view] != 0)
    {
        POLY_F4 *b = &h->unk4C8C[db][view];
        func_80108A94((s32)h, (500 - h->players[view]->weapons.unk8) * 16 / 500, (FontSprite *)b);
        (h->unk4C8C[db] + view)->x0 = 139;
        (h->unk4C8C[db] + view)->y0 = 215;
        (h->unk4C8C[db] + view)->x1 = 148;
        (h->unk4C8C[db] + view)->y1 = 215;
        (h->unk4C8C[db] + view)->x2 = 139;
        (h->unk4C8C[db] + view)->y2 = 222;
        (h->unk4C8C[db] + view)->x3 = 148;
        (h->unk4C8C[db] + view)->y3 = 222;
        AddPrim(ot, b);
    }
    if (h->players[view]->unk82A != 0)
    {
        (h->unk5374.sprt[db] + view)->x0 = 48;
        (h->unk5374.sprt[db] + view)->y0 = 203;
        AddPrim(ot, &h->unk5374.sprt[db][view]);
        AddPrim(ot, &h->unk5374.mode[db][view]);
    }
    else if (D_801C34EC->unk127E5 != 0)
    {
        Camera *o = &D_801C34EC->camera;
        s32 t;
        Player *p;
        func_801253C8((Vec3 *)pos, (Vec3 *)(*(s32 *)((u8 *)o + 0x38) + 0x1C));
        pos[2] += 80;
        p = h->players[view];
        a = ratan2(pos[0] - p->unk1E4.vx, pos[1] - p->unk1E4.vy);
        a = a - h->players[view]->unk1F8;
        mathBoundSAngle(&a);
        t = a;
        if (t < 0)
        {
            t = -t;
        }
        if (t < 512)
        {
            func_8012552C((Vec3 *)pos, (Vec3 *)scr, view);
            (h->arrow[db] + view)->x0 = scr[0];
            (h->arrow[db] + view)->y0 = scr[1];
            (h->arrow[db] + view)->x1 = scr[0] - 5;
            (h->arrow[db] + view)->y1 = scr[1] - 10;
            (h->arrow[db] + view)->x2 = scr[0] + 5;
            (h->arrow[db] + view)->y2 = scr[1] - 10;
            if (scr[2] > 80)
            {
                AddPrim(ot, &h->arrow[db][view]);
            }
        }
    }
    {
        s32 m = h->players[view]->score;
        if (m > 99999)
        {
            m = 99999;
        }
        sprintf(buf, "%c%d", '$', m);
        func_801675F4(1, 10, 213, buf, (TextPrims *)otp);
    }
    if (h->unk3EE[view] != 0)
    {
        if (D_801C34EC->unk7D8 == 3 && D_801C34EC->unk12688 == 4)
        {
            s32 t = D_801C34EC->unk12680 / 60;
            if (t > 0)
            {
                sprintf(buf, "%d", t);
                fontSetColor(0, 200, 200, 50);
                func_80167620(0, 120, 30, buf, (TextPrims *)otp);
            }
        }
    }
}

static inline void barBlink2(Hud *h, s32 n, s32 view)
{
    if (n < 5)
    {
        if (++h->barTime[view] >= 6)
        {
            h->barOn[view] ^= 1;
            h->barTime[view] = 0;
        }
    }
    else
    {
        h->barOn[view] = 1;
        h->barTime[view] = 0;
    }
}
void func_80108650(Hud *h, u_long *ot, s32 view, s32 buf, TextPrims *t, s32 y)
{
    char text[32];
    s32 n, i, y1, y2;
    POLY_F4 *f;

    text[0] = D_801C34EC->unk12754 + '0';
    text[1] = 0;
    func_801675F4(1, 92, y + 21, text, t);
    if (D_801C34EC->unk1106D)
    {
        h->unk1AE4 = 0;
        n = D_801C34EC->unk11088 * 16 / 500;
        if (n > 16)
        {
            n = 16;
        }
        if (n == 0)
        {
            n = 1;
        }
        barBlink2(h, n, view);
        for (i = 0; i < n; i++)
        {
            f = &h->bar[i][buf][view];
            func_80108A94((s32)h, n, (FontSprite *)f);
            if (h->barOn[view])
            {
                y1 = y;
                y1 += 63 - i * 2;
                setXY4(f, 92, y1, 97, y1, 92, y1 + 1, 97, y1 + 1);
                AddPrim(ot, f);
            }
        }
    }
    else
    {
        h->unk1AE4 = func_8010B4EC(h, view);
        if (h->unk1AE4)
        {
            n = h->unk1AE4->unk10C * 16 / h->unk1AE4->unk110;
            if (n > 16)
            {
                n = 16;
            }
            if (n == 0)
            {
                n = 1;
            }
            barBlink2(h, n, view);
            for (i = 0; i < n; i++)
            {
                f = &h->bar[i][buf][view];
                func_80108A94((s32)h, n, (FontSprite *)f);
                y2 = y;
                y2 += 63 - i * 2;
                setXY4(f, 92, y2, 97, y2, 92, y2 + 1, 97, y2 + 1);
                if (h->barOn[view])
                {
                    AddPrim(ot, f);
                }
            }
        }
    }
    setXY0(&h->unk1464.sprt[buf][view], 88, y - 8);
    AddPrim(ot, &h->unk1464.sprt[buf][view]);
    AddPrim(ot, &h->unk1464.mode[buf][view]);
}

void func_80108A94(s32 a0, s32 n, FontSprite *f)
{
    if (n < 5)
    {
        f->r = func_80176CBC(f->r, 255, 13);
        f->g = func_80176CBC(f->g, 0, 13);
        f->b = func_80176CBC(f->b, 0, 13);
    }
    else if (n < 9)
    {
        f->r = func_80176CBC(f->r, 255, 5);
        f->g = func_80176CBC(f->g, 255, 5);
        f->b = func_80176CBC(f->b, 0, 5);
    }
    else
    {
        f->r = func_80176CBC(f->r, 30, 3);
        f->g = func_80176CBC(f->g, 200, 3);
        f->b = func_80176CBC(f->b, 30, 3);
    }
}

void func_80108B74(Hud *p, s32 i)
{
    p->unk1460[i] = 0;
}

void func_80108B84(Hud *p, u_long *ot, s32 i, s32 buf, s32 y)
{
    s32 j;

    for (j = 0; j < (s8)p->unk1460[i]; j++)
    {
        AddPrim(ot, &p->unk458[j][buf][i]);
    }
#ifdef PLATFORM_PC
    rtUpgradersDraw(p, ot, i, buf, y); /* under the cars */
#endif
    if (func_80133040() != 0)
    {
        setXY2(&p->cross[buf][i][0], 47, y + 44, 51, y + 44);
        setXY2(&p->cross[buf][i][1], 49, y + 43, 49, y + 45);
        setXY4(&p->frame[buf][i], 12, y + 21, 85, y + 21, 12, y + 67, 85, y + 67);
    }
    AddPrim(ot, &p->cross[buf][i][0]);
    AddPrim(ot, &p->cross[buf][i][1]);
    AddPrim(ot, &p->frame[buf][i]);
    func_80108B74((Hud *)p, i);
}

void func_80108D60(Hud *p, s32 a, Vec3 *pos, s32 i, s32 e)
{
    Vec3 d;
    s32 x;
    s32 y;
    s32 up;
    s32 buf;
    s32 dz;
    LINE_F2 *l;
    LINE_F2 *m;

    buf = (s16)(p->buf ^ 1);
    up = 0;
    if (i == 1 && p->unk3A8 == 2)
    {
        up = -12;
    }
    dz = pos->vz - p->unk390[i]->pos.vz;
    dz = ABS(dz);
    if (dz <= 8000)
    {
        if ((s8)p->unk1460[i] + 2 <= 24)
        {
            if (D_801C34EC->unk1106D == 0 || (a != 380 && a != 1120))
            {
                d.vx = pos->vx - p->unk390[i]->pos.vx;
                d.vy = pos->vy - p->unk390[i]->pos.vy;
                d.vz = pos->vz - p->unk390[i]->pos.vz;
                x = (d.vx * rcos(p->unk390[i]->rot.vz) - d.vy * rsin(p->unk390[i]->rot.vz)) / p->unk145C;
                y = -(d.vx * rsin(p->unk390[i]->rot.vz) + d.vy * rcos(p->unk390[i]->rot.vz)) / p->unk145C;
                if (x > 34)
                {
                    x = 34;
                }
                if (x < -34)
                {
                    x = -34;
                }
                if (y > 21)
                {
                    y = 21;
                }
                if (y < -21)
                {
                    y = -21;
                }
                x += 49;
                y += 44;
                y += up;
                l = (LINE_F2 *)&p->unk458[(s8)p->unk1460[i]][buf][i];
                m = (LINE_F2 *)&p->unk458[(s8)p->unk1460[i] + 1][buf][i];
                if (e)
                {
                    setXY2(l, x - 2, y, x + 2, y);
                    setXY2(m, x, y - 2, x, y + 2);
                }
                else
                {
                    setXY2(l, x, y, x + 1, y);
                    setXY2(m, x, y + 1, x + 1, y + 1);
                }
                switch (a)
                {
                case 0x10:
                    setRGB0(l, 255, 144, 98);
                    setRGB0(m, 255, 144, 98);
                    break;
                case 0x20:
                    setRGB0(l, 222, 140, 24);
                    setRGB0(m, 222, 140, 24);
                    break;
                case 0x30:
                    setRGB0(l, 160, 160, 200);
                    setRGB0(m, 160, 160, 200);
                    break;
                case 0x40:
                    setRGB0(l, 111, 250, 84);
                    setRGB0(m, 111, 250, 84);
                    break;
                case 0x50:
                    setRGB0(l, 160, 32, 240);
                    setRGB0(m, 160, 32, 240);
                    break;
                case 0x60:
                    setRGB0(l, 255, 255, 255);
                    setRGB0(m, 227, 10, 10);
                    break;
                case 0x70:
                    setRGB0(l, 218, 112, 214);
                    setRGB0(m, 218, 112, 214);
                    break;
                case 0x80:
                    setRGB0(l, 227, 10, 10);
                    setRGB0(m, 227, 10, 10);
                    break;
                case 0x90:
                    setRGB0(l, 200, 180, 50);
                    setRGB0(m, 200, 180, 50);
                    break;
                case 0xA0:
                    setRGB0(l, 210, 172, 84);
                    setRGB0(m, 210, 172, 84);
                    break;
                case 0xB0:
                    setRGB0(l, 100, 50, 255);
                    setRGB0(m, 100, 50, 255);
                    break;
                case 380:
                case 1120:
                    setRGB0(l, 255, 255, 255);
                    setRGB0(m, 255, 255, 255);
                    break;
                default:
                    setRGB0(l, 255, 255, 255);
                    setRGB0(m, 255, 255, 255);
                    break;
                }
                p->unk1460[i] += 2;
            }
        }
    }
}

void func_8010935C(Hud *p, s32 i)
{
    p->unk3EE[i] = 1;
}

void func_80109370(Hud *p, s32 i)
{
    p->unk3EE[i] = 1 - p->unk3EE[i];
}

void func_8010938C(Hud *const p, SpriteSource *src)
{
    SpriteRect r;
    s32 i, j;
    s32 dy = 0;

    grutilsParse2DSprite(src, &r, 1);
    for (i = 0; i < 2; i++)
    {
        if (i == 1)
        {
            dy = -12;
        }
        for (j = 0; j < 2; j++)
        {
            setSprt(&p->unk10D8[0].sprt[j][i]);
            p->unk10D8[0].sprt[j][i].clut = r.clut;
            setUV0(&p->unk10D8[0].sprt[j][i], r.u, r.v);
            setWH(&p->unk10D8[0].sprt[j][i], r.w, r.h);
            func_8015B7B4(&p->unk10D8[0].sprt[j][i], 1);
            SetSemiTrans(&p->unk10D8[0].sprt[j][i], 1);
            setXY0(&p->unk10D8[0].sprt[j][i], 3, dy - 8);
            setRGB0(&p->unk10D8[0].sprt[j][i], r.r, r.g, r.b);
            SetDrawMode(&p->unk10D8[0].mode[j][i], 0, 0, r.tpage, 0);
        }
    }
}

void func_80109544(Hud *const p, SpriteSource *src)
{
    SpriteRect r;
    s32 i, j;

    grutilsParse2DSprite(src, &r, 1);
    for (i = 0; i < 2; i++)
    {
        for (j = 0; j < 2; j++)
        {
            setSprt(&p->unk1464.sprt[j][i]);
            p->unk1464.sprt[j][i].clut = r.clut;
            setUV0(&p->unk1464.sprt[j][i], r.u, r.v);
            setWH(&p->unk1464.sprt[j][i], r.w, r.h);
            setXY0(&p->unk1464.sprt[j][i], 88, -8);
            setRGB0(&p->unk1464.sprt[j][i], r.r, r.g, r.b);
            SetDrawMode(&p->unk1464.mode[j][i], 0, 0, r.tpage, 0);
        }
    }
}

void func_80109680(Hud *const p, SpriteSource *src)
{
    SpriteRect r[6];
    s32 dy = 0;
    s32 j, i;

    grutilsParse2DSprite(src, r, 6);
    for (i = 0; i < 2; i++)
    {
        if (i == 1)
        {
            dy = -12;
        }
        for (j = 0; j < 2; j++)
        {
            setSprt(&p->unk10D8[1].sprt[j][i]);
            p->unk10D8[1].sprt[j][i].clut = r[0].clut;
            setUV0(&p->unk10D8[1].sprt[j][i], r[0].u, r[0].v);
            setWH(&p->unk10D8[1].sprt[j][i], r[0].w, r[0].h);
            setXY0(&p->unk10D8[1].sprt[j][i], 9, dy - 7);
            setRGB0(&p->unk10D8[1].sprt[j][i], r[0].r, r[0].g, r[0].b);
            SetDrawMode(&p->unk10D8[1].mode[j][i], 0, 0, r[0].tpage, 0);
            setSprt(&p->unk10D8[2].sprt[j][i]);
            p->unk10D8[2].sprt[j][i].clut = r[1].clut;
            setUV0(&p->unk10D8[2].sprt[j][i], r[1].u, r[1].v);
            setWH(&p->unk10D8[2].sprt[j][i], r[1].w, r[1].h);
            setXY0(&p->unk10D8[2].sprt[j][i], 28, dy + 18);
            setRGB0(&p->unk10D8[2].sprt[j][i], r[1].r, r[1].g, r[1].b);
            SetDrawMode(&p->unk10D8[2].mode[j][i], 0, 0, r[1].tpage, 0);
            setSprt(&p->unk10D8[3].sprt[j][i]);
            p->unk10D8[3].sprt[j][i].clut = r[2].clut;
            setUV0(&p->unk10D8[3].sprt[j][i], r[2].u, r[2].v);
            setWH(&p->unk10D8[3].sprt[j][i], r[2].w, r[2].h);
            setXY0(&p->unk10D8[3].sprt[j][i], 68, dy - 7);
            setRGB0(&p->unk10D8[3].sprt[j][i], r[2].r, r[2].g, r[2].b);
            SetDrawMode(&p->unk10D8[3].mode[j][i], 0, 0, r[2].tpage, 0);
            setSprt(&p->unk10D8[4].sprt[j][i]);
            p->unk10D8[4].sprt[j][i].clut = r[3].clut;
            setUV0(&p->unk10D8[4].sprt[j][i], r[3].u, r[3].v);
            setWH(&p->unk10D8[4].sprt[j][i], r[3].w, r[3].h);
            setXY0(&p->unk10D8[4].sprt[j][i], 9, dy + 21);
            setRGB0(&p->unk10D8[4].sprt[j][i], r[3].r, r[3].g, r[3].b);
            SetDrawMode(&p->unk10D8[4].mode[j][i], 0, 0, r[3].tpage, 0);
            setSprt(&p->unk10D8[5].sprt[j][i]);
            p->unk10D8[5].sprt[j][i].clut = r[4].clut;
            setUV0(&p->unk10D8[5].sprt[j][i], r[4].u, r[4].v);
            setWH(&p->unk10D8[5].sprt[j][i], r[4].w, r[4].h);
            setXY0(&p->unk10D8[5].sprt[j][i], 12, dy + 67);
            setRGB0(&p->unk10D8[5].sprt[j][i], r[4].r, r[4].g, r[4].b);
            SetDrawMode(&p->unk10D8[5].mode[j][i], 0, 0, r[4].tpage, 0);
            setSprt(&p->unk10D8[6].sprt[j][i]);
            p->unk10D8[6].sprt[j][i].clut = r[5].clut;
            setUV0(&p->unk10D8[6].sprt[j][i], r[5].u, r[5].v);
            setWH(&p->unk10D8[6].sprt[j][i], r[5].w, r[5].h);
            setXY0(&p->unk10D8[6].sprt[j][i], 85, dy + 21);
            setRGB0(&p->unk10D8[6].sprt[j][i], r[5].r, r[5].g, r[5].b);
            SetDrawMode(&p->unk10D8[6].mode[j][i], 0, 0, r[5].tpage, 0);
        }
    }
}

void func_80109AEC(Hud *const p, SpriteSource *src)
{
    SpriteRect r[12];
    s32 i, j;

    grutilsParse2DSprite(src, r, 12);
    for (i = 0; i < 2; i++)
    {
        for (j = 0; j < 12; j++)
        {
            setSprt(&p->unk1AE8[j][i]);
            p->unk1AE8[j][i].clut = r[j].clut;
            setUV0(&p->unk1AE8[j][i], r[j].u, r[j].v);
            setWH(&p->unk1AE8[j][i], r[j].w, r[j].h);
            setXY0(&p->unk1AE8[j][i], 103, 28);
            setRGB0(&p->unk1AE8[j][i], r[j].r, r[j].g, r[j].b);
            SetDrawMode(&p->unk1CC8[j][i], 0, 0, r[j].tpage, 0);
        }
    }
}

void func_80109C40(Hud *const p, SpriteSource *src)
{
    SpriteRect r[4];
    s32 j, i;

    grutilsParse2DSprite(src, r, 4);
    for (i = 0; i < 2; i++)
    {
        for (j = 0; j < 2; j++)
        {
            setSprt(&p->unk1DEC[0].sprt[j][i]);
            p->unk1DEC[0].sprt[j][i].clut = r[0].clut;
            setUV0(&p->unk1DEC[0].sprt[j][i], r[0].u, r[0].v);
            setWH(&p->unk1DEC[0].sprt[j][i], r[0].w, r[0].h);
            setXY0(&p->unk1DEC[0].sprt[j][i], 112, -8);
            setRGB0(&p->unk1DEC[0].sprt[j][i], r[0].r, r[0].g, r[0].b);
            SetDrawMode(&p->unk1DEC[0].mode[j][i], 0, 0, r[0].tpage, 0);
            setSprt(&p->unk1DEC[1].sprt[j][i]);
            p->unk1DEC[1].sprt[j][i].clut = r[1].clut;
            setUV0(&p->unk1DEC[1].sprt[j][i], r[1].u, r[1].v);
            setWH(&p->unk1DEC[1].sprt[j][i], r[1].w, r[1].h);
            setXY0(&p->unk1DEC[1].sprt[j][i], 103, 14);
            setRGB0(&p->unk1DEC[1].sprt[j][i], r[1].r, r[1].g, r[1].b);
            SetDrawMode(&p->unk1DEC[1].mode[j][i], 0, 0, r[1].tpage, 0);
            setSprt(&p->unk1DEC[2].sprt[j][i]);
            p->unk1DEC[2].sprt[j][i].clut = r[2].clut;
            setUV0(&p->unk1DEC[2].sprt[j][i], r[2].u, r[2].v);
            setWH(&p->unk1DEC[2].sprt[j][i], r[2].w, r[2].h);
            setXY0(&p->unk1DEC[2].sprt[j][i], 231, 14);
            setRGB0(&p->unk1DEC[2].sprt[j][i], r[2].r, r[2].g, r[2].b);
            SetDrawMode(&p->unk1DEC[2].mode[j][i], 0, 0, r[2].tpage, 0);
            setSprt(&p->unk1DEC[3].sprt[j][i]);
            p->unk1DEC[3].sprt[j][i].clut = r[3].clut;
            setUV0(&p->unk1DEC[3].sprt[j][i], r[3].u, r[3].v);
            setWH(&p->unk1DEC[3].sprt[j][i], r[3].w, r[3].h);
            setXY0(&p->unk1DEC[3].sprt[j][i], 285, 14);
            setRGB0(&p->unk1DEC[3].sprt[j][i], r[3].r, r[3].g, r[3].b);
            SetDrawMode(&p->unk1DEC[3].mode[j][i], 0, 0, r[3].tpage, 0);
        }
    }
}

void func_80109F94(Hud *const p, SpriteSource *src)
{
    SpriteRect r[2];
    s32 dy = 0;
    s32 i, j;

    grutilsParse2DSprite(src, r, 2);
    for (i = 0; i < 2; i++)
    {
        if (i == 1)
        {
            dy = -12;
        }
        for (j = 0; j < 2; j++)
        {
            setSprt(&p->unk204C[0].sprt[j][i]);
            p->unk204C[0].sprt[j][i].clut = r[0].clut;
            setUV0(&p->unk204C[0].sprt[j][i], r[0].u, r[0].v);
            setWH(&p->unk204C[0].sprt[j][i], r[0].w, r[0].h);
            setRGB0(&p->unk204C[0].sprt[j][i], r[0].r, r[0].g, r[0].b);
            if (func_80133040() != 0)
            {
                setXY0(&p->unk204C[0].sprt[j][i], 278, dy + 44);
            }
            else
            {
                setXY0(&p->unk204C[0].sprt[j][i], 278, 149);
            }
            SetDrawMode(&p->unk204C[0].mode[j][i], 0, 0, r[0].tpage, 0);
            setSprt(&p->unk204C[1].sprt[j][i]);
            p->unk204C[1].sprt[j][i].clut = r[1].clut;
            setUV0(&p->unk204C[1].sprt[j][i], r[1].u, r[1].v);
            setWH(&p->unk204C[1].sprt[j][i], r[1].w, r[1].h);
            setRGB0(&p->unk204C[1].sprt[j][i], r[1].r, r[1].g, r[1].b);
            if (func_80133040() != 0)
            {
                setXY0(&p->unk204C[1].sprt[j][i], 318, dy + 70);
            }
            else
            {
                setXY0(&p->unk204C[1].sprt[j][i], 318, 200);
            }
            SetDrawMode(&p->unk204C[1].mode[j][i], 0, 0, r[1].tpage, 0);
        }
    }
}

void func_8010A208(Hud *const p, SpriteSource *src)
{
    SpriteRect r[9];
    s32 i, j, k;

    grutilsParse2DSprite(src, r, 9);
    for (i = 0; i < 2; i++)
    {
        for (j = 0; j < 2; j++)
        {
            for (k = 0; k < 9; k++)
            {
                setSprt(&p->unk214C[k][j][i]);
                p->unk214C[k][j][i].clut = r[k].clut;
                setUV0(&p->unk214C[k][j][i], r[k].u, r[k].v);
                setWH(&p->unk214C[k][j][i], r[k].w, r[k].h);
                setRGB0(&p->unk214C[k][j][i], r[k].r, r[k].g, r[k].b);
                SetDrawMode(&p->unk278C[k][j][i], 0, 0, r[k].tpage, 0);
            }
        }
    }
}

void func_8010A3B0(Hud *const p, SpriteSource *src)
{
    SpriteRect r;
    s32 dy = 0;
    s32 i, j;

    grutilsParse2DSprite(src, &r, 2);
    for (i = 0; i < 2; i++)
    {
        if (i == 1)
        {
            dy = -12;
        }
        for (j = 0; j < 2; j++)
        {
            setSprt(&p->unk2B4C.sprt[j][i]);
            p->unk2B4C.sprt[j][i].clut = r.clut;
            setUV0(&p->unk2B4C.sprt[j][i], r.u, r.v);
            setWH(&p->unk2B4C.sprt[j][i], r.w, r.h);
            setRGB0(&p->unk2B4C.sprt[j][i], r.r, r.g, r.b);
            if (func_80133040() != 0)
            {
                setXY0(&p->unk2B4C.sprt[j][i], 240, dy + 102);
            }
            else
            {
                setXY0(&p->unk2B4C.sprt[j][i], 240, 207);
            }
            SetDrawMode(&p->unk2B4C.mode[j][i], 0, 0, r.tpage, 0);
        }
    }
}

void func_8010A558(Hud *const p, SpriteSource *src)
{
    SpriteRect r[9];
    s32 i, j, k;

    grutilsParse2DSprite(src, r, 9);
    for (i = 0; i < 2; i++)
    {
        for (j = 0; j < 2; j++)
        {
            for (k = 0; k < 9; k++)
            {
                setSprt(&p->unk2BCC[k][j][i]);
                p->unk2BCC[k][j][i].clut = r[k].clut;
                setUV0(&p->unk2BCC[k][j][i], r[k].u, r[k].v);
                setWH(&p->unk2BCC[k][j][i], r[k].w, r[k].h);
                setRGB0(&p->unk2BCC[k][j][i], 35, 255, 35);
                SetDrawMode(&p->unk320C[k][j][i], 0, 0, r[k].tpage, 0);
            }
        }
    }
}

void func_8010A704(Hud *const p, SpriteSource *src)
{
    s32 i, j, k, n;

    grutilsParse2DSprite(src, p->unk3D1C, 10);
    for (i = 0; i < 2; i++)
    {
        for (j = 0; j < 2; j++)
        {
            for (k = 0; k < 9; k++)
            {
                for (n = 0; n < 2; n++)
                {
                    setSprt(&p->unk35CC[k][j][i][n]);
                    p->unk35CC[k][j][i][n].clut = p->unk3D1C[0].clut;
                    setRGB0(&p->unk35CC[k][j][i][n], 36, 150, 36);
                }
                SetDrawMode(&p->unk3B6C[k][j][i], 0, 0, p->unk3D1C[0].tpage, 0);
            }
        }
    }
}

void func_8010A888(Hud *const p, SpriteSource *src)
{
    SpriteRect r;
    s32 i, j, k;
    s32 dy = 0;

    grutilsParse2DSprite(src, &r, 1);
    for (i = 0; i < 2; i++)
    {
        if (i == 1)
        {
            dy = -12;
        }
        for (j = 0; j < 2; j++)
        {
            for (k = 0; k < 2; k++)
            {
                setSprt(&p->unk4BBC[k][j][i]);
                p->unk4BBC[k][j][i].clut = r.clut;
                setUV0(&p->unk4BBC[k][j][i], r.u, r.v);
                setWH(&p->unk4BBC[k][j][i], r.w, r.h);
                setRGB0(&p->unk4BBC[k][j][i], r.r, r.g, r.b);
                if (func_80133040() != 0)
                {
                    setXY0(&p->unk4BBC[k][j][i], k * 5 + 299, dy + 96);
                }
                else
                {
                    setXY0(&p->unk4BBC[k][j][i], k * 5 + 299, 201);
                }
            }
            SetDrawMode(&p->unk4C5C[j][i], 0, 0, r.tpage, 0);
        }
    }
}

void func_8010AA84(Hud *const p, SpriteSource *src)
{
    SpriteRect r[2];
    s32 dy = 0;
    s32 i, j;

    grutilsParse2DSprite(src, r, 2);
    for (i = 0; i < 2; i++)
    {
        if (i == 1)
        {
            dy = -12;
        }
        for (j = 0; j < 2; j++)
        {
            setSprt(&p->unk5274[0].sprt[j][i]);
            p->unk5274[0].sprt[j][i].clut = r[0].clut;
            setUV0(&p->unk5274[0].sprt[j][i], r[0].u, r[0].v);
            setWH(&p->unk5274[0].sprt[j][i], r[0].w, r[0].h);
            setRGB0(&p->unk5274[0].sprt[j][i], r[0].r, r[0].g, r[0].b);
            if (func_80133040() != 0)
            {
                setXY0(&p->unk5274[0].sprt[j][i], -4, dy + 101);
            }
            else
            {
                setXY0(&p->unk5274[0].sprt[j][i], -4, 202);
            }
            SetDrawMode(&p->unk5274[0].mode[j][i], 0, 0, r[0].tpage, 0);
            setSprt(&p->unk5274[1].sprt[j][i]);
            p->unk5274[1].sprt[j][i].clut = r[1].clut;
            setUV0(&p->unk5274[1].sprt[j][i], r[1].u, r[1].v);
            setWH(&p->unk5274[1].sprt[j][i], r[1].w, r[1].h);
            setRGB0(&p->unk5274[1].sprt[j][i], r[1].r, r[1].g, r[1].b);
            if (func_80133040() != 0)
            {
                setXY0(&p->unk5274[1].sprt[j][i], 51, dy + 99);
            }
            else
            {
                setXY0(&p->unk5274[1].sprt[j][i], 51, 199);
            }
            SetDrawMode(&p->unk5274[1].mode[j][i], 0, 0, r[1].tpage, 0);
        }
    }
}

void func_8010ACF8(Hud *const p, SpriteSource *src)
{
    SpriteRect r;
    s32 i, j;
    s32 dy = 0;

    grutilsParse2DSprite(src, &r, 1);
    for (i = 0; i < 2; i++)
    {
        if (i == 1)
        {
            dy = -12;
        }
        for (j = 0; j < 2; j++)
        {
            setSprt(&p->unk5374.sprt[j][i]);
            p->unk5374.sprt[j][i].clut = r.clut;
            setUV0(&p->unk5374.sprt[j][i], r.u, r.v);
            setWH(&p->unk5374.sprt[j][i], r.w, r.h);
            func_8015B7B4(&p->unk5374.sprt[j][i], 0);
            SetSemiTrans(&p->unk5374.sprt[j][i], 0);
            setRGB0(&p->unk5374.sprt[j][i], r.r, r.g, r.b);
            if (func_80133040() != 0)
            {
                setXY0(&p->unk5374.sprt[j][i], 54, dy + 101);
            }
            else
            {
                setXY0(&p->unk5374.sprt[j][i], 54, 203);
            }
            SetDrawMode(&p->unk5374.mode[j][i], 0, 0, r.tpage, 0);
        }
    }
}

void func_8010AED0(Hud *const p, SpriteSource *src)
{
    SpriteRect r;
    s32 dy = 0;
    s32 i, j;

    grutilsParse2DSprite(src, &r, 1);
    for (i = 0; i < 2; i++)
    {
        if (i == 1)
        {
            dy = -12;
        }
        for (j = 0; j < 2; j++)
        {
            setSprt(&p->unk53F4.sprt[j][i]);
            p->unk53F4.sprt[j][i].clut = r.clut;
            setUV0(&p->unk53F4.sprt[j][i], r.u, r.v);
            setWH(&p->unk53F4.sprt[j][i], r.w, r.h);
            setXY0(&p->unk53F4.sprt[j][i], 17, dy + 171);
            setRGB0(&p->unk53F4.sprt[j][i], r.r, r.g, r.b);
            SetDrawMode(&p->unk53F4.mode[j][i], 0, 0, r.tpage, 0);
        }
    }
}

void func_8010B048(Hud *const p, SpriteSource *src)
{
    s32 i, j, k, n;

    grutilsParse2DSprite(src, p->unk44E4, 10);
    for (i = 0; i < 2; i++)
    {
        for (j = 0; j < 2; j++)
        {
            for (k = 0; k < 9; k++)
            {
                for (n = 0; n < 2; n++)
                {
                    setSprt(&p->unk3D94[k][j][i][n]);
                    p->unk3D94[k][j][i][n].clut = p->unk44E4[0].clut;
                    setRGB0(&p->unk3D94[k][j][i][n], 36, 150, 36);
                }
                SetDrawMode(&p->unk4334[k][j][i], 0, 0, p->unk44E4[0].tpage, 0);
            }
        }
    }
}

void func_8010B1CC(Hud *const p, SpriteSource *src)
{
    SpriteRect r;
    s32 dy = 0;
    s32 i, j;

    grutilsParse2DSprite(src, &r, 1);
    for (i = 0; i < 2; i++)
    {
        if (i == 1)
        {
            dy = -12;
        }
        for (j = 0; j < 2; j++)
        {
            setSprt(&p->unk4CEC.sprt[j][i]);
            p->unk4CEC.sprt[j][i].clut = r.clut;
            setUV0(&p->unk4CEC.sprt[j][i], r.u, r.v);
            setWH(&p->unk4CEC.sprt[j][i], r.w, r.h);
            setXY0(&p->unk4CEC.sprt[j][i], 17, dy + 171);
            setRGB0(&p->unk4CEC.sprt[j][i], r.r, r.g, r.b);
            SetDrawMode(&p->unk4CEC.mode[j][i], 0, 0, r.tpage, 0);
        }
    }
}

void func_8010B344(Hud *const p, SpriteSource *src)
{
    SpriteRect r[10];
    s32 i, j, k;

    grutilsParse2DSprite(src, r, 10);
    for (i = 0; i < 2; i++)
    {
        for (j = 0; j < 2; j++)
        {
            for (k = 0; k < 10; k++)
            {
                setSprt(&p->unk4D74[k][j][i]);
                p->unk4D74[k][j][i].clut = r[k].clut;
                setUV0(&p->unk4D74[k][j][i], r[k].u, r[k].v);
                setWH(&p->unk4D74[k][j][i], r[k].w, r[k].h);
                setRGB0(&p->unk4D74[k][j][i], r[k].r, r[k].g, r[k].b);
                SetDrawMode(&p->unk5094[k][j][i], 0, 0, r[k].tpage, 0);
            }
        }
    }
}

Player *func_8010B4EC(Hud *v, s32 i)
{
    s32 range[2] = {0};
    s32 dist, who;
    Player *p = 0;

    range[0] = 3000;
    range[1] = 8000;
    if (func_80124A30(D_801C34EC, func_80123A68(D_801C34EC, v->players[i], &v->players[i]->unk738->pos, &v->players[i]->unk738->rot, range, &dist), &who))
    {
        p = func_801244FC(D_801C34EC, who);
    }
    return p;
}

void func_8010B5BC(Hud *p, s32 b)
{
    if (func_80133040())
    {
        if (p->unk3A8 == 1)
        {
            func_801072E0(p, b);
        }
        else
        {
            func_801057B8(p, b);
        }
    }
    else
    {
        func_80103CE4(p, b);
    }
}

void func_8010B62C(void *unused, s32 id, s32 level)
{
    if (D_801C3FA8.unk8 >= level)
    {
        D_801C3FA8.unk0 = id;
        D_801C3FA8.unk10 = 100;
        D_801C3FA8.unk8 = level;
        D_801C3FA8.unk4 = D_801C34EC->unk12754;
        D_801C3FA8.unkC = 50;
    }
    else
    {
        D_801C3FA8.unk4 = id;
        D_801C3FA8.unkC = level;
    }
}

void func_8010B684(Hud *h)
{
    if (--D_801C3FA8.unk10 <= 0 || D_801C3FA8.unkC < D_801C3FA8.unk8)
    {
        D_801C3FA8.unk10 = 100;
        D_801C3FA8.unk0 = D_801C3FA8.unk4;
        D_801C3FA8.unk8 = D_801C3FA8.unkC;
        if (!D_801C3FA8.unk0)
        {
            D_801C3FA8.unk0 = D_801C34EC->unk12754;
            D_801C3FA8.unk8 = 50;
        }
        D_801C3FA8.unk4 = D_801C34EC->unk12754;
        D_801C3FA8.unkC = 10;
    }
}

/* switch between the two screen splits */
void func_8010B71C(Player *p)
{
    if (p->unk3A8 == 1)
    {
        viewCreate((ViewEnv *)func_80132ED4(), 2, 0);
        viewCreate((ViewEnv *)func_80133034(), 3, 1);
        p->unk3A8 = 2;
    }
    else
    {
        viewCreate((ViewEnv *)func_80132ED4(), 5, 0);
        viewCreate((ViewEnv *)func_80133034(), 6, 1);
        p->unk3A8 = 1;
    }
}

} /* extern "C" */
