#include "game_b.h"
#include "engine_anim.h"
#include "engine_interp.h"
#include "game_a.h"
#include "game_c.h"
#include "game_mode.h"
#include "hud.h"
#include "path.h"
#include "player.h"
#include "timer.h"
#include "trails.h"
#include "world.h"

extern "C"
{

u8 D_801C3354[6] = {0, 1, 255, 255, 255, 255};

void func_8012EEA0(Player *p)
{
    if (func_8016BDA8(p->unk7D0))
    {
        p->unk8A8 = 5;
        p->unk8A0 = 0;
        p->unk8A4 = 0;
        p->unk8AC[0] = 0;
        p->unk8AC[1] = 0;
    }
}

void func_8012EEE8(Player *p, u8 a, u8 b, s32 t)
{
    s32 ok = func_8016BDA8(p->unk7D0) && p->unk8B5 != 0;

    if (ok && D_801C34EC->unk7D8 != 0)
    {
        if (t == 0)
        {
            p->unk8AC[0] = a;
            p->unk8AC[1] = b;
            p->unk8A0 = 0;
            p->unk8A4 = 0;
        }
        else if (p->unk82F == 0)
        {
            if (a)
            {
                p->unk8AC[0] = a;
                p->unk8A0 = t;
            }
            if (b)
            {
                p->unk8AC[1] = b;
                p->unk8A4 = t;
            }
        }
    }
}

void func_8012EFE4(Player *p)
{
    s32 port;

    if (func_8016BDA8(p->unk7D0))
    {
        if (p->unk8A8)
        {
            p->unk8A8--;
            port = (func_8016BE60(p->unk7D0) != 0) << 4;
            PadSetActAlign(port, D_801C3354);
            PadSetAct(port, p->unk8AC, 2);
            return;
        }
        if (p->unk8A0 > 0)
        {
            p->unk8A0 -= p->unk7D4;
            if (p->unk8A0 <= 0)
            {
                p->unk8AC[0] = 0;
            }
        }
        if (p->unk8A4 > 0)
        {
            p->unk8A4 -= p->unk7D4;
            if (p->unk8A4 <= 0)
            {
                p->unk8AC[1] = 0;
            }
        }
    }
}

void func_8012F0EC(UDEC *p, s32 node)
{
    s32 i;
    GamePathPt *pt;
    Vec3 d;

    if (node != -1)
    {
        p->unk62 = node;
    }
    else
    {
        p->unk62 = func_80120FE0((u8 *)D_801C34EC);
        if (D_801C34EC->unk12688 == 3)
        {
            i = 0;
            while (1)
            {
                if (!(i < 100))
                {
                    break;
                }
                pt = p->unk44->pts + p->unk62;
                if (pt->pos.vz < 8000)
                {
                    break;
                }
                i++;
                p->unk62 = func_80120FE0((u8 *)D_801C34EC);
            }
        }
    }
    if (p->unk62 >= 0)
    {
        pt = p->unk44->pts + p->unk62;
        func_801253C8(&p->unk1E4, &pt->pos);
        p->unk1E4.vz -= p->unk16C;
        func_80125050(&p->unk1E4, &(p->unk44->pts + pt->link[rand() % pt->unk1E])->pos, &d);
        if (d.vy == 0)
        {
            d.vy = 1;
        }
        p->unk1F0 = 0;
        p->unk1F4 = 0;
        p->unk1F8 = ratan2(d.vx, d.vy);
    }
    else
    {
        func_801254DC(&p->unk1E4, 1600, 1600, -1120);
        p->unk1F0 = 0;
        p->unk1F4 = 0;
        p->unk1F8 = 0;
    }
    func_801253F4(&p->unk738->rot, (VECTOR *)&p->unk1F0);
    func_801253C8(&p->unk738->pos, &p->unk1E4);
    func_800FF8B8(p != 0 ? (UDEC2 *)&p->unk4 : 0, p->unk62);
    func_80147DD0(p);
    p->unk77C = 420;
}

static inline void play_sound(s32 left, s32 right)
{
    D_801C31CC.id = left;
    D_801C31CC.idx = right;
    ((void (*)(void *, s32, s32))func_8013BDCC)((void *)D_801C34F4, 0, 0);
}

static inline s32 l2_armed(Player *c)
{
    s32 ok1 = 0;

    if (c->unkB8)
    {
        Weapons *s = &c->weapons;
        ok1 = s->unk33 != 0;
    }
    return ok1;
}

/* The PC's keyboard and mouse have a jump, a shield and a change of weapon of their own */
#ifdef PLATFORM_PC
#define OR_KEY(key) || (keys & (key))
static u32 rt_turbo; /* for func_801302A4 */

/* The key for it (E, which is R1 too, unless the player chose another) upgrades the weapon chosen, as L2 does, where
 * weapons are upgraded: the conditions are func_8012A5F0's. As long as it is held after that, it is not R1 or L1 */
static void upgradeKey(Player *c, u32 keys)
{
    static s32 held[4];
    s32 *upgrading = &held[c->unk7D0 & 3];
    Game *g = D_801C34EC;

    if (!(keys & PSX_KEY_USE))
    {
        *upgrading = 0;
    }
    if ((keys & PSX_KEY_USE_START) && g->unk123F8 != 0 && g->unk12408 != 0 && g->unk12408->unk7C4 == c->unk7C4 &&
        c->weapons.unk41 != 0 && (s8)c->weapons.unk42 == 50)
    {
        *upgrading = 1;
        c->unkB8 = 1; /* for one frame, and so one upgrade */
    }
    if (*upgrading)
    {
        c->unkB6 = (keys & PSX_KEY_WEAPON_UP) != 0;
        c->unkB7 = (keys & PSX_KEY_WEAPON_DOWN) != 0;
    }
}
#else
#define OR_KEY(key)
#endif

void func_8012F320(Player *c)
{
    s32 pad;
    s32 t;
    s32 ok4;
    s32 ok5;
    s32 ok6;
    s32 ok7;
    u8 ok8;
    s32 v1_;
    s32 v2_;
    s32 v3_;
    s32 v4_;
    s32 v5_;
    s32 v6_;
    s32 v7_;
    s32 a1;
    s32 a2;
    s32 ax;
    Weapons *s;
    Codes *q;

    pad = c->unk750;
#ifdef PLATFORM_PC
    u32 keys = psx_shortcuts(func_8016BE60(pad));
#endif
    t = func_8016BDC0(pad);
    if (t != c->unk7B4)
    {
        func_8012EEA0(c);
        c->unk7B4 = t;
    }
    c->unkB6 = func_8016B6DC(8, pad) OR_KEY(PSX_KEY_WEAPON_UP);
    c->unkB7 = func_8016B6DC(4, pad) OR_KEY(PSX_KEY_WEAPON_DOWN);
    c->unkB8 = func_8016B6DC(1, pad);
#ifdef PLATFORM_PC
    upgradeKey(c, keys);
#endif
    if (l2_armed(c))
    {
        c->unkBA = func_8016B6DC(0x10, pad);
    }
    else
    {
        c->unkBA = 0;
    }
    if (l2_armed(c))
    {
        s = &c->weapons;
        s->unk42 = 50;
        if (func_8012BD30(s) == 0 && ((Bank *)D_801C34F4)->busy[pad] == 0)
        {
            play_sound(29, 34);
        }
    }
    c->unkB9 = func_8016B6DC(2, pad);
    if (c->unk95)
    {
        if (c->unk81 == 0)
        {
            if (func_8016B6DC(4, pad) && func_8016B6DC(8, pad) != 0 OR_KEY(PSX_KEY_JUMP))
            {
                if (c->weapons.unk28 >= 167 || c->unk19A)
                {
                    ((void (*)(void *, s32))func_80148A00)(c, 1);
                    func_8012EEE8(c, 1, 0, 15);
                    c->weapons.unk28 -= 166;
                    if (c->weapons.unk28 < 0)
                    {
                        c->weapons.unk28 = 0;
                    }
                }
            }
        }
    }
    else if (c->unk81 == 0)
    {
        if (!func_8016B6DC(4, pad) || !func_8016B6DC(8, pad))
        {
#ifdef PLATFORM_PC
            if (!(keys & PSX_KEY_JUMP))
#endif
            c->unk95 = 1;
        }
    }
    func_8012EFE4(c);
    func_80130430(c);
#ifdef PLATFORM_PC
    /* the shield without its combination; it takes as much energy */
    if ((keys & PSX_KEY_SHIELD) && c->unk8B == 0 && c->weapons.unk28 >= 334)
    {
        c->weapons.unk42 = 51;
        func_8012B9AC(&c->weapons);
    }
    /* and a mine, behind the car even while Triangle is held, which turns shots around */
    if ((keys & PSX_KEY_MINE) && c->weapons.unk28 >= 166)
    {
        u8 rear = c->unkBA;

        c->unkBA = 0;
        c->weapons.unk42 = 54;
        func_8012B9AC(&c->weapons);
        c->unkBA = rear;
    }
#endif
    c->unkA7 = func_8016B6DC(0x800, pad);
    c->unkA8 = func_8016B6DC(0x100, pad);
    if (c->unkA8 == 0)
    {
        c->unkA9 = func_8016B6DC(0x40, pad);
        if (c->unk7B4 == 5 || c->unk7B4 == 7)
        {
            ax = ((s32 (*)(s32, s32))func_80124DAC)(2, pad);
            if (ax > 0)
            {
                c->unkAE = ax;
                goto clear_r;
            }
            if (ax >= 0)
            {
                goto clear_lr;
            }
            c->unkAF = -ax;
            c->unkAE = 0;
        }
        else
        {
            c->unkAF = func_8016B6DC(0x2000, pad);
            c->unkAE = func_8016B6DC(0x8000, pad);
        }
    }
    else
    {
        if (func_80133040())
        {
            ok7 = 0;
            if (func_8016B6DC(0x8000, pad))
            {
                ok7 = 1;
            }
            else if (func_8016B6DC(0x2000, pad))
            {
                ok7 = 1;
            }
            if (c->unk94)
            {
                if (ok7 && c->unkA8 && func_8016BDA8(c->unk7D0) != 0)
                {
                    ((void (*)(void *))func_8010B71C)(&D_801C34EC->unk6220);
                    c->unk94 = 0;
                }
            }
            else if (!ok7)
            {
                c->unk94 = 1;
            }
        }
    clear_lr:
        c->unkAE = 0;
    clear_r:
        c->unkAF = 0;
    }
    if (c->unk7B4 == 5 || c->unk7B4 == 7)
    {
        if (c->unkF4 == 0)
        {
            ax = ((s32 (*)(s32, s32))func_80124DAC)(3, pad);
            if (ax > 0)
            {
                c->unkB1 = ax;
                c->unkB0 = 0;
            }
            else if (ax < 0)
            {
                c->unkB0 = -ax;
                c->unkB1 = 0;
            }
            else
            {
                c->unkB1 = 0;
                c->unkB0 = 0;
            }
        }
    }
    else
    {
        c->unkB0 = 0;
        c->unkB1 = 0;
        if (c->unkF4 == 0)
        {
            c->unkB0 = func_8016B6DC(0x4000, pad);
            c->unkB1 = func_8016B6DC(0x1000, pad);
        }
    }
    if (c->unk8E)
    {
        func_80130B54(c);
    }
    c->unkAD = func_8016B6DC(0x20, pad);
    func_8012FF6C(c);
    if (c->unkAD)
    {
        c->unkAC = 0;
        c->unkAA = 0;
        c->unkAB = 0;
        if (c->unkA9)
        {
            c->unk84 = 1;
        }
        if (c->unk260)
        {
            c->unk260 = func_80176CBC(c->unk260, 0, 9);
        }
    }
    else
    {
#ifdef PLATFORM_PC
        rt_turbo = keys;
#endif
        c->unkAC = func_801302A4(c);
        {
            s32 w = 0;
            if (c->unkAC)
            {
                w = c->unk7D == 0;
            }
            if (w && c->unk199 == 0)
            {
                c->weapons.unk28 -= 20;
                if (c->weapons.unk28 < 5)
                {
                    c->weapons.unk28 = 0;
                    c->unkAC = 0;
                }
            }
        }
        if (c->unkAC)
        {
            func_8012EEE8(c, 1, 0, 7);
        }
        if (c->unk7B4 == 5 || c->unk7B4 == 7)
        {
            ax = ((s32 (*)(s32, s32))func_80124DAC)(1, pad);
            if (ax > 0)
            {
                c->unkAA = ax;
                c->unkAB = 0;
            }
            else if (ax < 0)
            {
                c->unkAA = 0;
                c->unkAB = -ax;
            }
            else
            {
                c->unkAA = 0;
                c->unkAB = 0;
            }
        }
        else
        {
            s32 w;
            c->unkAA = func_8016B6DC(0x80, pad);
            if (c->unkAA == 0 && c->unkA8 == 0 && c->unkF4 != 0)
            {
                c->unkAA = func_8016B6DC(0x1000, pad);
            }
            ok8 = 0;
            if (c->unkF4)
            {
                if (func_8016B6DC(0x4000, pad))
                {
                    if (c->unkA7 == 0)
                    {
                        ok8 = c->unkA8 == 0;
                    }
                }
                c->unkAB = ok8;
            }
        }
#ifdef PLATFORM_PC
        if (keys & PSX_KEY_TURBO)
        {
            c->unkAA = 1;
        }
#endif
        if (c->unk6BC)
        {
            c->unkAA = 0;
            c->unkAC = 0;
        }
        if (c->unkAC)
        {
            c->unkAA = 1;
        }
        c->unk84 = 0;
        if (c->unkAB)
        {
            if (c->unkAA && c->unkAC == 0)
            {
                c->unkAA = 0;
                c->unkAD = 1;
            }
            if (c->unkAC)
            {
                c->unkAC = 2;
            }
        }
        if (c->unkF4)
        {
            a2 = c->unk1F0;
            if (a2 < 0)
            {
                a2 = -a2;
            }
            a1 = 0;
            if (a2 >= 102)
            {
                if (c->unk1F0 >= 683)
                {
                    a1 = c->unkD0;
                }
                else if (c->unk1F0 < -682)
                {
                    a1 = -c->unkD0;
                }
                else
                {
                    a1 = c->unk1F0 * c->unkD0 / 682;
                }
            }
            if (c->unkAA || c->unkAB)
            {
                a1 >>= 1;
            }
            c->unk260 = func_80176CBC(c->unk260, a1, 1);
        }
        else
        {
            c->unk260 = 0;
        }
    }
    if (func_80133040() == 0)
    {
        v3_ = func_8016B6DC(0x4000, pad);
        if (c->unk92)
        {
            if (v3_ && c->unkA8 && func_8016BDA8(c->unk7D0) != 0)
            {
                ((void (*)(void *, s32))func_801033D8)(&D_801C34EC->unk6220, c->unk7CC);
                ((Hud *)&D_801C34EC->unk6220)->unk3E8[pad] = 0;
                c->unk92 = 0;
            }
        }
        else if (!v3_)
        {
            c->unk92 = 1;
        }
    }
    v4_ = func_8016B6DC(0x1000, pad);
    if (c->unk93)
    {
        if (v4_ && c->unkA8 && func_8016BDA8(c->unk7D0) != 0)
        {
            ((void (*)(void *, s32))func_801035E4)(&D_801C34EC->unk6220, c->unk7CC);
            c->unk93 = 0;
        }
    }
    else if (!v4_)
    {
        c->unk93 = 1;
    }
    q = (Codes *)&c->unk830;
    if (q->tutorial)
    {
        v5_ = c->unkA9 && !c->unkB8 && c->unkB9 && c->unkB6 && c->unkB7 && !c->unkAA && !c->unkAD;
        if (v5_ && c->unkAB)
        {
            if (!c->weapons.unk3E)
            {
                c->weapons.unk3E = 1;
                c->weapons.unk40 = 2;
                func_8010B62C(&D_801C34EC->unk6220, 0x69, 0);
            }
        }
        v6_ = c->unkBA && c->unkB8 && !c->unkB9 && c->unkB6 && c->unkB7 && !c->unkAA && !c->unkAD && !c->unkA9 && c->weapons.unk41 == 1;
        if (v6_ && c->unkAE)
        {
            if (!c->weapons.unk3F)
            {
                c->weapons.unk3F = 1;
                if (c->weapons.unk43[1] > 0)
                {
                    c->weapons.unk43[1] += 10;
                }
                func_8010B62C(&D_801C34EC->unk6220, 0x6A, 0);
            }
        }
        v7_ = c->unkBA && c->unkB8 && !c->unkB9 && c->unkB6 && c->unkB7 && !c->unkAA && !c->unkAD && !c->unkA9 && c->weapons.unk41 == 5;
        if (v7_ && c->unkAF)
        {
            if (!c->weapons.unk3D)
            {
                c->weapons.unk3D = 1;
                if (c->weapons.unk43[5] > 0)
                {
                    c->weapons.unk43[5] += 10;
                }
                func_8010B62C(&D_801C34EC->unk6220, 0x6B, 0);
            }
        }
    }
}

static inline s32 playerHasSticks(Player *p)
{
    return p->unk7B4 == 5 || p->unk7B4 == 7;
}

static inline s32 playerSlowed(Weapons *w, Player *p)
{
    return w->unk28 < 5 && p->unk199 == 0;
}

void func_8012FF6C(Player *p)
{
    s8 on;

    if (playerHasSticks(p))
    {
        s32 y = 127 - func_8016BE78(1, p->unk750);

        on = 1;
        if (y >= -120)
        {
            on = 0;
            p->unkA6 = 0;
        }
    }
    else
    {
        on = func_8016B6DC(0x20, p->unk750);
        p->unkA6 = 0;
    }
    if (on)
    {
        func_80130198(p, &p->unk884, &p->unk888, &p->unk8B1, &p->unk8B2);
    }
    else
    {
        if (p->unk8B3 != 0)
        {
            p->unk8B2 = 0;
            p->unk8B3 = 0;
            p->unkA6 = 0;
        }
        func_80130218(p, &p->unk884, &p->unk888, &p->unk8B1, &p->unk8B2);
    }
    if (p->unk8B2 != 0)
    {
        s32 start = p->unk7F == 0 && on && p->unk7A4 > p->unkC8;

        if (start)
        {
            p->unk7F = 1;
        }
        if (playerSlowed(&p->weapons, p))
        {
            p->unkA6 = 0;
            if (p->unk208.vy < 0)
            {
                p->unk8B1 = 0;
                p->unk8B2 = 0;
            }
        }
        else if (on)
        {
            p->unkA6 = 1;
        }
        if (p->unk7F != 0)
        {
            p->unk8B3 = 1;
            if (playerHasSticks(p))
            {
                if (p->unk208.vy < 0)
                {
                    p->unk7F = 0;
                }
            }
        }
    }
    else
    {
        p->unk7F = 0;
    }
    if (p->unk7F != 0 && p->unk7A4 < p->unkC4)
    {
        p->unk7F = 0;
    }
}

void func_80130198(Player *p, s32 *a, s32 *b, u8 *c, u8 *d)
{
    *b = 0;
    *a = *a + p->unk7D4;
    if (*a < 20)
    {
        s32 r = 0;

        if (!*c)
        {
            r = *d == 0;
        }
        if (r)
        {
            *c = 1;
        }
    }
    else if (!*d)
    {
        *c = 0;
        *d = 0;
    }
}

void func_80130218(Player *p, s32 *a, s32 *b, u8 *c, u8 *d)
{
    *a = 0;
    *b = *b + p->unk7D4;
    if (*b > 20)
    {
        s32 r = 0;

        if (*c)
        {
            r = 1;
        }
        else if (*d)
        {
            r = 1;
        }
        if (r)
        {
            *c = 0;
            *d = 0;
        }
    }
    else if (*c)
    {
        *c = 0;
        *d = 1;
    }
}

static inline void playSound(s32 id)
{
    D_801C31CC.id = id;
    func_8013BDCC((s32 *)D_801C34F4, 0, 0);
}

s32 func_801302A4(Player *p)
{
    s8 on;
    s32 r;

    if (playerHasSticks(p))
    {
        on = 127 - func_8016BE78(1, p->unk750) >= 101;
        if (p->unkA6 != 0)
        {
            on = 1;
            p->unk8AF = on;
        }
    }
    else
    {
        on = func_8016B6DC(0x80, p->unk750);
    }
#ifdef PLATFORM_PC
    /* a turbo without pressing the gas twice; when the energy is gone it takes another press, as that does */
    if (rt_turbo & PSX_KEY_TURBO)
    {
        on = 1;
    }
    if (rt_turbo & PSX_KEY_TURBO_START)
    {
        p->unk8AE = 0;
        p->unk8AF = 1;
    }
#endif
    if (on)
    {
        func_80130198(p, &p->unk87C, &p->unk880, &p->unk8AE, &p->unk8AF);
    }
    else
    {
        if (p->unk8B0 != 0)
        {
            p->unk8AF = 0;
            p->unk8B0 = 0;
        }
        func_80130218(p, &p->unk87C, &p->unk880, &p->unk8AE, &p->unk8AF);
    }
    if (p->unk8AF != 0)
    {
        r = on;
        if (r)
        {
            p->unk8B0 = 1;
            if (playerSlowed(&p->weapons, p))
            {
                playSound(7);
                p->unk8AE = 0;
                p->unk8AF = 0;
            }
        }
    }
    else
    {
        r = 0;
    }
    return r;
}

static inline void codes0(Player *c, U1122D0 *q, s32 code)
{
    if (code != -1)
    {
        if (code == 0)
        {
            Weapons *w = &c->weapons;
            if (w->unk28 >= 334)
            {
                c->unk8B = 1;
                c->unk192 = 240;
                w->unk42 = 51;
                c->unkB8 = 1;
                func_801122A0(q);
            }
        }
        else if (code == 1)
        {
            Weapons *w = &c->weapons;
            w->unk42 = 52;
            c->unkB8 = 1;
            func_801122A0(q);
        }
        else if (code == 2)
        {
            Weapons *w = &c->weapons;
            w->unk42 = 53;
            c->unkB8 = 1;
            func_801122A0(q);
        }
        else if (code == 3)
        {
            Weapons *w = &c->weapons;
            w->unk42 = 53;
            c->unkB8 = 1;
            c->unkBA = 1;
            func_801122A0(q);
        }
        else if (code == 4)
        {
            Weapons *w = &c->weapons;
            w->unk42 = 54;
            c->unkB8 = 1;
            func_801122A0(q);
        }
        else if (code == 5)
        {
            if (c->unk91 == 0)
            {
                c->unk97 = 1;
                c->unk99 = 1;
            }
            func_801122A0(q);
            code = 0;
        }
        else if (code == 6)
        {
            if (c->unk91 == 0)
            {
                c->unk97 = 1;
                c->unk99 = 0;
            }
            func_801122A0(q);
        }
    }
}

static inline void codes2(Player *c, s32 code)
{
    if (code != -1)
    {
        if (code == 0)
        {
            c->unk10C = c->unk110;
            code = 0;
        }
        else if (code == 1)
        {
            c->score += 10000;
            func_8010B62C(&D_801C34EC->unk6220, 59, 1);
        }
        func_80112308((U1122D0 *)((u8 *)c + 0x830));
        func_80130C14(c);
    }
}

static inline void codes3(Player *c, Stats *q, s32 code)
{
    s32 p;
    Game *g;
    u8 t;

    if (code != -1)
    {
        if (code == 1)
        {
            c->unk1A0 ^= 1;
            func_80112338((U1122D0 *)q);
            g = D_801C34EC;
            p = c->unk7D0;
            t = c->unk1A0;
            g->unk127BE[p] = t;
            (g->players + p)->unk1A0 = t;
            func_80130C14(c);
            code = 0;
        }
        else if (code == 0)
        {
            if (c->unk1A2)
            {
                c->unk1A2 = 0;
                c->unk1A3 = 0;
            }
            else
            {
                c->unk1A2 = 33;
                c->unk1A3 = 1;
            }
            func_80147934(c);
            func_80112338((U1122D0 *)((u8 *)c + 0x830));
            D_801C34EC->unk127C6[c->unk7D0] = c->unk1A2;
            func_80130C14(c);
        }
    }
}

void func_80130430(Player *c)
{
    Codes *q;
    Stats *q1;
    Codes *q2;
    s32 t1;
    s32 code;
    s32 m;

    q = (Codes *)((u8 *)c + 0x830);
    func_801110B0((U1122D0 *)q);
    func_80111528((U1122D0 *)q);
    func_80111AC4((U1122D0 *)q);
    func_80111EC4((U1122D0 *)q);
    codes0(c, (U1122D0 *)q, c->unk830);
    q1 = (Stats *)((u8 *)c + 0x830);
    t1 = q1->vals[1];
    code = t1;
    if (code != -1)
    {
        if (code == 3)
        {
            c->unk19D ^= 1;
            func_801122D0((U1122D0 *)q1);
            func_8011FE34(D_801C34EC, c->unk7D0, c->unk19D);
            m = c->unk19D ? 55 : 60;
            func_8010B62C(&D_801C34EC->unk6220, m, 1);
        }
        else if (code == 0)
        {
            c->unk19E ^= 1;
            func_801122D0((U1122D0 *)q1);
            {
                s32 p;
                Game *g;
                u8 t;
                t = c->unk19E == 0;
                g = D_801C34EC;
                p = c->unk7D0;
                g->unk127B6[p] = t;
                (g->players + p)->unk19E = t ^ 1;
            }
            m = c->unk19E ? 61 : 56;
            func_8010B62C(&D_801C34EC->unk6220, m, 1);
            func_80130C14(c);
        }
        else if (code == 1)
        {
            c->unk19F ^= 1;
            if (c->unk19F)
            {
                func_8012BCB0(&c->weapons, -1);
                code = 57;
            }
            else
            {
                func_8012BFD0(&c->weapons);
                code = 62;
            }
            func_8010B62C(&D_801C34EC->unk6220, code, 1);
            q1 = (Stats *)((u8 *)c + 0x830);
            func_801122D0((U1122D0 *)q1);
            {
                s32 p;
                Game *g;
                u8 t;
                g = D_801C34EC;
                p = c->unk7D0;
                t = c->unk19F;
                g->unk127BA[p] = t;
                (g->players + p)->unk19F = t;
            }
            func_80130C14(c);
        }
        else if (code == 2)
        {
            c->unk1A1 ^= 1;
            m = c->unk1A1 ? 58 : 63;
            q1 = &D_801C34EC->unk6220;
            func_8010B62C(q1, m, 1);
            q1 = (Stats *)((u8 *)c + 0x830);
            func_801122D0((U1122D0 *)q1);
            {
                s32 p;
                Game *g;
                u8 t;
                g = D_801C34EC;
                p = c->unk7D0;
                t = c->unk1A1;
                g->unk127C2[p] = t;
                (g->players + p)->unk1A1 = t;
            }
            func_80130C14(c);
        }
    }
    q2 = (Codes *)((u8 *)c + 0x830);
    codes2(c, *(s32 *)&q2->code2);
    q1 = (Stats *)((u8 *)c + 0x830);
    codes3(c, q1, q1->vals[3]);
}

static inline s32 StatsVal(Stats *s, s32 i) { return s->vals[i]; }

void func_80130984(Player *p, s32 *t)
{
    p->unk82F = 1;
    func_8012EEE8(p, 0, 0, 0);
    func_80147764(p, 1800);
    if (p->unk7B8 == 1 && func_8016BDA8(p->unk7D0) != 0)
    {
        p->unk894 = StatsVal(&D_801C34EC->unk6220, func_8016BE60(p->unk750));
        func_801011E4((Hud *)D_801C34EC->unk6220.vals, func_8016BE60(p->unk750), 5, (Car *)t[5]);
    }
    p->unk890 = t;
}

void func_80130A58(Player *p)
{
    Weapons *w;

    if (p->unk82F != 0)
    {
        p->unk82F = 0;
        func_800FE250(p, 0);
        p->unk154 = 0;
        func_801476C0(p);
        p->weapons.unk33 = 0;
        p->weapons.unk4 = 0;
        p->unkB8 = func_8016B6DC(1, p->unk750);
        if (p->unk7B8 == 1 && func_8016BDA8(p->unk7D0) != 0)
        {
            s32 k = 15;

            ((Hud *)&D_801C34EC->unk6220)->unk3D0[func_8016BE60(p->unk750)] = k;
            func_801011E4((Hud *)&D_801C34EC->unk6220, func_8016BE60(p->unk750), p->unk894, 0);
        }
        w = &p->weapons;
        w->unk3A = 0;
        func_8012CCFC((U33 *)w, 0);
        p->weapons.unk3C = 0;
        p->unk890 = 0;
    }
}

void func_80130B54(Player *p)
{
    s32 a = p->unk73C;

    if (p->unk73C != 0)
    {
        if (func_80144EE8(p, p->unk73C, (s16)timerGetFrameTicks() * 17550 / 1000, 1024) == 0)
        {
            p->unk73C = 0;
        }
    }
    p->unkF0 -= p->unk7D4;
    if (p->unkF0 < 0)
    {
        p->unk8E = 0;
    }
}

void func_80130C14(Player *p)
{
    s32 id = 30;
    Vec3 *pos;

    D_801C31CC.id = id;
    D_801C31CC.idx = id;
    pos = &p->unk1E4;
    D_801C3100.vx = pos->vx;
    D_801C3100.vy = pos->vy;
    D_801C3100.vz = pos->vz;
    D_801C31CC.pos = &D_801C3100;
    func_8013BDCC((s32 *)D_801C34F4, 0, 0);
}

} /* extern "C" */
