#include "world.h"
#include "camera.h"
#include "car.h"
#include "debris.h"
#include "engine_a.h"
#include "engine_anim.h"
#include "engine_b.h"
#include "engine_c.h"
#include "engine_draw.h"
#include "engine_font.h"
#include "engine_hdp.h"
#include "engine_hit.h"
#include "engine_interp.h"
#include "engine_math.h"
#include "engine_render.h"
#include "funcs_a.h"
#include "game_a.h"
#include "game_b.h"
#include "game_c.h"
#include "game_main.h"
#include "game_mode.h"
#include "hud.h"
#include "link_events.h"
#include "main_b.h"
#include "objects.h"
#include "overlay.h"
#include "particles.h"
#include "path.h"
#include "player.h"
#include "sdk.h"
#include "timer.h"
#include "trails.h"
#include "traps.h"
#include "view.h"
#include "wheels.h"

extern "C"
{

s16 D_80184018[18] = {0, 40, 20, 50, -20, -10, 10, -10, -10, 0, 0, 0, 0, 0, 0, 200, 50, 200};

Tex8 D_8018403C[2];
Rec4H D_8018404C[256];
Pair32 D_8018444C[9];
u8 D_8018456C[2][18];
Near D_80184590[3];
s32 D_801C32D4;
u16 D_801C32D8;
s32 D_801C32DC;

static RenderFrame *D_801C37A0;
static s32 D_801C37A4;
static s32 D_801C37A8;
static s32 D_801C37AC;
static s32 D_801C37B0;
static s32 D_801C37B4;
static s32 D_801C37B8;
static s32 D_801C37BC;
static s32 D_801C37C0;
static s32 D_801C37C4;
static Vec3 D_801CB950;

void func_8011EDA0(Game *g)
{
    s32 i;

    g->unk127E3 = 1;
    for (i = 0; i < 4; i++)
    {
        g->unk127AE[i] = 1;
        g->unk127B2[i] = 0;
        g->unk127B6[i] = 0;
        g->unk127BA[i] = 0;
        g->unk127C2[i] = 0;
        g->unk127BE[i] = 0;
        g->unk127C6[i] = 0;
    }
    g->unk12794 = 0;
    memset(g->players, 0, sizeof(g->players));
    memset(g->ais, 0, sizeof(g->ais));
}

static inline s32 hudViews(Hud *h) { return h->unk3CC; }
static inline void nukeSetTarget(U15C *n, Player *p, u8 on)
{
    n->unk78 = on;
    n->unk15C = p;
}
void func_8011EE48(Game *g)
{
    s32 i, k;

    if (D_801C37A8 != 0)
    {
        D_801C37A8 = 0;
        if (g->unk7D8 < 3)
            if (g->unk12688 == 0)
            {
                func_801254DC(&g->players[0].unk1E4, -8944, -6200, 0);
                g->players[0].unk1F8 = 1115;
                func_801253F4(&g->players[0].unk738->rot, (VECTOR *)&g->players[0].unk1F0);
                func_801253C8(&g->players[0].unk738->pos, &g->players[0].unk1E4);
                func_8014645C(&g->players[0]);
            }
        for (i = 0; i < g->unk12728; i++)
        {
            if (PLAYER(g, i)->unk7C0 == 256 || PLAYER(g, i)->unk7C0 == 272)
            {
                PLAYER(g, i)->unk1E4.vz += 400;
            }
            else if (PLAYER(g, i)->unk7C0 == 240)
            {
                nukeSetTarget((U15C *)g->unk10FF4, PLAYER(g, i), 1);
            }
        }
    }
    g->unk1272C = 0;
    for (i = 0; i < g->unk12728; i++)
    {
        func_801446DC(&g->players[i]);
        if (PLAYER(g, i)->unk8C == 0)
        {
            g->unk1272C++;
        }
    }
    func_801217A0(g);
    for (i = 0; i < g->unk12750; i++)
    {
        func_801446DC(&g->ais[i].p);
    }
    g->unk12754 = 0;
    for (i = 0; i < g->unk12750; i++)
    {
        if (AI(g, i)->unk8C == 0)
        {
            g->unk12754++;
        }
    }
    ((void (*)(void *))func_8011A0F4)(&g->unk10A60);
    func_80141270(&g->camera);
    func_8011FA30(g);
    func_8011F698(g);
    func_80123878(g);
    func_80123568(g);
    func_8014B840((U17DC *)g->unk496C);
    switch (g->unk12688)
    {
    case 0:
        D_801F901C.unk10 = -1;
        D_801F901C.unk14 = 0;
        D_801F901C.unk18 = 0;
        for (i = 0; i < 4; i++)
        {
            func_801F5FFC(&g->lanes[i]);
        }
        func_801F8498(&D_801F901C);
        if (*(u16 *)&g->unk117DC[6] != 0)
        {
            func_801F8A28(g->unk117DC);
        }
        break;
    case 2:
        if (*(u16 *)&g->unk11A54[0xA] != 0)
        {
            func_801FA008(g->unk11A54);
        }
        if (g->unk11AC0[4] != 0)
        {
            func_801F5868(g->unk11AC0);
        }
        func_801F6E1C(g->unk11ADC);
        if (*(u16 *)&g->unk11ADC[8] != 0)
        {
            func_801F7104(g->unk11ADC);
        }
        func_801F7788(g->unk11B1C);
        func_801F5F44(g->unk11B70);
        break;
    case 3:
        if (g->unk11CE4[5] != 0)
        {
            func_801F5708(g->unk11CE4);
        }
        if (g->unk11CE4[6] != 0)
        {
            func_801F5B94(g->unk11CE4);
        }
        if (g->unk11D2C != 0)
        {
            func_801F77C8(g->pad11D28);
        }
        break;
    case 5:
        for (i = 0; i < 5; i++)
        {
            if (g->unk11C6C[i][5] != 0)
            {
                func_801F5F2C(g->unk11C6C[i]);
            }
        }
        func_801F6854(g->unk11C24);
        break;
    case 7:
        func_801F5F34(g->unk11870);
        func_801F55E4(g->unk118E4);
        if (g->unk11A48[5] != 0)
        {
            func_801F6CE8(g->unk11A48);
        }
        for (i = 0; i < 3; i++)
        {
            if (g->unk1191C[i].pad5[0] != 0)
            {
                func_801F73F0(&g->unk1191C[i]);
            }
        }
        break;
    case 8:
        for (i = 0; i < 2; i++)
        {
            func_801F5608(g->unk11D50[i]);
        }
        for (i = 0; i < 3; i++)
        {
            if (g->unk11E30[i][4] != 0)
            {
                func_801F627C(g->unk11E30[i]);
            }
        }
        break;
    case 9:
        if (g->unk12170[5] != 0)
        {
            func_801F6724(g->unk12170);
        }
        if (g->unk121A0[5] != 0)
        {
            func_801F581C(g->unk121A0);
        }
        else
        {
            func_801F5750(g->unk121A0);
        }
        break;
    case 10:
        if (g->unk11E90[4] != 0)
        {
            func_801F5C90(g->unk11E90);
        }
        if (g->unk11EA4[4] != 0)
        {
            func_801F5760(g->unk11EA4);
        }
        func_801F5F38();
        break;
    case 11:
        for (i = 0; i < 4; i++)
        {
            for (k = 0; k < 3; k++)
            {
                if (g->unk11EB8[i].open[k] != 0)
                {
                    func_801FB940(&g->unk11EB8[i], k);
                }
            }
        }
        for (i = 0; i < 10; i++)
        {
            if (g->unk11FB8[i][5] != 0)
            {
                func_801FADFC(g->unk11FB8[i]);
            }
        }
        if (g->unk1106D != 0 || g->pad10FF8[0x1106C - 0x10FF8] != 0)
        {
            func_801F59F0(g->unk10FF4);
        }
        break;
    }
    for (i = 0; i < g->unk123F0; i++)
    {
        func_801296F8((Marker *)&g->unk12380[i]);
    }
    func_801260E4(g);
    func_8012313C(g);
    func_80101780((Hud *)&g->unk6220);
    for (i = 0; i < hudViews((Hud *)&D_801C34EC->unk6220); i++)
    {
        if (i == 0)
        {
            D_801C37A0 = func_80132F10();
        }
        else
        {
            D_801C37A0 = func_80132F28();
        }
    }
    func_8013BB4C((SoundBank *)D_801C34F4);
}

void func_8011F698(Game *g)
{
    s32 i;
    Player *p;

    g->unk12356 = 0;
    g->unk127E0 = 0;
    for (i = 0; i < g->unk12728; i++)
    {
        p = &g->players[i];
        if (p->unk8C == 0)
        {
            func_8010C098(p);
            if (p->unk829 != 0)
            {
                func_80127FD0(p);
            }
            else
            {
                func_80128B24(p);
            }
        }
    }
    for (i = 0; i < g->unk12750; i++)
    {
        p = &g->ais[i].p;
        if (p->unk8C == 0)
        {
            func_8010C098(p);
            if (p->unk829 != 0)
            {
                func_80127FD0(p);
            }
            else
            {
                func_80128B24(p);
            }
        }
    }
    for (i = 0; i < g->unk12728; i++)
    {
        if (PLAYER(g, i)->unk8C == 0)
        {
            func_8010D5FC(&g->players[i]);
        }
    }
    for (i = 0; i < g->unk12750; i++)
    {
        p = &g->ais[i].p;
        if (p->unk8C == 0)
        {
            func_8010D5FC(p);
        }
    }
    for (i = 0; i < g->unk12728; i++)
    {
        if (PLAYER(g, i)->unk8C == 0)
        {
            func_8010D7D0(&g->players[i]);
        }
    }
    for (i = 0; i < g->unk12750; i++)
    {
        p = &g->ais[i].p;
        if (p->unk8C == 0)
        {
            func_8010D7D0(p);
        }
    }
    for (i = 0; i < g->unk12728; i++)
    {
        if (PLAYER(g, i)->unk8C == 0)
        {
            func_801490D4(&g->players[i]);
        }
    }
    for (i = 0; i < g->unk12750; i++)
    {
        p = &g->ais[i].p;
        if (p->unk8C == 0)
        {
            func_801490D4(p);
        }
    }
    if (g->unk12356 == 0)
    {
        g->unk122D0 = 0;
        func_8016D6BC((AnimSteps *)D_801C34EC->unk122CC, 0);
    }
}

void func_8011FA30(Game *game)
{
    if (game->unk127E2 != 0)
    {
        if (game->unk12750 != 0 && game->unk12754 < 1)
        {
            func_8011D8AC(&game->players[0].unk1E4, &game->players[0].unk1A4);
        }
        return;
    }
    switch (game->unk7D8)
    {
    case 0:
        if (func_8016BF3C(0) & 0xFF)
        {
            func_80132CF4(3, 10);
            game->unk127E2 = 1;
            return;
        }
        func_80126250(game);
        return;
    case 1:
    case 2:
        if (func_8013A06C() != 0)
        {
            goto link;
        }
        if (game->unk1272C <= 0)
        {
            func_80132CF4(1, 300);
            game->unk127E2 = 1;
        }
        if (game->unk12750 != 0 && game->unk12754 < 1)
        {
            if (game->unk11D2C == 0)
            {
                func_80132CF4(4, 300);
                game->unk127E2 = 1;
            }
        }
        if (game->unk12688 == 11 && game->unk1106D != 0 && game->unk1106E != 0)
        {
            func_80132CF4(4, 300);
            game->unk127E2 = 1;
        }
        if (game->unk127E2 == 0 && game->unk7D8 == 1 && game->unk12688 == 4)
        {
            game->unk12680 -= timerGetFrameTicks();
            if (game->unk12680 <= 0)
            {
                game->unk12680 = 0;
                func_80132CF4(8, 60);
                game->unk127E2 = 1;
            }
        }
        return;
    case 3:
        if (game->unk12688 == 4)
        {
            game->unk12680 -= timerGetFrameTicks();
            if (game->unk12680 <= 0)
            {
                game->unk12680 = 0;
                func_80132CF4(8, 60);
                game->unk127E2 = 1;
            }
            return;
        }
        if (game->unk1272C < 2)
        {
            if (game->unk11D2C == 0)
            {
                func_80132CF4(game->players[0].unk10C > 0 ? 2 : 1, 300);
                game->unk127E2 = 1;
            }
        }
        if (game->unk12750 != 0 && game->unk12754 < 1)
        {
            if (game->unk11D2C == 0)
            {
                func_80132CF4(4, 300);
                game->unk127E2 = 1;
            }
        }
        if (game->unk12688 == 11 && game->unk1106D != 0 && game->unk1106E != 0)
        {
            func_80132CF4(4, 300);
            game->unk127E2 = 1;
        }
        return;
    case 4:
    case 5:
    default:
        if (func_8013A06C() != 0)
        {
        link:
            func_8011FE2C(game);
            return;
        }
        if (game->unk1272C < 2)
        {
            if (game->unk11D2C == 0)
            {
                func_80132CF4(game->players[0].unk10C > 0 ? 2 : 1, 300);
                game->unk127E2 = 1;
            }
        }
        return;
    }
}

void func_8011FE2C(Game *game)
{
}

void func_8011FE34(Game *g, s32 i, s32 on)
{
    Player *p;

    g->unk127B2[i] = on;
    g->unk127B6[i] = on;
    g->unk127BA[i] = on;
    g->unk127C2[i] = on;
    p = &g->players[i];
    p->unk19D = on;
    p->unk19E = !on;
    p->unk19F = on;
    p->unk1A1 = on;
    p->weapons.unk3E = on;
    if (on)
    {
        func_8012BCB0(&p->weapons, -1);
        p->weapons.unk40 = 2;
    }
    else
    {
        func_8012BFD0(&p->weapons);
    }
}

void func_8011FECC(Game *g, s32 i)
{
    if (g->unk127B2[i])
    {
        func_8011FE34(g, i, 1);
    }
    else if (g->unk127BA[i])
    {
        func_8012BCB0(&g->players[i].weapons, -1);
    }
}

void func_8011FF4C(Game *g, s32 i)
{
    Player *p = PLAYER(g, i);

    p->unk19D = g->unk127B2[i];
    p->unk19F = g->unk127BA[i];
    p->unk1A1 = g->unk127C2[i];
    p->unk1A0 = g->unk127BE[i];
    p->unk1A2 = g->unk127C6[i];
    if (p->unk1A2 != 0)
    {
        p->unk1A3 = 1;
    }
    else
    {
        p->unk1A3 = 0;
    }
    if (g->unk127BA[i])
    {
        func_8012BCB0(&g->players[i].weapons, -1);
    }
    if (g->unk127B2[i])
    {
        func_8011FE34(g, i, 1);
    }
}

void func_80120064(Game *g, s32 i, u32 bits)
{
    Player *p;

    g->unk127B2[i] = bits & 1;
    g->unk127B6[i] = (bits >> 1) & 1;
    g->unk127BA[i] = (bits >> 2) & 1;
    g->unk127C2[i] = (bits >> 3) & 1;
    g->unk127BE[i] = (bits >> 4) & 1;
    g->unk127C6[i] = (bits >> 5) & 1;
    PLAYER(g, i)->unk19E = (bits >> 6) & 1;
    PLAYER(g, i)->unk1A3 = (bits >> 7) & 1;
    PLAYER(g, i)->unk196 = (bits >> 8) & 1;
    PLAYER(g, i)->unk197 = (bits >> 9) & 1;
    PLAYER(g, i)->unk198 = (bits >> 10) & 1;
    func_8011FF4C(g, i);
    if (g->unk127BA[i] == 0)
    {
        func_8012BFD0(&g->players[i].weapons);
    }
}

s32 func_80120170(Game *g, s32 i)
{
    return (g->unk127B2[i] & 1) | (g->unk127B6[i] & 1) << 1 | (g->unk127BA[i] & 1) << 2 | (g->unk127C2[i] & 1) << 3 | (g->unk127BE[i] & 1) << 4 | (g->unk127C6[i] & 1) << 5 | ((g->players + i)->unk19E & 1) << 6 | ((g->players + i)->unk1A3 & 1) << 7 | ((g->players + i)->unk196 & 1) << 8 | ((g->players + i)->unk197 & 1) << 9 | ((g->players + i)->unk198 & 1) << 10;
}

void func_80120248(Game *g)
{
    s32 i;

    for (i = 0; i < 4; i++)
    {
        g->unk127B2[i] = 0;
        g->unk127B6[i] = 0;
        g->unk127BA[i] = 0;
        g->unk127C2[i] = 0;
        g->unk127BE[i] = 0;
        g->unk127C6[i] = 0;
    }
}

void func_80120288(Game *game)
{
    u8 a[18];
    u8 b[18];
    s32 keep[2];
    s32 p;
    s32 i;
    s32 j;
    s32 k;
    s32 m;
    u32 kind;
    Stats *views;

    p = 0;
    while (1)
    {
        if (!(p < 2))
        {
            break;
        }
        func_8011FECC(game, p);
        if (game->unk127AE[p] == 0)
        {
            keep[p] = (game->players + p)->score;
            for (j = 0; j < 9; j++)
            {
                a[j + p * 9] = (game->players + p)->weapons.unk43[j];
                b[j + p * 9] = (game->players + p)->weapons.unk4C[j];
            }
            game->unk1237C[p] = (game->players + p)->weapons.unk10;
            game->unk1237E[p] = (game->players + p)->weapons.unk40;
        }
        p++;
    }
    memset(game->players, 0, 0x1170);
    memset(game->ais, 0, 0x4168);
    memset(game->unk10A60, 0, 1);
    k = 0;
    while (1)
    {
        if (!(k < 2))
        {
            break;
        }
        if (game->unk127AE[k] == 0)
        {
            (game->players + k)->score = keep[k];
            for (m = 0; m < 9; m++)
            {
                (game->players + k)->weapons.unk43[m] = a[m + k * 9];
                (game->players + k)->weapons.unk4C[m] = b[m + k * 9];
            }
            (game->players + k)->weapons.unk10 = game->unk1237C[k];
            (game->players + k)->weapons.unk40 = game->unk1237E[k];
        }
        k++;
    }
    func_80120A00(game);
    func_80120A48(game);
    func_80120AD8(game);
    func_800FEC08((U74 *)game->unk3C44, (s32)&game->unk3C44[0x80], (s32)&game->unk3C44[0xD00]);
    func_800FEC08((U74 *)&game->path, (s32)game->lights, (s32)&game->lights[300]);
    game->unk12728 = 0;
    game->unk12750 = 0;
    game->unk12710[0] = 0;
    game->unk12760 = 0;
    game->unk1106D = 0;
    srand(GetCurTics());
    game->unk127A0 = rand() & 3;
    func_8016428C();
    func_80178CB8();
    func_80125B64(game);
    game->unk123F0 = 0;
    for (i = 0; i < 4; i++)
    {
        func_80129740((Marker *)(game->unk12380 + i));
    }
    func_801428A8((U428E4 *)((u8 *)game + 0x123F4));
    kind = game->unk12688;
    switch (kind)
    {
    case 0:
        for (i = 0; i < 4; i++)
        {
            func_801F5840((game->lanes + i), i);
        }
        func_801F85EC(game->unk117DC);
        break;
    case 2:
        func_801F5CD0(game->unk11B70);
        func_801F6D58(game->unk11ADC);
        func_801F7568(game->unk11B1C);
        func_801F9A20(game->unk11A54);
        func_801F5460(game->unk11AC0);
        break;
    case 3:
        func_801F542C(game->unk11CE4);
        func_801F769C((u8 *)game + 0x11D28);
        break;
    case 5:
        for (i = 0; i < 5; i++)
        {
            func_801F5C30((game->unk11C6C + i));
        }
        func_801F66AC(game->unk11C24);
        break;
    case 7:
        func_801F544C(game->unk118E4);
        func_801F5D5C(game->unk11870);
        func_801F6B20(game->unk11A48);
        for (i = 0; i < 3; i++)
        {
            func_801F7080((game->unk1191C + i), i);
        }
        func_801F80B0();
        break;
    case 8:
        for (i = 0; i < 2; i++)
        {
            ((void (*)(void *, s16))func_801F5414)((game->unk11D50 + i), i);
        }
        for (i = 0; i < 3; i++)
        {
            func_801F5D1C((game->unk11E30 + i), i);
        }
        break;
    case 9:
        func_801F648C(game->unk12170);
        func_801F542C(game->unk121A0);
        break;
    case 10:
        func_801F5918(game->unk11E90);
        func_801F5424(game->unk11EA4);
        break;
    case 11:
        for (i = 0; i < 4; i++)
        {
            func_801FB448((game->unk11EB8 + i), i);
        }
        for (i = 0; i < 10; i++)
        {
            func_801FA9E8((game->unk11FB8 + i), i);
        }
        func_801F54A0(game->unk10FF4);
        break;
    }
    func_80133098();
#ifdef PLATFORM_PC
    viewWide(1);
#endif
    switch (game->unk7D8)
    {
    case 3:
    case 4:
    case 5:
        func_8013304C(2);
        views = &game->unk6220;
        func_80179778();
        viewCreate((ViewEnv *)func_80132ED4(), 2, 0);
        viewCreate((ViewEnv *)func_80133034(), 3, 1);
        func_80100FBC((Hud *)views);
        func_80101144((Hud *)views, 2);
        func_801011E4((Hud *)views, 0, 6, 0);
        func_801011E4((Hud *)views, 1, 6, 0);
        break;
    case 0:
        D_801C37C4 = 1;
    default:
        views = &game->unk6220;
        viewCreate((ViewEnv *)func_80132ED4(), 0, 0);
        func_8013304C(0);
        func_80100FBC((Hud *)views);
        func_80101144((Hud *)views, 1);
        func_801011E4((Hud *)views, 0, 6, 0);
        break;
    }
    func_8016CDEC();
    func_8016CE68(0x2000);
    func_8016F064();
    func_8016F018(0, 255, 255, 255);
    func_80132FA4();
    func_8012A088((U7D0 *)(s32)D_801C34F0);
    func_8011A1D4();
    func_8012E3AC();
    func_8014996C((U17DC *)game->unk496C);
    func_80119E24(game->unk10A60);
    func_80140A84(&game->camera);
    func_8011B0B0();
    func_80176DCC();
    func_8013FF74();
    func_8012700C();
    func_801123F8();
    func_8013E560();
    func_800FD594();
    func_801787CC(0);
    clutAnimInit();
    func_8016FF7C();
    func_8013D090();
    game->unk127DE = 0;
    game->unk127DF = 0;
    game->unk127E0 = 0;
    game->unk127E1 = 0;
    func_80133974();
    D_801C37A8 = 1;
}

void func_80120A00(Game *g)
{
    s32 i;

    g->unk1270C = 0;
    for (i = 0; i < 8; i++)
    {
        g->unk1241C[i] = 0;
        g->unk1268C[i] = 0;
        g->unk126AC[i] = 0;
        g->unk126CC[i] = 0;
        g->unk126EC[i] = 0;
    }
}

void func_80120A48(Game *g)
{
    s32 i;

    g->unk12728 = 0;
    for (i = 0; i < 4; i++)
    {
        g->unk1240C[i] = 0;
        g->unk12718[i] = -1;
        func_8012EEA0(&g->players[i]);
    }
}

void func_80120AD8(Game *g)
{
    s32 i;

    g->unk12750 = 0;
    for (i = 0; i < 7; i++)
    {
        g->unk1243C[i] = 0;
        g->unk12734[i] = -1;
    }
    g->unk124D8 = 0;
    g->unk124DC = 0;
    func_801254DC(&g->unk7C8, 0, 0, 0);
    g->unk127E6 = 0;
    g->unk127AC = 0;
    g->unk127AD = 0;
    g->unk127A4 = 0;
}

void func_80120B68(Game *g)
{
    s32 i;
    UDEC *u;
    GamePath *a;

    g->unk127E2 = 0;
    func_8016BB9C();
    u = (UDEC *)&g->nodes;
    func_8016BB58();
    a = &g->path;
    func_80100A28();
    func_800FF868(u);
    func_800FEC24((GamePath *)g->unk3C44);
    func_800FEC24(a);
    func_80140BBC(&g->camera, a);
    func_8016F018(0, 255, 255, 255);
    viewSetBgColor(100, 125, 150);
    func_8016CE68(0x2000);
    func_801686BC();
    func_8016A630();
    func_80164D98();
    func_8013E62C();
    func_80127344();
    func_801333BC(D_801B2E1C);
    if (g->unk7D8 == 0)
    {
        D_801C37B0 = 0;
        D_801C37B4 = 0;
        D_801C37B8 = 0;
        D_801C37C0 = 0;
        D_801C37C4 = 1;
        D_801C37AC = 0;
    }
    func_800FF868(u);
    g->unk1267C = 16000;
    switch (g->unk12688)
    {
    case 0:
        for (i = 0; i < 4; i++)
        {
            func_801F585C(&g->lanes[i], i);
        }
        g->unk1267C = 2400;
        break;
    case 2:
        func_801F5478((u8 *)g + 0x11AC0);
        func_801F7578((u8 *)g + 0x11B1C);
        func_801F5CF0((u8 *)g + 0x11B70);
        g->unk1267C = 1520;
        break;
    case 3:
        g->unk1267C = 1000;
        break;
    case 1:
        g->unk1267C = 2720;
        break;
    case 6:
        g->unk1267C = 4000;
        break;
    case 5:
        func_801F66CC((u8 *)g + 0x11C24);
        g->unk1267C = 3600;
        break;
    case 7:
        func_801F5D68((u8 *)g + 0x11870);
        func_801F5458((u8 *)g + 0x118E4);
        g->unk1267C = 1520;
        break;
    case 4:
        g->unk12680 = 6000;
        g->unk1267C = 480;
        break;
    case 8:
        for (i = 0; i < 2; i++)
        {
            func_801F5420((u8 *)g + 0x11D50 + i * 0x70, i);
        }
        g->unk1267C = 2000;
        break;
    case 9:
        g->unk1267C = 3200;
        break;
    case 10:
        func_801F592C((u8 *)g + 0x11E90);
        func_801F5438((u8 *)g + 0x11EA4);
        g->unk1267C = 2400;
        break;
    case 11:
        g->unk1267C = 8000;
        func_801F54C8(g->unk10FF4);
        break;
    }
    g->unk12754 = g->unk12750;
}

s32 func_80120EB4(Game *g, Vec3 *pos)
{
    s32 r = g->unk1267C;

    if (g->unk12688 == 9)
    {
        if (pos->vy < 0)
        {
            r = __builtin_abs(pos->vy) / 4 + 0x230;
        }
        else if (pos->vy > 0x2F80)
        {
            r = 0x970;
        }
        else
        {
            r = pos->vy * 0x740 / 0x2F80 + 0x230;
        }
    }
    return r;
}

void func_80120F68(Game *g)
{
    s32 i;

    for (i = 0; i < g->unk12728; i++)
    {
        func_8012EEA0(&g->players[i]);
    }
}

s32 func_80120FE0(u8 *p)
{
    return (s16)func_800FED80((GamePath *)(p + 0x15CC), 1);
}

void func_80121008(Game *game, s32 player, s32 model, s32 view, s32 a4)
{
    s32 i;
    s32 **pp;

    i = 0;
    while (1)
    {
        if (!(i < game->unk1270C))
        {
            break;
        }
        if (game->unk1268C[i] == model && game->unk126AC[i] == 0)
        {
            game->unk126AC[i] = 1;
            game->unk12718[player] = i;
            if (game->unk1241C[i])
            {
                game->unk1240C[player] = game->unk1241C[i];
                game->unk1240C[player]->unkC = 1;
            }
            game->focus.unk24[i] = 1;
            game->unk126EC[i] = player;
            func_8012EB68((game->players + player), game->unk1240C[player], player, model, &game->path, game->unk126CC[i]);
            func_8011FF4C(game, player);
            pp = (s32 **)D_801C34F0 + game->unk126CC[i];
            **pp = (s32)&game->unk1240C[player]->pos;
            (game->players + player)->unk78 = a4;
            if (view >= 0)
            {
                func_80123058(game, view, i);
            }
            return;
        }
        i++;
    }
}

void func_801211B4(Game *game, s32 car, s32 model)
{
    s32 i;
    s32 found;
    s32 r;
    s32 is_cam;
    s32 over;
    s32 **pp;
    Car *c;

    found = 0;
    if (model == 208)
    {
        if (game->unk12688 == 11)
        {
            game->unk127AD = 1;
        }
        else if (game->unk127AD == 0)
        {
            game->unk127AC = 1;
            r = rand();
            game->unk127A4 = (r & 1) + 1 + (rand() & 1);
            over = game->unk127A4 >= game->unk12750;
            if (over)
            {
                game->unk127A4 = game->unk12750 - 1;
            }
            game->unk12750 = game->unk12750 - 1;
            car = game->unk12750;
        }
    }
    else if (game->unk127AC != 0)
    {
        car--;
    }
    for (i = 0; i < game->unk1270C; i++)
    {
        if (game->unk1268C[i] == model)
        {
            game->unk12734[car] = i;
            game->unk1243C[car] = game->unk1241C[i];
            game->unk1243C[car]->unkC = 1;
            if (model == 208 && game->unk127AD == 0)
            {
                game->unk1243C[car]->unkC = 0;
            }
            if (game->unk7D8 == 3)
            {
                func_800F5E1C((UDEC *)(game->ais + car), game->unk1240C[rand() & 1]);
            }
            else
            {
                func_800F5E1C((UDEC *)(game->ais + car), game->unk1240C[0]);
            }
            game->focus.unk24[i] = 2;
            game->unk126EC[i] = car;
            ((void (*)(void *, s32, s32, s32, void *, s32))func_800F56B0)((game->ais + car), (s32)game->unk1243C[car], car, model, &game->path, game->unk126CC[i]);
            pp = (s32 **)D_801C34F0 + game->unk126CC[i];
            **pp = (s32)&game->unk1243C[car]->pos;
            if ((game->ais + car)->p.unk82A != 0)
            {
                (game->ais + car)->p.unk824 = 0;
            }
            if (game->unk7D8 == 0 && D_801C37AC == (game->ais + car)->p.unk7D0)
            {
                func_80123058(game, 0, i);
            }
            found = 1;
            break;
        }
    }
    if (!found)
    {
        game->unk12750 = game->unk12750 - 1;
    }
}

static inline void playerMoveTo(Player *p, Vec3 *pos)
{
    p->unk1E4.vx = pos->vx;
    p->unk1E4.vy = pos->vy;
    p->unk1E4.vz = pos->vz;
}
static inline Player *aiPlayer2(Game *g)
{
    AiPlayer *a = g->ais;

    return &a[g->unk12750].p;
}
void func_801214D8(Game *g, s32 i)
{
    s32 on = g->unk127AC != 0 && g->unk127AD == 0;

    if (on)
    {
        if (g->unk12754 == g->unk127A4)
        {
            g->unk127AD = 1;
            aiPlayer2(g)->unk738->unkC = 1;
            playerMoveTo(aiPlayer2(g), &(&g->ais[i].p)->unk1E4);
            g->unk12750++;
        }
    }
}

void func_801215DC(Game *g, Car *cs, s32 b, s32 id)
{
    g->unk1241C[g->unk1270C] = cs;
    g->unk1268C[g->unk1270C] = b;
    g->unk126CC[g->unk1270C] = id;
    g->focus.unk24[g->unk1270C] = 0;
    cs->unkC = 0;
    g->unk1270C++;
}

void func_80121664(Game *g, s32 n, u8 v)
{
    s32 i;
    UDEC2 *q;
    Player *p;

    if (g->unk7D8 != 0)
    {
        for (i = 0; i < g->unk12750; i++)
        {
            q = FOLLOWER(g, i);
            p = PLAYER(g, n);
            if (q->unk3C == (s32)p->unk738)
            {
                g->ais[i].unk940 = v;
            }
        }
    }
}

s32 func_801216F0(Game *g, s32 id)
{
    s32 r = -1;
    s32 i;

    for (i = 0; i < g->unk12728; i++)
    {
        if (g->unk12718[i] == id)
        {
            r = i;
            break;
        }
    }
    return r;
}

s32 func_80121748(Game *g, s32 id)
{
    s32 r = -1;
    s32 i;

    for (i = 0; i < g->unk12750; i++)
    {
        if (g->unk12734[i] == id)
        {
            r = i;
            break;
        }
    }
    return r;
}

void func_801217A0(Game *g)
{
    s32 i;

    g->unk127A8 = 0;
    for (i = 0; i < g->unk12750; i++)
    {
        if ((&g->ais[i])->p.unk8C == 0)
        {
            if (g->ais[i].unk945 != 0)
            {
                g->unk127A8++;
            }
        }
    }
    if (g->unk7D8 != 0)
    {
        if (g->unk127DE != 0)
        {
            if (g->unk12790 != 0)
            {
                if (g->unk127E6 == 0)
                {
                    func_80121938(g);
                    g->unk127E6 = 1;
                }
                g->unk12790 -= (s16)timerGetFrameTicks();
                if (g->unk12790 <= 0)
                {
                    g->unk12790 = 0;
                }
            }
            else
            {
                func_80121A00(g);
            }
        }
        else if (g->unk127DF != 0)
        {
            func_80121C44(g);
        }
        else if (g->unk127E0 != 0)
        {
            func_8012224C(g);
        }
        else if (g->unk127E1 != 0)
        {
            func_80122398(g);
        }
        else
        {
            func_801223FC(g);
        }
    }
}

void func_80121938(Game *g)
{
    s32 i;

    for (i = 0; i < g->unk12750; i++)
    {
        func_800F6D3C((UDEC *)&g->ais[i], g->unk127A0);
        if (++g->unk127A0 >= 4)
        {
            g->unk127A0 = 0;
        }
        g->ais[i].unk947 = 0;
    }
}

void func_80121A00(Game *g)
{
    s32 i, d;
    s32 best, second, first, next;
    Player *p;
    Vec3 *lead;
    Camera *cam;

    g->unk12730 = 0;
    g->unk12600 = 0x7FFFFFFF;
    for (i = 0; i < g->unk12728; i++)
    {
        p = PLAYER(g, i);
        if (p->unk8C == 0)
        {
            d = p->unk790;
            if (d < g->unk12600)
            {
                g->unk12730 = i;
                g->unk12600 = d;
            }
        }
    }
    best = 0x7FFFFFFF;
    second = 0x7FFFFFFF;
    first = -1;
    next = -1;
    for (i = 0; i < g->unk12750; i++)
    {
        p = (Player *)(((i) * sizeof(AiPlayer) + (u32)(g)) + 0xC8F8);
        if (p->unk7C0 < 208)
        {
            if (p->unk8C == 0)
            {
                d = p->unk790;
                if (d < best)
                {
                    if (first >= 0)
                    {
                        second = best;
                        next = first;
                    }
                    first = i;
                    best = d;
                }
                else if (d < second)
                {
                    next = i;
                    second = d;
                }
                g->ais[i].unk939 = d < g->unk12600;
            }
        }
    }
    cam = &g->camera;
    lead = &cam->unk38->pos;
    for (i = 0; i < g->unk12750; i++)
    {
        Player *p = (Player *)(((i) * sizeof(AiPlayer) + (u32)(g)) + 0xC8F8);

        if (p->unk7C0 < 208)
        {
            if (i == first || i == next)
            {
                UDEC2 *f = (UDEC2 *)(((i) * sizeof(AiPlayer) + (u32)(g)) + 0xC8FC);
                UDEC *a = (UDEC *)&g->ais[i];

                f->unk4 = 3;
                f->unk54 = 11;
                f->unk30 = (s32)lead;
                p->unk780 = 0;
                UdecFollower(a)->unk6C = 0;
            }
            else if (((UDEC2 *)(((i) * sizeof(AiPlayer) + (u32)(g)) + 0xC8FC))->unk54 == 11)
            {
                ((UDEC2 *)(((i) * sizeof(AiPlayer) + (u32)(g)) + 0xC8FC))->unk54 = 0;
            }
            g->ais[i].unk93A = best < g->unk12600;
        }
    }
    g->unk127DF = 1;
}

#ifdef NON_MATCHING
void func_80121C44(Game *g)
{
    Camera *c = &g->camera;
    Player *p;
    s32 i, end;

    g->unk127DF = 0;
    g->unk127E6 = 0;
    if ((p = c->unk330) != 0)
    {
        end = 0;
        if (p->unk7B8 == 1)
        {
            end = 1;
        }
        else if (g->unk7D8 == 0)
        {
            end = 1;
        }
        if (end)
        {
            func_80121E70(g, p, 18);
        }
        else
        {
            for (i = 0; i < g->unk12750; i++)
            {
                if (((UDEC *)(((i) * sizeof(AiPlayer) + (u32)(g)) + 0xC8F8))->unk7C0 < 208)
                {
                    if (((UDEC *)(((i) * sizeof(AiPlayer) + (u32)(g)) + 0xC8F8))->unk82A != 0)
                    {
                        if (g->unk12355 == -1)
                        {
                            ((UDEC2 *)(((i) * sizeof(AiPlayer) + (u32)(g)) + 0xC8FC))->unk54 = 0;
                        }
                        else
                        {
                            UDEC2 *f = ((UDEC2 *)(((i) * sizeof(AiPlayer) + (u32)(g)) + 0xC8FC));
                            UDEC *a = (UDEC *)&g->ais[i];
                            s32 node;

                            f->unk30 = (s32)&g->unk122C8->pos;
                            ((UDEC *)(((i) * sizeof(AiPlayer) + (u32)(g)) + 0xC8F8))->unk81C = g->unk122C8->rot.vz;
                            f->unk4 = 3;
                            f->unk54 = 12;
                            ((UDEC *)(((i) * sizeof(AiPlayer) + (u32)(g)) + 0xC8F8))->unk780 = 0;
                            UdecFollower(a)->unk6C = 0;
                            node = func_801004E4(UdecFollower(a));
                            if (node != f->unk58)
                            {
                                f->unk5C = node;
                                func_800FF9C8(UdecFollower(a));
                            }
                        }
                        ((UDEC *)(((i) * sizeof(AiPlayer) + (u32)(g)) + 0xC8F8))->unk824[0] = 0;
                    }
                    else
                    {
                        func_800F6D3C((UDEC *)&g->ais[i], g->unk127A0);
                        g->unk127A0++;
                        if (g->unk127A0 > 3)
                        {
                            g->unk127A0 = 0;
                        }
                        g->ais[i].unk947 = 0;
                    }
                }
            }
        }
    }
}
#else
INCLUDE_ASM("asm/main/nonmatchings/world", func_80121C44);
#endif

void func_80121E70(Game *g, Player *p, s32 mode)
{
    s32 first, second;
    s32 i;
    UDEC *a;

    func_8012208C(g, p, &first, &second);
    if (first >= 0)
    {
        a = (UDEC *)&g->ais[first];
        a->unk8 = 3;
        a->unk58 = mode;
        a->unk34 = &p->unk1E4;
        a->unk780 = 0;
        func_800F5E1C(a, g->unk1241C[p->unk7C8]);
        if (a->unk6F != 0)
        {
            a->unk822 = 1;
        }
    }
    if (g->unk7D4 > 0)
    {
        a = (UDEC *)&g->ais[second];
        if (second >= 0)
        {
            a->unk8 = 3;
            a->unk58 = mode;
            a->unk34 = &p->unk1E4;
            a->unk780 = 0;
            func_800F5E1C(a, g->unk1241C[p->unk7C8]);
        }
    }
    for (i = 0; i < g->unk12750; i++)
    {
        a = (UDEC *)&g->ais[i];
        if (g->unk7D8 == 0)
        {
            if (&a->unk1A4 != &p->unk1A4 && i != first && i != second)
            {
                a->unk58 = 0;
            }
        }
        else
        {
            func_800F6D3C(a, g->unk127A0);
            g->unk127A0++;
            if (g->unk127A0 >= 4)
            {
                g->unk127A0 = 0;
            }
            a->unk947 = 0;
        }
    }
}

void func_8012208C(Game *g, Player *p, s32 *first, s32 *second)
{
    VECTOR at;
    Vec3 v;
    s32 i, d;
    s32 best, next;
    Player *a;

    v.vx = 0;
    v.vz = 0;
    if (p->unk7A4 > p->unkCC)
    {
        v.vy = 2400;
    }
    else
    {
        v.vy = 800;
    }
    mathMulTransVec(&p->unk738->mat, (VECTOR *)&v, &at);
    func_80124FC8(&p->unk1E4, (Vec3 *)&at, (Vec3 *)&at);
    best = 0x7FFFFFFF;
    next = 0x7FFFFFFF;
    *first = -1;
    *second = -1;
    for (i = 0; i < g->unk12750; i++)
    {
        a = &g->ais[i].p;
        if (a->unk7C0 >= 0xD0)
        {
            continue;
        }
        if (p->unk7C8 != a->unk7C8)
        {
            if (a->unk8C != 0)
            {
                continue;
            }
            if (a->unk82A != 0)
            {
                d = 0x7FFFFFFF;
            }
            else
            {
                d = func_80125094(&a->unk1E4, (Vec3 *)&at);
            }
            if (d < best)
            {
                if (*first >= 0)
                {
                    next = best;
                    *second = *first;
                }
                *first = i;
                best = d;
            }
            else if (d < next)
            {
                *second = i;
                next = d;
            }
        }
    }
}

static inline void followSet6C(UDEC2 *p, s16 v) { p->unk6C = v; }
void func_8012224C(Game *g)
{
    Camera *c = &g->camera;
    Player *t;
    s32 i;

    g->unk127E1 = 1;
    t = c->unk330;
    if (t != 0 && t->unk7B8 == 1)
    {
        for (i = 0; i < g->unk12750; i++)
        {
            UDEC *a = (UDEC *)&g->ais[i];

            if (a->unk7C0 < 0xD0)
            {
                if (t->unk80C > 3)
                {
                    a->unk8 = 3;
                    followSet6C(UdecFollower(a), 1);
                    if (t->unk7B8 == 1)
                    {
                        a->unk58 = 18;
                    }
                    else
                    {
                        a->unk58 = 16;
                    }
                    func_800F5E1C(a, g->unk1240C[t->unk7D0]);
                    a->unk34 = &t->unk1E4;
                    a->unk780 = 0;
                }
            }
        }
    }
}

void func_80122398(Game *g)
{
    Camera *cam = &g->camera;
    Player *p;

    g->unk127E1 = 0;
    g->unk1275C = 180;
    p = cam->unk330;
    if (p && p->unk7B8 == 1)
    {
        func_80121E70(g, p, 0x12);
    }
}

static inline UDEC *hunter(Game *g) { return g->unk124D8; }
static inline UDEC *hunterNext(Game *g) { return g->unk124DC; }
static inline s32 aiSpent(UDEC *a) { return a->unk918 > a->unk91C; }
void func_801223FC(Game *g)
{
    Player *p = func_80122E88(g);
    s32 pick;

    if (p != 0)
    {
        pick = 0;
        if (hunter(g) != 0)
        {
            s32 lost;

            if (func_800FD498(hunter(g)) != 0)
            {
                g->unk1279C = 0;
            }
            else
            {
                g->unk1279C += timerGetFrameTicks();
            }
            lost = 0;
            if (hunter(g)->unk8C != 0)
            {
                lost = 1;
            }
            else if (aiSpent(hunter(g)))
            {
                lost = 1;
            }
            if (lost)
            {
                pick = 1;
                hunter(g)->unk918 = 0;
            }
            else if (hunter(g)->unk8F8 == 0)
            {
                s32 pair = g->unk12754 > 1 && hunterNext(g) != 0 && hunter(g)->unk7C0 < 208;

                if (pair)
                {
                    s32 swap = 0;

                    if (hunterNext(g)->unk945 != 0)
                    {
                        swap = 1;
                    }
                    else if (hunterNext(g)->unk788 < hunter(g)->unk788 + 800)
                    {
                        swap = 1;
                    }
                    if (swap)
                    {
                        pick = 1;
                    }
                    else if (hunter(g)->unk8 != 1)
                    {
                        hunter(g)->unk8 = 1;
                        hunter(g)->unk58 = 4;
                        hunter(g)->unk780 = 0;
                    }
                }
            }
            else if (hunter(g)->unk788 > g->unk12684)
            {
                if (g->unk1279C > 600)
                {
                    pick = 1;
                }
            }
        }
        else
        {
            pick = 1;
        }
        if (pick)
        {
            s32 live = hunter(g) != 0 && hunter(g)->unk7C0 < 208;

            if (live)
            {
                hunter(g)->unk942 = 0;
                if (hunter(g)->unk58 > 15)
                {
                    hunter(g)->unk8 = 1;
                    hunter(g)->unk58 = 2;
                    hunter(g)->unk780 = 0;
                    s32 n = func_800FF828(hunter(g)->unk44, &hunter(g)->unk1E4);

                    hunter(g)->unk64 = n;
                    func_800F7E84(hunter(g));
                }
            }
            g->unk124D8 = 0;
            func_8012277C(g, p);
            g->unk1279C = 0;
            if (hunter(g) != 0)
            {
                g->unk12684 = hunter(g)->unk788 + 1600;
            }
        }
        if (hunter(g) != 0)
        {
            if (hunter(g)->unk788 + 3200 < g->unk12684)
            {
                g->unk12684 = hunter(g)->unk788 + 3200;
            }
        }
        func_80122904(g, p);
        func_80122C74(g);
    }
}

void func_8012277C(Game *g, Player *p)
{
    if (g->unk12754 == 1)
    {
        if (g->unk124D8 != 0 && g->unk124D8->unk58 == 18)
        {
            g->unk124DC = g->unk124D8;
        }
        else
        {
            g->unk124DC = 0;
        }
    }
    if (g->unk124DC != 0)
    {
        g->unk124D8 = g->unk124DC;
        g->unk12798 = g->unk124D8->unk7D0;
        g->unk124D8->unk8 = 3;
        g->unk124D8->unk58 = 18;
        g->unk124D8->unk942 = 1;
        g->unk124D8->unk34 = &p->unk1E4;
        g->unk124D8->unk780 = 0;
        g->unk124D8->unk8F0 = 0;
        g->unk124D8->unk8F8 = g->unk124D8->unk8FC + (rand() & 1);
        g->unk124D8->unk8F4 = 0;
        func_800F5E1C(g->unk124D8, g->unk1240C[p->unk7D0]);
        g->unk124D8->unk918 = 0;
        func_801253C8(&g->unk7C8, &p->unk1E4);
    }
}

static inline s32 hasMoved(Game *g, Player *p)
{
    if (g->unk124DC == 0)
    {
        return 1;
    }
    if (func_801250C8(&p->unk1E4, &g->unk7C8) > 800)
    {
        func_801253C8(&g->unk7C8, &p->unk1E4);
        return 1;
    }
    return 0;
}
void func_80122904(Game *g, Player *p)
{
    s32 i, ok;
    s32 *b;
    s32 on, hunted;
    Vec3 w, v;
    s32 best, who, d;
    Player *q;
    Player *r;

    if (g->unk12754 < 2)
    {
        if (g->unk124D8 == 0)
        {
            for (i = 0; i < g->unk12750; i++)
            {
                on = 0;
                r = (Player *)((u8 *)g + i * 0x958 + 0xC8F8);
                if (r->unk8C == 0)
                {
                    on = r->unk82A == 0;
                }
                if (on)
                {
                    g->unk124DC = (UDEC *)&g->ais[i];
                    func_8012277C(g, p);
                    g->unk124DC = 0;
                    break;
                }
            }
        }
    }
    else
    {
        if (hasMoved(g, p))
        {
            v.vx = 0;
            v.vz = 0;
            if (p->unk7A4 > p->unkCC)
            {
                v.vy = 2400;
            }
            else
            {
                v.vy = 800;
            }
            mathMulTransVec(&p->unk738->mat, (VECTOR *)&v, (VECTOR *)&w);
            func_80124FC8(&p->unk1E4, &w, &w);
            best = 0x7FFFFFFF;
            who = -1;
            for (i = 0; i < g->unk12750; i++)
            {
                q = (Player *)((u8 *)g + i * 0x958 + 0xC8F8);
                if (q->unk7C0 < 208)
                {
                    if (p->unk7C8 != q->unk7C8)
                    {
                        if (q->unk8C == 0)
                        {
                            if (q->unk82A)
                            {
                                d = 0x7FFF;
                            }
                            else
                            {
                                b = (s32 *)((u8 *)g + i * 0x958 + 0xC8FC);
                                if (b[1] == 1)
                                {
                                    d = 64000;
                                }
                                else
                                {
                                    hunted = 0;
                                    if (g->unk124D8)
                                    {
                                        hunted = ((Player *)g->unk124D8)->unk7C8 == q->unk7C8;
                                    }
                                    if (hunted)
                                    {
                                        d = 0x7FFF;
                                    }
                                    else if (q->unk828)
                                    {
                                        d = 0x7FFF;
                                    }
                                    else
                                    {
                                        d = func_80125094(&g->ais[i].p.unk1E4, &w);
                                    }
                                }
                            }
                            if (d < best)
                            {
                                who = i;
                                best = d;
                            }
                        }
                    }
                }
            }
            if (who >= 0)
            {
                g->unk124DC = (UDEC *)&g->ais[who];
            }
        }
    }
    ok = 0;
    if (g->unk124DC)
    {
        if (g->unk124D8)
        {
            ok = ((Player *)g->unk124DC)->unk7C0 == ((Player *)g->unk124D8)->unk7C0;
        }
    }
    if (ok)
    {
        g->unk124DC = 0;
    }
}

void func_80122C74(Game *g)
{
    s32 i, n, ready;
    UDEC *a;

    if (g->unk12754 >= 2)
    {
        n = 0;
        for (i = 0; i < g->unk12750; i++)
        {
            if ((((UDEC2 *)&((UDEC *)&g->ais[i])->unk4))->unk54 == 8)
            {
                n++;
            }
        }
        if (n == 0)
        {
            for (i = 0; i < g->unk12750; i++)
            {
                if ((g->ais + i)->p.unk10C < 25)
                {
                    if (func_800F7F9C((UDEC *)&g->ais[i]) != 0)
                    {
                        break;
                    }
                }
            }
        }
    }
    if (g->unk12754 >= 2)
    {
        for (i = 0; i < g->unk12750; i++)
        {
            a = (UDEC *)&g->ais[i];
            if (a->unk7C0 < 0xD0)
            {
                if (a->unk947 != 0 && a->unk8C == 0 && a->unk942 == 0 && a->unk58 != 18)
                {
                    func_800F6D3C(a, g->unk127A0);
                    g->unk127A0++;
                    if (g->unk127A0 > 3)
                    {
                        g->unk127A0 = 0;
                    }
                    a->unk947 = 0;
                }
            }
        }
    }
}

/* the player with the most of unk10C */
Player *func_80122E88(Game *g)
{
    Player *r;

    if (!g->unk7D8)
    {
        Camera *c = &g->camera;

        r = c->unk330;
    }
    else
    {
        s32 best = 0;
        s32 i;

        r = 0;
        for (i = 0; i < g->unk12728; i++)
        {
            if ((g->players + i)->unk10C > best)
            {
                r = g->players + i;
                best = (g->players + i)->unk10C;
            }
        }
    }
    return r;
}

static inline Car *ViewCar(Hud *v, s32 i) { return v->unk390[i]; }

s32 func_80122F24(Game *g, Vec3 *pos, s32 range, s32 *dist)
{
    Hud *v = (Hud *)&g->unk6220;
    s32 found = 0;
    s32 n = v->unk3CC;
    s32 i;

    for (i = 0; i < n && !found; i++)
    {
        Car *cs = ViewCar(v, i);
        Vec3 d;
        s32 ang;

        func_80125050(&cs->pos, pos, &d);
        *dist = func_801250C8(&d, 0);
        if (*dist < 800)
        {
            found = 1;
        }
        else if (*dist < range)
        {
            ang = ratan2(d.vx, d.vy) - cs->rot.vz;
            mathBoundAngle(&ang);
            if (__builtin_abs(ang) < 568)
            {
                found = 1;
            }
        }
    }
    return found;
}

void func_80123058(Game *g, s32 i, s32 who)
{
    Player *p;
    Hud *h;
    s32 n;

    g->unk12710[i] = who;
    if (g->focus.unk24[who] == 1)
    {
        n = func_801216F0(g, who);
        p = &g->players[n];
    }
    else
    {
        n = func_80121748(g, who);
        p = &g->ais[n].p;
    }
    h = (Hud *)&g->unk6220;
    func_80101150(h, i, p);
    func_80101750(h, i, 1);
}

void func_8012313C(Game *g)
{
    Vec3 d;
    VECTOR n;
    s32 i, j;

    for (i = 0; i < g->unk1270C; i++)
    {
        for (j = 0; j < g->unk1270C; j++)
        {
            if (i != j)
            {
                func_80125050(&g->unk1241C[j]->pos, &g->unk1241C[i]->pos, &d);
                g->unk12500[i][j] = func_80125094(&d, 0);
                while (d.vx > 0x3FFF || d.vx < -0x3FFF || d.vy > 0x3FFF || d.vy < -0x3FFF || d.vz > 0x3FFF || d.vz < -0x3FFF)
                {
                    d.vx >>= 2;
                    d.vy >>= 2;
                    d.vz >>= 2;
                }
                VectorNormal((VECTOR *)&d, &n);
                func_80125050(&g->unk0[i][j], (Vec3 *)&n, &g->unk300[i][j]);
                func_801253C8(&g->unk0[i][j], (Vec3 *)&n);
            }
        }
        g->unk124E0[i] = func_80125094(&g->unk600[i], &g->unk1241C[i]->pos);
        func_801253C8(&g->unk600[i], &g->unk1241C[i]->pos);
    }
}

s32 func_801233B4(Game *g, s32 id)
{
    s32 r = -1;
    s32 i;

    for (i = 0; i < g->unk1270C; i++)
    {
        if (g->unk126CC[i] == id)
        {
            r = i;
            break;
        }
    }
    return r;
}

s32 func_8012340C(Game *g, s32 id)
{
    s32 r = -1;
    s32 i;

    for (i = 0; i < g->unk1270C; i++)
    {
        if ((s32)g->unk1241C[i] == id)
        {
            r = i;
            break;
        }
    }
    return r;
}

s32 func_80123464(Game *g, s32 i, s32 j)
{
    return g->unk12500[i][j];
}

Vec3 *func_80123488(Vec3 (*tab)[8], s32 i, s32 j)
{
    return &tab[i][j];
}

void func_801234AC(Game *g, s32 a, s32 b)
{
    s32 i;

    for (i = 0; i < g->unk1278C; i++)
    {
        if (b == g->unk124A8[i] || a == g->unk12764[i])
        {
            return;
        }
    }
    g->unk124A8[g->unk1278C] = b;
    g->unk12764[g->unk1278C] = a;
    g->unk1278C++;
}

/* how far each of the marked things moved, and where it is now */
void func_80123568(Game *g)
{
    s32 i;

    for (i = 0; i < g->unk1278C; i++)
    {
        g->unk12654[i] = func_80125094(&g->unk750[i], &((Car *)g->unk124A8[i])->pos);
        func_801253C8(&g->unk750[i], &((Car *)g->unk124A8[i])->pos);
    }
}

s32 func_80123630(Game *g, s32 id)
{
    s32 i;
    s32 r = 0;

    for (i = 0; i < g->unk1278C; i++)
    {
        if (g->unk12764[i] == id)
        {
            r = g->unk12654[i];
            break;
        }
    }
    return r;
}

s32 func_80123694(Game *g, s32 id)
{
    s32 found = 0;
    s32 r = 0;
    s32 i;

    for (i = 0; i < g->unk1270C && found == 0; i++)
    {
        if ((s32)g->unk1241C[i] == id)
        {
            r = g->unk124E0[i];
            found = 1;
        }
    }
    if (found == 0)
    {
        for (i = 0; i < g->unk12760 & found == 0; i++)
        {
            if ((s32)g->unk12458[i] == id)
            {
                r = g->unk12604[i];
                found = 1;
            }
        }
    }
    return r;
}

void func_8012376C(Game *g, Car *cs, u8 v)
{
    s32 i;

    for (i = 0; i < g->unk12760; i++)
    {
        if (cs == g->unk12458[i])
        {
            return;
        }
    }
    for (i = 0; i < g->unk1270C; i++)
    {
        if (cs == g->unk1241C[i])
        {
            if ((cs->obj->hdr.word & 0xFFF0) != 0x2120)
            {
                return;
            }
        }
    }
    g->unk12458[g->unk12760] = cs;
    g->unk127CA[g->unk12760] = v;
    g->unk12760++;
}

void func_80123878(Game *g)
{
    s32 i;

    for (i = 0; i < g->unk12760; i++)
    {
        g->unk12604[i] = func_80125094(&g->unk660[i], &g->unk12458[i]->pos);
        func_801253C8(&g->unk660[i], &g->unk12458[i]->pos);
    }
}

s32 func_80123940(Game *g, Player *p, s32 b, Vec3 *pos, SVECTOR *rot)
{
    s32 range[2];
    s32 dist;
    s32 r;

    func_8014B7D8(g->unk496C, b, range);
    if (D_801C37A4 != 0)
    {
        dist = 0;
        r = func_80123A68(g, p, pos, rot, range, &dist);
        if (r == 0)
        {
            if (p->unk7B8 == 1 || p->unk82A == 0)
            {
                r = func_80123E88(g, pos, rot, range, dist);
            }
        }
    }
    else
    {
        r = func_80123E88(g, pos, rot, range, 0);
        if (r == 0)
        {
            r = func_80123A68(g, p, pos, rot, range, &dist);
        }
    }
    return r;
}

static inline Player *nthPlayer(Player *p, s32 i) { return p + i; }
static inline AiPlayer *nthAi(AiPlayer *p, s32 i) { return p + i; }
static inline s32 smaxA(s32 a, s32 b)
{
    if (a < b)
    {
        a = b;
    }
    return a;
}
s32 func_80123A68(Game *g, Player *p, Vec3 *pos, SVECTOR *rot, s32 *range, s32 *dist)
{
    s32 best = 0x7FFFFFFF;
    s32 found = 0;
    s32 i;

    for (i = 0; i < g->unk1270C; i++)
    {
        VECTOR n, r;
        VECTOR v;
        Player *q;
        s32 d, m, lim, e, act;
        s32 on;
        u8 ok;

        if (g->unk1241C[i])
        {
            ok = 1;
            if (g->focus.unk24[i] == 1)
            {
                q = nthPlayer(g->players, g->unk126EC[i]);
            }
            else
            {
                q = &nthAi(g->ais, g->unk126EC[i])->p;
            }
            if (q->unk10C > 0)
            {
                if (p)
                {
                    if (p->unk7C0 == g->unk1268C[i])
                    {
                        if (p->unk78 == q->unk78)
                        {
                            ok = 0;
                        }
                    }
                    on = 0;
                    if (g->unk7D8 == 3)
                    {
                        on = q->unk7B8 == 1;
                    }
                    if (on)
                    {
                        ok = 0;
                    }
                }
            }
            else
            {
                ok = 0;
            }
            if (ok)
            {
                func_80125050(pos, &g->unk1241C[i]->pos, (Vec3 *)&v);
                d = func_80125094((Vec3 *)&v, 0);
                on = 0;
                if (*dist)
                {
                    on = range[1] < d;
                }
                if (!on)
                {
                    while (v.vx > 16383 || v.vx < -16383 || v.vy > 16383 || v.vy < -16383 || v.vz > 16383 || v.vz < -16383)
                    {
                        v.vx >>= 2;
                        v.vy >>= 2;
                        v.vz >>= 2;
                    }
                    VectorNormal(&v, &n);
                    func_8012538C(rot, &r);
                    func_80125050((Vec3 *)&n, (Vec3 *)&r, (Vec3 *)&v);
                    v.vx = ABS(v.vx);
                    v.vy = ABS(v.vy);
                    v.vz = ABS(v.vz);
                    m = v.vy;
                    if (v.vx >= m)
                    {
                        m = v.vx;
                    }
                    m = smaxA(m, v.vz);
                    act = 0;
                    lim = range[0];
                    if (g->focus.unk24[i] == 1)
                    {
                        act = p->unk7B8 == 2;
                    }
                    if (act)
                    {
                        if (g->unk7D4 == 0)
                        {
                            lim >>= 1;
                        }
                    }
                    if (m < lim)
                    {
                        *dist = 1;
                        if (d < range[1])
                        {
                            if (d < best)
                            {
                                e = d + d * m / lim;
                                if (e < best)
                                {
                                    best = e;
                                    found = (s32)g->unk1241C[i];
                                }
                            }
                        }
                    }
                }
            }
        }
    }
    return found;
}

s32 func_80123E88(Game *g, Vec3 *pos, SVECTOR *rot, s32 *range, s32 dist)
{
    VECTOR n;
    Vec3 dir, d;
    s32 best = 0x7FFFFFFF;
    s32 i, r, m, lim, n2;
    Car *found = 0;

    for (i = 0; i < g->unk12760; i++)
    {
        if (g->unk12458[i]->unkC != 0)
        {
            func_80125050(pos, &g->unk12458[i]->pos, &d);
            r = func_80125094(&d, 0);
            if (dist != 0)
            {
                r *= 16;
            }
            else if (g->unk12458[i]->obj->hdr.f.type != 0x212)
            {
                if (g->unk127CA[i] != 0)
                {
                    r *= 2;
                }
                else
                {
                    r *= 4;
                }
            }
            if (range[1] >= r)
            {
                while (d.vx > 0x3FFF || d.vx < -0x3FFF || d.vy > 0x3FFF || d.vy < -0x3FFF || d.vz > 0x3FFF || d.vz < -0x3FFF)
                {
                    d.vx >>= 2;
                    d.vy >>= 2;
                    d.vz >>= 2;
                }
                VectorNormal((VECTOR *)&d, &n);
                func_8012538C(rot, &dir);
                func_80125050((Vec3 *)&n, &dir, &d);
                d.vx = ABS(d.vx);
                d.vy = ABS(d.vy);
                d.vz = ABS(d.vz);
                m = d.vx < d.vy ? d.vy : d.vx;
                m = m < d.vz ? d.vz : m;
                lim = range[0];
                lim = lim * 3 >> 2;
                if (m < lim)
                {
                    n2 = r + r * m / lim;
                    if (n2 < best)
                    {
                        best = n2;
                        found = g->unk12458[i];
                    }
                }
            }
        }
    }
    return (s32)found;
}

void func_801241AC(Vec3 *from, s32 speed, Car *cs, Vec3 *out)
{
    Vec3 v;
    VECTOR w;
    s32 dist = func_80125094(from, &cs->pos);
    s32 vel = func_80123694(D_801C34EC, (s32)cs) / (s16)timerGetFrameTicks();
    s32 t;

    if (speed != 0)
    {
        t = dist / speed;
    }
    else
    {
        t = dist;
    }
    if (dist < 2400)
    {
        vel = vel * dist / 2400;
    }
    v.vx = 0;
    v.vy = vel * t;
    v.vz = 0;
    mathMulTransVec(&cs->mat, (VECTOR *)&v, &w);
    out->vx = cs->pos.vx + w.vx;
    out->vy = cs->pos.vy + w.vy;
    out->vz = cs->pos.vz + w.vz;
}

s32 func_8012430C(s32 unused, Player *a, Player *b, s32 speed)
{
    Vec3 pa, pb;
    s32 d;

    d = func_801250C8(&a->unk1E4, &b->unk1E4);
    if (speed != 0)
    {
        speed = d / speed;
    }
    else
    {
        speed = d;
    }
    speed /= (s16)timerGetFrameTicks();
    pa.vx = a->unk1E4.vx + a->unk244.vx * speed;
    pa.vy = a->unk1E4.vy + a->unk244.vy * speed;
    pa.vz = a->unk1E4.vz + a->unk244.vz * speed;
    pb.vx = b->unk1E4.vx + b->unk244.vx * speed;
    pb.vy = b->unk1E4.vy + b->unk244.vy * speed;
    pb.vz = b->unk1E4.vz + b->unk244.vz * speed;
    return func_801250C8(&pa, &pb);
}

/* the far corner opposite to a player */
void func_80124480(Game *g, s32 i, Vec3 *out)
{
    out->vx = 16000;
    out->vy = 16000;
    out->vz = 3200;
    if ((g->players + i)->unk1E4.vx > 0)
    {
        out->vx = -out->vx;
    }
    if ((g->players + i)->unk1E4.vy > 0)
    {
        out->vy = -out->vy;
    }
}

/* the player or computer player i */
Player *func_801244FC(Game *g, s32 i)
{
    if (g->focus.unk24[i] == 1)
    {
        Player *p = g->players;

        return &p[g->unk126EC[i]];
    }
    else
    {
        AiPlayer *a = g->ais;

        return &a[g->unk126EC[i]].p;
    }
}

Player *func_80124584(Game *g, s32 id, s32 v)
{
    Player *p = 0;
    s32 i;
    Player *ps, *q;

    for (i = 0; i < g->unk1270C; i++)
    {
        if (g->unk1268C[i] == id)
        {
            if (g->focus.unk24[i] == 1)
            {
                ps = g->players;
                q = &ps[g->unk126EC[i]];
                if (q->unk78 == v)
                {
                    p = &g->players[g->unk126EC[i]];
                    break;
                }
            }
            else
            {
                p = &g->ais[g->unk126EC[i]].p;
            }
        }
    }
    return p;
}

Player *func_8012468C(Game *g, Vec3 *pos, Car *cs)
{
    s32 best = 0x7FFFFFFF;
    s32 i, d, on;
    Player *r = 0;
    Player *p;
    Player *ps;
    AiPlayer *as;

    for (i = 0; i < g->unk1270C; i++)
    {
        on = g->unk1241C[i] != 0 && ((Car *)g->unk1241C[i])->unkC != 0 && (Car *)g->unk1241C[i] != cs;
        if (on)
        {
            if (g->focus.unk24[i] == 1)
            {
                ps = g->players;
                p = &ps[g->unk126EC[i]];
            }
            else
            {
                as = g->ais;
                p = &as[g->unk126EC[i]].p;
            }
            if (p != 0)
            {
                d = func_801250C8(pos, &p->unk1E4);
                if (d < best)
                {
                    best = d;
                    r = p;
                }
            }
        }
    }
    return r;
}

Player *func_80124820(Game *g, Vec3 *pos, SVECTOR *rot, Player *skip, s32 range)
{
    s32 best = 0x7FFFFFFF;
    Player *found = 0;
    s32 i, ok, dist, ang;
    Player *p, *pl;
    AiPlayer *ai;
    Vec3 d;

    for (i = 0; i < g->unk1270C; i++)
    {
        ok = g->unk1241C[i] != 0 && g->unk1241C[i]->unkC != 0 && g->unk1241C[i] != (Car *)skip;
        if (ok)
        {
            if (g->focus.unk24[i] == 1)
            {
                pl = g->players;
                p = &pl[g->unk126EC[i]];
            }
            else
            {
                ai = g->ais;
                p = &ai[g->unk126EC[i]].p;
            }
            if (p != 0)
            {
                func_80125050(pos, &p->unk1E4, &d);
                dist = func_801250C8(&d, 0);
                if (dist < best && dist < range)
                {
                    ang = rot->vz - ratan2(d.vx, d.vy);
                    mathBoundAngle(&ang);
                    if (ABS(ang) < 910)
                    {
                        best = dist;
                        found = p;
                    }
                }
            }
        }
    }
    return found;
}

u8 func_80124A30(Game *g, s32 id, s32 *out)
{
    u8 found = 0;
    s32 i;

    for (i = 0; i < g->unk1270C; i++)
    {
        if ((s32)g->unk1241C[i] == id)
        {
            found = 1;
            *out = i;
            break;
        }
    }
    return found;
}

s32 func_80124A94(Game *g, s32 id, s32 *out)
{
    u8 found = 0;
    s32 i;

    for (i = 0; i < g->unk1270C; i++)
    {
        if (g->unk126CC[i] == id)
        {
            found = 1;
            *out = i;
            break;
        }
    }
    return found;
}

s32 func_80124AF8(void *gp, s32 slot)
{
    Game *g = (Game *)gp;
    s8 found = 0;
    s32 i;

    for (i = 0; i < g->unk12750; i++)
    {
        if (g->ais[i].pad948[4])
        {
            s32 *q = (s32 *)((u8 *)g + i * 0x958 + 0xC8FC);
            if (q[21] == 1)
            {
                if (q[12] == *(s32 *)((u8 *)g + 0x15CC) + slot * 32)
                {
                    found = 1;
                    break;
                }
            }
        }
    }
    return found;
}

void func_80124B80(Game *g, s32 event)
{
    g->unk127AE[0] = 1;
    g->unk127AE[1] = 1;
    if (func_80126E2C(g, g->unk12688))
    {
        g->unk127AE[0] = 0;
        g->unk127AE[1] = 0;
        return;
    }
    switch (g->unk7D8)
    {
    case 1:
        if (event == 4)
        {
            g->unk127AE[0] = 0;
        }
        break;
    case 3:
        g->unk127AE[0] = 0;
        g->unk127AE[1] = 0;
        if (event == 1)
        {
            g->unk127AE[0] = 1;
        }
        else if (event == 2)
        {
            g->unk127AE[1] = 1;
        }
        break;
    }
}

/* the path point nearest to v */
void func_80124C4C(Game *g, Vec3 *v, Vec3 *out)
{
    GamePath *path = &g->path;

    func_801253C8(out, &path->pts[func_800FF2B0(path, v, func_800FF594(path, v))].pos);
}

Focus *func_80124CBC(Game *g)
{
    Focus *f = &g->focus;

    memset(f, 0, 0x24);
    return f;
}

/* a random point within dx, dy, dz of another */
void func_80124CF4(Vec3 *out, Vec3 *in, s32 dx, s32 dy, s32 dz)
{
    out->vx = in->vx + (rand() & (dx * 2 + 1)) - dx;
    out->vy = in->vy + (rand() & (dy * 2 + 1)) - dy;
    out->vz = in->vz + (rand() & (dz * 2 + 1)) - dz;
}

s32 func_80124DAC(s16 x, s16 y)
{
    s32 v;
    s32 d = 128 - (u8)func_8016BE78(x, y);

    if (d > 120)
    {
        d = 120;
    }
    else if (d < -120)
    {
        d = -120;
    }
    else if (ABS(d) < 32)
    {
        d = 0;
    }
    if (d != 0)
    {
        if (d > 90)
        {
            v = d - 90;
            d = v * 38 / 30 + 90;
            if (d > 127)
            {
                d = 127;
            }
        }
        else if (d > 0)
        {
            v = 90 - d;
            d = 90 - v * 90 / 58;
            if (d < 0)
            {
                d = 0;
            }
        }
        else if (d > -90)
        {
            v = -90 - d;
            d = -90 - v * 90 / 58;
            if (d > 0)
            {
                d = 0;
            }
        }
        else
        {
            v = d + 90;
            d = v * 38 / 30 - 90;
            if (d < -127)
            {
                d = -127;
            }
        }
    }
    return d;
}

void func_80124F78(SVECTOR *a, Vec3 *b, Vec3 *out)
{
    out->vx = a->vx + b->vx;
    out->vy = a->vy + b->vy;
    out->vz = a->vz + b->vz;
}

void func_80124FC8(Vec3 *a, Vec3 *b, Vec3 *out)
{
    out->vx = a->vx + b->vx;
    out->vy = a->vy + b->vy;
    out->vz = a->vz + b->vz;
}

void func_8012500C(SVECTOR *a, SVECTOR *b, SVECTOR *out)
{
    out->vx = a->vx + b->vx;
    out->vy = a->vy + b->vy;
    out->vz = a->vz + b->vz;
}

void func_80125050(Vec3 *from, Vec3 *to, Vec3 *out)
{
    out->vx = to->vx - from->vx;
    out->vy = to->vy - from->vy;
    out->vz = to->vz - from->vz;
}

s32 func_80125094(Vec3 *p, Vec3 *v)
{
    Vec3 zero;

    if (v == 0)
    {
        v = &zero;
        zero.vx = zero.vy = zero.vz = 0;
    }
    return func_8016FDC4(p, v);
}

s32 func_801250C8(Vec3 *p, Vec3 *v)
{
    Vec3 zero;

    if (v == 0)
    {
        v = &zero;
        zero.vx = zero.vy = zero.vz = 0;
    }
    return func_8016FEA4(p, v);
}

void func_801250FC(Vec3 *from, Vec3 *to, VECTOR *out)
{
    Vec3 d;

    func_80125050(from, to, &d);
    func_80125130((VECTOR *)&d, out);
}

/* pitch and yaw of a direction */
void func_80125130(VECTOR *in, VECTOR *out)
{
    Vec3 zero;
    s32 dist;

    zero.vx = zero.vy = zero.vz = 0;
    dist = func_8016FEA4((Vec3 *)in, &zero);
    if (!in->vy)
    {
        in->vy = 1;
    }
    if (!dist)
    {
        dist = 1;
    }
    out->vx = -ratan2(in->vz, dist);
    out->vy = 0;
    out->vz = ratan2(in->vx, in->vy);
}

void func_801251C0(void *a, void *b)
{
    VECTOR w;
    VECTOR v;

    func_80125420(&v, a);
    func_80125130(&v, &w);
    func_801253F4(b, &w);
}

/* the direction angles point in, as a unit vector */
void func_80125214(VECTOR *in, void *out)
{
    VECTOR v;
    Vec3 a;

    if (__builtin_abs(in->vx) > 1024)
    {
        a.vx = in->vx + 2048;
        a.vy = in->vy;
        a.vz = in->vz + 2048;
        mathBoundVector((VECTOR *)&a);
        v.vx = rsin(a.vz);
        v.vy = rcos(a.vz);
        v.vz = rsin(a.vx);
    }
    else
    {
        v.vx = rsin(in->vz);
        v.vy = rcos(in->vz);
        v.vz = rsin(in->vx);
    }
    while (v.vx > 16383 || v.vx < -16383 || v.vy > 16383 || v.vy < -16383 || v.vz > 16383 || v.vz < -16383)
    {
        v.vx >>= 2;
        v.vy >>= 2;
        v.vz >>= 2;
    }
    VectorNormal(&v, (VECTOR *)out);
}

void func_8012538C(void *a, void *b)
{
    VECTOR v;

    func_80125420(&v, a);
    func_80125214(&v, b);
}

void func_801253C8(Vec3 *dst, Vec3 *src)
{
    dst->vx = src->vx;
    dst->vy = src->vy;
    dst->vz = src->vz;
}

void func_801253F4(void *b, VECTOR *in)
{
    SVECTOR *out = (SVECTOR *)b;

    out->vx = in->vx;
    out->vy = in->vy;
    out->vz = in->vz;
}

void func_80125420(VECTOR *out, void *a)
{
    SVECTOR *in = (SVECTOR *)a;

    out->vx = in->vx;
    out->vy = in->vy;
    out->vz = in->vz;
}

void func_80125464(SVECTOR *dst, SVECTOR *src)
{
    dst->vx = src->vx;
    dst->vy = src->vy;
    dst->vz = src->vz;
}

void func_80125490(s32 *dst, s32 *src)
{
    memCopyWords(dst, src, 8);
}

/* clamp to [-limit, limit] */
s32 func_801254B0(s32 v, s32 limit)
{
    if (v < -limit)
    {
        v = -limit;
    }
    else if (v > limit)
    {
        v = limit;
    }
    return v;
}

void func_801254DC(Vec3 *v, s32 x, s32 y, s32 z)
{
    v->vx = x;
    v->vy = y;
    v->vz = z;
}

void func_801254F0(Vec3 *v)
{
    v->vx = 0;
    v->vy = 0;
    v->vz = 0;
}

void func_80125504(SVECTOR *v)
{
    v->vx = 0;
    v->vy = 0;
    v->vz = 0;
}

void func_80125518(SVECTOR *v, s16 x, s16 y, s16 z)
{
    v->vx = x;
    v->vy = y;
    v->vz = z;
}

void func_8012552C(Vec3 *in, Vec3 *out, s32 i)
{
    Vec3 v;
    VECTOR w;
    s32 cx, cy;
    s32 dx, dy, z;
    Vec3 *o;
    MATRIX *m;

    viewGetCentre(i, &cx, &cy);
    dx = func_801797B4(i);
    dy = func_801797B4(i);
    o = func_80179278(i);
    m = (MATRIX *)func_8017929C(i);
    v.vx = in->vx + o->vx;
    v.vy = in->vy + o->vy;
    v.vz = in->vz + o->vz;
    mathMulVec(m, (VECTOR *)&v, &w);
    z = w.vz;
    if (z == 0)
    {
        z = 1;
    }
    out->vx = w.vx * dx / z + cx;
    out->vy = w.vy * dy / z + cy;
    out->vz = z;
}

void func_801256B0(HdpPoints *hp, s32 i, SVECTOR *out, Vec3 *n, VECTOR *v, s32 pct)
{
    VECTOR u;
    Vec3 p;
    s32 dot;

    func_801253C8(n, (Vec3 *)&hp->pts[i].nx);
    while (1)
    {
        s32 big = v->vx > 0x3FFF || v->vx < -0x3FFF || v->vy > 0x3FFF || v->vy < -0x3FFF || v->vz > 0x3FFF || v->vz < -0x3FFF;

        if (!big)
        {
            break;
        }
        v->vx >>= 2;
        v->vy >>= 2;
        v->vz >>= 2;
    }
    VectorNormal(v, &u);
    dot = (u.vx * n->vx + u.vy * n->vy + u.vz * n->vz) >> 12;
    p.vx = dot * n->vx >> 12;
    p.vy = dot * n->vy >> 12;
    p.vz = dot * n->vz >> 12;
    out->vx = u.vx - pct * p.vx / 100;
    out->vy = u.vy - pct * p.vy / 100;
    out->vz = u.vz - pct * p.vz / 100;
}

s32 func_801258F4(s32 kind)
{
    s32 n;

    switch (kind)
    {
    case 1:
        n = 72;
        break;
    case 2:
        n = 60;
        break;
    case 4:
        n = 46;
        break;
    case 6:
        n = 16;
        break;
    case 0:
    case 7:
        n = 53;
        break;
    case 8:
    case 13:
        n = 93;
        break;
    default:
        n = 0;
        break;
    }
    if (n == 0)
    {
        n = 46;
    }
    return n * (s16)timerGetFrameTicks();
}

s32 func_80125990(Game *g, Player *p)
{
    s32 r = 0;
    s32 i, a;
    Vec3 d;

    for (i = 0; i < g->unk12728; i++)
    {
        if ((g->players + i)->unk7C8 != p->unk7C8)
            if ((g->players + i)->unk74C != 0)
            {
                func_80125050(&p->unk1E4, &g->players[i].unk1E4, &d);
                if (func_801250C8(&d, 0) < 2800)
                {
                    a = p->unk1F8 - ratan2(d.vx, d.vy);
                    if (__builtin_abs(a) <= 112)
                    {
                        r = 1;
                        break;
                    }
                }
            }
    }
    return r;
}

void func_80125AC4(Game *g, Car *cs)
{
    g->unk122C8 = cs;
    g->unk122C8->unkC = 0;
}

void func_80125AE4(Game *g, s32 v)
{
    g->unk122CC = v;
}

void func_80125AF8(Game *g)
{
    s32 i;

    g->unk12320 = 0;
    g->unk12355 = -1;
    if (g->unk7D8 == 5)
    {
        g->unk12318 = 1250;
        g->unk1231C = 250;
    }
    else
    {
        g->unk12318 = 2500;
        g->unk1231C = 500;
    }
    for (i = 0; i < 16; i++)
    {
        g->unk12344[i] = 0;
    }
}

void func_80125B64(Game *g)
{
    s32 i;

    g->unk122C8 = 0;
    g->unk122CC = 0;
    if (g->unk7D8 == 5)
    {
        g->unk12318 = 1250;
        g->unk1231C = 250;
    }
    else
    {
        g->unk12318 = 2500;
        g->unk1231C = 500;
    }
    g->unk12354 = 0;
    g->unk12355 = -1;
    g->unk12357 = 0;
    g->unk12320 = 0;
    for (i = 0; i < 16; i++)
    {
        g->unk12344[i] = 0;
    }
    switch (g->unk12688)
    {
    case 0:
        g->unk12354 = 16;
        break;
    case 1:
        g->unk12354 = 13;
        break;
    case 2:
    case 8:
        g->unk12354 = 8;
        break;
    case 3:
    case 5:
        g->unk12354 = 11;
        break;
    case 6:
        g->unk12354 = 6;
        break;
    case 7:
        g->unk12354 = 9;
        break;
    case 9:
        g->unk12354 = 15;
        break;
    case 11:
        g->unk12354 = 7;
        break;
    }
}

void func_80125CD8(Game *g)
{
    g->unk122C8->unkC = 1;
    func_8016D6BC((AnimSteps *)g->unk122CC, 0);
    func_801253C8(&g->unk122C8->pos, &g->unk12208[g->unk12355]);
    func_80125518(&g->unk122C8->rot, 0, 0, g->unk12324[g->unk12355]);
    RotMatrixYXZ(&g->unk122C8->rot, &g->unk122C8->mat);
}

void func_80125DA4(Game *g)
{
    s32 i, k, on, near;
    Player *p;
    UDEC *a;
    Camera *cam;

    if (g->unk122C8 != 0)
    {
        g->unk12355 = -1;
        for (i = 0; i < 30; i++)
        {
            k = rand() % g->unk12354;
            on = g->unk12344[k] == 0 && g->unk122D8[k] <= g->unk12318;
            if (on)
            {
                near = g->unk12320 == 0 || func_801250C8(&g->unk122C8->pos, &g->unk12208[k]) > 8000;
                if (near)
                {
                    g->unk12355 = k;
                    break;
                }
            }
        }
        if (g->unk12355 == -1)
        {
            for (i = 0; i < g->unk12354; i++)
            {
                on = g->unk12344[i] == 0 && g->unk122D8[i] <= g->unk12318;
                if (on)
                {
                    g->unk12355 = i;
                    break;
                }
            }
        }
        on = g->unk12355 >= 0 && g->unk12320 < 6;
        if (on)
        {
            g->unk12318 += g->unk1231C;
            g->unk12320++;
            func_80125CD8(g);
            g->unk122D4 = 0;
        }
        else
        {
            g->unk12355 = -1;
            g->unk122C8->unkC = 0;
            for (i = 0; i < g->unk12750; i++)
            {
                if (((UDEC2 *)&((UDEC *)&g->ais[i])->unk4)->unk54 == 12)
                {
                    ((UDEC *)&g->ais[i])->unk824[1] = 0;
                    ((UDEC2 *)&((UDEC *)&g->ais[i])->unk4)->unk54 = 0;
                }
            }
        }
        cam = &g->camera;
        p = cam->unk330;
        a = (UDEC *)p;
        if (p != 0 && p->unk7B8 == 2)
        {
            if (g->unk12355 >= 0)
            {
                p->unk81C = g->unk122C8->rot.vz;
            }
            else
            {
                func_800F7E84(a);
            }
        }
    }
}

void func_801260E4(Game *g)
{
    Hud *hud;
    Vec3 pos;
    s32 i;

    g->unk12357 = 0;
    if (g->unk12355 >= 0)
    {
        hud = (Hud *)&g->unk6220;
        for (i = 0; i < hud->unk3CC; i++)
        {
            Player *q = hud->players[i];
            Player *p = q;

            func_801253C8(&pos, &g->unk122C8->pos);
            if ((func_80178A70() & 3) == 0)
            {
                if (D_801C34EC->unk11D2C == 0)
                {
                    if (ABS(p->unk1E4.vz - g->unk122C8->pos.vz) > 8000)
                    {
                        func_801254F0(&pos);
                    }
                    func_80108D60((Hud *)&D_801C34EC->unk6220, 1120, &pos, i, 0);
                }
                else
                {
                    g->unk122C8->unkC = 0;
                }
            }
        }
    }
}

void func_80126250(Game *game)
{
    s32 i;
    s32 n;
    s32 flag;
    s32 a;
    s32 b;
    s32 local;
    AiPlayer *hot;
    Camera *p;
    UDEC2 *sub;
    UDEC2 *sub2;
    s32 id;
    s32 v;

    local = game->unk127DF;
    if (D_801C37C4 != 0)
    {
        D_801C37C4 = 0;
        game->players[0].unk738->unkC = 0;
        if (game->players[0].unk7C0 == 16)
        {
            game->unk610C[game->players[0].unk78]->unkC = 0;
        }
        game->players[0].unk9D = 1;
        for (i = 0; i < game->unk12750; i++)
        {
            func_800F56B0((UDEC *)(game->ais + i), game->unk1243C[i], i, (game->ais + i)->p.unk7C0, &game->path, game->unk126CC[game->unk12734[i]]);
            func_8012AF9C(&game->ais[i].p.weapons, 1, 2);
            func_8012AF9C(&game->ais[i].p.weapons, 8, 2);
            func_8012AF9C(&game->ais[i].p.weapons, 3, 2);
        }
    }
    D_801C37B4 += timerGetFrameTicks();
    D_801C37B8 += timerGetFrameTicks();
    D_801C37BC += timerGetFrameTicks();
    if (D_801C37B8 >= 301)
    {
        i = 0;
        n = rand() & 3;
        while (1)
        {
            if (!(i < n))
            {
                break;
            }
            func_801033D8((Hud *)&game->unk6220, 0);
            i++;
        }
        D_801C37B8 = 0;
    }
    if (D_801C37B4 >= 2701)
    {
        func_80132CF4(3, 0);
        game->unk127E2 = 1;
    }
    else if (game->unk127DE != 0)
    {
        func_80121A00(game);
        if (local == 0)
        {
            func_801268A0(game, 0);
        }
        if (D_801C37BC >= 601)
        {
            func_801268A0(game, 0);
        }
    }
    else
    {
        if (game->unk127DF != 0 || game->unk122D4 == 0)
        {
            func_80121C44(game);
            game->unk122D4 = 1;
            func_801268A0(game, 1);
            D_801C37BC = 300;
        }
        else if (D_801C37BC >= 601)
        {
            func_801268A0(game, 2);
        }
    }
    func_8012208C(game, (Player *)(game->ais + D_801C37AC), &a, &b);
    p = &game->camera;
    hot = (AiPlayer *)p->unk330;
    if (hot != 0 && game->unk122C8 != 0)
    {
        if (func_801250C8(&hot->p.unk1E4, &game->unk122C8->pos) < 2400)
        {
            game->unk122D4 += timerGetFrameTicks();
            if (game->unk122D4 >= 601)
            {
                for (i = 0; i < game->unk12750; i++)
                {
                    if ((game->ais + i)->p.unk82A == 0)
                    {
                        if (func_80125094(&hot->p.unk1E4, &game->ais[i].p.unk1E4) < 2400)
                        {
                            sub = FOLLOWER(game, i);
                            sub->unk4 = 1;
                            sub->unk54 = 3;
                            (game->ais + i)->p.unk780 = (game->ais + i)->p.unk784 - 180;
                            func_800F5E1C((UDEC *)(game->ais + i), hot->p.unk738);
                            sub->unk60 = func_800FF828(sub->path, &game->ais[i].p.unk1E4);
                            if (i == D_801C37AC)
                            {
                                id = hot->p.unk7D0;
                                D_801C37AC = id;
                                func_80123058(game, 0, (game->ais + id)->p.unk7C8);
                            }
                        }
                    }
                }
            }
        }
    }
    for (i = 0; i < game->unk12750; i++)
    {
        if (local == 0 && game->unk127DF != 0)
        {
            v = func_801004E4((game->ais + i) ? (UDEC2 *)&game->ais[i].p.unk4 : 0);
            if (v != FOLLOWER(game, i)->unk58)
            {
                FOLLOWER(game, i)->unk5C = v;
                func_800FF9C8((game->ais + i) ? (UDEC2 *)&game->ais[i].p.unk4 : 0);
            }
        }
        if (i != D_801C37AC && i != a && i != b && func_80125094(&game->ais[D_801C37AC].p.unk1E4, &game->ais[i].p.unk1E4) < 2400)
        {
            sub2 = FOLLOWER(game, i);
            sub2->unk4 = 1;
            sub2->unk54 = 2;
            (game->ais + i)->p.unk780 = (game->ais + i)->p.unk784 - 420;
            func_800F5E1C((UDEC *)(game->ais + i), (game->ais + D_801C37AC)->p.unk738);
            sub2->unk60 = func_800FF828(sub2->path, &game->ais[i].p.unk1E4);
        }
    }
}

void func_801268A0(Game *game, s32 mode)
{
    s32 alt;
    s32 best;
    s32 second;
    s32 prev;
    Vec3 *target;
    s32 i;
    s32 d;
    s32 id;
    Player *hot;
    Camera *p;
    Camera *q;
    s32 pos[3];

    prev = D_801C37AC;
    D_801C37AC = -1;
    alt = -1;
    best = 0x7FFFFFFF;
    second = 0x7FFFFFFF;
    D_801C37BC = 0;
    D_801C37B8 = 0;
    p = &game->camera;
    target = &p->unk38->pos;
    for (i = 0; i < game->unk12750; i++)
    {
        d = func_80125094(&(game->ais + i)->p.unk1E4, target);
        if (d < best)
        {
            D_801C37AC = i;
            best = d;
        }
        else if (d < second && d < best + 1600)
        {
            alt = i;
            second = d;
        }
    }
    if (D_801C37AC == -1)
    {
        D_801C37AC = 0;
    }
    if (mode == 0)
    {
        func_80123058(game, 0, (game->ais + D_801C37AC)->p.unk7C8);
        if (D_801C37C0 != 0)
        {
            func_80102E88((Hud *)&game->unk6220, 0, &(game->ais + prev)->p.unk1E4, 0);
        }
        else if (best < 2400)
        {
            func_801253C8((Vec3 *)pos, target);
            if (rand() & 1)
            {
                pos[0] += 200;
            }
            else
            {
                pos[0] -= 200;
            }
            if (rand() & 1)
            {
                pos[1] += 200;
            }
            else
            {
                pos[1] -= 200;
            }
            pos[2] += 120 + (rand() & 31);
            func_80102E88((Hud *)&game->unk6220, 0, (Vec3 *)pos, 1);
            D_801C37C0 = 1;
        }
        return;
    }
    if (mode == 1)
    {
        if (D_801C37C0 != 0)
        {
            func_80102E88((Hud *)&game->unk6220, 0, &(game->ais + prev)->p.unk1E4, 0);
            D_801C37C0 = 0;
        }
        if (D_801C37AC == prev && alt != -1)
        {
            D_801C37AC = alt;
        }
        func_80123058(game, 0, (game->ais + D_801C37AC)->p.unk7C8);
        return;
    }
    if (D_801C37C0 != 0 || game->unk122C8 == 0)
    {
        func_80102E88((Hud *)&game->unk6220, 0, &(game->ais + prev)->p.unk1E4, 0);
        D_801C37C0 = 0;
        if (D_801C37AC == prev && alt != -1)
        {
            D_801C37AC = alt;
        }
        func_80123058(game, 0, (game->ais + D_801C37AC)->p.unk7C8);
    }
    else
    {
        q = &game->camera;
        hot = q->unk330;
        if (hot != 0 && func_80125094(&hot->unk1E4, &game->unk122C8->pos) < 2400)
        {
            id = hot->unk7D0;
            D_801C37C0 = 1;
            D_801C37AC = id;
            ((void (*)(Game *, s32, s32, s32))func_80123058)(game, 0, (game->ais + id)->p.unk7C8, id);
            func_801253C8((Vec3 *)pos, &game->unk122C8->pos);
            if (rand() & 1)
            {
                pos[0] += 200;
            }
            else
            {
                pos[0] -= 200;
            }
            if (rand() & 1)
            {
                pos[1] += 200;
            }
            else
            {
                pos[1] -= 200;
            }
            pos[2] += 120 + (rand() & 31);
            func_80102E88((Hud *)&game->unk6220, 0, (Vec3 *)pos, 1);
        }
        if (D_801C37C0 == 0)
        {
            if (D_801C37AC == prev && alt != -1)
            {
                D_801C37AC = alt;
            }
            func_80123058(game, 0, (game->ais + D_801C37AC)->p.unk7C8);
        }
    }
}

s32 func_80126D8C(Game *g, Vec3 *pos)
{
    s32 i;
    s32 best = func_801250C8(pos, &((Car *)g->unk6220.vals[0xE4])->pos);
    Stats *st;

    i = 1;
    st = &g->unk6220;
    while (i < st->count)
    {
        s32 d = func_801250C8(pos, &((Car *)g->unk6220.vals[0xE4])->pos);

        if (d < best)
        {
            best = d;
        }
        i++;
    }
    return best;
}

s32 func_80126E2C(Game *g, s32 kind)
{
    if (g->unk7D8 == 1 || g->unk7D8 == 3)
    {
        if (kind == 4 || kind == 10)
        {
            return 1;
        }
    }
    return 0;
}

static inline void playerWeaponsKeep(Game *g, s32 i)
{
    s32 j;

    for (j = 0; j < 9; j++)
    {
        g->unk12358[i][j] = PLAYER(g, i)->weapons.unk43[j];
        g->unk1236A[i][j] = PLAYER(g, i)->weapons.unk4C[j];
    }
    g->unk1237C[i] = PLAYER(g, i)->weapons.unk10;
    g->unk1237E[i] = PLAYER(g, i)->weapons.unk40;
}
void func_80126E7C(Game *g)
{
    s32 i;

    for (i = 0; i < 2; i++)
    {
        playerWeaponsKeep(g, i);
    }
}

static inline void playerWeaponsBack(Game *g, s32 i)
{
    s32 j;

    for (j = 0; j < 9; j++)
    {
        PLAYER(g, i)->weapons.unk43[j] = g->unk12358[i][j];
        PLAYER(g, i)->weapons.unk4C[j] = g->unk1236A[i][j];
    }
    PLAYER(g, i)->weapons.unk10 = g->unk1237C[i];
    PLAYER(g, i)->weapons.unk40 = g->unk1237E[i];
}
void func_80126F0C(Game *g)
{
    s32 i;

    for (i = 0; i < 2; i++)
    {
        playerWeaponsBack(g, i);
    }
}

void func_80126FA4(Game *g)
{
    Camera *cam = &g->camera;
    Player *p = cam->unk330;

    if (p)
    {
        func_8014936C(p);
    }
    func_80140BBC(cam, &g->path);
    func_80179904((AnimPlayer *)&g->unk10DE4);
}

void func_8012700C(void)
{
    s32 i;
    Pair32 *p;
    TwoCars *q;
    SpriteObj *v;

    D_801C32D4 = 0;
    D_801C32DC = 0;
    for (i = 255; i >= 0; i--)
    {
        D_8018404C[i].unk2 = D_801C32D8;
    }
    for (i = 0; i < 18; i++)
    {
        D_8018456C[1][i] = 255;
        D_8018456C[0][i] = 255;
    }
    for (i = 0; i < 9; i++)
    {
        p = D_8018444C + i;
        q = &D_8018444C[i].c[1];
        v = p->c[0].cs[1] = q->cs[0] = q->cs[1] = 0;
        p->unk18 = 0;
        p->unk1C = 0;
        p->c[0].cs[0] = v;
        p->c[0].unk8 = q->unk8 = p->c[0].unkA = q->unkA = p->c[0].unkB = q->unkB = 0;
    }
    D_801C32D8++;
}

void func_80127108(SpriteSource *source, u16 unk12, u16 unkE)
{
    SpritePrim *prim = (SpritePrim *)source->prims;
    s32 n;

    for (n = source->count; n; n--)
    {
        prim->unkE = unkE;
        prim->unk12 = unk12;
        prim = (SpritePrim *)((u32 *)prim + (prim->len >> 4));
    }
}

void func_80127148(s32 i, SpriteSource *src)
{
    SpriteRect r;

    grutilsParseSpriteRects(src, &r, 1);
    D_8018403C[i].u = r.u;
    D_8018403C[i].v = r.v;
    D_8018403C[i].tpage = r.tpage;
    D_8018403C[i].clut = r.clut;
    D_8018403C[i].half = r.w >> 1;
    switch (r.w)
    {
    case 255:
        D_8018403C[i].shift = 5;
        break;
    case 127:
        D_8018403C[i].shift = 6;
        break;
    case 63:
        D_8018403C[i].shift = 7;
        break;
    default:
        D_8018403C[i].shift = 8;
        break;
    }
    D_801C32DC++;
}

/* a number for (a, b), given out the first time it's asked for */
s32 func_80127230(s32 a, s32 b)
{
    u8 *p = &D_8018456C[a][b];

    if (*p == 0xFF)
    {
        *p = D_801C32D4;
        D_801C32D4++;
    }
    return *p;
}

static inline void pairSet(s32 k, s32 id, s32 v)
{
    s32 n = func_80127230(id, k);

    D_8018444C[n].unk1C = k;
    D_8018444C[n].unk1E = id;
    D_8018444C[n].unk18 = v;
}
void func_80127284(s32 a, s32 id, s32 v)
{
    if (a == 0x212)
    {
        s32 k = 15;
        s32 i;

        i = 2;
        do
        {
            pairSet(k, id, v);
            k += 2;
        } while (--i != 0);
        return;
    }
    else
    {
        a >>= 4;
        pairSet(a, id, v);
    }
}

void func_80127344(void)
{
    s32 n = 0;
    s32 i, j, k;
    SpriteSource *s;
    u16 u, v;

    for (i = 0; i < D_801C32D4; i++)
    {
        if (D_8018444C[i].unk18 != 0 && (D_8018444C[i].c[0].cs[0] != 0 || D_8018444C[i].c[0].cs[1] != 0))
        {
            if (n < i)
            {
                D_8018444C[n] = D_8018444C[i];
            }
            n++;
        }
    }
    D_801C32D4 = n;
    for (i = 0; i < D_801C32D4; i++)
    {
        for (j = 0; j < 2; j++)
        {
            s = (SpriteSource *)D_8018444C[i].c[j].cs[0];
            u = D_8018403C[0].tpage;
            v = D_8018403C[0].clut;
            for (k = 0; k < 2; k++)
            {
                if (s != 0)
                {
                    func_80127108(s, u, v);
                }
                s = (SpriteSource *)D_8018444C[i].c[j].cs[1];
                u = D_8018403C[1].tpage;
                v = D_8018403C[1].clut;
            }
        }
    }
}

void func_801274CC(SpriteObj *m, MATRIX *mat)
{
    union Uv
    {
        u16 w;
        struct
        {
            u16 u : 8;
            u16 v : 8;
        } b;
    } uv;
    Tex8 *t;
    u8 *prim, *out;
    u16 *ids;
    u32 sides;
    s32 shaded, k, kv;
    s32 v[4];
    u16 n, i, id;

    SetRotMatrix(mat);
    t = &D_8018403C[(m->unk0 >> 4) & 1];
    prim = m->prims;
    for (n = m->count; n != 0; n--)
    {
        out = prim + 12;
        shaded = prim[2] & 2;
        if (*(s32 *)prim & 0x40000)
        {
            ids = (u16 *)(prim + ((*(s32 *)prim & 1) ? 40 : 36));
        }
        else
        {
            ids = (u16 *)(prim + 28);
        }
        sides = (*(s32 *)prim & 1) ? 4 : 3;
        id = ids[0];
        for (i = 0; i < sides; i++)
        {
            if (id < 256 && D_801C32D8 == D_8018404C[id].unk2)
            {
                uv.w = D_8018404C[id].unk0;
            }
            else
            {
                ((s32 (*)(s32, s32 *))func_80159C9C)(m->unk8 + id * 8, v);
                v[0] = (v[0] >> t->shift) + t->half;
                v[2] = t->half - (v[2] >> t->shift);
                k = t->u;
                if (v[0] >= 0)
                {
                    k += v[0];
                }
                uv.b.u = k;
                kv = t->v;
                if (v[2] >= 0)
                {
                    kv += v[2];
                }
                uv.b.v = kv;
                if (id < 256)
                {
                    D_8018404C[id].unk0 = uv.w;
                    D_8018404C[id].unk2 = D_801C32D8;
                }
            }
            switch (i)
            {
            case 0:
                out[0] = uv.w;
                out[1] = uv.w >> 8;
                if (shaded)
                {
                    id = ids[1];
                }
                break;
            case 1:
                out[4] = uv.w;
                out[5] = uv.w >> 8;
                if (shaded)
                {
                    id = ids[2];
                }
                break;
            case 2:
                out[8] = uv.w;
                out[9] = uv.w >> 8;
                if (shaded)
                {
                    id = ids[3];
                }
                break;
            case 3:
                out[10] = uv.w;
                out[11] = uv.w >> 8;
                break;
            }
        }
        prim += (prim[1] >> 4) * 4;
    }
    D_801C32D8++;
}

static inline s32 roughLength8(VECTOR *d)
{
    s32 x = d->vx;
    s32 y = d->vy;
    s32 a = ABS(x);
    s32 b = ABS(y);
    s32 r;
    if (a < b)
        r = b + (a >> 1);
    else
        r = a + (b >> 1);
    return r;
}
static inline s32 inView8(Car *car, View *view, VECTOR *d)
{
    VECTOR out;
    s32 test = 0;
    ObjInfo *o = (ObjInfo *)car->obj;

    if ((o->hdr & 0xF) == 1)
    {
        if ((o->unk14 & 8) == 0)
        {
            test = 1;
        }
    }
    if (test)
    {
        s32 r = o->unk10 >> 1;
        s32 far;
        s32 x;
        s32 y;
        mathMulVec((MATRIX *)&view->unk14, d, &out);
        x = out.vz + r;
        if (x < 0)
            return 0;
        y = x + (r >> 2);
        far = r >> 3;
        far = y - -far;
        x = out.vx;
        x = ABS(x);
        x = x > WIDER(far);
        if (x)
            return 0;
        far = far * 3 >> 2;
        y = out.vy;
        y = ABS(y);
        if (y > far)
            return 0;
    }
    return 1;
}
void func_801277B4(void)
{
    VECTOR d;
    SVECTOR rot;
    VECTOR flat;
    VECTOR to;
    MATRIX m;
    Near t;
    s32 n;
    Near *p;
    s32 v;
    s32 count;
    s32 k;
    s32 i;
    Pair32 *pr;
    Car *car;
    TwoCars *c;
    View *view;
    SpriteObj *o;

    n = 0;
    p = D_80184590;
    {
        Stats *st = &D_801C34EC->unk6220;
        count = st->count;
    }
    for (v = 0; v < count; v++)
    {
        view = func_801793C0(v);
        for (i = 0; i < D_801C32D4; i++)
        {
            pr = &D_8018444C[i];
            car = (Car *)pr->unk18;
            s32 dist;
            s32 seen;
            s32 close;
            d.vx = view->unk8.vx + car->pos.vx;
            d.vy = view->unk8.vy + car->pos.vy;
            d.vz = view->unk8.vz + car->pos.vz;
            c = &pr->c[v];
            dist = (roughLength8(&d) >> 3) - D_80184018[pr->unk1C];
            seen = 0;
            if (car->unkC != 0 && dist < 150)
            {
                if (pr->unk1C != 1)
                {
                    if (pr->unk1C < 15)
                    {
                        if (func_800FE044(pr->unk1C, pr->unk1E))
                        {
                            goto hidden;
                        }
                    }
                }
                if (inView8(car, view, &d))
                {
                    seen = 1;
                }
            hidden:;
            }
            if (seen)
            {
                c->unk9 = 1;
                close = -dist;
                if (n < 2)
                {
                    p->i = i;
                    p->v = v;
                    p->dist = close;
                    p++;
                    n++;
                }
                else
                {
                    s32 best;
                    s32 min;
                    p = D_80184590;
                    best = 0;
                    min = p->dist;
                    p++;
                    for (k = 1; k < 2; k++, p++)
                    {
                        if (p->dist < min)
                        {
                            best = k;
                            min = p->dist;
                        }
                    }
                    if (min < close)
                    {
                        p = &D_80184590[best];
                        t.i = p->i;
                        t.v = p->v;
                        t.dist = p->dist;
                        p->i = i;
                        p->v = v;
                        p->dist = close;
                    }
                    else
                    {
                        t.i = i;
                        t.v = v;
                        t.dist = close;
                    }
                    p = &D_80184590[2];
                    if (n < 3)
                    {
                        p->i = t.i;
                        p->v = t.v;
                        n++;
                        p->dist = t.dist;
                    }
                    else
                    {
                        if (D_8018444C[t.i].c[t.v].unk8 > D_8018444C[p->i].c[p->v].unk8)
                        {
                            D_8018444C[p->i].c[p->v].unk8++;
                            p->i = t.i;
                            p->v = t.v;
                            p->dist = t.dist;
                        }
                        else
                        {
                            D_8018444C[t.i].c[t.v].unk8++;
                        }
                    }
                }
            }
            else
            {
                c->unk9 = 0;
            }
        }
    }
    p = D_80184590;
    for (k = 0; k < n; k++, p++)
    {
        i = p->i;
        v = p->v;
        pr = &D_8018444C[i];
        c = &pr->c[v];
        c->unk8 = 0;
        car = (Car *)pr->unk18;
        TransposeMatrix(&car->mat, &m);
        view = func_801793C0(v);
        to.vx = view->unk8.vx + car->pos.vx;
        to.vy = view->unk8.vy + car->pos.vy;
        to.vz = view->unk8.vz + car->pos.vz;
        rot.vz = -ratan2(-to.vx, to.vy) >> 1;
        flat.vy = SquareRoot0(to.vx * to.vx + to.vy * to.vy);
        flat.vz = to.vz;
        rot.vx = -ratan2(flat.vz, flat.vy) >> 1;
        RotMatrixZ(rot.vz, &m);
        RotMatrixX(rot.vx, &m);
        o = c->cs[0];
        if (o)
        {
            o->count = c->unkA;
            func_801274CC(o, &m);
        }
        o = c->cs[1];
        if (o)
        {
            o->count = c->unkB;
            func_801274CC(o, &m);
        }
    }
}

void func_80127DC4(s32 kind, s32 a, SpriteObj *m)
{
    MATRIX mat;
    s32 n, side;

    mat.m[0][0] = mat.m[1][1] = mat.m[2][2] = 0x1000;
    mat.m[0][1] = mat.m[0][2] = mat.m[1][0] = mat.m[1][2] = mat.m[2][0] = mat.m[2][1] = 0;
    n = m->unk2;
    side = kind & 1;
    if (n < 2)
    {
        s32 i;

        if (kind >= 0x212)
        {
            if (kind < 0x215)
            {
                kind = 15;
            }
            else
            {
                kind = 17;
            }
        }
        else
        {
            kind >>= 4;
        }
        i = func_80127230(a, kind);
        if (side)
        {
            D_8018444C[i].c[n].cs[1] = m;
            D_8018444C[i].c[n].unkB = m->count;
        }
        else
        {
            D_8018444C[i].c[n].cs[0] = m;
            D_8018444C[i].c[n].unkA = m->count;
        }
    }
    else
    {
        func_80127108((SpriteSource *)m, D_8018403C[side].tpage, D_8018403C[side].clut);
        func_801274CC(m, &mat);
        m->unk0 &= 15;
        m->unk2 = m->unk0 >> 4;
    }
}

void func_80127F18(s32 a)
{
    s32 i;
    TwoCars *p, *q;

    for (i = 0; i < D_801C32D4; i++)
    {
        p = &D_8018444C[i].c[a];
        if (p->unk9 != 0)
        {
            q = &D_8018444C[i].c[0];
            if (a == 0)
            {
                q++;
            }
            if (p->unkA != 0)
            {
                p->cs[0]->count = p->unkA;
                q->cs[0]->count = 0;
            }
            if (p->unkB != 0)
            {
                p->cs[1]->count = p->unkB;
                q->cs[1]->count = 0;
            }
        }
    }
}

static inline void carWrecked(Player *p, s32 t)
{
    D_801C34EC->unk1275C = t;
    ((void (*)(Player *, s32))func_80144BC8)(p, 0);
}
static inline s32 percentOf(s32 n, s32 pct)
{
    return n * pct / 100;
}
void func_80127FD0(Player *p)
{
    s32 i;
    u8 was = p->unk90;
    s32 air = p->unk91;
    s32 fell;

    p->unk90 = 0;
    p->unk91 = 1;
    fell = p->unk6C4;
    p->unk6C4 = 600;
    func_801254DC((Vec3 *)p->unk46C, 0, 0, 0);
    for (i = 0; i < 4; i++)
    {
        Wheel *w = &p->wheels[i];
        HdpPoint *pt = &p->unk2C8[i];

        if (pt->hit != 0 && p->unkA0 != 0 && pt->unk1E != 1120)
        {
            if (p->unk8C == 0)
            {
                p->unk10C = -1;
                p->unk8C = 1;
                carWrecked(p, 180);
            }
        }
        if ((u16)pt->unk1E >= 400 && (u16)pt->unk1E <= 418)
        {
            pt->hit = 0;
        }
        if (pt->hit != 0 && pt->nz < -2400 && pt->unk1E != 1120)
        {
            if ((u16)pt->unk1E >= 820 && (u16)pt->unk1E <= 828)
            {
                p->unk9F = 1;
            }
            w->unk52 = 0;
            w->unk4A = pt->unk18;
            p->unk6C6 = pt->unk1E;
            p->unk6BC = 0;
            if (w->unk4A == 2 || p->unk8A != 0)
            {
                if (p->unk88 != 0)
                {
                    p->unk88 = 0;
                    if (p->unk8A == 0 && (func_80178A70() & 7) == 0)
                    {
                        func_8011BC6C(&p->unk1E4, 0, 20, 13, 0, 0);
                    }
                    func_8011B994(p->unk740);
                }
            }
            w->unk3E = w->pos.vz + (-pt->nz * pt->depth >> 12);
            if (pt->depth > 3)
            {
                w->pos.vx += -pt->nx * pt->depth >> 12;
                w->pos.vy += -pt->ny * pt->depth >> 12;
                w->pos.vz = w->unk3E;
            }
            if (w->unk4C != 0)
            {
                if (air)
                {
                    VECTOR dir;

                    func_80125130((VECTOR *)&pt->nx, &dir);
                    dir.vx -= 1024;
                    p->unk1FC.vx = rcos(dir.vz - p->unk1FC.vz) * dir.vx >> 12;
                    if (p->unk7B8 == 1)
                    {
                        u8 power = fell > 128 ? 255 : fell * 2;

                        if (p->unk508 > 60 && power != 0)
                        {
                            func_8012EEE8(p, 0, power, 15);
                        }
                    }
                }
                s32 hard;

                if (w->unk34 > 60)
                {
                    w->unk42 = p->unk6B4;
                    hard = 4;
                }
                else if (w->unk34 > 30)
                {
                    w->unk42 = p->unk6B4;
                    hard = 3;
                }
                else if (w->unk34 > 15)
                {
                    w->unk42 = p->unk6B4;
                    hard = 2;
                }
                else
                {
                    w->unk42 = w->unk34 * p->unk6B4 / 15;
                    hard = 1;
                }
                func_8013FD30(p, hard, 2, 1);
                if (w->unk42 > p->unk6B4)
                {
                    w->unk42 = p->unk6B4;
                }
                w->unk44 = w->unk42;
                w->unk4D = 1;
                func_80128E80(p, (U4C *)w);
                w->unk4C = 0;
            }
            else if (i == 0 && p->unk6F8 <= 0)
            {
                func_8013FD30(p, 1, 2, 0);
            }
            if ((u16)pt->unk1E >= 16 && (u16)pt->unk1E <= 287)
            {
                func_8010FEB8(p, func_801244FC(D_801C34EC, func_801233B4(D_801C34EC, pt->unk1C)));
            }
            if (p->unk7A4 < p->unkC8)
            {
                func_801253C8((Vec3 *)w->pad18, &w->pos);
            }
        }
        else
        {
            if (pt->hit != 0 && pt->unk1E != 1120 && p->unk19C != 0)
            {
                w->unk52 = 1;
                if (w->unk4C != 0)
                {
                    s32 k;

                    func_80128E80(p, (U4C *)w);
                    w->unk34 = 0;
                    for (k = 0; k < 4; k++)
                    {
                        if (i != k)
                        {
                            if (p->wheels[k].unk52 != 0 && p->wheels[k].unk34 > w->unk34)
                            {
                                w->unk34 = p->wheels[k].unk34;
                            }
                        }
                    }
                    w->unk4C = 0;
                    func_8013FD30(p, 4, 2, 2);
                }
                if ((ABS(pt->nz) > 1000 || ABS(p->unk1F0) > 170) && p->unkF4 != 0)
                {
                    p->unk6BC = 1;
                    memCopyWords((s32 *)((u8 *)p + 0x694), (s32 *)&p->unk2C8[i], 8);
                }
            }
            else if (w->unk52 != 0)
            {
                w->unk52 = 0;
            }
            if (pt->hit == 0 && w->unk52 == 0 && w->unk4C == 0)
            {
                func_80128E80(p, (U4C *)w);
            }
        }
        if (w->unk4C != 0)
        {
            if (p->unkF4 == 100)
            {
                w->unk3C = (s16)timerGetFrameTicks() * -(w->unk34 * 18) * w->unk34 >> 12;
            }
            else
            {
                w->unk3C = ((s16)timerGetFrameTicks() * -(w->unk34 * 18) * w->unk34 >> 12) * p->unkF4 / 100;
            }
            if (p->unk81 != 0 || p->unk1FC.vx == 0)
            {
                w->unk3C += w->unk36 * p->unk7D4;
            }
            else
            {
                w->unk36 = p->unk244.vz / p->unk7D4;
            }
            if (p->unkF4 == 100)
            {
                if (w->unk3C > -((s16)timerGetFrameTicks() * 23400 / 1000))
                {
                    w->unk34 += p->unk7D4;
                }
            }
            else if (p->unkF4 == 0)
            {
                w->unk3C = 0;
            }
            else if (w->unk3C > -percentOf(p->unkF4, (s16)timerGetFrameTicks() * 23400 / 1000))
            {
                w->unk34 += p->unk7D4;
            }
            p->unk90 = 1;
            w->unk3E = w->pos.vz - 800;
            if (w->unk52 == 0)
                if (p->unk6C4 > w->unk34)
                {
                    p->unk6C4 = w->unk34;
                }
        }
        else
        {
            w->unk3C = 0;
            p->unk91 = 0;
            w->unk38 += p->unk7D4;
        }
        w->pos.vz += w->unk3C;
        if (w->unk4C != 0 && w->pos.vz < w->unk3E - 3)
        {
            w->pos.vz = w->unk3E;
            func_80128E80(p, (U4C *)w);
            w->unk4C = 0;
        }
    }
    if (p->unk90 == 0)
    {
        p->unk6C4 = 0;
    }
    if (p->unk90 == 0)
    {
        p->unk81 = 0;
        p->unk82 = 0;
        p->unk83 = 0;
        if (p->unk7B8 == 2)
        {
            p->unk95 = 1;
        }
        p->unk186 = 0;
        p->unk188 = 0;
    }
    if (func_801250C8((Vec3 *)p->wheels[0].pad18, &p->wheels[0].pos) < 8)
    {
        p->unk9E = 1;
    }
    else
    {
        p->unk9E = 0;
    }
    if (p->unk9F != 0)
    {
        func_801F7F00(p);
    }
    func_80128EF0(p);
    if (p->unk9A == 0 && p->unk9B == 0)
    {
        func_8013F050(p);
    }
    func_80133B08(p);
}

void func_80128B24(Player *p)
{
    s32 on = 0;
    s32 i;
    HdpPoint *h = &p->unk2C8[0];
    Wheel *w;
    VECTOR a;
    int b;

    p->unk90 = 0;
    p->unk91 = 0;
    if (h->hit)
    {
        if (h->nz < -2400)
        {
            on = h->unk1E != 0x460;
        }
    }
    w = &p->wheels[0];
    if (on)
    {
        s32 z = p->unk1E4.vz + p->unk16C + (-h->nz * h->depth >> 12);

        if (h->depth >= 4)
        {
            p->unk1E4.vx += -h->nx * h->depth >> 12;
            p->unk1E4.vy += -h->ny * h->depth >> 12;
            p->unk1E4.vz = z - p->unk16C;
        }
        for (i = 0; i < 4; i++)
        {
            w = &p->wheels[i];
            if (w->unk4C)
            {
                func_80128E80(p, (U4C *)w);
                w->unk4C = 0;
            }
        }
        func_80125130((VECTOR *)&h->nx, &a);
        a.vx -= 0x400;
        mathBoundAngle((int *)&a.vx);
        b = p->unk1F8 - a.vz;
        mathBoundAngle(&b);
        p->unk1F4 = a.vx * rsin(b) >> 12;
        p->unk1F0 = a.vx * rcos(b) >> 12;
    }
    else
    {
        if (w->unk4C == 0)
        {
            for (i = 0; i < 4; i++)
            {
                func_80128E80(p, (U4C *)w);
            }
        }
    }
    if (w->unk4C)
    {
        w->unk3C = w->unk36 + (timerGetFrameTicks() * -(w->unk34 * 18) * w->unk34 >> 12);
        if (w->unk34 < 600)
        {
            w->unk34 += timerGetFrameTicks();
        }
    }
    if (p->unkF4 == 0)
    {
        w->unk3C = 0;
    }
    p->unk1E4.vz += w->unk3C;
    p->unk9E = 0;
    func_801253F4(&p->unk738->rot, (VECTOR *)&p->unk1F0);
    RotMatrixYXZ(&p->unk738->rot, &p->unk738->mat);
    for (i = 0; i < 4; i++)
    {
        w = &p->wheels[i];
        mathMulTransVec(&p->unk738->mat, (VECTOR *)&w->unk24, (VECTOR *)&w->pos);
        func_80124FC8(&p->unk1E4, &w->pos, &w->pos);
        w->unk3E = w->pos.vz;
    }
    func_80133B08(p);
}

void func_80128E80(Player *p, U4C *q)
{
    q->unk4C = 1;
    q->unk34 = 10;
    q->unk3A = q->unk8;
    q->unk36 = p->unk244.vz / p->unk7D4;
    q->unk3C = -1;
    q->unk38 = 0;
}

static inline Player *viewPlayer(Hud *h, s32 i) { return h->players[i]; }
static inline s32 wheelsSlide(Player *p, Wheel *w)
{
    return w[0].unk4A == 2 || w[1].unk4A == 2 || p->unk8A != 0 || p->unk9F != 0;
}
void func_80128EF0(Player *p)
{
    VECTOR v;
    VECTOR out;
    s32 off;
    Wheel *w;
    s32 i;

    if (p->unkF4 == 0)
    {
        p->unk1F0 = func_80176C1C(p->unk1F0, 0, 3);
        p->unk1F4 = func_80176C1C(p->unk1F4, 0, 3);
    }
    else if (p->unk9A != 0 || p->unk9B != 0)
    {
        p->unk1F0 = func_80176C1C(p->unk1F0, p->unk186, 1);
        p->unk1F4 = func_80176C1C(p->unk1F4, p->unk188, 1);
    }
    else if (p->unk91 != 0)
    {
        s32 t = 5;

        if (p->unk6C4 < 61)
        {
            s32 n = p->unk6C4;
            t = n / 12;
        }
        p->unk1F0 = func_80176C1C(p->unk1F0, 113, t);
        p->unk1F4 = func_80176C1C(p->unk1F4, 0, t);
    }
    else
    {
        s32 d, base, a;

        d = (p->wheels[3].pos.vz - p->wheels[0].pos.vz + (p->wheels[2].pos.vz - p->wheels[1].pos.vz)) >> 1;
        base = SquareRoot0(p->unk176 * p->unk176 - d * d);
        if (base == 0)
        {
            base = 1;
        }
        a = ratan2(d, base);
        if (p->unk98 != 0 || p->unk97 != 0)
        {
            p->unk1F0 = func_80176C1C(p->unk1F0, a, 5);
        }
        else
        {
            off = p->unk1F0 - a;
            mathBoundAngle(&off);
            if (ABS(off) > 22)
            {
                p->unk1F0 = func_80176C1C(p->unk1F0, a, 20);
            }
        }
        d = (p->wheels[1].pos.vz - p->wheels[0].pos.vz + (p->wheels[2].pos.vz - p->wheels[3].pos.vz)) >> 1;
        base = SquareRoot0(p->unk164 * p->unk164 - d * d);
        if (base == 0)
        {
            base = 1;
        }
        a = ratan2(d, base);
        if (p->unk98 != 0 || p->unk97 != 0)
        {
            p->unk1F4 = func_80176C1C(p->unk1F4, a, 5);
        }
        else
        {
            off = p->unk1F4 - a;
            mathBoundAngle(&off);
            if (ABS(off) > 22)
            {
                p->unk1F4 = func_80176C1C(p->unk1F4, a, 20);
            }
        }
    }
    func_801253F4(&p->unk738->rot, (VECTOR *)&p->unk1F0);
    RotMatrixYXZ(&p->unk738->rot, &p->unk738->mat);
    w = &p->wheels[0];
    if (p->unk1F4 < 0)
    {
        w = &p->wheels[1];
    }
    v.vx = -w->unk24.vx;
    v.vy = -w->unk24.vy;
    v.vz = -w->unk24.vz;
    mathMulTransVec(&p->unk738->mat, &v, &out);
    func_80125050(&p->unk1E4, (Vec3 *)&p->unk250, (Vec3 *)&v);
    func_80124FC8((Vec3 *)&out, &w->pos, &p->unk1E4);
    func_80125050((Vec3 *)&v, &p->unk1E4, &p->unk1E4);
    if (p->unk9A != 0 || p->unk9B != 0)
    {
        s32 ground = func_80133AE0(p->unk7C0, p->unk78);

        if (p->unk1E4.vz < ground - p->unk16C)
        {
            p->unk1E4.vz = ground - p->unk16C;
            p->unk90 = 0;
            for (i = 0; i < 4; i++)
            {
                w = &p->wheels[i];
                func_80128E80(p, (U4C *)w);
                w->unk4C = 0;
            }
        }
    }
    p->unk738->pos.vz = p->unk1E4.vz;
    if (p->unk820 != 0)
    {
        s32 side = 0;
        s32 fall;

        if (func_80133040() != 0 && viewPlayer((Hud *)&D_801C34EC->unk6220, 1) == p)
        {
            side = 1;
        }
        fall = p->unk220.vz - p->unk1E4.vz;
        if (((SoundBank *)D_801C34F4)->unk268[side] != 0 && p->unk91 == 0 && ((SoundBank *)D_801C34F4)->unk270[side] > 8)
        {
            if (wheelsSlide(p, w))
            {
                soundSetId(12);
                D_801C31CC.idx = p->unk7C4;
                D_801C31CC.unk18 = ((SoundBank *)D_801C34F4)->unk270[side];
                soundSetPos(&p->unk1E4);
                func_8013BDCC((s32 *)D_801C34F4, 0, 0);
            }
            else if (((SoundBank *)D_801C34F4)->unk270[side] < 46)
            {
                func_8013C9C0((U298 *)D_801C34F4, 9, &p->unk1E4, ((SoundBank *)D_801C34F4)->unk270[side]);
            }
            else
            {
                func_8013C9C0((U298 *)D_801C34F4, 10, &p->unk1E4, ((SoundBank *)D_801C34F4)->unk270[side]);
            }
        }
        else if ((p->unk7A4 >> 6) * 1000 / ((s16)timerGetFrameTicks() * 195) > 0 && p->unk22C.vx - p->unk1F0 >= 60)
        {
            if (wheelsSlide(p, w))
            {
                soundSetId(12);
                D_801C31CC.idx = p->unk7C4;
                D_801C31CC.unk18 = p->unk7A4 * 50 / p->unkD0;
                func_8013BDCC((s32 *)D_801C34F4, 0, 0);
            }
            else
            {
                func_8013C9C0((U298 *)D_801C34F4, 9, &p->unk1E4, p->unk7A4 * 50 / p->unkD0);
            }
        }
        ((SoundBank *)D_801C34F4)->unk268[side] = p->unk91;
        ((SoundBank *)D_801C34F4)->unk270[side] = fall;
    }
}

void func_801296F8(Marker *m)
{
    if (m->unk16 > 0 && m->unk18)
    {
        func_80129AAC(m);
    }
}

void func_80129740(Marker *m)
{
    m->unk10 = 0;
    func_801254DC(&m->pos, 0, 0, 0);
    m->unk16 = 0;
    m->unk18 = 0;
}

void func_80129780(Marker *m, Vec3 *pos)
{
    D_801C34EC->unk123F0++;
    m->unk10 = 1;
    m->pos.vx = pos->vx;
    m->pos.vy = pos->vy;
    m->pos.vz = pos->vz;
}

/* the marker nearest to pos */
/* the marker nearest to pos */
Vec3 *func_801297D4(Game *g, Vec3 *pos, s32 unused, s32 *which)
{
    s32 best = 0x7FFFFFFF;
    Vec3 *r = 0;
    s32 i, d;
    Vec3 *q;

    for (i = 0; i < g->unk123F0; i++)
    {
        if (g->unk12380[i].unk10 != 0)
        {
            q = &g->unk12380[i].pos;
            d = func_801250C8(pos, q);
            if (d < best)
            {
                best = d;
                r = q;
                *which = i;
            }
        }
    }
    return r;
}

void func_801298E0(Game *g, Player *p, s32 i)
{
    if (g->unk12380[i].unk18 == 0)
    {
        p->unkA3 = 1;
        g->unk12380[i].unk18 = p;
        g->unk12380[i].unk16 = 20;
        p->unk738->light = func_8016F210(3);
        lightSetEnvDirection(3, 0, 0, 90);
        func_8016EFC0(3, 0, 25, 25, 255);
        func_8016EFC0(3, 1, 255, 25, 25);
        func_8016EFC0(3, 2, 25, 255, 25);
        func_8016F018(3, 128, 160, 255);
        if (rand() & 1)
        {
            g->unk12380[i].unk11 = 1;
        }
        else
        {
            g->unk12380[i].unk11 = -1;
        }
        if (rand() & 1)
        {
            g->unk12380[i].unk12 = 1;
        }
        else
        {
            g->unk12380[i].unk12 = -1;
        }
        if (rand() & 1)
        {
            g->unk12380[i].unk13 = 1;
        }
        else
        {
            g->unk12380[i].unk13 = -1;
        }
    }
}

static inline void markerPlay(s32 id, Vec3 *pos)
{
    D_801C31CC.id = id;
    D_801C31CC.idx = id;
    soundSetPos(pos);
    func_8013BDCC((s32 *)D_801C34F4, 0, 0);
}

static inline void markerStop(s32 id)
{
    D_801C31CC.id = id;
    D_801C31CC.idx = id;
    func_8013BEA8((s32)D_801C34F4);
}

void func_80129AAC(Marker *m)
{
    Car *cs = ((Player *)m->unk18)->unk738;

    m->unk16--;
    if (m->unk16 > 0)
    {
        if (m->unk11 < 0)
        {
            cs->unk8 = func_80176CBC(cs->unk8, 0, 13);
            if (cs->unk8 < 91)
            {
                m->unk11 = 1;
            }
        }
        else
        {
            cs->unk8 = func_80176CBC(cs->unk8, 255, 13);
            if (cs->unk8 > 163)
            {
                m->unk11 = -1;
            }
        }
        if (m->unk12 < 0)
        {
            cs->unk9 = func_80176CBC(cs->unk9, 0, 5);
            if (cs->unk9 < 91)
            {
                m->unk12 = 1;
            }
        }
        else
        {
            cs->unk9 = func_80176CBC(cs->unk9, 255, 5);
            if (cs->unk9 > 163)
            {
                m->unk12 = -1;
            }
        }
        if (m->unk13 < 0)
        {
            cs->unkA = func_80176CBC(cs->unkA, 0, 9);
            if (cs->unkA < 91)
            {
                m->unk13 = 1;
            }
        }
        else
        {
            cs->unkA = func_80176CBC(cs->unkA, 255, 9);
            if (cs->unkA > 163)
            {
                m->unk13 = -1;
            }
        }
        if (((Player *)m->unk18)->unk7C0 == 0x10)
        {
            D_801C34EC->unk610C[((Player *)m->unk18)->unk78]->unk8 = cs->unk8;
            D_801C34EC->unk610C[((Player *)m->unk18)->unk78]->unk9 = cs->unk9;
            D_801C34EC->unk610C[((Player *)m->unk18)->unk78]->unkA = cs->unkA;
        }
        if (rand() < 4000)
        {
            ((Player *)m->unk18)->unk208.vz = 1024;
        }
        markerPlay(32, &m->pos);
    }
    else
    {
        ((Player *)m->unk18)->unkA3 = 0;
        cs->unk8 = 127;
        cs->unk9 = 127;
        cs->unkA = 127;
        if (((Player *)m->unk18)->unk7C0 == 0x10)
        {
            D_801C34EC->unk610C[((Player *)m->unk18)->unk78]->unk8 = 127;
            D_801C34EC->unk610C[((Player *)m->unk18)->unk78]->unk9 = 127;
            D_801C34EC->unk610C[((Player *)m->unk18)->unk78]->unkA = 127;
        }
        m->unk18 = 0;
        m->unk16 = 0;
        markerStop(32);
    }
}

void func_80129E1C(Zap *z, s32 b, void *ot)
{
    Vec3 from, to;

    Prim *t1 = (Prim *)PSX_SPAD(0x1F800000);
    func_800F0318(t1, 0);
    func_800F012C((Prim *)PSX_SPAD(0x1F800000), 0xFF9696);
    if (z->unk16 > 0)
    {
        t1 = (Prim *)PSX_SPAD(0x1F800000);
        func_80124CF4(&from, &z->unk18->unk1E4, 63, 0, 63);
        func_8011D3A4(func_8011BC6C(&from, 0, 10, 20, 0, 0), -15);
        func_800F0154(t1, 0, &from);
        to.vx = rand() & 1 ? z->pos.vx + (rand() & 0x7F) : z->pos.vx - (rand() & 0x7F);
        if (rand() & 1)
        {
            to.vy = z->pos.vy + (rand() & 0x7F);
        }
        else
        {
            to.vy = z->pos.vy - (rand() & 0x7F);
        }
        to.vz = z->pos.vz + 280;
        func_800F0154(t1, 1, &to);
        func_8016679C(ot, t1);
        func_80124CF4(&from, &z->unk18->unk1E4, 63, 0, 63);
        func_8011D3A4(func_8011BC6C(&from, 0, 10, 20, 0, 0), -15);
        func_800F0154(t1, 0, &from);
        to.vx = rand() & 1 ? z->pos.vx + (rand() & 0x7F) : z->pos.vx - (rand() & 0x7F);
        if (rand() & 1)
        {
            to.vy = z->pos.vy + (rand() & 0x7F);
        }
        else
        {
            to.vy = z->pos.vy - (rand() & 0x7F);
        }
        to.vz = z->pos.vz + 280;
        func_800F0154(t1, 1, &to);
        func_8016679C(ot, t1);
    }
}

void func_8012A088(U7D0 *p)
{
    s32 i;

    for (i = 0; i < 250; i++)
    {
        p->unk0[i] = 0;
        p->unk3E8[i] = 0;
    }
    p->unk7D0 = 2;
}

s32 func_8012A0B8(U7D0 *p, s32 a, s32 *b, s32 c)
{
    p->unk3E8[p->unk7D0] = a;
    p->unk0[p->unk7D0] = b;
    if (b)
    {
        *p->unk0[p->unk7D0] = c;
    }
    p->unk7D0++;
    return p->unk7D0 - 1;
}

void func_8012A120(s32 **tab, s32 i, s32 *p, s32 v)
{
    tab += i;
    *tab = p;
    **tab = v;
}

s32 func_8012A140(Rec14 *p, s32 i)
{
    return p->unk0[i];
}

static inline Camera *CameraOf(void *p) { return p != 0 ? (Camera *)((u8 *)p - 0x74) : 0; }

void func_8012A154(s32 a, Vec3 *v, s32 c, s32 d, s32 e, s32 f)
{
    U7D0 *tab = (U7D0 *)a;
    void *p;

    if (e >= 2 && e < tab->unk7D0)
    {
        p = tab->unk0[e];
        switch (tab->unk3E8[e])
        {
        case 1:
        {
            s32 n = D_801C34EC->focus.unk24[((Player *)p)->unk7C8];
            s32 k = n;

            if (n == 1)
            {
                func_8014662C((Player *)p, v, c, d);
            }
            else if (k == 2)
            {
                func_800FCC68((UDEC *)p, v, c, d);
            }
            break;
        }
        case 25:
            func_80140D70(CameraOf(p), v, c, d);
            break;
        case 26:
            func_801F8C38(p, v, c, d);
            break;
        case 2:
            func_801168B4(CameraOf(p), v, c, d);
            break;
        case 3:
            func_801F8D40(CameraOf(p), v, c, d);
            break;
        case 4:
            func_801F76B8(p, v, c, d);
            break;
        case 5:
            func_801F8784(p, v, c, d);
            break;
        case 6:
            func_801F59A8(p, v, c, d);
            break;
        case 11:
            func_801F67BC(p, v, c, d);
            break;
        case 12:
            func_801F5DA0(p, v, c, d);
            break;
        case 7:
            func_801F7254(p, v, c, d);
            break;
        case 8:
            func_801F6B88(p, v, c, d);
            break;
        case 9:
            func_801F65C0(p, v, c, d);
            break;
        case 10:
            func_801F55B8(p, v, c, d);
            break;
        case 13:
            func_801F9D9C(p, v, c, d);
            break;
        case 14:
            func_801F55C8(p, v, c, d);
            break;
        case 15:
            func_801F7A54(p, v, c, d);
            break;
        case 16:
            func_801F6F34(p, v, c, d);
            break;
        case 17:
            func_801F67D4(p, v, c, d);
            break;
        case 18:
            func_801F556C(p, v, c, d);
            break;
        case 19:
            func_801F58D0(p, v, c, d);
            break;
        case 20:
            func_801F5DE8(p, v, c, d);
            break;
        case 21:
            func_801F5A58(p, v, c, d);
            break;
        case 22:
            func_801F5550(p, v, c, d);
            break;
        case 23:
            func_801FB668(p, v, c, d);
            break;
        case 24:
            func_801FAC24(p, v, c, d);
            break;
        case 27:
            func_8011A4AC((Rec32 *)p, v, c, d);
            break;
        case 28:
            func_8012EA50((ObjRec18 *)p, v, (void *)c, d);
            break;
        }
    }
}

void func_8012A3F0(Weapons *w, Player *p)
{
    w->owner = p;
    w->unk42 = 50;
    w->unk28 = 1000;
    func_8012C290(w);
    if (w->owner->unk7B8 == 1)
    {
        if (func_80126E2C(D_801C34EC, D_801C34EC->unk12688) != 0)
        {
            func_8012BFD0(w);
            func_8012C1BC(w);
        }
        else
        {
            s16 id = w->owner->unk7D0;

            if (D_801C34EC->unk127AE[id] != 0)
            {
                func_8012BFD0(w);
            }
        }
    }
    else if (w->owner->unk7B8 == 2)
    {
        func_8012BFD0(w);
    }
    func_8012A578((UPl18 *)w);
    w->unk41 = 0;
    if (w->unk43[w->unk41] == 0)
    {
        func_8012B094(w, 1);
    }
    w->unk35 = 0;
    w->unk36 = 0;
    w->unk37 = 0;
    w->unk33 = 0;
    w->unk34 = 0;
    w->unk3D = 0;
    w->unk3E = 0;
    w->unk3A = 0;
    w->unk3C = 0;
    if (w->owner->unk7B8 == 2)
    {
        w->unk4 = -120;
        w->unkC = -180;
    }
    else
    {
        w->unk4 = 0;
        w->unkC = 0;
    }
    w->unk14 = 0;
    w->unk31 = 1;
    w->unk32 = 1;
}

void func_8012A578(UPl18 *p)
{
    switch (p->player->unk7C0)
    {
    case 0x50:
    case 0xA0:
    case 0xB0:
        p->unk18 = 1200;
        break;
    case 0xF0:
        p->unk18 = 300;
        break;
    default:
        p->unk18 = 1500;
        break;
    }
}

static inline void weaponBought(U17DC *u, Weapons *w)
{
    func_80153B20(u, &w->owner->unk738->pos, &w->owner->unk738->rot, func_8012CD0C(w));
}
static inline void weaponShow(U17DC *u, Weapons *w) { func_80153CA0(u, func_8012CD0C(w)); }
static inline void soundSetBoth(s32 id)
{
    D_801C31CC.id = id;
    D_801C31CC.idx = id;
}
static inline s32 needsSound(Player *p) { return p->unk820 != 0 && ((SoundBank *)D_801C34F4)->unk278[p->unk750] == 0; }
void func_8012A5F0(Weapons *w)
{
    s32 dt = timerGetFrameTicks();
    s32 slot;

    w->unk20 += dt;
    w->unk24 += dt;
    u8 fired = 0;
    u8 special = 0;
    if (w->unk28 < 1000)
        if (w->owner->unk87 == 0)
        {
            switch (w->owner->unk7C0)
            {
            case 80:
            case 160:
            case 176:
                w->unk28 += 2 + (func_80178A70() & 1);
                break;
            default:
                w->unk28 += 2;
                break;
            }
        }
    if ((s8)w->unk43[0] < 6)
        if ((u8)w->unk43[0] >> 7 == 0)
        {
            w->unk14 += dt;
            if (w->unk14 > w->unk18)
            {
                w->unk14 = 0;
                func_8012AF9C(w, 0, 1);
            }
        }
    if (w->unk35 != 0)
    {
        if (w->unk31 != 0 && w->unk3A == 0)
        {
            w->unk31 = 0;
            func_8012B094(w, -1);
        }
    }
    else
    {
        w->unk31 = 1;
    }
    if (w->unk36 != 0)
    {
        if (w->unk32 != 0 && w->unk3A == 0)
        {
            w->unk32 = 0;
            func_8012B094(w, 1);
        }
    }
    else
    {
        w->unk32 = 1;
    }
    slot = w->unk41;
    if (D_801C34EC->unk123F8 != 0 && NOT_NULL(D_801C34EC->unk12408) D_801C34EC->unk12408->unk7C4 == w->owner->unk7C4 && slot != 0 && (s8)w->unk42 == 50)
    {
        if (w->unk37 != 0 && w->unk33 != 0)
        {
            if (w->unk4C[slot] < w->unk43[slot])
            {
                if (slot == 7)
                {
                    if (w->owner->score >= 2000)
                    {
                        w->unk4C[slot]++;
                        w->owner->score -= 2000;
                        w->unk33 = 0;
                        weaponBought((U17DC *)D_801C34EC->unk496C, w);
                    }
#ifdef PLATFORM_PC
                    else if (w->owner->unk820 != 0 && rt_upgrade_cash_message())
                    {
                        func_8010B62C(&D_801C34EC->unk6220, 109, 0);
                    }
#endif
                }
                else if (w->owner->score >= 1000)
                {
                    w->unk4C[slot]++;
                    w->owner->score -= 1000;
                    w->unk33 = 0;
                    weaponBought((U17DC *)D_801C34EC->unk496C, w);
                }
                else if (needsSound(w->owner))
                {
                    soundSetId(29);
                    D_801C31CC.idx = rand();
                    func_8013BDCC((s32 *)D_801C34F4, 0, 0);
                }
#ifdef PLATFORM_PC
                if (slot != 7 && w->unk33 != 0 && w->owner->unk820 != 0 && rt_upgrade_cash_message())
                {
                    func_8010B62C(&D_801C34EC->unk6220, 108, 0); /* w->unk33: nothing was bought */
                }
#endif
            }
        }
        else if (w->unk37 == 0)
        {
            w->unk33 = 1;
        }
        weaponShow((U17DC *)D_801C34EC->unk496C, w);
        return;
    }
    if (NOT_NULL(D_801C34EC->unk12408) D_801C34EC->unk12408->unk7C4 == w->owner->unk7C4)
    {
        (*(Car **)&D_801C34EC->unk496C[0x60A8 - 0x496C])->unkC = 0;
    }
    if (w->owner->unk7B8 == 1)
        if (slot == 7)
            if (w->unk30 != 0)
            {
                w->unk33 = 1;
                w->unk4 = 60;
            }
    if (w->unk37 != 0 && w->unk4 >= 60)
    {
        if (w->owner->unk7B8 == 1)
        {
            if (slot == 7 && w->unk33 != 0 && w->unk30 == 0)
            {
                s32 vol;

                w->unk1C++;
                vol = w->unk1C;
                if (vol > 64)
                {
                    vol = 64;
                }
                w->unk1C = vol;
                soundSetBoth(43);
                D_801C31CC.unk14 = w->unk1C * 127 / 64;
                D_801C31CC.unk10 = -1;
                ((SoundBank *)D_801C34F4)->unk2B0[2] = 1;
                func_8013BDCC((s32 *)D_801C34F4, 0, 0);
            }
        }
        if ((w->unk33 != 0 && w->unk3A == 0) || (s8)w->unk42 != 50)
        {
            w->unk20 = 0;
            if ((s8)w->unk42 != 50)
            {
                special = func_8012B9AC(w);
            }
            else if (w->unk43[0] != 0 && slot == 0)
            {
                if (func_8012B180(w))
                {
                    fired = 1;
                }
            }
            else if (slot == 7)
            {
                if (w->unk30 != 0)
                {
                    fired = 1;
                    func_8014E9F4((U17DC *)D_801C34EC->unk496C, (s32)w->owner);
                    w->unk30 = 0;
                }
            }
            else if (w->unk43[slot] != 0 && func_8012C64C(w, slot) != 0)
            {
                fired = 1;
                if (slot == 8 && w->owner->unk7B8 == 1)
                {
                    w->unk3A = 1;
                }
            }
            if (fired && slot != 7)
            {
                if (slot != 0)
                {
                    func_8012CDF4(w, slot);
                }
                else if (w->owner->unk7C0 != 32)
                {
                    func_8012CDF4(w, 0);
                }
            }
        }
    }
    else if (w->unk33 != 0 && w->unk4 >= 61)
    {
        if (w->unk1C != 0)
            if (w->unk43[slot] != 0)
                if (func_8012C64C(w, slot) != 0)
                {
                    fired = 1;
                    if (slot == 7)
                    {
                        w->unk30 = 1;
                        soundSetBoth(43);
                        func_8013BEA8(D_801C34F4);
                    }
                }
    }
    w->unkC += dt;
    if (w->unk38 != 0)
    {
        if (w->unk3E == 0)
        {
            w->unk8 += dt;
            if (w->unk8 > 500)
            {
                w->unk8 = 500;
                if (w->unk40 > 0)
                {
                    func_8010B62C(&D_801C34EC->unk6220, 89, 5);
                }
                w->unk40 = w->unk40 < 0 ? 0 : w->unk40;
            }
        }
        if (w->unk34 != 0)
        {
            w->unk34 = 0;
            if (w->unk8 == 500)
            {
                w->unkC = -24;
            }
            else
            {
                w->unkC = 0;
            }
            w->unk39 ^= 1;
            func_8012C55C(w);
            if (w->unk3E == 0)
                if (w->unk40 != 0)
                {
                    w->unk10--;
                    if (w->unk10 == 0)
                    {
                        w->unk40 = 0;
                    }
                }
            goto done;
        }
    }
    else
    {
        w->unk8 -= dt;
        w->unk8 = w->unk8 < 0 ? 0 : w->unk8;
    }
    if (w->unkC > 6)
    {
        w->unk34 = 1;
    }
done:
    if (fired || special)
    {
        w->unk33 = 0;
        w->unk1C = 0;
        w->unk4 = 0;
        return;
    }
    if (w->unk37 == 0)
    {
        w->unk33 = 1;
        w->unk3B = 0;
        if (w->owner->unk7C0 == 48)
        {
            ((U17DC *)D_801C34EC->unk496C)->unk17D8[w->owner->unk78] = 0;
        }
    }
    w->unk4 += dt;
    if (w->owner->unk7C0 == 240)
    {
        w->unk4 += dt;
    }
}

void func_8012AF9C(Weapons *w, s32 i, s16 n)
{
    if (func_8012BD30(w) <= 24)
    {
        if (n > 0)
        {
            if (w->unk43[i] != -1)
            {
                w->unk43[i] += n;
            }
            if (i == 0 && w->unk43[0] >= 7)
            {
                w->unk43[0] = 6;
            }
        }
        else
        {
            w->unk43[i] = -1;
        }
        if (w->unk43[w->unk41] == 0)
        {
            w->unk41 = i;
        }
    }
}

void func_8012B084(Weapons *w, s32 i)
{
    w->unk43[i] = 0;
}

void func_8012B094(Weapons *w, s32 v)
{
    s32 old, done;

    if (func_8016BDA8(w->owner->unk7D0) != 0)
    {
        old = w->unk41;
        do
        {
            w->unk41 += v;
            if (w->unk41 < 0)
            {
                w->unk41 = 8;
            }
            else if (w->unk41 > 8)
            {
                w->unk41 = 0;
            }
            done = w->unk43[w->unk41] != 0 || w->unk41 == old;
        } while (!done);
    }
}

static inline u8 trapFire(U17DC *u, s32 kind, Player *p, Vec3 *pos, s32 target, s32 strong)
{
    return func_80149D84(u, kind, p, pos, target, strong);
}
static inline void trapStart(U17DC *u, Player *p) { func_80150710(u, p, p->unk78); }
static inline s32 fireFrom(U17DC *u, s32 kind, Player *p, s32 target, s32 strong)
{
    return func_80149D84(u, kind, p, &p->unk714, target, strong);
}
u8 func_8012B180(Weapons *w)
{
    SVECTOR rot;
    Vec3 v;
    u8 fired = 1;
    s32 kind = 27;
    s32 target;

    switch (w->owner->unk7C0)
    {
    case 0x10:
    {
        Game *g = D_801C34EC;
        s32 side = w->owner->unk78;
        if (g->unk6122[side] == 0)
        {
            func_8014F2CC((U17DC *)g->unk496C, side);
            if (w->owner->unk7B8 == 2)
            {
                func_800FD278((UDEC *)w->owner, 180);
            }
        }
        else
        {
            fired = 0;
        }
        break;
    }
    case 0x20:
        if (((U17DC *)D_801C34EC->unk496C)->unk17D0[w->owner->unk78] == 0)
        {
            trapStart((U17DC *)D_801C34EC->unk496C, w->owner);
        }
        else
        {
            fired = 0;
        }
        break;
    case 0x30:
        if (((U17DC *)D_801C34EC->unk496C)->unk17D8[w->owner->unk78] == 0)
        {
            target = func_80123940(D_801C34EC, w->owner, 17, &w->owner->unk1E4, &rot);
            fired = fireFrom((U17DC *)D_801C34EC->unk496C, 14, w->owner, target, 0);
            w->owner->unk7E0++;
            if (w->owner->unk7B8 == 2)
            {
                func_800FD278((UDEC *)w->owner, 180);
            }
        }
        break;
    case 0x40:
        kind = 15;
        if (w->owner->unk7B8 == 2)
        {
            func_800FD278((UDEC *)w->owner, 180);
        }
        break;
    case 0x50:
        if (((U17DC *)D_801C34EC->unk496C)->unk17F8[w->owner->unk78] == 0)
        {
            func_8015100C((U17DC *)D_801C34EC->unk496C, w->owner->unk738, w->owner->unk78);
            if (w->owner->unk7B8 == 2)
            {
                func_800FD278((UDEC *)w->owner, 180);
            }
        }
        else
        {
            fired = 0;
        }
        break;
    case 0x60:
        if (((U17DC *)D_801C34EC->unk496C)->unk17FC[w->owner->unk78] == 0)
        {
            AIM_ROT(w, rot);
            target = func_80123940(D_801C34EC, w->owner, 17, &w->owner->unk1E4, &rot);
            func_80151864((U17DC *)D_801C34EC->unk496C, (s32)w->owner->unk738, target, w->owner->unk78);
            if (w->owner->unk7B8 == 2)
            {
                func_800FD278((UDEC *)w->owner, 180);
            }
        }
        else
        {
            fired = 0;
        }
        break;
    case 0x70:
        if (((U17DC *)D_801C34EC->unk496C)->unk1850[w->owner->unk78] == 0)
        {
            AIM_ROT(w, rot);
            target = func_80123940(D_801C34EC, w->owner, 18, &w->owner->unk1E4, &rot);
            func_80151944((U17DC *)D_801C34EC->unk496C, w->owner->unk738, target, w->owner->unk78);
        }
        else
        {
            fired = 0;
        }
        break;
    case 0x80:
        kind = 19;
        break;
    case 0xA0:
        if (((U17DC *)D_801C34EC->unk496C)->unk18A0[w->owner->unk78] == 0)
        {
            kind = 21;
        }
        else
        {
            fired = 0;
        }
        break;
    case 0x90:
        fired = 0;
        break;
    case 0xB0:
        kind = 22;
        break;
    case 0xE0:
    {
        target = func_80123940(D_801C34EC, w->owner, 0, &w->owner->unk1E4, &rot);
        v.vx = w->owner->unk714.vx + 32;
        v.vy = w->owner->unk714.vy;
        v.vz = w->owner->unk714.vz;
        trapFire((U17DC *)D_801C34EC->unk496C, 1, w->owner, &v, target, 0);
        v.vx = w->owner->unk714.vx - 64;
        v.vz = w->owner->unk714.vz + 32;
        fired = trapFire((U17DC *)D_801C34EC->unk496C, 1, w->owner, &v, target, 0);
        break;
    }
    case 0xF0:
        func_801FA4EC(&D_801C34EC->unk10FF4);
        break;
    case 0x100:
        kind = 24;
        break;
    case 0x110:
        kind = 0;
        break;
    default:
        kind = 1;
        break;
    }
    if (kind != 27)
    {
        AIM_ROT(w, rot);
        target = func_80123940(D_801C34EC, w->owner, kind, &w->owner->unk1E4, &rot);
        if (w->unk4C[0] != 0)
        {
            fired = fireFrom((U17DC *)D_801C34EC->unk496C, kind, w->owner, target, 1);
            w->unk4C[0]--;
        }
        else
        {
            fired = fireFrom((U17DC *)D_801C34EC->unk496C, kind, w->owner, target, 0);
        }
    }
    func_8012B878(w);
    return fired;
}

void func_8012B878(Weapons *w)
{
    Player *t, *q;
    UDEC *a;

    w->owner->unk7E0++;
    t = (Player *)D_801C34EC->unk124D8;
    if (t != 0)
    {
        if (w->owner != 0)
        {
            if (w->owner->unk7B8 == 2)
            {
                q = w->owner;
                a = (UDEC *)q;
                if (t->unk7C0 == q->unk7C0)
                {
                    ((UDEC *)q)->unk8F0 = 0;
                    if (func_800FD454((UDEC *)q) != 0)
                    {
                        if (func_800FD498((UDEC *)q) != 0)
                        {
                            ((UDEC *)q)->unk8F4++;
                            if (((UDEC *)q)->unk8F4 > 10)
                            {
                                if (((UDEC *)q)->unk8F8 > 0)
                                {
                                    ((UDEC *)q)->unk8F8--;
                                }
                            }
                        }
                        else if (a->unk8F8 > 0)
                        {
                            if (a->unk82D == 0)
                            {
                                a->unk8F8--;
                            }
                        }
                    }
                }
            }
        }
    }
}

static inline s32 fireAt(U17DC *u, s32 kind, Player *p, s32 target)
{
    return func_80149D84(u, kind, p, &p->unk714, target, 0);
}
u8 func_8012B9AC(Weapons *w)
{
    u8 fired = 0;
    s32 kind = 27;
    s16 cost = 0;
    SVECTOR rot;
    s32 target;

    switch ((s8)w->unk42)
    {
    case 0x34:
        if (w->unk28 > 332)
        {
            kind = 9;
            cost = 333;
            if (w->owner->unk820 != 0)
            {
                func_8010B62C(&D_801C34EC->unk6220, 0x34, 5);
            }
        }
        else
        {
            w->unk42 = 0x32;
        }
        break;
    case 0x36:
        if (w->unk28 > 165)
        {
            kind = 11;
            cost = 166;
            w->unk24 = 0;
            if (w->owner->unk820 != 0)
            {
                func_8010B62C(&D_801C34EC->unk6220, 0x36, 5);
            }
        }
        else
        {
            w->unk42 = 0x32;
        }
        break;
    case 0x35:
        if (w->unk28 > 332)
        {
            kind = 10;
            cost = 333;
            if (w->owner->unk820 != 0)
            {
                func_8010B62C(&D_801C34EC->unk6220, 0x33, 5);
            }
        }
        else
        {
            w->unk42 = 0x32;
        }
        break;
    case 0x33:
        if (w->unk28 > 332)
        {
            w->owner->unk8B = 1;
            w->owner->unk192 = 240;
            func_800FE250(w->owner, 1);
            cost = 333;
            if (w->owner->unk820 != 0)
            {
                func_8010B62C(&D_801C34EC->unk6220, 0x32, 5);
            }
        }
        else
        {
            w->unk42 = 0x32;
        }
        break;
    }
    if (cost != 0 || kind != 27)
    {
        fired = 1;
    }
    if (cost > 0 && w->owner->unk19F == 0)
    {
        w->unk28 = w->unk28 - cost;
        if (w->unk28 < 0)
        {
            w->unk28 = 0;
        }
    }
    if (kind != 27)
    {
        if (w->owner->unkBA != 0)
        {
            rot.vx = -w->owner->unk738->rot.vx;
            rot.vy = w->owner->unk738->rot.vy;
            rot.vz = w->owner->unk738->rot.vz + 2048;
        }
        else
        {
            func_80125464(&rot, &w->owner->unk738->rot);
        }
        target = func_80123940(D_801C34EC, w->owner, kind, &w->owner->unk1E4, &rot);
        fired = fireAt((U17DC *)D_801C34EC->unk496C, kind, w->owner, target);
        w->owner->unk7E0++;
    }
    w->unk42 = 0x32;
    return fired;
}

void *func_8012BCA8(void *p)
{
    return p;
}

/* n of every weapon */
void func_8012BCB0(Weapons *w, s8 n)
{
    s32 i;

    if (n == -1)
    {
        w->unk28 = 1000;
    }
    for (i = 0; i < 9; i++)
    {
        func_8012BD20(w, i, n);
    }
}

void func_8012BD20(Weapons *w, s32 i, s32 n)
{
    w->unk43[i] = n;
}

/* shots of all the weapons together; 1000 when one has no limit */
s32 func_8012BD30(Weapons *w)
{
    s32 n = 0;
    s32 i;

    for (i = 1; i < 9; i++)
    {
        if (w->unk43[i] < 0)
        {
            n = 1000;
            break;
        }
        n += w->unk43[i];
    }
    return n;
}

void func_8012BD80(Weapons *w, s32 kind, WeaponStat *o)
{
    o->unk0 = 2400;
    o->unk2 = 80;
    o->unk4 = 113;
    o->unk6 = 0;
    o->unk8 = 0;
    if (w->unk4C[kind] != 0)
    {
        o->unk0 >>= 1;
        o->unk4 >>= 1;
    }
    switch (kind)
    {
    case 1:
    case 3:
        o->unk0 <<= 1;
        o->unk4 <<= 1;
        break;
    case 4:
        o->unk0 = 640;
        o->unk2 = 240;
        break;
    case 5:
        o->unk0 = 3200;
        o->unk2 = 640;
        if (w->unk4C[kind] == 0)
        {
            o->unk4 = 284;
        }
        break;
    case 7:
        if (w->unk4C[kind] != 0)
        {
            o->unk0 = 3200;
            o->unk2 = 2000;
        }
        else
        {
            o->unk0 = 5600;
            o->unk2 = 1200;
            o->unk4 = 284;
        }
        break;
    case 0:
        switch (w->owner->unk7C0)
        {
        case 0x20:
            o->unk0 = 3200;
            break;
        case 0x60:
            o->unk0 = 1800;
            o->unk4 = 682;
            break;
        case 0xA0:
            o->unk0 = 800;
            o->unk4 = 682;
            break;
        case 0x10:
            o->unk0 = 560;
            o->unk4 = 682;
            break;
        case 0x30:
            o->unk0 = 1400;
            break;
        case 0x50:
            o->unk0 = 1200;
            o->unk4 = 682;
            break;
        case 0x90:
            o->unk0 = 0;
            o->unk2 = 0;
            break;
        }
        break;
    case 2:
    case 6:
        break;
    }
}

void func_8012BF88(void *p, s32 kind, Window8 *win)
{
    win->x = 800;
    win->y = 240;
    win->w = 227;
    win->h = 0;
    win->unk8 = 0;
    if (kind == 53)
    {
        win->x = 1200;
        win->y = 400;
        win->w = 56;
    }
}

void func_8012BFD0(Weapons *w)
{
    s32 i;

    func_8012BCB0(w, 0);
    for (i = 0; i < 9; i++)
    {
        w->unk4C[i] = 0;
    }
    w->unk40 = 0;
    w->unk10 = 0;
    if (D_801C34EC->unk7D8 == 0)
    {
        func_8012AF9C(w, 0, 6);
    }
    else
    {
        func_8012AF9C(w, 0, 2);
    }
    if (w->owner->unk7B8 == 1)
    {
        if (D_801C34EC->unk12728 >= 2)
        {
            s32 rich;

            func_8012AF9C(w, 1, 2);
            func_8012AF9C(w, 3, 4);
            func_8012AF9C(w, 6, 2);
            rich = D_801C34EC->unk127E5 == 0 && func_80126E2C(D_801C34EC, D_801C34EC->unk12688) == 0;
            if (rich)
            {
                w->owner->score = 3000;
            }
        }
        else
        {
            s32 rich;

            func_8012AF9C(w, 1, 2);
            func_8012AF9C(w, 3, 4);
            func_8012AF9C(w, 6, 2);
            rich = D_801C34EC->unk127E5 == 0 && D_801C34EC->unk7D8 == 2;
            if (rich)
            {
                w->owner->score = 10000;
            }
        }
    }
    else
    {
        s32 n = D_801C34EC->unk7D4 + 1;

        func_8012C3BC(w, n);
        func_8012C3BC(w, n);
        func_8012C3BC(w, n);
    }
}

void func_8012C1BC(Weapons *w)
{
    func_8012BCB0(w, 0);
    if (D_801C34EC->unk12688 == 4)
    {
        func_8012AF9C(w, 2, 15);
    }
    else if (D_801C34EC->unk12688 == 10)
    {
        func_8012AF9C(w, 1, 4);
        func_8012AF9C(w, 2, 4);
        func_8012AF9C(w, 3, 4);
        func_8012AF9C(w, 4, 4);
        func_8012AF9C(w, 5, 4);
        func_8012AF9C(w, 7, 4);
        func_8012AF9C(w, 8, 4);
    }
}

void func_8012C290(Weapons *w)
{
    s32 i;

    for (i = 0; i < 9; i++)
    {
        w->unk55[i] = 2;
    }
    w->unk55[6] = 15;
    switch (w->owner->unk7C0 >> 4)
    {
    case 1:
    case 4:
        w->unk55[1] = 20;
        w->unk55[8] = 25;
        w->unk55[2] = 30;
        break;
    case 2:
        w->unk55[5] = 25;
        w->unk55[3] = 30;
        w->unk55[2] = 20;
        break;
    case 6:
    case 9:
        w->unk55[1] = 25;
        w->unk55[3] = 30;
        w->unk55[2] = 20;
        break;
    case 5:
    case 8:
        w->unk55[1] = 30;
        w->unk55[8] = 30;
        w->unk55[2] = 15;
        break;
    default:
        w->unk55[3] = 20;
        w->unk55[8] = 30;
        w->unk55[2] = 25;
        break;
    }
    for (i = 0; i < 9; i++)
    {
        w->unk55[i] = w->unk55[i] * 64 / 100;
    }
}

static inline s32 weaponsOfAi(Weapons *w)
{
    return w->owner != 0 && w->owner->unk7B8 == 2;
}

static inline s32 playerOwed(Player *p)
{
    return p != 0 && p->unk850 != 0 && (u32)p->unk850->unk80C > 0;
}

s32 func_8012C3BC(Weapons *w, s32 n)
{
    s32 hit = 0;
    s32 i, at;
    s8 sum;

    if (weaponsOfAi(w))
    {
        Player *p = w->owner;

        if (playerOwed(p))
        {
            if (D_801C34EC->unk12688 >= 2)
            {
                if (w->unk43[6] < p->unk850->unk80C >> 1)
                {
                    if (rand() & 1)
                    {
                        func_8012AF9C(w, 6, 2);
                    }
                }
            }
        }
    }
    at = rand();
    sum = 0;
    for (i = 0; i < 9; i++)
    {
        sum += w->unk55[i];
        if ((at & 63) < sum)
        {
            hit = 1;
            break;
        }
    }
    if (!hit)
    {
        i = 1;
        if (w->unk55[3] > w->unk55[1])
        {
            i = 3;
        }
    }
    func_8012AF9C(w, i, n);
    return i;
}

void func_8012C55C(Weapons *w)
{
    Player *p;
    Vec3 v;

    func_801253C8(&v, &w->owner->unk720);
    if (w->unk39 == 0)
    {
        v.vx = -v.vx;
    }
    func_8011BC6C((Vec3 *)w->owner->unk738, &v, 4, 35, 0, 2);
    p = w->owner;
    if (p->unk7C0 == 0xF0 && p->unk7B8 == 1)
    {
        func_801FA318(D_801C34EC->unk10FF4);
        w->unkC = -12;
    }
    else
    {
        s8 lane = w->unk40;
        func_80149D84((U17DC *)D_801C34EC->unk496C, 8, p, &v, 0, lane);
    }
}

static inline s32 weaponKind(s8 slot)
{
    switch (slot)
    {
    case 0:
        return 0;
    case 2:
        return 2;
    case 3:
        return 3;
    case 4:
        return 4;
    case 5:
        return 5;
    case 6:
        return 6;
    case 7:
        return 7;
    default:
        return 1;
    }
}
static inline u8 trapDrop(U17DC *u, s32 kind, Vec3 *pos, SVECTOR *rot, Car *on, s32 id, s32 who, s32 strong)
{
    return func_8014A344(u, kind, pos, rot, on, id, who, strong);
}
s16 func_8012C64C(Weapons *w, s8 slot)
{
    Vec3 ofs;
    VECTOR v;
    VECTOR ang;
    SVECTOR rot;
    u16 ok = 0;
    s32 kind = weaponKind(slot - 1);
    s32 target;
    s32 strong;
    s32 i;

    if (w->owner->unkBA != 0)
    {
        rot.vx = -w->owner->unk738->rot.vx;
        rot.vy = w->owner->unk738->rot.vy;
        rot.vz = w->owner->unk738->rot.vz + 2048;
    }
    else
    {
        func_80125464(&rot, &w->owner->unk738->rot);
    }
    target = func_80123940(D_801C34EC, w->owner, kind, &w->owner->unk1E4, &rot);
    strong = w->unk4C[slot] != 0 || w->owner->unk1A1 != 0;
    if (kind == 0)
    {
        s32 n;
        u8 toe = 0;

        if (w->unk3F != 0)
        {
            n = 3;
            strong = 1;
        }
        else
        {
            n = 1;
        }
        if (target != 0)
        {
            if (func_801250C8(&w->owner->unk738->pos, &((Car *)target)->pos) > 1600)
            {
                toe = 1;
            }
        }
        for (i = 0; i < n; i++)
        {
            s32 z = i * 64 + 16;

            D_801CB950.vx = -64;
            D_801CB950.vy = w->owner->unk714.vy + i * 32;
            D_801CB950.vz = w->owner->unk714.vz + i * 64;
            if (toe)
            {
                w->owner->unk738->rot.vz -= 227;
            }
            trapFire((U17DC *)D_801C34EC->unk496C, kind, w->owner, (Vec3 *)&D_801CB950, target, strong);
            w->owner->unk7E0++;
            D_801CB950.vx = 0;
            D_801CB950.vz = w->owner->unk714.vz + z;
            if (toe)
            {
                w->owner->unk738->rot.vz += 227;
            }
            trapFire((U17DC *)D_801C34EC->unk496C, kind, w->owner, (Vec3 *)&D_801CB950, target, strong);
            w->owner->unk7E0++;
            D_801CB950.vx = 64;
            D_801CB950.vz = w->owner->unk714.vz + i * 64;
            if (toe)
            {
                w->owner->unk738->rot.vz += 227;
            }
            ok = trapFire((U17DC *)D_801C34EC->unk496C, kind, w->owner, (Vec3 *)&D_801CB950, target, strong);
            if (toe)
            {
                w->owner->unk738->rot.vz -= 227;
            }
        }
        if (w->unk4C[slot] != 0)
        {
            w->unk4C[slot]--;
        }
        w->owner->unk7E0++;
    }
    else if (kind == 3)
    {
        if (w->unk3B == 0)
        {
            ok = fireFrom((U17DC *)D_801C34EC->unk496C, 3, w->owner, target, strong);
            if (w->unk4C[slot] != 0)
            {
                w->unk4C[slot]--;
            }
            w->unk3B = 1;
            w->owner->unk7E0++;
        }
    }
    else if (kind == 4)
    {
        s32 n;

        if (w->unk3D != 0)
        {
            n = 10;
            strong = 1;
        }
        else
        {
            n = 3;
        }
        for (i = 0; i < n; i++)
        {
            s32 x = ((rand() & 0xFF) - 127) * 8;
            func_801254DC(&ofs, x, 1600, ((rand() & 0x1FF) + 200) * 8);
            mathMulTransVec(&w->owner->unk738->mat, (VECTOR *)&ofs, &v);
            func_80124FC8(&w->owner->unk738->pos, (Vec3 *)&v, (Vec3 *)&D_801CB950);
            if (target != 0)
            {
                func_80125050((Vec3 *)&D_801CB950, &((Car *)target)->pos, (Vec3 *)&v);
                func_80125130(&v, &ang);
                func_801253F4(&rot, &ang);
            }
            else
            {
                func_80125518(&rot, 341, 0, w->owner->unk738->rot.vz);
            }
            ok = trapDrop((U17DC *)D_801C34EC->unk496C, kind, (Vec3 *)&D_801CB950, &rot, (Car *)target, w->owner->unk7C0, w->owner->unk7C4, strong);
            w->owner->unk7E0++;
        }
        if (w->unk4C[slot] != 0)
        {
            w->unk4C[slot]--;
        }
        w->owner->unk7E0++;
    }
    else
    {
        ok = fireFrom((U17DC *)D_801C34EC->unk496C, kind, w->owner, target, strong);
        if (w->unk4C[slot] != 0)
        {
            w->unk4C[slot]--;
            if (kind == 7)
            {
                if (w->owner->unk7B8 == 1)
                {
                    w->unk3C = 1;
                }
            }
        }
    }
    func_8012B878(w);
    return ok;
}

void func_8012CCFC(U33 *p, u8 v)
{
    p->unk33 = v;
    p->unk4 = 0;
}

s32 func_8012CD0C(Weapons *w)
{
    switch (w->unk41)
    {
    case 0:
        switch (w->owner->unk7C0)
        {
        case 0x10:
            return 12;
        case 0x20:
            return 13;
        case 0x30:
        case 0x40:
            return 14;
        default:
            return 27;
        }
    case 1:
        return 0;
    case 2:
        return 1;
    case 3:
        return 2;
    case 4:
        return 3;
    case 5:
        return 4;
    case 6:
        return 5;
    case 7:
        return 6;
    case 8:
        return 7;
    }
    return 1;
}

/* use one shot of weapon i */
void func_8012CDF4(Weapons *w, s8 i)
{
    if (w->unk43[i] != -1)
    {
        w->unk43[i]--;
        if (w->unk43[i] <= 0)
        {
            func_8012B084(w, i);
            func_8012B094(w, 1);
        }
    }
}

s32 func_8012CE70(Weapons *w)
{
    s32 found = 0;
    s32 i;

    for (i = 1; i < 9; i++)
    {
        if (w->unk4C[i])
        {
            found = 1;
            break;
        }
    }
    return found;
}

/* a weapon in use, looked for from a random one */
s32 func_8012CEA8(Weapons *w)
{
    s32 r = -1;
    s32 k = rand() & 7;
    s32 i;

    for (i = 1; i < 9; i++)
    {
        if (w->unk4C[k])
        {
            r = k;
            break;
        }
        k++;
        if (k >= 9)
        {
            k = 1;
        }
    }
    return r;
}

} /* extern "C" */
