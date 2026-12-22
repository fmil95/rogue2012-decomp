#include "game_a.h"
#include "car.h"
#include "engine_hit.h"
#include "engine_interp.h"
#include "engine_math.h"
#include "game_c.h"
#include "game_mode.h"
#include "hud.h"
#include "link_events.h"
#include "path.h"
#include "player.h"
#include "timer.h"
#include "traps.h"
#include "wheels.h"
#include "world.h"

extern "C"
{

static s32 D_801C3720;
static s32 D_801C3724;
static s32 D_801C3728;    /* skill of the computer players, 0-100 */
static s32 D_801C372C;
static Car *D_801C3730[2];
static Car *D_801C3738[2];
static s32 D_801C3740[2];
static s32 D_801C3748[2];
static s32 D_801C3750[2];
static Obj *D_801C3758[2];
static U2 *D_801C3760[2];
static U2 *D_801C3768[2];
static Car *D_801C3770[2];
static U2 *D_801C3778;
static U2 *D_801C377C;
static U2 *D_801C3918[18][2];
static StripSet D_801C39A8[18];
static Obj *D_801C3BE8[18][2];
static U2 *D_801C3C78[18][2];
static Obj *D_801C3D08[18][2];
static s32 D_801C3D98[18][2];
static s32 D_801C3E28[18][2];
static s16 D_801C3EB8[20][2];
static u32 D_801C3F08[18][2];
static s32 D_801C3F98[2][2];

void func_800F56B0(UDEC *a, Car *car, s32 id, s32 kind, void *path, s32 n)
{
    a->unk7B8 = 2;
    a->unk738 = car;
    a->unk750 = -1;
    a->unk7C0 = kind;
    a->unk7C4 = n;
    a->unk7C8 = func_801233B4(D_801C34EC, n);
    a->unk7D0 = (s16)id;
    a->unk860 = 200;
    func_8012A120((s32 **)D_801C34F0, n, (s32 *)a, (s32)&a->unk1E4);
    func_800FF890(a != 0 ? (U6C *)&a->unk4 : 0, (s32)a->unk738, (s32)path);
    a->unk4 = 0;
    a->unk894 = -1;
    a->unk93B = 0;
    a->unk8B8 = 0;
    a->unk8D0 = 0;
    a->score = 0;
    a->unk62 = func_800FED80((GamePath *)path, 1);
    func_800FF8B8(a != 0 ? (UDEC2 *)&a->unk4 : 0, a->unk62);
    func_80125420((VECTOR *)&a->unk1F0, &a->unk738->rot);
    func_801253C8(&a->unk1E4, &a->unk738->pos);
    a->unk1E4.vz -= a->unk16C;
    a->unk77C = 420;
    a->unk8D8 = 1680;
    func_80142918(a);
    func_800F587C(a);
    a->unk15E = a->unk15C;
    if (a->unk7C0 == 0xD0)
    {
        D_801C3724 = 0;
        a->unk19E = 0;
        D_801C3720 = 0;
        a->unk3C->unk8 = 0;
        a->unk3C->unk9 = 0;
        a->unk3C->unkA = 0;
    }
    func_8014645C((Player *)a);
    a->unk947 = 1;
}

void func_800F587C(UDEC *a)
{
    a->unk936 = 0;
    a->unk937 = 0;
    a->unk8FC = 2;
    a->unk880 = 0x38;
    a->unk91C = 0x28;
    a->unk904 = 2;
    a->unk908 = 1;
    a->unk90C = 2;
    a->unk910 = 0;
    a->unk955 = 1;
    a->unk956 = 0x5A;
    switch (a->unk7C0 >> 4)
    {
    case 1:
        a->unk880 = 0x66;
        a->unk937 = 1;
        a->unk74 = 1;
        a->unk908 = 2;
        a->unk955 = 0;
        a->unk956 = 0x3D;
        break;
    case 2:
        a->unk936 = 1;
        a->unk91C = 0x3C;
        a->unk880 = 0xAA;
        a->unk94F = 1;
        a->unk8FC = 5;
        a->unk950 = 1;
        break;
    case 3:
        a->unk880 = 0x71;
        a->unk936 = 1;
        a->unk91C = 0x3C;
        a->unk8FC = 6;
        a->unk950 = 1;
        a->unk955 = 0;
        break;
    case 4:
        a->unk8FC = 5;
        a->unk94C = 1;
        a->unk94F = 1;
        a->unk904 = 0x14;
        a->unk90C = 0xC;
        a->unk956 = 0x36;
        break;
    case 5:
        a->unk937 = 1;
        a->unk8FC = 1;
        a->unk74 = 1;
        a->unk949 = 1;
        a->unk952 = 1;
        a->unk880 = 0x22;
        a->unk904 = 0xA;
        a->unk908 = 0xA;
        a->unk955 = 0;
        a->unk956 = 0x20;
        break;
    case 6:
        a->unk8FC = 3;
        a->unk74 = 1;
        a->unk953 = 1;
        a->unk880 = 0x71;
        a->unk910 = 0x19;
        break;
    case 7:
        a->unk94E = 1;
        a->unk94D = 1;
        a->unk94A = 1;
        a->unk880 = 0x4F;
        a->unk90C = 0xC;
        a->unk956 = 0x3A;
        break;
    case 8:
        a->unk94E = 1;
        a->unk951 = 1;
        a->unk952 = 1;
        a->unk908 = 5;
        a->unk956 = 0x34;
        break;
    case 9:
        a->unk936 = 1;
        a->unk948 = 1;
        a->unk880 = 0x22;
        a->unk90C = 0x64;
        a->unk910 = 0xA;
        a->unk955 = 0;
        break;
    case 10:
        a->unk75 = 1;
        a->unk94C = 1;
        a->unk904 = 0xF;
        a->unk908 = 5;
        break;
    case 11:
        a->unk94B = 1;
        a->unk951 = 1;
        a->unk904 = 0x64;
        a->unk908 = 8;
        a->unk956 = 0x28;
        break;
    case 12:
        a->unk90C = 0xC;
        break;
    case 13:
    case 14:
    case 15:
        a->unk936 = 1;
        a->unk91C = 0x2710;
        break;
    case 16:
    case 17:
        break;
    }
    D_801C3728 = D_801C34EC->unk12688 * 100 / 11;
    D_801C372C = (D_801C3728 << 6) / 100;
    a->unk956 -= D_801C3728 / 5;
    a->unk87C = (D_801C3728 << 12) / 360 + 0x155;
    a->unk92C = 4 - D_801C3728 * 3 / 100;
    if (a->unk7C0 >= 0xD0)
    {
        a->unk8A8 = 60;
        a->unk8AC = 60;
    }
    else
    {
        a->unk8A8 = 420 - D_801C3728 * 360 / 100;
        a->unk8AC = 300 - D_801C3728 * 240 / 100;
    }
    if (D_801C34EC->unk12688 == 11)
    {
        a->unk87C = 0x800;
        a->unk92C = 1;
    }
    switch (D_801C34EC->unk7D4)
    {
    case 0:
        a->unk8A8 *= 2;
        a->unk8AC *= 2;
        a->unk936 = 0;
        a->unk87C -= 0xE3;
        a->unk904 = 0;
        D_801C372C >>= 1;
        a->unk956 >>= 1;
        a->unk87C >>= 1;
        a->unk92C++;
        a->unk110 >>= 1;
        a->unk10C >>= 1;
        break;
    case 1:
        break;
    default:
        a->unk8A8 >>= 1;
        a->unk8AC >>= 1;
        D_801C372C *= 2;
        a->unk904 *= 2;
        a->unk956 *= 2;
        a->unk87C *= 2;
        a->unk92C--;
        a->unk110 += 30;
        a->unk10C += 30;
        break;
    }
    if (D_801C34EC->unk7D8 == 0)
    {
        a->unk87C = 0x800;
        a->unk8AC = 0x1E;
        a->unk8A8 = 0x3C;
    }
}

void func_800F5E1C(UDEC *a, Car *cs)
{
    a->unk40 = (s32)cs;
    a->unk884 = func_8012340C(D_801C34EC, a->unk40);
    a->unk858 = (s32)cs;
    a->unk888 = func_8012340C(D_801C34EC, a->unk858);
    a->unk850 = (Player *)func_801244FC(D_801C34EC, a->unk888);
    UdecFollower(a)->unk6C = 1;
    a->unk34 = (Vec3 *)(a->unk40 + 0x1C);
}

void func_800F5EBC(UDEC *a)
{
    PathTurn s;
    s32 busy;

    func_80144EC0((Player *)a);
    a->unk84 = 0;
    a->unk920 += a->unk7D4;
    if (a->unk8B != 0)
    {
        a->unk920 = 0;
    }
    func_800F6010(a);
    func_800F6340(a);
    func_800F840C(a);
    func_800FD138(a);
    busy = (a->unk537 != 0 || a->unk538 != 0) && a->unk7A4 > a->unkC8;
    if (!busy)
    {
        if (a->unk6E != 0)
        {
            func_800F836C(a);
        }
        else if (a->unk944 != 0)
        {
            func_801250FC(&a->unk1E4, a->unk34, (VECTOR *)&s);
            a->step.yaw = s.yaw;
            func_80144FF8(a, a->step.yaw);
        }
        else
        {
            func_80100630(UdecFollower(a));
        }
    }
    if (a->unk7C0 == 0xD0 && D_801C3724 == 0)
    {
        func_800FD29C(a);
    }
}

void func_800F6010(UDEC *a)
{
    VECTOR ang;
    s32 i, n, on, d;

    a->unk78C = func_80123464(D_801C34EC, a->unk7C8, a->unk884);
    a->unk788 = func_80123464(D_801C34EC, a->unk7C8, a->unk888);
    a->unk931 = 0;
    a->unk932 = 0;
    a->unk945 = a->unk78C < 4000;
    if (a->unk829 == 0)
    {
        a->unk88C += a->unk7D4;
    }
    func_80125130((VECTOR *)func_80123488(D_801C34EC->unk0, a->unk7C8, a->unk884), &ang);
    a->unk868 = ang.vz - ((Car *)a->unk40)->rot.vz;
    mathBoundAngle(&a->unk868);
    func_80125130((VECTOR *)func_80123488(D_801C34EC->unk0, a->unk884, a->unk7C8), &ang);
    a->unk86C = ang.vz - a->unk1F8;
    mathBoundAngle(&a->unk86C);
    a->unk870 = ang.vx - a->unk1F0;
    mathBoundAngle(&a->unk870);
    if (a->unk78C < 4800)
    {
        if (a->unk78C < 1600)
        {
            a->unk931 = 1;
        }
        if (ABS(a->unk868) < 853)
        {
            a->unk932 = 1;
            a->unk931 = 1;
            goto near;
        }
    }
    if (a->unk928 != 0)
    {
        a->unk928--;
    }
near:
    on = a->unk58 < 7 || a->unk8D != 0;
    if (!on)
    {
        a->unk85C = (s16)((u16 *)a->unk44->nodes[a->unk44->pts[a->unk5C].node])[0x25];
        if (func_80125094(&a->unk1E4, a->unk34) < a->step.dist)
            if (__builtin_abs(a->unk1E4.vz - a->unk34->vz) > 240)
            {
                a->unk85C = 0;
            }
    }
    else
    {
        a->unk85C = 0;
    }
    a->unk878 = a->unk788;
    a->unk8DC = 0;
    n = D_801C34EC->unk12728;
    i = 1;
    if (n > 1)
    {
        while (1)
        {
            Player *p;

            if (!(i < n))
            {
                break;
            }
            p = &D_801C34EC->players[i];
            d = func_80123464(D_801C34EC, a->unk7C8, p->unk7C8);
            if (d < a->unk878)
            {
                a->unk8DC = p->unk7D0;
                a->unk878 = d;
            }
            i++;
        }
    }
}

void func_800F6340(UDEC *a)
{
    s32 on;

    if (a->unk7C0 >= 0xD0)
    {
        a->unk780 += a->unk7D4;
        if (a->unk780 > 1200)
        {
            Player *p;

            a->unk8 = 3;
            a->unk58 = 18;
            p = func_80122E88(D_801C34EC);
            if (p != 0)
            {
                func_800F5E1C(a, p->unk738);
                a->unk780 = 0;
            }
        }
    }
    else
    {
        if (a->unk82A != 0)
        {
            func_800F7A58(a);
        }
        a->unk780 += a->unk7D4;
        if (a->unk942 != 0)
        {
            func_800F65F4(a);
        }
        else
        {
            func_800F6974(a);
        }
        if (a->unk82B != 0)
        {
            a->unk808 -= a->unk7D4;
            on = a->unk808 <= 0 || a->unk73C == 0;
            if (on)
            {
                a->unk808 = 0;
                a->unk82B = 0;
                a->unk73C = 0;
                a->unk780 = a->unk784 + 1;
            }
            else if (a->unk58 != 18)
            {
                a->unk8 = 3;
                a->unk58 = 18;
                a->unk34 = &a->unk73C->pos;
                if (a->unk73C == (Car *)a->unk40)
                {
                    UdecFollower(a)->unk6C = 1;
                }
                else
                {
                    UdecFollower(a)->unk6C = 0;
                }
            }
        }
    }
    on = a->unk6A == 0 && a->unk822 == 0 && a->unk6F != 0;
    if (on)
    {
        func_800F7EE0(a);
    }
    if (a->unk58 != a->unk8BC)
    {
        a->unk93B = 0;
        a->unk8BC = a->unk58;
        a->unk943 = 0;
    }
    a->unk938 = 0;
    if (D_801C34EC->unk12688 > 0)
    {
        on = a->unk58 >= 11 || a->unk878 < 3200;
        if (on && a->unk7B0 < a->step.dist)
        {
            Weapons *w = &a->weapons;

            if (w->unk28 > 166)
            {
                a->unk938 = 1;
            }
        }
    }
}

static inline void aiMode(UDEC *a, s32 mode, s32 anim)
{
    a->unk8 = mode;
    a->unk58 = anim;
    a->unk34 = (Vec3 *)(a->unk40 + 0x1C);
}
void func_800F65F4(UDEC *a)
{
    Player *lead = (Player *)D_801C34EC->unk124D8;
    s32 on;
    s32 f;
    s32 t1;

    if (lead)
    {
        if (lead->unk7D0 != a->unk7D0)
        {
            if (D_801C34EC->unk12754 > 1)
            {
                a->unk947 = 1;
                a->unk942 = 0;
            }
        }
    }
    on = func_800FD454(a) != 0 || (rand() & 3) == 1;
    if (on)
    {
        a->unk8F0 += (s16)timerGetFrameTicks();
        if (a->unk8F0 > 1200)
        {
            if (a->unk8F8 > 1)
            {
                a->unk8F8--;
            }
        }
    }
    if (func_800FD498(a) != 0)
    {
        f = a->unk934 == 0 && a->unk788 < 1200;
        if (f)
        {
            a->unk934 = 1;
            a->unk854 = (Player *)a->unk850;
            a->unk93C = 0;
            a->unk8CC = 0;
            a->unk89C = 420;
            a->unk8C4 = 0;
            a->unk8C8 = D_801C34EC->unk7D4 + 2;
        }
        aiMode(a, 3, 18);
    }
    else if (a->unk918 < a->unk91C)
    {
        if (a->unk8 == 1)
        {
            f = a->unk788 > 8000 || (a->unk788 > 4000 && ABS(a->unk868) > 1024);
            if (f)
            {
                aiMode(a, 3, 18);
                a->unk780 = 0;
            }
        }
        else if (a->unk58 != 8)
        {
            f = a->unk788 < 2400 && ABS(a->unk868) < 682 && ABS(a->unk86C) > 682;
            if (f)
            {
                aiMode(a, 1, 2);
                a->unk780 = 0;
                a->unk64 = func_800FF828(a->unk44, &a->unk1E4);
                a->unk8B0 = 0;
                if (a->unk10C < a->unk110 >> 1)
                {
                    func_800F7F9C(a);
                }
            }
        }
    }
    if (a->unk58 != 18)
    {
        t1 = (u32)a->unk58 < 2 || D_801C34EC->unk12754 < 2;
        if (t1)
        {
            aiMode(a, 3, 18);
            a->unk780 = 0;
            a->unk918 = 0;
        }
    }
    else
    {
        a->unk780 = 1;
    }
}

static inline void setAlert5(UDEC *p, u8 on)
{
    u8 *m = p ? (u8 *)&p->unk4 : 0;

    m[0x6C] = on;
}
void func_800F6974(UDEC *p)
{
    Player *lead = (Player *)D_801C34EC->unk124D8;
    s32 on;
    Player *boss = lead;
    s32 link;
    Player *rival;

    if (lead != 0 && lead->unk7D0 != p->unk7D0)
    {
        rival = (Player *)D_801C34EC->unk124DC;
        if (rival != 0 && rival->unk7D0 == p->unk7D0)
        {
            if (p->unk58 != 18)
            {
                s32 on;

                on = 0;
                if (*(s32 *)((u8 *)boss + 0x8F8) <= 0)
                {
                    on = 1;
                }
                else if (*(s32 *)((u8 *)boss + 0x8F8) == 1)
                {
                    if (p->unk945 == 0)
                    {
                        if (*(s32 *)((u8 *)boss + 0x8F0) > 600)
                        {
                            on = 1;
                        }
                    }
                }
                if (on)
                {
                    if (p->unk58 != 8)
                    {
                        p->unk8 = 3;
                        p->unk58 = 18;
                        p->unk34 = &((Car *)p->unk40)->pos;
                        setAlert5(p, 1);
                    }
                }
            }
        }
        else if (p->unk82A == 0)
        {
            s32 idle = 0;

            if (p->unk58 == 0)
            {
                idle = 1;
            }
            else if (p->unk58 > 16)
            {
                idle = 1;
            }
            else if (p->unk780 > p->unk784)
            {
                idle = 1;
            }
            if (idle)
            {
                p->unk947 = 1;
            }
            else
            {
                on = 0;
                if (p->unk788 < 4000)
                {
                    on = p->unk58 != 1;
                }
                if (on)
                {
                    on = 0;
                    if (p->unk58 > 6)
                    {
                        on = p->unk58 != 8;
                    }
                    if (on)
                    {
                        p->unk8 = 1;
                        p->unk58 = 2;
                        p->unk34 = &((Car *)p->unk40)->pos;
                        p->unk64 = func_800FF828(p->unk44, &p->unk1E4);
                        p->unk780 = p->unk784 - 420;
                    }
                }
                else if (p->unk94C == 0)
                {
                }
                else if (p->unk58 != 1)
                {
                    if (p->unk924 != 0)
                    {
                        p->unk924 -= p->unk7D4;
                        if (p->unk924 < 0)
                        {
                            p->unk924 = 0;
                        }
                    }
                    else if (p->unk943 == 0)
                    {
                        link = func_800FF380(p->unk44, &p->unk1E4, func_800FF594(p->unk44, &p->unk1E4));
                        if (link != -1 && func_80124AF8(D_801C34EC, link) == 0)
                        {
                            p->unk34 = &p->unk44->pts[link].pos;
                            p->unk58 = 1;
                            p->unk8 = 2;
                            p->unk943 = 1;
                            p->unk780 = p->unk784 - 600;
                        }
                        else
                        {
                            p->unk924 = (rand() & 0xFF) + 180;
                            p->unk943 = 0;
                        }
                    }
                }
            }
        }
    }
    if (D_801C34EC->unk12754 < 2)
    {
        p->unk947 = 1;
        p->unk942 = 1;
    }
    else if (D_801C34EC->unk12754 < 3)
    {
        on = 0;
        if (p->unk58 != 18)
        {
            on = p->unk780 > 420;
        }
        if (on)
        {
            p->unk8 = 3;
            p->unk58 = 18;
            p->unk34 = &((Car *)p->unk40)->pos;
            p->unk780 = 0;
            p->unk918 = 0;
        }
    }
}

void func_800F6D3C(UDEC *a, s32 i)
{
    Vec3 pos;
    s32 flee;

    a->unk66 = func_800F6E14(a, i, &pos);
    a->unk8 = 3;
    a->unk58 = 14;
    a->unk780 = 0;
    a->unk900 = func_800FF2B0(a->unk44, &pos, a->unk66);
    a->unk34 = &a->unk44->pts[a->unk900].pos;
    UdecFollower(a)->unk6C = 0;
    func_800F7EA8(a);
    flee = a->unk951 != 0 && (rand() & 1);
    if (flee)
    {
        a->unk58 = 16;
        a->unk34 = &((Car *)a->unk40)->pos;
        UdecFollower(a)->unk6C = 1;
    }
}

s16 func_800F6E14(UDEC *a, s32 i, Vec3 *pos)
{
    s32 road = 0;
    s32 at;

    func_801253C8(pos, &a->unk1E4);
    at = func_800FF594(a->unk44, &((Car *)a->unk40)->pos);
    switch (D_801C34EC->unk12688)
    {
    case 0:
        switch (i)
        {
        case 0:
            if (((Car *)a->unk40)->pos.vy > 4000)
            {
                road = 14;
                pos->vx = -8800;
            }
            else if (at < 5)
            {
                road = at == 4 ? 0 : 4;
            }
            else
            {
                road = 7;
            }
            break;
        case 1:
            if (((Car *)a->unk40)->pos.vy > 4000)
            {
                road = 14;
                pos->vx = 8800;
            }
            else if (at < 5)
            {
                if (at == 3)
                {
                    road = 0;
                }
                else
                {
                    road = 3;
                }
            }
            else
            {
                road = 9;
            }
            break;
        case 2:
        case 3:
        default:
            if (at < 5)
            {
                road = 15;
            }
            else if (((Car *)a->unk40)->pos.vy < -1600)
            {
                road = 16;
            }
            else
            {
                road = 14;
            }
            if (i == 2)
            {
                pos->vx = 9600;
            }
            else
            {
                pos->vx = -9600;
            }
            break;
        }
        break;
    case 1:
        if (at == 5 || at == 6 || at == 11)
        {
            road = rand() & 1;
        }
        else
        {
            switch (i)
            {
            case 0:
            case 3:
                road = 2;
                if (((Car *)a->unk40)->pos.vy >= -5120 && ((Car *)a->unk40)->pos.vy <= 1536)
                {
                    road = 4;
                    pos->vx = -14400;
                }
                break;
            case 1:
            case 2:
            default:
                road = 3;
                if (((Car *)a->unk40)->pos.vy >= -5120 && ((Car *)a->unk40)->pos.vy <= 1536)
                {
                    road = 4;
                    pos->vx = 6000;
                }
                break;
            }
        }
        break;
    case 2:
        if (at < 5)
        {
            if (a->unk74 != 0 || a->unk952 != 0)
            {
                road = 8;
            }
            else if (a->unk75 != 0)
            {
                road = 9;
            }
            else
            {
                if (rand() & 1)
                {
                    road = 23;
                }
                else
                {
                    road = 25;
                }
            }
        }
        else
        {
            switch (i)
            {
            case 0:
            {
                Car *foe = (Car *)a->unk40;

                if (foe->pos.vy > 5120)
                {
                    road = 17;
                }
                else if (foe->pos.vy > -2400)
                {
                    road = 8;
                }
                else if (foe->pos.vy > -8000)
                {
                    road = (rand() & 1) + 11;
                }
                else
                {
                    road = (rand() & 1) + 17;
                }
                break;
            }
            case 1:
            {
                Car *foe = (Car *)a->unk40;

                if (foe->pos.vy > 5120)
                {
                    road = 21;
                }
                else if (foe->pos.vy > -2400)
                {
                    road = 9;
                }
                else if (foe->pos.vy > -8000)
                {
                    road = (rand() & 1) + 14;
                }
                else
                {
                    road = (rand() & 1) + 20;
                }
                break;
            }
            case 2:
            {
                Car *foe = (Car *)a->unk40;

                if (foe->pos.vy > 5120)
                {
                    road = (rand() & 1) + 14;
                }
                else if (foe->pos.vy > -800)
                {
                    road = (rand() & 1) + 20;
                }
                else if (foe->pos.vy > -8000)
                {
                    road = 25;
                }
                else
                {
                    road = (rand() & 1) + 14;
                }
                break;
            }
            case 3:
            {
                Car *foe = (Car *)a->unk40;

                if (foe->pos.vy > 5120)
                {
                    road = (rand() & 1) + 11;
                }
                else if (foe->pos.vy > -800)
                {
                    road = (rand() & 1) + 17;
                }
                else if (foe->pos.vy > -8000)
                {
                    road = 23;
                }
                else
                {
                    road = (rand() & 1) + 11;
                }
                break;
            }
            }
        }
        break;
    case 3:
        switch (i)
        {
        case 0:
        {
            Car *foe = (Car *)a->unk40;

            if (foe->pos.vz > 8000)
            {
                road = 1;
            }
            else if (foe->pos.vx > 4080)
            {
                road = 11;
            }
            else if (foe->pos.vx > 0)
            {
                road = 8;
            }
            else
            {
                road = 2;
                if (foe->pos.vy > 0)
                {
                    pos->vy = -8000;
                }
                else
                {
                    pos->vy = 8000;
                }
            }
            break;
        }
        case 1:
        {
            Car *foe = (Car *)a->unk40;

            if (foe->pos.vz > 8000)
            {
                road = 4;
            }
            else if (foe->pos.vx < -4080)
            {
                road = 13;
            }
            else
            {
                road = 3;
                if (foe->pos.vy > 0)
                {
                    pos->vy = -8000;
                }
                else
                {
                    pos->vy = 8000;
                }
            }
            break;
        }
        case 2:
        {
            Car *foe = (Car *)a->unk40;

            if (foe->pos.vz > 8000)
            {
                road = 6;
            }
            else if (foe->pos.vx < -4080)
            {
                road = 16;
            }
            else if (foe->pos.vx > 4080)
            {
                road = 18;
            }
            else
            {
                road = 3;
            }
            break;
        }
        case 3:
            if (((Car *)a->unk40)->pos.vx < -4080)
            {
                road = 3;
            }
            else
            {
                road = 2;
            }
            break;
        }
        break;
    case 5:
        switch (i)
        {
        case 0:
            if (at == 5)
            {
                if (((Car *)a->unk40)->pos.vx > 0)
                {
                    road = rand() & 1;
                }
                else
                {
                    if (a->unk1E4.vx > 0)
                    {
                        road = 10;
                    }
                    else
                    {
                        road = 8;
                    }
                }
            }
            else if (at != 8)
            {
                road = 5;
                pos->vx = -4800;
            }
            else
            {
                road = 5;
                pos->vx = -1600;
            }
            break;
        case 1:
            if (at == 9)
            {
                if ((rand() & 7) == 1)
                {
                    road = 7;
                }
                else
                {
                    road = 5;
                    pos->vx = 3200;
                }
            }
            else
            {
                road = 9;
            }
            break;
        case 2:
            if (at == 5)
            {
                if (((Car *)a->unk40)->pos.vx < 0)
                {
                    road = 5;
                }
                else
                {
                    if ((rand() & 3) == 1)
                    {
                        road = 2;
                    }
                    else
                    {
                        road = 9;
                    }
                }
            }
            else if (at == 9)
            {
                road = 5;
                pos->vx = 3200;
            }
            else
            {
                road = 9;
            }
            break;
        case 3:
            if (at == 8)
            {
                if (rand() & 1)
                {
                    road = (rand() & 1) + 3;
                }
                else
                {
                    road = 5;
                    pos->vx = -1600;
                }
            }
            else
            {
                road = 8;
            }
            break;
        }
        break;
    case 6:
        switch (i)
        {
        case 0:
            if (at == 6)
            {
                road = 2;
            }
            else
            {
                if (((Car *)a->unk40)->pos.vy > 0)
                {
                    road = 6;
                }
                else
                {
                    road = 4;
                }
            }
            break;
        case 1:
            if (at == 7)
            {
                road = 3;
            }
            else
            {
                if (((Car *)a->unk40)->pos.vy > 0)
                {
                    road = 7;
                }
                else
                {
                    road = 5;
                }
            }
            break;
        case 2:
            if (at == 1)
            {
                road = 5;
            }
            else
            {
                if (((Car *)a->unk40)->pos.vy < 0)
                {
                    road = 1;
                }
                else
                {
                    road = 3;
                }
            }
            break;
        case 3:
            if (at == 0)
            {
                road = 4;
            }
            else
            {
                road = ((Car *)a->unk40)->pos.vy < 0 ? 0 : 2;
            }
            break;
        }
        break;
    case 7:
        switch (i)
        {
        case 0:
            if (((Car *)a->unk40)->pos.vz < 400)
            {
                road = 2;
            }
            else
            {
                road = 8;
            }
            break;
        case 1:
            if (((Car *)a->unk40)->pos.vz < 400)
            {
                road = 7;
            }
            else
            {
                road = 9;
            }
            break;
        case 2:
            if (((Car *)a->unk40)->pos.vx > 800)
            {
                road = 7;
                pos->vx = 0;
            }
            else
            {
                road = 7;
                pos->vx = 12000;
            }
            break;
        case 3:
            if (((Car *)a->unk40)->pos.vy < -2400)
            {
                road = 10;
            }
            else
            {
                road = 3;
            }
            break;
        }
        break;
    case 8:
        switch (i)
        {
        case 0:
            if (((Car *)a->unk40)->pos.vy > 0)
            {
                road = 8;
            }
            else
            {
                road = 5;
            }
            break;
        case 1:
            if (((Car *)a->unk40)->pos.vy > 0)
            {
                road = 2;
            }
            else
            {
                road = 3;
            }
            break;
        case 2:
            if (((Car *)a->unk40)->pos.vy > 0)
            {
                road = 8;
            }
            else
            {
                road = 4;
            }
            break;
        case 3:
            if (((Car *)a->unk40)->pos.vy > -800)
            {
                road = 9;
            }
            else
            {
                road = 6;
            }
            break;
        }
        break;
    case 9:
        switch (i)
        {
        case 0:
        {
            Car *foe = (Car *)a->unk40;

            if (foe->pos.vy < 800)
            {
                road = 0;
            }
            else if (foe->pos.vy > 9600)
            {
                road = 5;
            }
            else
            {
                road = 2;
            }
            break;
        }
        case 1:
            if (((Car *)a->unk40)->pos.vy > 9600)
            {
                road = 7;
            }
            else
            {
                road = 1;
            }
            break;
        case 2:
        {
            Car *foe = (Car *)a->unk40;

            if (foe->pos.vy > 12000)
            {
                road = 7;
            }
            else if (foe->pos.vy > 4800)
            {
                road = 4;
            }
            else
            {
                road = 1;
            }
            break;
        }
        case 3:
        {
            Car *foe = (Car *)a->unk40;

            if (foe->pos.vy > 12000)
            {
                road = 5;
            }
            else if (foe->pos.vy > 4800)
            {
                road = 4;
            }
            else
            {
                road = 0;
            }
            break;
        }
        }
        break;
    case 10:
        switch (i)
        {
        case 0:
            pos->vx = -3200;
            pos->vy = 3200;
            break;
        case 1:
            pos->vx = 3200;
            pos->vy = 3200;
            break;
        case 2:
            pos->vx = 3200;
            pos->vy = -3200;
            break;
        default:
            pos->vx = -3200;
            pos->vy = -3200;
            break;
        }
        break;
    case 11:
        switch (i)
        {
        case 0:
        {
            Car *foe = (Car *)a->unk40;

            if (foe->pos.vy > -1600 && foe->pos.vx < -10400)
            {
                road = 2;
            }
            else
            {
                road = 3;
            }
            break;
        }
        case 1:
        {
            Car *foe = (Car *)a->unk40;

            if (foe->pos.vy > -1600 && foe->pos.vx > -2400)
            {
                road = 5;
            }
            else
            {
                road = 4;
            }
            break;
        }
        case 2:
        {
            Car *foe = (Car *)a->unk40;

            if (foe->pos.vy < -1600 && foe->pos.vx > -5600)
            {
                road = 4;
            }
            else
            {
                road = 5;
            }
            break;
        }
        case 3:
        {
            Car *foe = (Car *)a->unk40;

            if (foe->pos.vy < -1600 && foe->pos.vx < -5600)
            {
                road = 3;
            }
            else
            {
                road = 2;
            }
            break;
        }
        }
        break;
    }
    return road;
}

static inline void setAl3r(UDEC *p, u8 on)
{
    u8 *m = p ? (u8 *)&p->unk4 : 0;

    m[0x6C] = on;
}
void func_800F7A58(UDEC *p)
{
    s32 done = 0;
    s32 on;
    Player *q;
    Vec3 *pos;

    if (p->unk58 == 5)
    {
        done = 1;
    }
    else
    {
        on = 0;
        if (p->unk824[3])
        {
            on = 1;
        }
        else if (p->unk821)
        {
            on = 1;
        }
        if (on)
        {
            done = 1;
        }
        else if (func_8012CE70(&p->weapons))
        {
            q = func_80122E88(D_801C34EC);
            if (q)
            {
                if (p->unk58 == 18)
                {
                    done = 1;
                    if ((Car *)p->unk40 != q->unk738)
                    {
                        func_800F5E1C(p, q->unk738);
                    }
                }
                else if (q->unk7C8 != p->unk7C8)
                {
                    p->unk8 = 3;
                    p->unk58 = 18;
                    p->unk34 = &q->unk738->pos;
                    done = 1;
                    func_800F5E1C(p, q->unk738);
                }
            }
        }
    }
    if (!done)
    {
        if (p->unk110 - (p->unk110 >> 2) < p->unk10C)
        {
            s32 rich = p->score > 2000 && (D_801C34EC->unk7D8 == 0 || func_80178A70() > 1000);

            if (rich)
            {
                if (func_8012BD30(&p->weapons) >= 3)
                {
                    pos = (Vec3 *)((u8 *)D_801C34EC + 0x123FC);
                    if (pos)
                    {
                        done = 1;
                        p->unk34 = pos;
                        p->unk8 = 3;
                        p->unk58 = 10;
                    }
                }
                if (!done)
                {
                    Vec3 *spot = &p->unk72C;

                    if (func_8012E544(&p->unk1E4, spot, 1, 0))
                    {
                        done = 1;
                        p->unk8 = 3;
                        p->unk58 = 7;
                        p->unk34 = spot;
                    }
                }
            }
            if (!done)
            {
                if ((s8)D_801C34EC->unk12355 != -1)
                {
                    p->unk34 = &D_801C34EC->unk122C8->pos;
                    done = 1;
                    p->unk81C = D_801C34EC->unk122C8->rot.vz;
                    p->unk8 = 3;
                    p->unk58 = 12;
                    setAl3r(p, 0);
                    p->unk824[0] = 0;
                }
                else
                {
                    Vec3 *spot = &p->unk72C;

                    if (func_8012E544(&p->unk1E4, spot, 1, 1))
                    {
                        done = 1;
                        p->unk8 = 3;
                        p->unk58 = 9;
                        p->unk34 = spot;
                    }
                }
            }
        }
        if (!done)
        {
            if (p->score > 3000)
            {
                if (p->unk58 == 8)
                {
                    done = 1;
                }
                else
                {
                    pos = func_801297D4(D_801C34EC, &p->unk1E4, 3000, &p->unk8E0);
                    if (pos)
                    {
                        done = 1;
                        p->unk34 = pos;
                        p->unk8 = 3;
                        p->unk58 = 8;
                    }
                }
            }
            if (!done)
            {
                if (p->unk58 == 12)
                {
                    done = 1;
                }
                else
                {
                    if ((s8)D_801C34EC->unk12355 != -1)
                    {
                        p->unk34 = &D_801C34EC->unk122C8->pos;
                        done = 1;
                        p->unk81C = D_801C34EC->unk122C8->rot.vz;
                        p->unk8 = 3;
                        p->unk58 = 12;
                        setAl3r(p, 0);
                        p->unk824[0] = 0;
                    }
                    else
                    {
                        Vec3 *spot = &p->unk72C;

                        if (func_8012E544(&p->unk1E4, spot, 1, 1))
                        {
                            done = 1;
                            p->unk8 = 3;
                            p->unk58 = 9;
                            p->unk34 = spot;
                        }
                    }
                }
                if (!done)
                {
                    if (p->unk8 != 1)
                    {
                        p->unk8 = 1;
                        p->unk58 = 2;
                        p->unk34 = &((Car *)p->unk40)->pos;
                        p->unk64 = func_800FF828(p->unk44, &p->unk1E4);
                        p->unk780 = p->unk784 - 600;
                        p->unk8B0 = 0;
                        p->unk918 = 0;
                    }
                }
            }
        }
    }
}

void func_800F7E84(UDEC *p)
{
    p->unk58 = 0;
    func_800F7EA8(p);
}

void func_800F7EA8(UDEC *p)
{
    p->unk824[0] = 0;
    p->unk824[1] = 0;
    p->unk824[2] = 0;
    p->unk824[3] = 0;
    p->unk824[4] = 0;
    p->unk934 = 0;
    p->unk822 = 0;
    p->unk941 = 0;
    p->unk823 = 0;
    p->unk89C = 0;
    p->unk924 = 600;
}

void func_800F7EE0(UDEC *a)
{
    if (a->unk58 == 18 && a->unk78C < a->unk85C * 2)
    {
        Vec3 *pos = &a->unk844;

        if (func_801250C8(a->unk34, pos) > 800)
        {
            func_801253C8(pos, a->unk34);
            if (a->unk78C < func_801250C8(a->unk34, &a->unk44->pts[a->unk5C].pos))
            {
                a->unk941 = 1;
                a->unk8EC = 420;
            }
        }
    }
}

s32 func_800F7F9C(UDEC *a)
{
    s32 r = 0;

    if (D_801C34EC->unk7D4 > 0)
    {
        if (a->unk10C < a->unk110 >> 1)
        {
            if (a->score < 1000)
            {
                func_800F81F8(a);
            }
            if (a->score >= 1000)
            {
                Vec3 *q = func_801297D4(D_801C34EC, &a->unk1E4, 1000, &a->unk8E0);

                if (q != 0)
                {
                    r = 1;
                    a->unk34 = q;
                    a->unk8 = 3;
                    a->unk58 = 8;
                    a->unk918 = 0;
                }
            }
            if (r == 0)
            {
                if (func_8012BD30(&a->weapons) >= 2)
                {
                    a->unk8 = 3;
                    a->unk58 = 9;
                    func_80124480(D_801C34EC, a->unk8DC, &a->unk72C);
                    if ((rand() & 3) == 1)
                    {
                        a->unk72C.vx = -a->unk72C.vx;
                    }
                    else if ((rand() & 3) == 1)
                    {
                        a->unk72C.vy = -a->unk72C.vy;
                    }
                    a->unk34 = &a->unk72C;
                    func_8012E544(a->unk34, &a->unk72C, 0, 1);
                    r = 1;
                }
            }
        }
    }
    return r;
}

void func_800F810C(UDEC *a)
{
    s32 i, n;

    if (a->unk88C > 1800)
    {
        if (a->unk820 == 0 && (D_801C34EC->unk7D8 != 0 || func_8012BD30(&a->weapons) < D_801C34EC->unk12688 * 2))
        {
            n = D_801C34EC->unk7D4 + 1;
            for (i = 0; i < n; i++)
            {
                func_8012C3BC(&a->weapons, 2);
            }
        }
        a->unk58 = 0;
    }
}

void func_800F81F8(UDEC *p)
{
    s32 r = 0;

    if (!p->unk954)
    {
        r = p->unk88C >= 1801;
    }
    if (r)
    {
        Game *g = D_801C34EC;

        if (g->unk7D8)
        {
            if (p->score < g->unk12688 * 1000)
            {
                p->score += (g->unk7D4 * 2 + 1) * 1000;
                p->unk954 = 1;
            }
        }
    }
}

static inline Rec1C *GameRec1C(Game *g, s16 i) { return &g->unk12380[i]; }

void func_800F82AC(UDEC *a)
{
    if (D_801C34EC->unk7D8 != 0)
    {
        s32 step = a->unk110 >> 3;

        if (GameRec1C(D_801C34EC, a->unk8E0) != 0)
        {
            while (a->score > 0 && a->unk10C < a->unk110)
            {
                a->score -= 1000;
                if (a->score < 0)
                {
                    a->score = 0;
                }
                a->unk10C += step;
            }
        }
    }
}

void func_800F836C(UDEC *p)
{
    p->unkAD = 1;
    func_800FF4C8(p->unk44, p->unk5C, &p->step.ofs, p->unk4);
    func_800FECB4(p->unk44, &p->unk3C->pos, p->unk5C, &p->step);
    func_80144FF8(p, p->step.yaw);
    if (func_80147B88(p))
    {
        p->unk6E = 0;
        p->unk77C = 420;
    }
    p->unk874 = 0;
}

void func_800F840C(UDEC *a)
{
    s32 on, low;

    if (a->unk58 == 5)
    {
        a->unk8B0 += a->unk7D4;
        if (a->unk8B0 > 900)
        {
            a->unk58 = 0;
        }
    }
    else if (a->unk58 == 11)
    {
        func_800F86A0(a);
    }
    else if (a->unk58 == 12)
    {
        func_800F893C(a);
    }
    else if (a->unk58 == 8)
    {
        func_800F8774(a);
    }
    else if (a->unk58 == 10)
    {
        func_800F8ABC(a);
    }
    else if (a->unk58 == 1)
    {
        func_800F8858(a);
    }
    else if (a->unk824[0] != 0)
    {
        if (a->unk8D >= 2)
        {
            func_80147A6C(a, -800);
        }
        else
        {
            func_80147A6C(a, 2400);
        }
        func_80147DD0(a);
        a->unk824[0] = 0;
    }
    if (a->unk824[3] != 0)
    {
        on = D_801C34EC->unk123F8 != 0 && (UDEC *)D_801C34EC->unk12408 == a;
        if (on)
        {
            low = func_8012BD30(&a->weapons) <= 0 || a->score < 1000;
            if (low && ((U17DC *)D_801C34EC->unk496C)->unk173C->unkC == 0)
            {
                a->unk58 = 0;
            }
            if (a->unk8E4 == 0)
            {
                func_800F9178(a, a->unk58);
                if (a->unk894 == -1)
                {
                    a->unk58 = 0;
                    a->unk780 = 0;
                    a->unk824[3] = 0;
                }
            }
            a->unk8E4 += a->unk7D4;
            if (a->unk8E4 > a->unk17A)
            {
                Weapons *w = &a->weapons;

                if (w->unk33 != 0)
                {
                    w->unk41 = a->unk894;
                    a->unkB8 = 1;
                    a->unk8E4 = 0;
                }
            }
        }
        else
        {
            a->unk8E4 = 0;
        }
    }
    else
    {
        func_800F8BF4(a);
    }
}

void func_800F86A0(UDEC *a)
{
    if (a->unk790 < a->unk85C && a->unk6F != 0)
    {
        a->unk824[0] = 1;
    }
    else if (a->unk824[0] != 0)
    {
        if (a->unk790 > a->unk85C || a->unk6F == 0)
        {
            if (a->unk8D >= 2)
            {
                func_80147A6C(a, -800);
            }
            else
            {
                func_80147A6C(a, 2400);
            }
            func_80147DD0(a);
            a->unk824[0] = 0;
        }
    }
}

void func_800F8774(UDEC *a)
{
    a->unk798 = func_801250C8(&a->unk1E4, a->unk34);
    if (a->unk798 < a->step.dist && a->unk6F != 0)
    {
        a->unk824[2] = 1;
    }
    else if (a->unk824[2] != 0)
    {
        if (a->unk798 > a->unk85C || a->unk6F == 0)
        {
            if (a->unk8D >= 2)
            {
                func_80147A6C(a, -800);
            }
            else
            {
                func_80147A6C(a, 2400);
            }
            func_80147DD0(a);
            a->unk824[2] = 0;
        }
    }
}

void func_800F8858(UDEC *a)
{
    a->unk7A0 = func_801250C8(&a->unk1E4, a->unk34);
    if (a->unk7A0 < a->step.dist && a->unk6F != 0)
    {
        a->unk824[4] = 1;
    }
    else if (a->unk824[4] != 0)
    {
        if (a->unk7A0 > a->unk85C || a->unk6F == 0)
        {
            if (a->unk8D >= 2)
            {
                func_80147A6C(a, -800);
            }
            else
            {
                func_80147A6C(a, 2400);
            }
            func_80147DD0(a);
            a->unk824[4] = 0;
        }
    }
}

void func_800F893C(UDEC *a)
{
    a->unk794 = func_801250C8(&a->unk1E4, a->unk34);
    if (a->unk794 < a->step.dist && a->unk6F != 0)
    {
        if (a->unk824[1] == 0)
        {
            a->unk8E8 = 0;
        }
        a->unk824[1] = 1;
        if (a->unk508 == 0)
        {
            a->unk8E8++;
            if (a->unk8E8 > 2)
            {
                a->unk780 = a->unk784 - 900;
                a->unk8 = 1;
                a->unk58 = 5;
                a->unk34 = (Vec3 *)(a->unk40 + 0x1C);
                a->unk8B0 = 0;
                a->unk64 = func_800FF828(a->unk44, &a->unk1E4);
                a->unk824[1] = 0;
            }
        }
    }
    else if (a->unk824[1] != 0)
    {
        if (a->unk794 > a->unk85C || a->unk6F == 0)
        {
            if (a->unk8D >= 2)
            {
                func_80147A6C(a, -800);
            }
            else
            {
                func_80147A6C(a, 2400);
            }
            func_80147DD0(a);
            a->unk824[1] = 0;
        }
    }
}

void func_800F8ABC(UDEC *a)
{
    if (a->unk506 < 300)
    {
        if (a->unk824[3] != 0)
        {
            func_80147A6C(a, -800);
            a->unk824[3] = 0;
        }
    }
    else
    {
        a->unk79C = func_801250C8(&a->unk1E4, a->unk34);
        if (a->unk79C < a->step.dist && a->unk6F != 0)
        {
            a->unk824[3] = 1;
        }
        else if (a->unk824[3] != 0)
        {
            if (a->unk79C > a->unk85C || a->unk6F == 0 || func_8012BD30(&a->weapons) <= 0)
            {
                if (a->unk8D >= 2)
                {
                    func_80147A6C(a, -800);
                }
                else
                {
                    func_80147A6C(a, 2400);
                }
                func_80147DD0(a);
                a->unk824[3] = 0;
            }
        }
    }
}

void func_800F8BF4(UDEC *a)
{
    s32 kind = -1;
    s32 hit;
    Player *p;
    Weapons *w;
    s8 *n;

    a->unk8D0 += a->unk7D4;
    if (a->unk914 != 0)
    {
        kind = a->unk914 > 10 ? 2 : 3;
        n = a->weapons.unk43;
        if (kind != -1 && n[kind] == 0)
        {
            func_8012AF9C(&a->weapons, kind, 1);
        }
        a->unk914 = 0;
    }
    else if (ABS(a->unk21C) < a->unkE0 >> 1)
    {
        if (a->unk58 == 11)
        {
            if (a->unk93A == 0)
            {
                if (a->unk824[0] != 0)
                {
                    Player *q = GamePlayer(D_801C34EC, D_801C34EC->unk12730);
                    Camera *cam = &D_801C34EC->camera;
                    Vec3 *eye = &cam->unk38->pos;
                    s32 front = func_801250C8(&q->unk1E4, eye);
                    s32 seen = front < func_801250C8(&q->unk220, eye);

                    if (seen)
                    {
                        func_800F9108((Player *)a);
                    }
                }
            }
        }
        kind = -1;
        a->unk82D = 0;
        if (a->unk824[4] != 0)
        {
            if (a->unk894 != 0)
            {
                a->unk894 = 0;
                n = a->weapons.unk43;
                w = &a->weapons;
                if (n[a->unk894] <= 0)
                {
                    func_8012AF9C(w, a->unk894, 1);
                }
                w->unk41 = a->unk894;
            }
        }
        else
        {
            if (func_800F992C(a, &kind) == 0)
            {
                Weapons *q = &a->weapons;

                if (q->unk20 > a->unk8AC)
                {
                    func_800F96EC(a);
                }
            }
            if (func_80125990(D_801C34EC, (Player *)a) != 0)
            {
                func_800F9108((Player *)a);
            }
            s32 near_ = a->unk78C < 3200 && a->unk58 > 16;
            if (near_)
            {
                if (ABS(a->unk86C) < a->unk880)
                {
                    func_800F9108((Player *)a);
                }
            }
        }
    }
    if (kind != -1)
    {
        Weapons *q = &a->weapons;

        n = a->weapons.unk43;
        if (n[kind] != 0)
        {
            q->unk41 = kind;
            a->unkB8 = 1;
            switch (kind)
            {
            case 5:
            case 7:
                p = func_801244FC(D_801C34EC, a->unk884);
                a->unk78C = func_8012430C((s32)D_801C34EC, (Player *)a, p, (s16)timerGetFrameTicks() * 19500 / 1000);
                if (a->unk78C > 4800)
                {
                    a->weapons.unk1C = 40;
                }
                else
                {
                    a->weapons.unk1C = a->unk78C / 120;
                }
                break;
            case 0:
            {
                s32 held = a->unkBA != 0 && a->unk955 == 0;
                if (held)
                {
                    a->unkB8 = 0;
                }
            }
            break;
            }
            a->unk93B = 0;
            if (a->unk7C0 > 207)
            {
                if (n[0] < 4)
                {
                    func_8012AF9C(&a->weapons, 0, 2);
                }
            }
        }
    }
    hit = a->unk94A != 0 && a->unk70 != 0 && a->unk8D0 > 1200;
    if (hit)
    {
        if (a->unk78C < a->unk830)
        {
            p = func_801244FC(D_801C34EC, a->unk884);
            if (p != 0)
            {
                a->unk934 = 1;
                a->unk854 = p;
                a->unk93C = 0;
                a->unk8CC = 0;
                a->unk89C = 420;
                a->unk8C4 = 0;
                a->unk8C8 = D_801C34EC->unk7D4 * 2;
            }
        }
    }
}

void func_800F90BC(UDEC *p, U20 *q)
{
    if (q->unk20 != 8)
    {
        if (p->unk934 && p->unk8C4)
        {
            p->unk8CC++;
        }
    }
}

void func_800F9108(Player *p)
{
    Weapons *w = &p->weapons;
    s32 n = 500 - (func_80178A70() & 0x7F);

    if (w->unk8 <= n)
    {
        s32 v = __builtin_abs(p->unk870);

        if (v < p->unk880)
        {
            p->unkB9 = 1;
        }
    }
}

static inline s32 WeaponsLocked(Weapons *w) { return w->unk33; }
static inline s32 weaponSlot(Weapons *w, s32 i) { return w->unk4C[i]; }
static inline s32 weaponLoaded(Weapons *w, s32 i) { return w->unk43[i] != 0 && w->unk43[i] > w->unk4C[i]; }
void func_800F9178(UDEC *a, s32 v)
{
    s32 loaded, i, full, hurt, near_, both, own, far_, idle, last;
    s8 *n;
    Weapons *w, *q;
    Player *p;

    if (a->unk824[3] != 0)
    {
        if (a->unk894 != -1)
        {
            loaded = 0;
            if (a->unk894 != 0)
            {
                Weapons *k = &a->weapons;
                s32 kind = a->unk894;

                loaded = k->unk43[kind] != 0 && k->unk43[kind] > k->unk4C[kind];
            }
            if (loaded == 0)
            {
                a->unk894 = -1;
            }
        }
        if (a->unk894 == -1)
        {
            a->unk894 = rand() & 7;
            if (a->unk894 == 0)
            {
                a->unk894 = 1;
            }
            for (i = 1; i < 9; i++)
            {
                if (weaponLoaded(&a->weapons, a->unk894))
                {
                    break;
                }
                a->unk894++;
                if (a->unk894 > 8)
                {
                    a->unk894 = 1;
                }
            }
        }
        return;
    }
    w = &a->weapons;
    a->unk894 = -1;
    a->unk894 = func_8012CEA8(w);
    if (a->unk894 != -1)
    {
        a->unk93F = weaponSlot(w, a->unk894);
    }
    if (a->unk93F == 0)
    {
        n = a->weapons.unk43;
        full = a->weapons.unk43[0] > 2 && a->unk8 != 1;
        if (full)
        {
            a->unk894 = 0;
        }
        else if (func_8012BD30(w) > 0)
        {
            if (a->unk58 == 18)
            {
                p = func_801244FC(D_801C34EC, a->unk884);
                hurt = p->unk82A != 0 && p->unk80C >= a->unk92C;
                if (hurt)
                {
                    if (rand() & 1)
                    {
                        a->unk894 = 6;
                        if (n[6] <= 0)
                        {
                            func_8012AF9C(w, 6, 2);
                        }
                    }
                }
            }
            near_ = 0;
            if (a->unk894 == -1)
            {
                if (a->unk78C > 3200)
                {
                    near_ = 1;
                }
                else if (a->unk8 == 1)
                {
                    near_ = 1;
                }
            }
            else if (a->unk8 == 1)
            {
                near_ = 1;
            }
            if (near_)
            {
                both = 0;
                if (n[3] > 0)
                {
                    both = 1;
                }
                else if (n[1] > 0)
                {
                    both = 1;
                }
                if (both)
                {
                    a->unk894 = 3;
                    if (n[1] > n[3])
                    {
                        a->unk894 = 1;
                    }
                    own = a->unk937 == 0 && a->unk824[3] == 0;
                    if (own)
                    {
                        if (n[0] > n[a->unk894])
                        {
                            a->unk894 = 0;
                        }
                    }
                }
            }
            far_ = a->unk894 == -1 && a->unk78C > 1600;
            if (far_)
            {
                if (n[5] > n[8])
                {
                    a->unk894 = 5;
                    if (n[7] > n[5])
                    {
                        a->unk894 = 7;
                    }
                }
                else if (n[8] != 0)
                {
                    a->unk894 = 8;
                    if (n[7] > n[8])
                    {
                        a->unk894 = 7;
                    }
                }
            }
            if (a->unk894 == -1)
            {
                if (n[2] > n[4])
                {
                    a->unk894 = 2;
                }
                else if (n[4] != 0)
                {
                    a->unk894 = 4;
                }
                if (n[6] > 0)
                {
                    p = func_801244FC(D_801C34EC, a->unk884);
                    if (p->unk82A != 0)
                    {
                        a->unk894 = 6;
                    }
                }
                idle = a->unk937 != 0 && a->unk894 != 6 && a->unk824[3] == 0;
                if (idle)
                {
                    last = 0;
                    if (a->unk894 == -1)
                    {
                        last = 1;
                    }
                    else if (n[0] > 2)
                    {
                        last = 1;
                    }
                    if (last)
                    {
                        a->unk894 = 0;
                    }
                }
            }
        }
    }
    if (a->unk894 != -1)
    {
        a->unk93B = 1;
        a->unk8B8 = 0;
        q = &a->weapons;
        q->unk41 = a->unk894;
        func_8012BD80(&a->weapons, a->unk894, (WeaponStat *)&a->unk830);
        a->unk2C = (a->unk830 + a->unk832) >> 1;
        a->unk28 = (rand() & 1 ? -a->unk2C : a->unk2C) >> 2;
        a->unk30 = 0;
    }
    a->unk8B4 = v;
}

void func_800F96EC(UDEC *a)
{
    Weapons *w = &a->weapons;
    s32 kind, roll;
    Weapons *q;
    s8 *ammo;
    s8 *held;

    if (a->unk824[0] == 0)
    {
        if (w->unk33 != 0)
            if (carsOut((U17DC *)D_801C34EC->unk496C) < 3)
                if (func_80123940(D_801C34EC, (Player *)a, 7, &a->unk1E4, &a->unk738->rot) != 0)
                {
                    kind = w->unk41;
                    roll = 1;
                    if (a->unk820 != 0)
                    {
                        if (kind == 1 || kind == 8 || kind == 3)
                        {
                            roll = 0;
                        }
                    }
                    if (roll)
                    {
                        if ((rand() & 5) == 1)
                        {
                            kind = 1;
                        }
                        else if ((rand() & 15) == 1)
                        {
                            kind = 8;
                        }
                        else
                        {
                            kind = 3;
                        }
                    }
                    if (weaponSlot(&a->weapons, kind) == 0)
                    {
                        if (kind == 1 || kind == 8 || kind == 3)
                        {
                            q = &a->weapons;
                            ammo = a->weapons.unk43;
                            held = a->weapons.unk43;
                            if (a->unk820 == 0)
                            {
                                if (ammo[kind] < 3)
                                {
                                    func_8012AF9C(q, kind, 1);
                                }
                                q->unk41 = kind;
                                a->unkB8 = 1;
                                a->unk82D = 1;
                            }
                            else if (held[kind] != 0)
                            {
                                q->unk41 = kind;
                                a->unkB8 = 1;
                                a->unk82D = 1;
                            }
                            if (a->unk82D != 0)
                            {
                                if (a->unk94B != 0)
                                {
                                    if (ABS(a->unk868) < 1024)
                                    {
                                        a->unk82D = 0;
                                    }
                                }
                                else if (D_801C34EC->unk12688 > 5)
                                {
                                    if (ABS(a->unk868) < 1024)
                                    {
                                        if ((rand() & 7) == 1)
                                        {
                                            a->unk82D = 0;
                                        }
                                    }
                                }
                            }
                        }
                    }
                }
    }
}

static inline void weaponsFire(Weapons *w, s32 what) { w->unk42 = what; }
s32 func_800F992C(UDEC *a, s32 *pick)
{
    s32 yaw, pitch;
    s32 n;
    s32 hold = 0;

    if (a->unk93B == 0)
    {
        func_800F9178(a, a->unk58);
    }
    else
    {
        a->unk8B8 += a->unk7D4;
        if (a->unk8B8 > 300)
        {
            a->unk93B = 0;
        }
    }
    if (a->unk934 != 0)
    {
        Weapons *w = &a->weapons;
        s32 done = 0;

        a->unk8D0 = 0;
        if (w->unk33 != 0)
        {
            if (a->unk854->unk8B == 0)
            {
                *pick = func_800FAA90(a);
                if (*pick == -1)
                {
                    done = 1;
                }
                else
                {
                    func_800FAE38((Player *)a, (s32)a->unk854->unk738, &yaw, &pitch, *pick);
                    a->unk93F = weaponSlot(w, a->unk894);
                    if (ABS(yaw) + ABS(pitch) < 227)
                    {
                        if (a->unk10C < 25)
                        {
                            done = 1;
                        }
                        if (a->unk8C4 > a->unk8C8)
                        {
                            done = 1;
                        }
                        else
                        {
                            a->unk8C4++;
                        }
                    }
                    else
                    {
                        *pick = -1;
                    }
                }
                if (ABS(a->unk86C) < a->unk880 * 2)
                {
                    func_800F9108((Player *)a);
                }
            }
            if (func_8012BD30(&a->weapons) <= 0)
            {
                done = 1;
            }
        }
        if (done)
        {
            s32 on = a->unk87 == 0 && a->unk854->unk87 == 0 && a->unk93C == 0 && a->unk854->unk810 > a->unk854->unk814;

            if (on)
            {
                func_800FAE38((Player *)a, (s32)a->unk854->unk738, &yaw, &pitch, 3);
                if (ABS(yaw) + ABS(pitch) < 227)
                {
                    if ((rand() & 15) < a->unk90C)
                    {
                        s32 on;

                        weaponsFire(&a->weapons, 53);
                        a->unkB8 = 1;
                        a->unk93C = 1;
                        a->unk854->unk810 = 0;
                        on = a->unk948 != 0 && a->unk6F != 0 && a->unk78C < a->unk85C * 2;
                        if (on)
                        {
                            a->unk941 = 1;
                            a->unk8EC = 180;
                        }
                    }
                }
            }
            a->unk89C = 0;
        }
    }
    else
    {
        Weapons *w = &a->weapons;
        s32 fire;
        s32 hit;

        if (func_8012BD30(w) <= 0)
        {
            if (D_801C34EC->unk7D8 == 0)
            {
                if (a->unk58 >= 10)
                {
                    a->unk780 = a->unk784;
                }
            }
            else
            {
                func_8012C3BC(w, 2);
            }
            return hold;
        }
        fire = 0;
        {
            s32 on = a->unk78C < a->unk830 || a->unk58 == 10;

            if (on)
            {
                hold = 1;
            }
        }
        if (a->unk58 >= 13)
        {
            if (a->unk78C < a->unk85C)
            {
                s32 on = a->unk6F != 0 && a->unk71 == 0;

                if (on)
                {
                    a->unk822 = 1;
                }
            }
        }
        {
            s32 on = a->unk948 != 0 && a->unk6F != 0 && a->unk850 != 0 && a->unk850->unk87 != 0;

            if (on)
            {
                a->unk941 = 1;
                a->unk8EC = 420;
            }
        }
        yaw = a->unk86C;
        pitch = a->unk870;
        if (ABS(a->unk868) < a->unk87C)
        {
            hit = func_800FAE38((Player *)a, a->unk40, &yaw, &pitch, a->unk894);
        }
        else
        {
            s32 id;

            hit = 0;
            if (a->unk894 == 0)
            {
                if (a->unk937 != 0)
                {
                    id = func_80123940(D_801C34EC, (Player *)a, 14, &a->unk1E4, &a->unk738->rot);
                }
                else
                {
                    id = func_80123940(D_801C34EC, (Player *)a, 13, &a->unk1E4, &a->unk738->rot);
                }
            }
            else
            {
                id = func_80123940(D_801C34EC, (Player *)a, 7, &a->unk1E4, &a->unk738->rot);
            }
            if (id != 0)
            {
                if (func_80124A30(D_801C34EC, id, &n) != 0)
                {
                    Player *o = func_801244FC(D_801C34EC, n);
                    s32 on = o->unk829 != 0 && o->unk7B8 == 2;

                    if (on)
                    {
                        yaw = 0;
                        pitch = 0;
                    }
                }
            }
        }
        {
            s32 off = ABS(yaw) + ABS(pitch);

            if (off < (s16)a->unk834)
            {
                if (a->unk78C < a->unk830 + 800)
                {
                    a->unk8C0 += a->unk7D4;
                    if (a->unk8C0 > a->unk17A || hit == 0 || off < 113)
                    {
                        fire = 1;
                    }
                    else
                    {
                        fire = a->unk94F;
                    }
                }
                else
                {
                    a->unk8C0 = 0;
                }
            }
            else if (a->unk87 == 0)
            {
                Weapons *w = &a->weapons;
                s32 on;

                a->unk8C0 = 0;
                on = w->unk20 > a->unk8AC && w->unk28 > 166;
                if (on)
                {
                    s32 on = a->unk78C < 1600 && (rand() & 127) < a->unk908;

                    if (on)
                    {
                        s32 on = ABS(a->unk86C) >= 1366 && ABS(a->unk868) < 341;

                        if (on)
                        {
                            s32 on = a->unk850 != 0 && a->unk850->unk208.vy > a->unk850->unkC8;

                            if (on)
                            {
                                w->unk42 = 54;
                                a->unkB8 = 1;
                            }
                        }
                    }
                }
            }
        }
        {
            s32 on = a->unk949 != 0 && a->unk87 == 0;

            if (on)
            {
                if (a->unk81 == 0)
                {
                    s32 on = a->unk6F != 0 && ABS(a->unk86C) < 227;

                    if (on)
                    {
                        if (a->unk20C > a->unkCC)
                        {
                            s32 more = 0;
                            s32 range = a->unk20C * 1200 / a->unkD0;
                            s32 on;

                            if (a->unk850 != 0)
                            {
                                if (ABS(a->unk868) < 341)
                                {
                                    more = a->unk850->unk208.vy * 1200 / a->unkD0;
                                }
                                else if (ABS(a->unk868) >= 1650)
                                {
                                    more = -(a->unk850->unk208.vy * 1200) / a->unkD0;
                                }
                            }
                            range += more;
                            on = a->unk78C < range && a->unk78C > range - 400;
                            if (on)
                            {
                                func_80148A00((Player *)a, 1);
                                a->unk81 = 1;
                                a->unk83 = 1;
                                a->unk6F = 0;
                                a->unk85C = 0;
                                func_800F7EA8(a);
                                func_80147A6C(a, 4000);
                                a->unk780 = a->unk784 - 300;
                                a->unk8 = 1;
                                a->unk58 = 2;
                                a->unk34 = &((Car *)a->unk40)->pos;
                                a->unk64 = -1;
                                a->unk8B0 = 0;
                            }
                        }
                    }
                }
                else if (a->unk81 != 0)
                {
                    if (a->weapons.unk24 > a->unk8A8)
                    {
                        s32 on;

                        if (a->weapons.unk28 < 166)
                        {
                            a->weapons.unk28 = 167;
                        }
                        on = ABS(a->unk86C) >= 1707 || ABS(a->unk868) < 512;
                        if (on)
                        {
                            if (a->unk78C > 160 && a->unk78C < 800)
                            {
                                weaponsFire(&a->weapons, 54);
                                a->unkB8 = 1;
                            }
                        }
                    }
                }
            }
        }
        if (a->unk822 != 0)
        {
            if (ABS(yaw) + ABS(pitch) < (s16)a->unk834)
            {
                if (a->unk78C < a->unk830)
                {
                    fire = 1;
                }
            }
            if (a->unk7C0 == 144)
            {
                if (a->unk941 != 0)
                {
                    if ((func_80178A70() & 7) == 1)
                    {
                        fire = 1;
                        a->unk894 = 0;
                        *pick = 0;
                    }
                }
            }
            if (a->unk78C < a->unk832)
            {
                if (ABS(a->unk868) < 682)
                {
                    if (a->unk506 < 600)
                    {
                        a->unk930 = 0;
                    }
                    else
                    {
                        a->unk930 = a->unk936;
                    }
                }
                if (a->unk930 == 0)
                {
                    if (a->unk941 == 0)
                    {
                        a->unk822 = 0;
                    }
                }
            }
        }
        else if (a->unk7A4 < a->unkC8)
        {
            fire = 1;
        }
        else
        {
            s32 on = a->unk8 == 1 && a->unk78C > 2400 && a->unk78C < 3200;

            if (on)
            {
                if ((rand() & 127) < a->unk904)
                {
                    Weapons *w = &a->weapons;
                    s32 on = w->unk20 > a->unk8AC && ABS(a->unk86C) > 1536;

                    if (on)
                    {
                        fire = 1;
                        a->unkBA = 1;
                    }
                }
                else
                {
                    s32 on = a->unk98 == 0 && a->unk97 == 0 && (rand() & 127) < a->unk910;

                    if (on)
                    {
                        if (ABS(a->unk868) < 512)
                        {
                            if (a->unk91 == 0)
                            {
                                a->unk97 = 1;
                                a->unk99 = rand() & 1;
                            }
                        }
                    }
                }
            }
        }
        {
            s32 on = fire == 0 && a->unk7C0 == 16 && a->unk91 != 0 && (s16)a->unk6C4 > 60;

            if (on)
            {
                *pick = func_800FAA90(a);
                if (*pick == -1)
                {
                    if ((rand() & 5) == 1)
                    {
                        *pick = 1;
                    }
                    else
                    {
                        if ((rand() & 15) == 1)
                        {
                            *pick = 8;
                        }
                        else
                        {
                            *pick = 3;
                        }
                    }
                }
            }
        }
        {
            s32 on = (fire == 0 && a->unk94D != 0) || (a->unk850 != 0 && a->unk850->unk82E != 0);

            if (on)
            {
                s32 on;

                if (a->unk8D8 != 0)
                {
                    a->unk8D8 -= a->unk7D4;
                    if (a->unk8D8 < 0)
                    {
                        a->unk8D8 = 0;
                    }
                }
                on = WeaponsLocked(&a->weapons) != 0 && func_800FAD9C(a) != 0 && a->unk87 == 0;
                if (on)
                {
                    if (a->weapons.unk28 >= 334)
                    {
                        s32 on = a->unk788 < 1600 && ABS(a->unk86C) < 341;

                        if (on)
                        {
                            s32 on;

                            weaponsFire(&a->weapons, 52);
                            a->unkB8 = 1;
                            a->unk8D8 = 420;
                            on = a->unk850 != 0 && a->unk850->score > 1000;
                            if (on)
                            {
                                a->unk8D8 <<= 2;
                            }
                        }
                    }
                }
            }
        }
        {
            s32 on = fire != 0 && a->unk850 != 0 && a->unk850->unk8B == 0;

            if (on)
            {
                Weapons *w = &a->weapons;
                s32 on = w->unk33 != 0 && func_800FAD9C(a) != 0;

                if (on)
                {
                    *pick = a->unk894;
                    a->unk93B = 0;
                }
                if (D_801C34EC->unk7D8 == 0)
                {
                    if (a->unk58 != 18)
                    {
                        s32 on = w->unk20 < 10 && a->unk8AC > 120;

                        if (on)
                        {
                            s32 on = a->unk822 != 0 && a->unk930 == 0 && a->unk932 != 0;

                            if (on)
                            {
                                Game *g;

                                func_80147A6C(a, 800);
                                func_80147DD0(a);
                                a->unk822 = 0;
                                g = D_801C34EC;
                                if (g->unk7D4 < 2)
                                {
                                    if (g->unk7D4 == 0)
                                    {
                                        a->unk780 = a->unk784 - 420;
                                        a->unk8 = 1;
                                        a->unk58 = 2;
                                    }
                                    else
                                    {
                                        s32 r = rand() & 3;
                                        s32 less, from;

                                        if (r != 1)
                                        {
                                            return hold;
                                        }
                                        less = rand() & 511;
                                        from = a->unk784 - 300;
                                        a->unk780 = from - less;
                                        a->unk8 = r;
                                        a->unk58 = 2;
                                    }
                                    a->unk8B0 = 0;
                                    a->unk64 = func_800FF828(a->unk44, &a->unk1E4);
                                    a->unk34 = &((Car *)a->unk40)->pos;
                                }
                            }
                        }
                    }
                }
            }
            else if (a->unk87 == 0)
            {
                if ((rand() & 127) < a->unk90C)
                {
                    Weapons *w = &a->weapons;

                    if (w->unk20 > a->unk8A8)
                    {
                        s32 on = ABS(a->unk868) < 1536 && ABS(a->unk86C) < 170;

                        if (on)
                        {
                            s32 on = a->unk78C > 320 && a->unk78C < a->unk85C * 2;

                            if (on)
                            {
                                if (w->unk28 >= 334)
                                {
                                    s32 on;

                                    w->unk42 = 53;
                                    a->unkB8 = 1;
                                    on = a->unk948 != 0 && a->unk6F != 0;
                                    if (on)
                                    {
                                        a->unk941 = 1;
                                        a->unk8EC = 180;
                                    }
                                }
                            }
                        }
                    }
                }
            }
        }
    }
    return hold;
}

s32 func_800FAA90(UDEC *a)
{
    s32 pick = -1;
    Weapons *w = &a->weapons;
    s8 *c = w->unk43;
    s32 best, on;
    s8 m;

    if (a->unk820 == 0)
        if (func_8012BD30(w) < 5)
        {
            func_8012C3BC(w, 2);
        }
    best = c[2] < c[5] ? c[5] : c[2];
    best = best < c[3] ? c[3] : best;
    best = best < c[1] ? c[1] : best;
    if (a->unk78C > 1200)
    {
        best = best < c[7] ? c[7] : best;
        if (a->unk937 == 0)
        {
            best = best < c[0] ? c[0] : best;
        }
    }
    else
    {
        on = a->unk937 != 0 && a->unk78C < 400;
        if (on)
        {
            best = best < c[0] ? c[0] : best;
        }
    }
    if (best != 0)
    {
        if (a->unk78C > 1200)
        {
            on = a->unk937 == 0 && c[0] == best;
            if (on)
            {
                pick = 0;
            }
            else if (c[7] == best)
            {
                pick = 7;
            }
        }
        else
        {
            on = a->unk937 != 0 && a->unk78C < 400;
            if (on)
                if (c[0] == best)
                {
                    pick = 0;
                }
        }
        if (pick == -1)
        {
            if (c[2] == best)
            {
                pick = 2;
            }
            else if (c[5] == best)
            {
                pick = 5;
            }
            else if (c[3] == best)
            {
                pick = 3;
            }
            else if (c[1] == best)
            {
                pick = 1;
            }
        }
    }
    if (pick != -1)
    {
        a->unk93F = weaponSlot(&a->weapons, pick);
    }
    return pick;
}

static inline s32 gameUnkA8(Game *g) { return g->unk127A8 >= 3; }
s32 func_800FAD9C(UDEC *a)
{
    u8 r = 0;

    if (a->unk40 == a->unk858)
    {
        if (gameUnkA8(D_801C34EC))
        {
            s32 on = a->unk58 == 18 || ABS(a->unk86C) > 1024;

            if (on)
            {
                r = 1;
            }
        }
        else if (a->unk931 != 0)
        {
            r = 1;
        }
    }
    else
    {
        r = 1;
    }
    return r;
}

/* how far a player's shot at something is from where it points, in both angles */

/* how far a player's shot at something is from where it points, in both angles */
s32 func_800FAE38(Player *p, s32 b, s32 *yaw, s32 *pitch, s32 kind)
{
    Vec3 to, d;
    VECTOR ang;
    s32 r = 0;

    if (WeaponsLocked(&p->weapons) != 0)
    {
        func_801241AC(&p->unk1E4, func_801258F4(kind), (Car *)b, &to);
        func_80125050(&p->unk1E4, &to, &d);
        func_80125130((VECTOR *)&d, &ang);
        *yaw = ang.vz - p->unk738->rot.vz;
        mathBoundAngle(yaw);
        *yaw = __builtin_abs(*yaw);
        *pitch = ang.vx - p->unk738->rot.vx;
        mathBoundAngle(pitch);
        *pitch = __builtin_abs(*pitch);
    }
    else
    {
        r = 1;
    }
    return r;
}

u8 func_800FAF70(UDEC *a)
{
    u8 r;

    if (a->unk934 != 0)
    {
        r = 1;
        func_800FCA44(a);
        a->unk38 = a->unk34;
    }
    else if (a->unk946 != 0)
    {
        if (a->unk21C > 0)
        {
            a->unkAF = 1;
        }
        else
        {
            a->unkAE = 1;
        }
        a->unkA9 = 1;
        a->unkAA = 1;
        a->unkAC = 1;
        if (a->unk874 >= 6600 || a->unk8D != 0)
        {
            s32 d = a->unk1F8 - a->step.yaw;

            mathBoundAngle(&d);
            if (ABS(d) < 512)
            {
                a->unk946 = 0;
            }
        }
        r = 1;
    }
    else if (func_800FB0A0(a) != 0)
    {
        r = 1;
    }
    else
    {
        r = func_800FB234(a);
    }
    return r;
}

static inline s32 weaponLeft(Weapons *w, s32 i)
{
    return w->unk43[i] > 0;
}

static inline s32 udecArmed(UDEC *a)
{
    return a->unk894 != -1 && weaponLeft(&a->weapons, a->unk894);
}

static inline s32 udecHunting(UDEC *a)
{
    return a->unk8 == 3 && a->unk58 >= 13;
}

static inline s32 udecInRange(UDEC *a)
{
    return a->unk78C < a->unk830 && a->unk78C > a->unk832;
}

static inline s32 weaponReady(Weapons *w, UDEC *a)
{
    return w->unk33 != 0 && func_800FAD9C(a) != 0;
}

s32 func_800FB0A0(UDEC *a)
{
    s32 r = 0;
    s32 ang;

    if (a->unk822 == 0)
    {
        if (udecArmed(a))
        {
            if (udecHunting(a))
            {
                if (udecInRange(a))
                {
                    if (ABS(a->unk868) < 512)
                    {
                        if (weaponReady(&a->weapons, a))
                        {
                            Player *p = func_801244FC(D_801C34EC, a->unk884);

                            if (p->unk542 == 0)
                            {
                                if (p->unk7A4 < p->unkC8)
                                {
                                    r = 1;
                                    a->unkAD = r;
                                    a->unkAA = 0;
                                    a->unkAC = 0;
                                    ang = a->unk86C + a->unk1F8;
                                    mathBoundAngle(&ang);
                                    func_80144FF8(a, ang);
                                }
                            }
                        }
                    }
                }
            }
        }
    }
    return r;
}

#ifdef NON_MATCHING
static inline s32 anyoneHigh4(Game *g)
{
    s32 high = 0;
    s32 i = 0;
    s32 n = g->unk12728;

    while (1)
    {
        if (!(i < n))
        {
            break;
        }
        if (GamePlayer(g, i)->unk1E4.vz > 8000)
        {
            high = 1;
            break;
        }
        i++;
    }
    return high;
}
s32 func_800FB234(UDEC *a)
{
    s32 done;
    s32 d, v;

    if (a->unk933 != 0)
    {
        a->unk933 = 0;
        a->unk8D = 0;
        a->unk533 = 0;
        func_800FFB58(UdecFollower(a), -1);
        a->unk68 = 0;
        func_80147DD0(a);
        if (a->unk73 != 0)
        {
            v = timerGetFrameTicks() * 975 / 1000;
            a->unk760 = v << 6;
            a->unk764 = (a->unk760 << 6) / a->unkD0;
        }
    }
    if (func_80147B88(a) != 0)
    {
        done = 0;
    }
    else
    {
        func_80144FF8(a, a->step.yaw);
        done = 1;
        if (a->unk6B != 0)
        {
            d = a->unk1F8 - a->step.yaw;
            mathBoundAngle(&d);
            if (ABS(d) >= 342)
            {
                a->unk84 = 1;
            }
        }
    }
    if (a->unk822 != 0)
    {
        a->unkAD = 0;
        done = 0;
        a->unk38 = a->unk34;
    }
    else if (a->unk20C > a->unk760)
    {
        a->unkAD = 1;
    }
    else if (a->unk20C < a->unk760 >> 1)
    {
        a->unkAA = 1;
    }
    if (!done)
    {
        a->unk930 = a->unk936;
        a->unk77C = 420;
        a->unk874 = 0;
        func_80147DD0(a);
        a->unk82C = 0;
        if (D_801C34EC->unk12688 == 3)
        {
            s32 post = 0;

            if (a->unk5C == 119)
            {
                post = 1;
            }
            else if (a->unk5C == 125)
            {
                post = 1;
            }
            if (post)
            {
                a->unk82C = 1;
            }
            else if (a->unk5C == 123 || a->unk5C == 124)
            {
                if (!anyoneHigh4(D_801C34EC))
                {
                    func_80147778((Player *)a);
                    a->unkA1 = 0;
                    a->unk1E4.vx = 1023 - (rand() & 2047);
                    a->unk1E4.vy = 1023 - (rand() & 2047);
                    a->unk1E4.vz = 1600;
                    if (a->unkF4 != 0)
                    {
                        a->unkF4 = 100;
                        func_80144150((Player *)a);
                    }
                    func_80147A6C(a, 2400);
                    func_80147DD0(a);
                    a->unk82C = 0;
                }
            }
        }
    }
    return done;
}
#else
INCLUDE_ASM("asm/main/nonmatchings/game_a", func_800FB234);
#endif

static inline s32 udecBusy(UDEC *a)
{
    return a->unk821 != 0 || a->unk822 != 0 || a->unk824[0] != 0 || a->unk824[1] != 0 || a->unk824[3] != 0 || a->unk824[2] != 0 || a->unk82C != 0 || a->unk824[4];
}
u8 func_800FB590(UDEC *a)
{
    VECTOR ang;
    Vec3 d;
    Vec3 side;
    s32 yaw;
    s32 there = 0;
    u8 moving = 1;
    s32 near_, dist, goal, slow, go, i, sum, speed, over, from, to;

    if (a->unk58 == 16)
    {
        if (a->unk788 < 1600)
        {
            a->unk8 = 1;
            a->unk58 = 2;
            a->unk780 = 0;
            a->unk8B0 = 0;
            a->unk34 = &((Car *)a->unk40)->pos;
            a->unk64 = -1;
        }
    }
    near_ = a->unk75C * a->unk7A4 / a->unkD0;
    if (a->unk7A4 < a->unkD0)
    {
        near_ = near_ * a->unk7A4 / a->unkD0;
    }
    if (near_ < 160)
    {
        near_ = 160;
    }
    if (a->unk941 != 0)
    {
        s32 on;

        if (a->unk71 == 0)
        {
            if (a->unk6F != 0)
            {
                a->unk822 = 1;
                a->unk930 = 1;
            }
        }
        a->unk8EC -= a->unk7D4;
        on = a->unk8EC < 0 || a->unk822 != 0;
        if (on)
        {
            a->unk8EC = 0;
            a->unk941 = 0;
        }
    }
    s32 far_ = func_801250C8(a->unk34, &a->unk1E4);
    if (udecBusy(a))
    {
        a->unk6D = 0;
        near_ = a->step.dist;
        a->unk38 = a->unk34;
    }
    else if (a->unk58 >= 7 && a->unk58 <= 9)
    {
        if ((from = func_800FF594(a->unk44, &a->unk72C)) == (to = func_800FF594(a->unk44, &a->unk1E4)))
        {
            s32 on = far_ < a->step.dist && a->unk6F != 0;

            if (on)
            {
                func_801250FC(&a->unk1E4, a->unk34, &ang);
                a->step.yaw = ang.vz;
                a->step.pitch = ang.vx;
                a->step.dist = far_;
                a->unk6D = 0;
                near_ = a->step.dist;
                a->unk38 = a->unk34;
                there = 1;
                if (a->unk829 != 0)
                {
                    if (a->unk69 == 0)
                    {
                        func_800FC8A4(a);
                    }
                }
                else
                {
                    if (a->unk58 == 7)
                    {
                        if (func_8012E738(a->unk34) == 0)
                        {
                            func_800F810C(a);
                        }
                    }
                    else if (a->unk58 == 9)
                    {
                        if (func_8012E738(a->unk34) == 0)
                        {
                            func_800F81F8(a);
                            a->unk58 = 0;
                        }
                    }
                    else if (a->unk58 == 8)
                    {
                        if (a->unk829 == 0)
                        {
                            func_800F82AC(a);
                        }
                    }
                    a->unk58 = 0;
                }
            }
        }
    }
    dist = a->step.dist * 2;
    if (a->step.dist < near_)
    {
        if (a->unk68 == 0)
        {
            func_800FFB58(a != 0 ? (UDEC2 *)&a->unk4 : 0, -1);
            func_80147DD0(a);
            a->unkAA = 1;
        }
        else
        {
            s32 on = a->unk71 != 0 && a->unk87 == 0;

            if (on)
            {
                s32 on = a->unk6D != 0 || a->step.dist < 160 || a->unk1E4.vz < a->unk4C;

                if (on)
                {
                    GamePathPt *p = &a->unk44->pts[a->unk5E];
                    GamePathPt *q = &a->unk44->pts[a->unk60];
                    s32 on = a->unk71 == 2 || (u8)p->node != (u8)q->node;

                    if (on)
                    {
                        func_80148A00((Player *)a, 1);
                        moving = 0;
                        a->unk81 = 1;
                        a->unk77C = 300;
                    }
                    else
                    {
                        moving = 0;
                        a->unk77C = 300;
                    }
                }
            }
            else
            {
                moving = 0;
                a->unk77C = 300;
            }
        }
    }
    else if (a->unk6D == 0)
    {
        if (there)
        {
            dist = a->step.dist * 2;
            goal = a->unkD0;
        }
        else if (a->unk824[0] != 0)
        {
            if (a->unk58 != 11)
            {
                func_800F7E84(a);
            }
            dist = a->unk790;
            goal = a->unkD0 - (a->unkD0 >> 2);
        }
        else if (a->unk824[1] != 0)
        {
            if (a->unk58 != 12)
            {
                func_800F7E84(a);
            }
            dist = a->unk794;
            goal = 0;
        }
        else if (a->unk824[2] != 0)
        {
            if (a->unk58 != 8)
            {
                func_800F7E84(a);
            }
            dist = a->unk798;
            goal = 0;
        }
        else if (a->unk824[3] != 0)
        {
            if (a->unk58 != 10)
            {
                func_800F7E84(a);
            }
            dist = a->unk79C;
            goal = 0;
        }
        else if (a->unk824[4] != 0)
        {
            if (a->unk58 != 1)
            {
                func_800F7E84(a);
            }
            dist = a->unk7A0;
            goal = 0;
        }
        else if (a->unk82C != 0)
        {
            if (a->unk8D != 0)
            {
                func_80147A6C(a, 2400);
                func_80147DD0(a);
                a->unk82C = 0;
            }
            else if (a->unk788 < 1600)
            {
                a->unk86 = 0;
            }
            dist = a->step.dist;
            goal = 0;
        }
        else
        {
            s32 on = a->unk948 != 0 && a->unk6F != 0 && a->unk78C < 2000 && a->unk58 > 16;

            if (on)
            {
                s32 on;

                goal = 0;
                dist = a->unk78C >> 1;
                if (a->unk78C < 1200)
                {
                    dist = 240;
                }
                on = a->unk81 == 0 && a->unk87 == 0;
                if (on)
                {
                    if (ABS(a->unk86C) < 79)
                    {
                        s32 on;

                        if (a->unk78C < 560)
                        {
                            func_80148A00((Player *)a, 1);
                            moving = 0;
                            a->unk81 = 1;
                            a->unk77C = 300;
                        }
                        on = a->unk850 != 0 && a->unk850->unk87 == 0;
                        if (on)
                        {
                            Weapons *w = &a->weapons;

                            if (w->unk20 > a->unk8A8)
                            {
                                if (w->unk28 >= 334)
                                {
                                    w->unk42 = 53;
                                    a->unkB8 = 1;
                                }
                            }
                        }
                    }
                }
            }
            else if (a->unk822 != 0)
            {
                s32 on;

                if (a->unk58 < 13)
                {
                    a->unk822 = 0;
                }
                if (a->unk930 != 0)
                {
                    dist = a->unk78C;
                    goal = a->unkD0;
                }
                else if (a->unk941 != 0)
                {
                    dist = a->unk78C - a->unk860;
                    goal = 0;
                }
                else
                {
                    dist = a->unk78C - a->unk860;
                    goal = a->unkD0 * 2;
                }
                on = a->unk78C > a->unk85C || a->unk6F == 0;
                if (on)
                {
                    s32 on;

                    from = func_800FF594(a->unk44, &a->unk1E4);
                    to = func_800FF594(a->unk44, a->unk34);
                    on = a->unk78C > a->unk85C * 2 || (from != to && ((Rec84 *)a->unk44->nodes[from])->unk14[to] != -1);
                    if (on)
                    {
                        func_80147A6C(a, 2400);
                        func_80147DD0(a);
                        func_800F7EA8(a);
                    }
                }
            }
            else
            {
                if (a->unk69 == 0)
                {
                    func_800FC8A4(a);
                }
                if (a->unk821 != 0)
                {
                    dist = 8000;
                    goal = a->unkD0;
                }
                else
                {
                    dist = a->step.dist - near_;
                    goal = a->unk760;
                }
            }
        }
        slow = 0;
        go = 0;
        if (goal == 0 && dist < 40)
        {
            slow = 1;
        }
        else if (a->unk20C < goal)
        {
            go = 1;
        }
        else
        {
            speed = goal;
            sum = 0;
            over = 0;
            for (i = 0; i < 100; i++)
            {
                speed += a->unkEC;
                sum += speed >> 6;
                if (speed > a->unk20C * 2)
                {
                    over = 1;
                }
                if (speed > a->unk20C + (a->unkD0 >> 1))
                {
                    go = 1;
                    break;
                }
                if (speed > a->unk20C * 2)
                {
                    go = 1;
                    break;
                }
                if (sum > dist)
                {
                    if (over == 0)
                    {
                        slow = 1;
                    }
                    break;
                }
                if (i >= 99)
                {
                    go = 1;
                    break;
                }
            }
        }
        {
            s32 on = a->unk81 != 0 && a->unk83 != 0;

            if (on)
            {
                a->unkAC = 1;
            }
            else if (go)
            {
                if (func_800FC7C8(a) == 0)
                {
                    a->unkAA = 1;
                }
                if (a->unk938 != 0)
                {
                    a->unkAC = 1;
                }
                if (a->unkAC != 0)
                {
                    if (ABS(a->unk21C) > a->unkE0 >> 1)
                    {
                        a->unkAC = 0;
                    }
                }
            }
            else if (slow)
            {
                if (a->unk68 == 0)
                {
                    func_800FFB58(a != 0 ? (UDEC2 *)&a->unk4 : 0, -1);
                    func_80147DD0(a);
                }
                else if (a->unk822 == 0)
                {
                    a->unkAD = 1;
                }
            }
        }
    }
    else if (a->unk822 == 0)
    {
        a->unkAD = 1;
    }
    if (a->unk8 == 1)
    {
        if (a->unkAA != 0)
        {
            if (a->unk78C < 4000)
            {
                if (a->unk938 != 0)
                {
                    a->unkAC = 1;
                }
            }
        }
    }
    if (a->unk82C != 0)
    {
        s32 on = a->unk5C != 119 && a->unk5C != 125;

        if (on)
        {
            a->unk82C = 0;
        }
    }
    if (a->unk821 != 0)
    {
        if (a->unk506 < 180)
        {
            a->unk821 = 0;
        }
        func_80125050(&a->unk1E4, &a->unk72C, &d);
        yaw = ratan2(d.vx, d.vy);
    }
    else if (a->unk824[1] != 0)
    {
        if (dist < 40)
        {
            yaw = a->unk81C;
        }
        else
        {
            func_80125050(&a->unk1E4, a->unk34, &d);
            yaw = ratan2(d.vx, d.vy);
        }
    }
    else if (a->unk824[2] != 0)
    {
        if (dist < 40)
        {
            yaw = a->unk1F8;
        }
        else
        {
            func_80125050(&a->unk1E4, a->unk34, &d);
            yaw = ratan2(d.vx, d.vy);
        }
    }
    else if (a->unk824[4] != 0)
    {
        if (dist < 40)
        {
            yaw = a->unk86C + a->unk1F8;
            a->unk77C = 420;
            a->unk874 = 0;
            a->unk780 = a->unk784 - 300;
            if (a->unk78C < 2400)
            {
                UDEC2 *u;

                a->unk8 = 3;
                a->unk58 = 18;
                a->unk34 = &((Car *)a->unk40)->pos;
                u = a != 0 ? (UDEC2 *)&a->unk4 : 0;
                u->unk6C = 1;
                func_800F7EA8(a);
                yaw = (s16)a->unk24;
                func_800FF9C8(a != 0 ? (UDEC2 *)&a->unk4 : 0);
            }
            else if (a->unk78C < 4000)
            {
                s32 at = func_800FF594(a->unk44, &a->unk1E4);

                if (func_80100228(a != 0 ? (UDEC2 *)&a->unk4 : 0, &((Car *)a->unk40)->pos, a->unk5C, at) != a->unk60)
                {
                    func_800FFB58(a != 0 ? (UDEC2 *)&a->unk4 : 0, a->unk60);
                    func_800FF164(a->unk44, a->unk5C, a->unk60, (PathDir *)&a->step);
                }
                yaw = (s16)a->unk24;
            }
        }
        else
        {
            func_80125050(&a->unk1E4, a->unk34, &d);
            yaw = ratan2(d.vx, d.vy);
        }
    }
    else if (a->unk82C != 0)
    {
        if (dist < 40)
        {
            yaw = a->unk1F8;
        }
        else
        {
            yaw = a->step.yaw;
        }
    }
    else if (a->unk824[3] != 0)
    {
        s32 on = D_801C34EC->unk123F8 != 0 && D_801C34EC->unk12408 == (U210 *)a;

        if (on)
        {
            yaw = a->unk1F8;
            a->unk21C = 0;
            a->unkAA = 0;
            a->unkAD = 1;
        }
        else
        {
            func_80125050(&a->unk1E4, a->unk34, &d);
            yaw = ratan2(d.vx, d.vy);
            if (a->unkAA == 0)
            {
                if (a->unk7A4 >> 6 < 2)
                {
                    a->unkAA = 1;
                    a->unkAD = 0;
                }
            }
        }
    }
    else if (a->unk824[0] != 0)
    {
        func_80125050(&a->unk1E4, a->unk34, &d);
        yaw = ratan2(d.vx, d.vy);
    }
    else if (a->unk822 != 0)
    {
        s32 on = a->unk930 != 0 && (a->unk7C0 == 80 || a->unk508 > 300);

        if (on)
        {
            yaw = a->unk86C + a->unk1F8;
        }
        else if (a->unk823 != 0)
        {
            if (func_800FB0A0(a) != 0)
            {
                moving = 0;
            }
            else
            {
                s32 on;

                if (a->unk868 > 0)
                {
                    side.vx = 800;
                }
                else
                {
                    side.vx = -800;
                }
                side.vy = 1600;
                side.vz = 0;
                mathMulTransVec(&((Car *)a->unk40)->mat, (VECTOR *)&side, (VECTOR *)&d);
                func_80124FC8(&d, &((Car *)a->unk40)->pos, &side);
                func_80125050(&a->unk1E4, &side, &d);
                yaw = ratan2(d.vx, d.vy);
                on = func_801250C8(&d, 0) < 160 || a->unk78C > 960 || a->unk508 > 420;
                if (on)
                {
                    a->unk823 = 0;
                }
            }
        }
        else
        {
            s32 on;

            yaw = a->unk86C + a->unk1F8;
            if (ABS(a->unk86C) > 682)
            {
                a->unk84 = 1;
            }
            on = a->unk950 == 0 && a->unk508 < 60 && a->unk78C < 400;
            if (on)
            {
                a->unk823 = 1;
            }
            if (a->unk78C < 1200)
            {
                s32 turn = 568 - a->unk78C * 568 / 1200;

                if (a->unk868 < 0)
                {
                    turn = -turn;
                }
                yaw += turn;
            }
        }
    }
    else
    {
        yaw = a->step.yaw;
    }
    mathBoundAngle(&yaw);
    func_80144FF8(a, yaw);
    if (moving == 0 || a->unk934 != 0)
    {
        moving = 0;
        a->unk874 = 0;
        a->unk933 = 1;
    }
    return moving;
}

s32 func_800FC7C8(UDEC *a)
{
    s32 r = 0;

    if (a->unk8 == 3 && a->unk58 > 12)
    {
        if (a->unk78C < 4000)
        {
            if (a->unk940 != 0 && a->unkD0 >> 1 < a->unk7A4)
            {
                Player *p = func_801244FC(D_801C34EC, a->unk884);

                if (p->unk542 == 0)
                {
                    if (p->unk7A4 < a->unk7A4 >> 1)
                    {
                        r = 1;
                    }
                }
            }
        }
    }
    return r;
}

void func_800FC8A4(UDEC *a)
{
    Vec3 v;
    s32 ang, ok, node;

    a->unk821 = 0;
    if (func_8012BD30(&a->weapons) < 12)
    {
        if (a->unk58 != 10)
        {
            if (a->unk506 > 900)
            {
                if (a->unk7AC < 2800)
                {
                    if (a->unk58 == 8)
                    {
                        Vec3 *q = func_801297D4(D_801C34EC, &a->unk1E4, 3000, &a->unk8E0);

                        if (q != 0)
                        {
                            ok = 1;
                            a->unk34 = q;
                            func_801253C8(&a->unk72C, a->unk34);
                        }
                        else
                        {
                            a->unk58 = 0;
                            ok = 0;
                        }
                    }
                    else
                    {
                        ok = func_8012E544(&a->unk1E4, &a->unk72C, 0, 0);
                    }
                    if (ok)
                    {
                        func_80125050(&a->unk1E4, &a->unk72C, &v);
                        if (func_801250C8(&v, 0) < a->step.dist)
                        {
                            ang = a->unk1F8 - ratan2(v.vx, v.vy);
                            mathBoundAngle(&ang);
                            if (ABS(ang) < 341)
                            {
                                node = func_800FF594(a->unk44, &a->unk1E4);
                                if (func_800FF594(a->unk44, &a->unk72C) == node)
                                {
                                    a->unk821 = 1;
                                }
                            }
                        }
                    }
                }
            }
        }
    }
    a->unk69 = 1;
}

void func_800FCA44(UDEC *a)
{
    Vec3 *pos = &a->unk1E4;

    if (func_801250C8(&a->unk854->unk738->pos, pos) < 1600)
    {
        a->unkAD = 1;
    }
    else
    {
        s32 from = func_800FF594(a->unk44, pos);
        s32 to = func_800FF594(a->unk44, &a->unk854->unk738->pos);

        if (from == to)
        {
            a->unkAA = 1;
        }
        else
        {
            Rec84 *r = (Rec84 *)a->unk44->nodes[from];
            s32 n = r->unk14[to];
            s32 m = r->unk4E[to];

            if (n < 0 || m < 0)
            {
                a->unkAA = 1;
            }
        }
    }
    func_80144EE8((Player *)a, (s32)a->unk854->unk738, 50 * ((s16)timerGetFrameTicks() * 195) / 1000, 0x800);
    if (a->unk7C0 == 0x90)
    {
        s32 idle = a->unk90 == 0 && a->unk87 == 0;

        if (idle && (rand() & 0x3F) == 42)
        {
            func_80148A00((Player *)a, 1);
            a->unk81 = 1;
        }
    }
    a->unk89C -= a->unk7D4;
    if (a->unk89C <= 0)
    {
        a->unk934 = 0;
        func_80147A6C(a, 0x960);
        func_80147DD0(a);
        if (D_801C34EC->unk7D8 == 0)
        {
            a->unk780 = a->unk784;
        }
        if (a->unk94E != 0)
        {
            a->unk946 = 1;
            a->unk874 = 0;
            a->unk8D = 1;
        }
    }
    else if (a->unk89C < 120)
    {
        a->unkAA = 1;
    }
}

void func_800FCC68(UDEC *p, Vec3 *a1, s32 damage, s32 cause)
{
    s32 slot;
    Player *att;
    s32 flee;
    s32 f;
    s32 f2;
    s32 f3;
    s32 f4;
    s32 f5;
    s32 d;
    s32 v;
    Weapons *w;
    Vec3 *r;
    Vec3 *c;
    Focus *hit;
    Game *g;
    GamePathPt *e;

    flee = 0;
    if (p->unk7C0 == 0xD0 && D_801C3724 == 0)
    {
        return;
    }
    hit = &D_801C34EC->focus;
    if (func_80124A94(D_801C34EC, hit->unk18, &slot))
    {
        att = func_801244FC(D_801C34EC, slot);
        if (att->unk7B8 == 1)
        {
            v = p->unk868;
            if (v < 0)
            {
                v = -v;
            }
            if (v < 853)
            {
                p->unk928 += damage;
            }
            if (func_801250C8(&p->unk1E4, &att->unk1E4) < 4000)
            {
                if (p->unk10C - damage < 15)
                {
                    flee = 1;
                }
                else if (p->unk956 < p->unk928)
                {
                    flee = 1;
                }
                else
                {
                    if (p->unk934 == 0 && func_8012BD30(&p->weapons) >= 2)
                    {
                        p->unk8C8 = D_801C34EC->unk12688 >> 2;
                        d = 0;
                        if (att->unk208.vy < att->unkC8 && p->unk58 != 11 && p->unk58 != 12)
                        {
                            d = p->unk94C != 0 || (rand() & 7) == 1;
                        }
                        if (d)
                        {
                            p->unk934 = 1;
                            p->unk93C = 0;
                            g = D_801C34EC;
                            p->unk854 = att;
                            p->unk89C = 420;
                            p->unk8C4 = 0;
                            p->unk8C8 += g->unk7D4 * 2;
                            p->unk8CC = 0;
                        }
                    }
                }
            }
        }
        else if (p->unk829 == 0)
        {
            damage = 0;
        }
        else
        {
            damage >>= 1;
            if (p->unk10C - damage <= 0)
            {
                damage = 0;
            }
        }
        if (p->unk7C0 == 0x90)
        {
            f3 = 0;
            if (p->unk90 == 0)
            {
                f3 = p->unk87 == 0;
            }
            if (f3 && (rand() & 15) == 7)
            {
                v = p->unk5C;
                e = &p->unk44->pts[v];
                if (e->unk1C >= 2)
                {
                    func_80148A00((Player *)p, 1);
                    p->unk81 = 1;
                }
            }
        }
    }
    func_8014662C((Player *)p, a1, damage, cause);
    if (flee && p->unk10C > 0 && rand() & 1)
    {
        p->unk8 = 1;
        p->unk8B0 = 0;
        p->unk64 = func_800FF828(p->unk44, &p->unk1E4);
        p->unk34 = (Vec3 *)(p->unk40 + 0x1C);
        p->unk58 = 2;
        func_800F7F9C(p);
        f5 = 0;
        if (p->unk87 == 0)
        {
            v = *(s16 *)((u8 *)p + 380);
            f5 = v < p->unk920;
        }
        if (f5)
        {
            d = 0;
            if (p->unk82A != 0)
            {
                d = 1;
            }
            else if ((rand() & 0x40) < D_801C372C)
            {
                d = 1;
            }
            w = &p->weapons;
            if (d && w->unk28 >= 334)
            {
                w->unk42 = 51;
                w->unk35 = 0;
                w->unk36 = 0;
                p->weapons.unk37 = 1;
                w->unk38 = 0;
                func_8012A5F0(w);
            }
        }
    }
    else
    {
        p->unk918 += damage;
        if (p->unk918 > p->unk91C)
        {
            p->unk780 = 0;
            p->unk8B0 = 0;
            if (p->score > 3000)
            {
                if (p->unk58 != 8)
                {
                    r = func_801297D4(D_801C34EC, &p->unk1E4, 3000, &p->unk8E0);
                    if (r)
                    {
                        p->unk34 = r;
                        p->unk8 = 3;
                        p->unk58 = 8;
                    }
                }
            }
            else
            {
                c = &p->unk72C;
                if (func_8012E544(&p->unk1E4, c, 1, 1))
                {
                    p->unk8 = 3;
                    p->unk58 = 9;
                    p->unk34 = c;
                }
            }
        }
    }
}

void func_800FD138(UDEC *a)
{
    s32 d;

    if (a->unk85 == 0)
    {
        d = a->unk1F8 - a->unk234;
        mathBoundAngle(&d);
        a->unk874 += __builtin_abs(d);
    }
    else if (a->unk533 > 5)
    {
        func_80147A6C(a, -800);
        a->unk6E = 1;
        a->unk874 = 0;
        a->unk533 = 0;
    }
    if (a->unk874 > 4096 && a->unk946 == 0)
    {
        a->unk77C = 420;
        func_80147A6C(a, 800);
        a->unk6E = 1;
        a->unk874 = 0;
    }
    a->unk77C -= a->unk7D4;
    if (a->unk77C < 0)
    {
        if (a->unk8D != 0)
        {
            func_80147A6C(a, 800);
        }
        else
        {
            func_80147A6C(a, 2400);
        }
        a->unk68 = 1;
        a->unk77C = 420;
    }
}

void func_800FD278(UDEC *p, s32 v)
{
    if (v)
    {
        p->unk941 = 1;
    }
    else
    {
        p->unk941 = 0;
    }
    p->unk8EC = v;
}

void func_800FD29C(UDEC *a)
{
    s32 c;

    a->unkAD = 1;
    c = a->unk3C->unkA;
    if (D_801C3720 == 0)
    {
        if (c == 0)
        {
            func_8010B62C(&D_801C34EC->unk6220, 104, 0);
        }
        c += 10;
        if (c > 240)
        {
            D_801C3720++;
        }
    }
    else if (D_801C3720 == 1)
    {
        c -= 10;
        if (c < 50)
        {
            D_801C3720 = 2;
        }
    }
    else if (D_801C3720 == 2)
    {
        c += 10;
        if (c > 240)
        {
            D_801C3720 = 3;
        }
    }
    else if (D_801C3720 == 3)
    {
        c -= 10;
        if (c < 50)
        {
            D_801C3720 = 4;
        }
    }
    else if (D_801C3720 == 4)
    {
        c += 10;
        if (c > 240)
        {
            D_801C3720 = 5;
        }
    }
    else if (D_801C3720 == 5)
    {
        c -= 10;
        if (c < 128)
        {
            D_801C3720 = 6;
        }
    }
    else
    {
        a->unk19E = 1;
        D_801C3724 = 1;
        c = 128;
        func_80147778((Player *)a);
        a->unk8 = 3;
        a->unk58 = 18;
        func_800F5E1C(a, ((Player *)func_80122E88(D_801C34EC))->unk738);
        a->unk780 = 0;
    }
    a->unk3C->unk8 = a->unk3C->unk9 = a->unk3C->unkA = c;
}

s32 func_800FD454(UDEC *p)
{
    s32 i = func_800FF594(p->unk44, &p->unk1E4);

    return i == func_800FF594(p->unk44, p->unk34);
}

s32 func_800FD498(UDEC *a)
{
    s32 on = 0;
    s32 n = func_800FF594(a->unk44, (Vec3 *)&a->unk1E4);

    switch (D_801C34EC->unk12688)
    {
    case 0:
        if (n < 10)
        {
            on = 1;
        }
        break;
    case 1:
        if (n == 11 || (n >= 5 && n < 9))
        {
            on = 1;
        }
        break;
    case 2:
        if (n < 8)
        {
            on = 1;
        }
        break;
    case 5:
        if (n < 4)
        {
            on = 1;
        }
        break;
    case 6:
        if (n == 8)
        {
            on = 1;
        }
        break;
    case 7:
        if (n < 4 || n == 5)
        {
            on = 1;
        }
        break;
    case 8:
        if (n < 2)
        {
            on = 1;
        }
        break;
    case 9:
        if (n < 2 || (n >= 4 && n < 8))
        {
            on = 1;
        }
        break;
    case 3:
    case 4:
    case 11:
        break;
    case 10:
        if (n < 3)
        {
            on = 1;
        }
        break;
    }
    return on;
}

void func_800FD594(void)
{
    s32 i = 0;

    while (1)
    {
        s32 j;

        if (!(i < 18))
        {
            break;
        }
        for (j = 0; j < 2; j++)
        {
            D_801C3918[i][j] = 0;
            D_801C39A8[i].strips[0][j] = 0;
            D_801C39A8[i].strips[1][j] = 0;
            D_801C39A8[i].strips[2][j] = 0;
            D_801C39A8[i].strips[3][j] = 0;
            D_801C3BE8[i][j] = 0;
            D_801C3C78[i][j] = 0;
            D_801C3D08[i][j] = 0;
            D_801C3D98[i][j] = 0;
            D_801C3E28[i][j] = 0;
            D_801C3EB8[i][j] = 0;
            D_801C3F08[i][j] = 0;
        }
        i++;
    }
    D_801C3F98[0][0] = 0;
    D_801C3758[0] = 0;
    D_801C3758[1] = 0;
    D_801C3F98[0][1] = 0;
    D_801C3F98[1][0] = 0;
    D_801C3F98[1][1] = 0;
    D_801C3768[0] = 0;
    D_801C3770[1] = 0;
    D_801C3760[0] = 0;
    D_801C3760[1] = 0;
    func_8013EEFC();
}

static inline U17DC *gameTraps(Game *g) { return (U17DC *)g->unk496C; }
void func_800FD6E0(s32 a, Obj *b, s32 c)
{
    s32 kind;
    s32 n;
    s32 i;

    kind = a & 0xF;
    n = a >> 4;
    if (a == 0xD5)
    {
        D_801C3730[c] = (Car *)b;
        D_801C3740[c] = 0;
        D_801C3748[c] = 0;
    }
    else if (a == 0xDC)
    {
        D_801C3738[c] = (Car *)b;
        D_801C3750[c] = 0;
    }
    else if (kind == 1)
    {
        D_801C3918[n][c] = (U2 *)b;
        if (a == 0xE1)
        {
            *(u16 *)b &= 0xF;
        }
    }
    else if (kind == 2)
    {
        kind = ((U2 *)b)->unk2;
        if (a == 0xE2 && b->hdr.f.unk2 == 1)
        {
            D_801C3758[c] = b;
        }
        if (a == 0x42)
        {
            D_801C39A8[n].strips[0][c] = (TexStrip *)b;
        }
        else if (kind)
        {
            kind--;
            D_801C39A8[n].strips[kind][c] = (TexStrip *)b;
        }
    }
    else if (kind == 3)
    {
        func_8013EF98(n, b, c);
    }
    else if (kind == 4)
    {
        if (a == 0xE4)
        {
            D_801C3F98[b->hdr.f.unk2][c] = (s32)b;
        }
        else
        {
            func_801339B8(n, b, c);
        }
    }
    else if (kind == 6)
    {
        D_801C3BE8[n][c] = b;
        b->hdr.f.level = 0;
        switch (((U2 *)b)->unk2)
        {
        case 0:
            b->unk18 = ((Obj **)gameTraps(D_801C34EC))[1];
            break;
        case 1:
            b->unk18 = ((Obj **)gameTraps(D_801C34EC))[2];
            break;
        default:
            b->unk18 = ((Obj **)gameTraps(D_801C34EC))[3];
            break;
        }
    }
    else if (kind == 7)
    {
        if (a == 0xE7 && b->hdr.f.unk2 == 1)
        {
            D_801C3760[c] = (U2 *)b;
        }
        else
        {
            D_801C3C78[n][c] = (U2 *)b;
        }
        func_800FDCE0(b);
    }
    else if (kind == 8)
    {
        D_801C3D08[n][c] = b;
        b->hdr.f.level = 0;
        b->unk18 = ((Obj **)gameTraps(D_801C34EC))[0];
    }
    else if (kind == 9)
    {
        if (b->hdr.f.kind == 9)
        {
            if (n == 0xE)
            {
                if (b->hdr.f.unk2 == 1)
                {
                    D_801C3D98[14][c] = (s32)b;
                }
                else
                {
                    D_801C3768[c] = (U2 *)b;
                }
            }
            else
            {
                D_801C3D98[n][c] = (s32)b;
            }
        }
        else if (b->hdr.f.kind == 5)
        {
            if (n == 0xE && b->hdr.f.unk2 == 2)
            {
                D_801C3770[c] = (Car *)b;
            }
            else
            {
                D_801C3E28[n][c] = (s32)b;
            }
        }
    }
    else if (kind == 10)
    {
        switch (a)
        {
        case 0x1A:
            func_8014F27C((U17DC *)D_801C34EC->unk496C, dbInitCsForAModel(b), c);
            break;
        case 0x2A:
            func_8015069C((U17DC *)D_801C34EC->unk496C, dbInitCsForAModel(b), c);
            break;
        case 0x3A:
            func_80149D40((U17DC *)D_801C34EC->unk496C, 14, (s32)b, 0);
            break;
        case 0x4A:
            func_80149D40((U17DC *)D_801C34EC->unk496C, 15, (s32)b, 0);
            break;
        case 0x5A:
            ((U17DC *)D_801C34EC->unk496C)->unk16D8[c] = (s32)b;
            break;
        case 0x7A:
            for (i = 0; i < 3; i++)
            {
                Car *cs = dbInitCsForAModel(b);
                func_8015190C((U17DC *)D_801C34EC->unk496C, cs, i, c);
            }
            break;
        case 0x8A:
            func_80149D40((U17DC *)D_801C34EC->unk496C, 19, (s32)b, 0);
            break;
        case 0x9A:
            func_80152404((U17DC *)D_801C34EC->unk496C, dbInitCsForAModel(b), c);
            break;
        case 0xAA:
            func_80149D40((U17DC *)D_801C34EC->unk496C, 21, (s32)b, 0);
            func_80152BB4((U17DC *)D_801C34EC->unk496C, dbInitCsForAModel(b), c);
            break;
        case 0xBA:
            func_80149D40((U17DC *)D_801C34EC->unk496C, 22, (s32)b, 0);
            break;
        }
    }
}

void func_800FDCE0(Obj *o)
{
    s32 i;
    Obj *l, *c;

    l = o->unk10;
    for (i = 0; i < (s32)OBJ_LEVEL(l); i++)
    {
        c = ((ObjGroup *)l)->child[i];
        if (OBJ_KIND(c) == 4)
        {
            c->unk10 = (Obj *)D_801C3778;
        }
    }
    if (OBJ_LEVEL(o) >= 3)
    {
        l = o->unk14;
        for (i = 0; i < (s32)OBJ_LEVEL(l); i++)
        {
            c = ((ObjGroup *)l)->child[i];
            if (OBJ_KIND(c) == 4)
            {
                c->unk10 = (Obj *)D_801C377C;
            }
        }
    }
}

void func_800FDDC8(U2 *p)
{
    if (p->unk2 == 0)
    {
        D_801C3778 = p;
    }
    else if (p->unk2 == 1)
    {
        D_801C377C = p;
    }
}

static inline void soundSetBoth(s32 id)
{
    D_801C31CC.id = id;
    D_801C31CC.idx = id;
}
static inline void cardFlash(Obj **objs, Player *p, s32 side)
{
    SVECTOR rot;

    if (objs != 0)
    {
        Obj **o = &objs[side];

        ((s16 *)&rot)[0] = 0;
        ((s16 *)&rot)[1] = 0;
        ((s16 *)&rot)[2] = 0x1000;
        func_80164F34(*o, &p->unk1E4, &rot, -20, 100);
        (*o)->state = 0;
        soundSetBoth(74);
        soundSetPos(&p->unk1E4);
        func_8013BDCC((s32 *)D_801C34F4, 0, 0);
    }
}
void func_800FDE00(Player *p)
{
    s32 side = p->unk78;
    s32 car = p->unk7C0 >> 4;
    U2 *u = D_801C3918[car][side];
    s32 pct, a, b;

    if (u == 0)
    {
        return;
    }
    pct = p->unk10C * 100 / p->unk110;
    if (p->unk7C0 != 224)
    {
        if (pct < 25)
        {
            u->unk4 = 2;
        }
        else if (pct < 60)
        {
            u->unk4 = 1;
        }
        else
        {
            u->unk4 = 0;
        }
    }
    else if (pct < 40)
    {
        if (u->unk4 == 0)
        {
            cardFlash(D_801C3758, p, side);
            func_80142AF8(p);
            func_8010B7C8(p);
            func_80144150(p);
            u->unk4 = 1;
            p->unk720.vx = -56;
            p->unk720.vz = 0;
        }
    }
    else if (u->unk4 == 1)
    {
        Obj *o = D_801C3758[side];

        if (o != 0)
        {
            o->state = 1;
        }
        a = p->unk10C;
        b = p->unk110;
        p->unk10C = 0;
        func_80142AF8(p);
        func_8010B7C8(p);
        p->unk10C = a;
        p->unk110 = b;
        func_80144150(p);
        u->unk4 = 0;
    }
}

s32 func_800FE044(s32 i, s32 j)
{
    U2 *p = D_801C3918[i][j];

    if (!p)
    {
        return -1;
    }
    return p->unk4;
}

void func_800FE080(Player *p)
{
    s32 row = p->unk7C0 >> 4;
    TexStrip *t = D_801C39A8[row].strips[0][p->unk78];

    if (t != 0)
    {
        s32 d = p->unk260 + p->unk208.vy;

        p->unk7A8 += ABS(d);
        if (p->unk7A8 > 320)
        {
            if (d > 0)
            {
                u8 n;
                s32 past;

                t->unk4++;
                n = t->unk4;
                past = n >= (t->unk3 & 0x7F);
                if (past)
                {
                    t->unk4 = 0;
                }
            }
            else
            {
                t->unk4 = (t->unk4 == 0 ? t->unk3 & 0x7F : t->unk4) - 1;
            }
            if (D_801C39A8[row].strips[1][p->unk78] != 0)
            {
                D_801C39A8[row].strips[1][p->unk78]->unk4 = t->unk4;
            }
            if (D_801C39A8[row].strips[2][p->unk78] != 0)
            {
                D_801C39A8[row].strips[2][p->unk78]->unk4 = t->unk4;
            }
            if (D_801C39A8[row].strips[3][p->unk78] != 0)
            {
                D_801C39A8[row].strips[3][p->unk78]->unk4 = t->unk4;
            }
        }
        p->unk7A8 = 0;
    }
}

static inline void sfxId(s32 id) { D_801C31CC.id = id; }
void func_800FE250(Player *p, s32 on)
{
    s32 car = p->unk7C0 >> 4;
    Obj *o = D_801C3BE8[car][p->unk78];

    if (o != 0)
    {
        if (on != 0)
        {
            p->unk8B = 1;
            OBJ_LEVEL(o) = 1;
            if (p->unk7B8 == 1)
            {
                sfxId(27);
                D_801C31CC.idx = p->unk7D0;
                soundSetPos(&p->unk1E4);
                func_8013BDCC((s32 *)D_801C34F4, 0, 0);
            }
        }
        else
        {
            p->unk8B = 0;
            OBJ_LEVEL(o) = 0;
            if (p->unk7B8 == 1)
            {
                sfxId(27);
                D_801C31CC.idx = p->unk7D0;
                func_8013BEA8(D_801C34F4);
            }
        }
    }
}

void func_800FE36C(UDEC *a, s32 on)
{
    U2 *w = D_801C3C78[a->unk7C0 >> 4][a->unk78];

    if (a->unk7C0 == 0xE0 && a->unk160 == 64)
    {
        w = D_801C3760[a->unk78];
    }
    if (w != 0)
    {
        if (on != 0 && a->unkAB != 0)
        {
            w->unk4 = 2;
        }
        else
        {
            w->unk4 = on;
        }
    }
    if (on == 0)
    {
        s32 id = 5;

        D_801C31CC.id = id;
        D_801C31CC.idx = a->unk7C4;
        func_8013BEA8(D_801C34F4);
    }
}

void func_800FE458(Player *p, s32 on)
{
    Obj *o = D_801C3D08[p->unk7C0 >> 4][p->unk78];

    if (o)
    {
        if (on)
        {
            o->hdr.f.level = 1;
        }
        else
        {
            o->hdr.f.level = 0;
        }
    }
}

void func_800FE4CC(UDEC *a)
{
    SVECTOR r;
    Obj *o = D_801C3D08[a->unk7C0 >> 4][a->unk78];
    s32 row, raised, moved;
    U2 *part;
    Car *cs;
    s16 *ang;
    s32 goal;
    s16 now;

    if (o != 0 && o->hdr.f.level != 0)
    {
        func_8013C824((s32 *)D_801C34F4, 10, &a->unk1E4, 0);
    }
    row = a->unk7C0 >> 4;
    raised = a->unk7C0 == 0xE0 && a->unk160 == 0x40;
    if (raised)
    {
        part = D_801C3768[a->unk78];
        cs = D_801C3770[a->unk78];
    }
    else
    {
        part = (U2 *)D_801C3D98[row][a->unk78];
        cs = (Car *)D_801C3E28[row][a->unk78];
    }
    ang = &D_801C3EB8[row][a->unk78];
    if (cs != 0 && part != 0)
    {
        moved = 0;
        now = *ang;
        if (func_800FE76C(a) != 0)
        {
            goal = -910;
            if (a->unk7C0 == 0xE0)
            {
                goal = -682;
            }
            if (now != goal)
            {
                *ang = func_80176C1C(now, goal + 227, 9);
                if (now < goal)
                {
                    *ang = goal;
                }
                moved = 1;
            }
        }
        else if (now != 0)
        {
            *ang = func_80176C1C(now, 341, 9);
            if (now > 0)
            {
                *ang = 0;
            }
            moved = 1;
        }
        if (moved)
        {
            if (*ang != 0)
            {
                part->unk4 = 1;
            }
            else
            {
                part->unk4 = 0;
            }
            r.vy = 0;
            if (a->unk7C0 == 0xE0)
            {
                r.vx = 0;
                r.vy = -*ang;
                r.vz = 0;
            }
            else if (a->unk7C0 == 0x40)
            {
                r.vx = *ang;
                r.vz = 0;
            }
            else
            {
                r.vx = 0;
                r.vz = *ang;
            }
            RotMatrixYXZ(&r, (MATRIX *)((s32 *)cs + 1));
        }
    }
}

s32 func_800FE76C(UDEC *a)
{
    s32 r = 0;
    Game *g = D_801C34EC;
    Camera *cam = &g->camera;
    Vec3 *pos = &cam->unk38->pos;
    u32 *flag = &D_801C3F08[a->unk7C0 >> 4][a->unk78];

    if (g->unk127DE != 0)
    {
        a->unk790 = func_801250C8(&a->unk1E4, pos);
        if (a->unk790 < 1200)
        {
            r = 1;
            if (a->unk7D != 0)
            {
                r = *flag < r;
            }
            else
            {
                *flag = r;
            }
            return r;
        }
    }
    *flag = 0;
    return r;
}

void func_800FE848(Player *p)
{
    D_801C3C78[p->unk7C0 >> 4][p->unk78]->unk4 = 0;
    D_801C3BE8[p->unk7C0 >> 4][p->unk78]->hdr.f.level = 0;
    D_801C3D08[p->unk7C0 >> 4][p->unk78]->hdr.f.level = 0;
}

void func_800FE8EC(Player *p)
{
    SVECTOR r;

    if (D_801C3738[p->unk78] != 0)
    {
        D_801C3750[p->unk78] += p->unk208.vy * 762 / p->unk25C;
        mathBoundAngle(&D_801C3750[p->unk78]);
        r.vx = D_801C3750[p->unk78];
        r.vy = 0;
        r.vz = 0;
        RotMatrixYXZ(&r, (MATRIX *)((s32 *)D_801C3738[p->unk78] + 1));
    }
    if (D_801C3730[p->unk78] != 0)
    {
        if (p->unk214.vz > p->unkE0)
        {
            r.vz = 512;
        }
        else if (p->unk214.vz < -p->unkE0)
        {
            r.vz = -512;
        }
        else
        {
            r.vz = (p->unk214.vz << 9) / p->unkE0;
        }
        if (p->unk208.vy < 0)
        {
            r.vz = -r.vz;
        }
        D_801C3740[p->unk78] = func_80176C1C(D_801C3740[p->unk78], r.vz, 5);
        r.vx = p->unk1F0 - p->unk22C.vx;
        mathBoundSAngle(&r.vx);
        r.vx <<= 2;
        D_801C3748[p->unk78] = func_80176C1C(D_801C3748[p->unk78], r.vx, 9);
        r.vx = D_801C3748[p->unk78];
        r.vy = 0;
        r.vz = D_801C3740[p->unk78];
        RotMatrixYXZ(&r, (MATRIX *)((s32 *)D_801C3730[p->unk78] + 1));
    }
}

void func_800FEBAC(Player *p)
{
    s32 screen = p->unk7C0 >> 4;
    s32 k = p->unk160 == 0x40;
    s32 id = D_801C3F98[k][p->unk78];

    func_801339B8(screen, (Obj *)id, p->unk78);
}

void func_800FEC08(U74 *p, s32 a, s32 b)
{
    p->unk74 = 0;
    p->unk78 = 0;
    p->unk7C = 0;
    p->unk0 = a;
    p->unk4 = b;
}

void func_800FEC24(GamePath *p)
{
    GameNodes *nodes;
    s32 i;

    p->count = func_80100C5C((Rec20 *)p->pts);
    nodes = &D_801C34EC->nodes;
    p->nodeCount = nodes->count;
    for (i = 0; i < p->nodeCount; i++)
    {
        GameNode *n = &nodes->node[i];

        p->nodes[i] = (struct PathNode *)n;
    }
    p->unk78 = func_80100C88((SVECTOR *)p->unk4);
    func_800FF004((U78 *)p);
}

void func_800FECB4(GamePath *path, Vec3 *pos, s32 i, PathStep *out)
{
    Vec3 a, b;
    s32 d;

    func_80124FC8(&path->pts[i].pos, &out->ofs, &b);
    func_80125050(pos, &b, &a);
    out->dist = func_801250C8(&a, 0);
    d = func_801250C8(&a, 0);
    if (a.vy == 0)
    {
        a.vy = 1;
    }
    if (d == 0)
    {
        d = 1;
    }
    out->yaw = ratan2(a.vx, a.vy);
    out->pitch = -ratan2(a.vz, d);
}

s32 func_800FED80(GamePath *p, s32 random)
{
    Rec4B *recs = p->unk4;
    s32 n = p->unk78;
    s32 i = 0;
    s32 k;

    if (n != 0)
    {
        if (random)
        {
            i = rand() % n;
            k = 0;
            while (recs[i].unk2 != 0 && k < n)
            {
                i = rand() % n;
                k++;
            }
            k = 0;
            while (recs[i].unk2 != 0 && k < n)
            {
                i++;
                if (i >= n)
                {
                    i = 0;
                }
                if (recs[i].unk2 == 0)
                {
                    break;
                }
                k++;
            }
            if (recs[i].unk2 != 0 || k >= n)
            {
                func_800FF004((U78 *)p);
                i = rand() % n;
            }
        }
        else
        {
            for (k = 0; i < n; k++, i++)
            {
                if (recs[i].unk2 == 0)
                {
                    break;
                }
            }
            if (k >= n)
            {
                func_800FF004((U78 *)p);
                i = rand() % n;
            }
        }
    }
    else if (p->count > 0)
    {
        recs[0].unk0 = rand() % p->count;
    }
    else
    {
        recs[0].unk0 = -1;
    }
    recs[i].unk2 = 1;
    return recs[i].unk0;
}

void func_800FF004(U78 *p)
{
    s32 i;

    for (i = 0; i < p->unk78; i++)
    {
        p->unk4[i].unk2 = 0;
    }
}

/* a link of point a other than b, picked at random */
s16 func_800FF040(GamePath *path, s16 a, s16 b)
{
    GamePathPt *pt = path->pts + a;
    s32 i = 0;

    if (pt->unk1E > 1)
    {
        u8 same = 1;
        s32 n = 0;

        do
        {
            if (pt->unk1E != 0)
            {
                i = rand() % pt->unk1E;
            }
            else
            {
                i = 0;
            }
            if (pt->link[i] != b)
            {
                same = 0;
                break;
            }
        } while (++n < 8);
        if (same)
        {
            i = 0;
        }
    }
    return pt->link[i];
}

void func_800FF164(GamePath *p, s32 a, s32 b, PathDir *out)
{
    Vec3 d;

    func_80125050(&p->pts[a].pos, &p->pts[b].pos, &d);
    out->dist = func_80125094(&d, 0);
    if (!d.vy)
    {
        d.vy = 1;
    }
    if (!out->dist)
    {
        out->dist = 1;
    }
    out->yaw = ratan2(d.vx, d.vy);
    out->pitch = -ratan2(d.vz, out->dist);
}

/* the point nearest to pos */
s32 func_800FF20C(GamePath *p, Vec3 *pos)
{
    s32 best = 0x7FFFFFFF;
    s32 i, d;
    s32 r = 0;

    for (i = 0; i < p->count; i++)
    {
        d = func_80125094(pos, &p->pts[i].pos);
        if (d < best)
        {
            r = i;
            best = d;
        }
    }
    return r;
}

s32 func_800FF2B0(GamePath *path, Vec3 *pos, s32 node)
{
    s32 best = 0x7FFFFFFF;
    s32 i, d;
    s32 r = 0;

    for (i = 0; i < path->count; i++)
    {
        if (node == path->pts[i].node)
        {
            d = func_80125094(pos, &path->pts[i].pos);
            if (d < best)
            {
                r = i;
                best = d;
            }
        }
    }
    return r;
}

s32 func_800FF380(GamePath *path, Vec3 *pos, s32 node)
{
    s32 best = -1;
    s32 dist = 0x7FFFFFFF;
    s32 i;

    for (i = 0; i < path->count; i++)
    {
        if (node == path->pts[i].node)
        {
            if (path->pts[i].unk1F == 3)
            {
                if (func_80125094(pos, &path->pts[i].pos) < dist)
                {
                    best = i;
                    if (rand() & 1)
                    {
                        break;
                    }
                }
            }
        }
    }
    return best;
}

/* the middle of a node */
void func_800FF47C(GamePath *path, Vec3 *out, s32 i)
{
    PathNode *n = path->nodes[i];

    out->vx = n->x + (n->w >> 1);
    out->vy = n->y + (n->h >> 1);
    out->vz = n->z;
}

} /* extern "C" */
