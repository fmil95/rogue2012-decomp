#include "game_main.h"
#include "cd_audio.h"
#include "engine_a.h"
#include "engine_anim.h"
#include "engine_c.h"
#include "engine_draw.h"
#include "engine_font.h"
#include "engine_math.h"
#include "engine_render.h"
#include "engine_sfx.h"
#include "game_c.h"
#include "game_mode.h"
#include "link_packet.h"
#include "link_session.h"
#include "movie.h"
#include "objects.h"
#include "overlay.h"
#include "player.h"
#include "sdk.h"
#include "timer.h"
#include "view.h"
#include "vram.h"
#include "world.h"

extern "C"
{

u8 D_801B2F1C[2160] = {0};
char *D_801B378C[4] = {"2 PLAYER", "3 PLAYER", "4 PLAYER", 0};

char *D_801B379C[13] = {
    "AIRPORT", "HOLLY", "DC", "A51", "FUN", "VEGAS", "GREEK", "SOCAL", "PARK", "SANFRAN", "GHOST", "NUKE",
    0};

char *D_801B37D0[18] = {
    "MEAT WAGON", "DESTROYING ANGEL", "PYRO", "BIOHAZARD", "INTRUDER", "OZONE", "BITCHIN' WHEELS",
    "ROCK N' RULE", "GATOR BAIT", "SIDEWINDER", "VERMIN", "CYCLE BABE", "GOLIATH", "NIGHTSHADE",
    "BIG DADDY", "ALIEN SAUCER", "HELICOPTER", 0};

char *D_801B3818[4] = {"SAVE", "CONTINUE", "QUIT", 0};

char *D_801B3828[17] = {
    "MW", "DA", "PY", "BH", "IT", "OZ", "BC", "RR", "GB", "SW", "VM", "MB", "B1", "B2", "B3", "FS", "HE"};

s32 D_801B386C[12] = {6, 5, 6, 5, 3, 6, 7, 5, 6, 6, 7, 6};
s32 D_801C3470 = 0;
s32 D_801C3474 = 0;

s32 D_801B38E4[4];
s32 D_801B38F4[18];
s32 D_801B393C[4];
s32 D_801B394C[5];
MatchState D_801B3960;
struct CarOptions D_801B399C;
u_long *D_801B39B0[25];
u_long *D_801B3A14[12];
U47C *D_801C34E8;
Game *D_801C34EC;
s32 D_801C34F0;
s32 D_801C34F4;
Manager *D_801C34F8;
s32 D_801C34FC;
s32 D_801C3500;
s32 D_801C3504;
s32 D_801C3508;

static RECT D_801C3828;    /* screenDisplayImage: where the image goes */
static s32 D_801C3830;
static s32 D_801C3834;
static s32 D_801C3838;
static s32 D_801C383C;
static s32 D_801C3840;
static s32 D_801C3844;
static s32 D_801C3848[2];
static s32 D_801C3850;
static char D_801CC6B0[32];
static char D_801CC6D0[32];
static GsIMAGE D_801CC6F0;
static DRAWENV D_801CC710[2];
static DISPENV D_801CC7D0[2];
static POLY_F4 D_801CC800;
static Game D_801CC820;
static s32 D_801DF010[504];
static s32 D_801DF7F0[176];
#ifdef PLATFORM_PC
/* func_80170598 takes it for a U484, which is longer */
static struct
{
    U47C sound;
    s32 more[4];
} rt_sound;
#define D_801DFAB0 rt_sound.sound
#else
static U47C D_801DFAB0;
#endif
static s32 D_801DFF30[4];
static s32 D_801DFF40[4];
static s32 D_801DFF50[4];

static inline void set_sfx_volume(s32 v)
{
    D_801C36CC = v < D_801C36D8 ? v : D_801C36D8;
    D_801C36CC = v < D_801C36DC ? D_801C36DC : v;
}

static inline void set_music_volume(s32 v)
{
    D_801C36C0 = v < D_801C36D8 ? v : D_801C36D8;
    D_801C36C0 = v < D_801C36DC ? D_801C36DC : v;
    ((void (*)(s32, s32, s32))SsSetSerialVol)(0, (s16)D_801C36C0, (s16)D_801C36C0);
}

static inline s32 isAbove(Vec3 *pos)
{
    return pos->vz > 8000;
}

#ifdef PLATFORM_PC
static s32 rt_booting;

/* straight into a level of a vacation, as the menus would start it: one player, in the level and car asked for.
 * The difficulty is the middle one, as at every start */
static s32 bootGame(s32 *mode)
{
    s32 ret;

    mode[0] = 0;
    D_801C3834 = 11;
    func_8016BD94(0, 0);
    func_8016BD94(1, 1);
    D_801B3960.lives[0] = 3;
    D_801B3960.unk5 = 1;
    D_801B3960.unk6 = 1;
    D_801B3960.linked = 0;
    D_801B399C.lock = 1;
    D_801C34EC->unk7D8 = 1;
    func_80136840();
    D_801C3470 = rt_start_level();
    func_801F8F70(0, PSX_RAM(0x800201D0), (s32)&D_801B399C);
    D_801B38E4[0] = rt_start_car();
    rt_booting = 1;
    ret = func_8013689C();
    rt_booting = 0;
    SetDispMask(1); /* the menus do it */
    return ret;
}
#endif

s32 main(void)
{
    CdPlayer cd;
    s32 mode[2];
    void *buf;
    s32 heap;
    s32 state;
    s32 track;

    cdAudioCtor(&cd);
    D_801C34EC = &D_801CC820;
    D_801C34F0 = (s32)D_801DF010;
    D_801C34F4 = (s32)D_801DF7F0;
    D_801C34E8 = &D_801DFAB0;
    D_801C34F8 = (Manager *)&cd;
    func_80136C58();
    heap = PSX_RAM(0x800201D0);
    func_80136CFC();
    buf = func_80132F8C();
    SetDispMask(0);
    D_801C3504 = 12;
    D_801C3844 = 0;
    D_801C3838 = 11;
    state = 1;
    D_801C3508 = 1;
#ifdef PLATFORM_PC
    switch (rt_skip_intros())
    {
    case 1:
        goto start;
    case 2:
        state = bootGame(mode);
        goto start;
    }
#endif
    if (func_8013B28C("\\\\MOVIES\\GTLOGO.STR;1", 118, 1, func_8013B1FC) == 0x800)
    {
        goto skip;
    }
    if (func_8013B28C("\\\\MOVIES\\STLOGO.STR;1", 178, 1, func_8013B1FC) != 0x800)
    {
        func_801F8A78(buf);
        func_8013B28C("\\\\MOVIES\\OPENMOV.STR;1", 2009, 1, func_8013B1FC);
    }
    else
    {
    skip:
        func_801F8A78(buf);
    }
#ifdef PLATFORM_PC
start:
#endif
    while (1)
    {
        D_801C34FC = 0;
        if (state != 11)
        {
            func_8013C120((SoundBank *)D_801C34F4, 1, "RTSHELL");
        }
        while (state != 11)
        {
            switch (state)
            {
            case 1:
                D_801C34FC = 0;
                D_801B3960.linked = 0;
                state = func_801345EC((s32)buf);
                break;
            case 2:
                state = func_801F82C0(mode, buf, (s32)&D_801B399C);
                break;
            case 3:
                state = func_801F8658(mode, buf, (s32)&D_801B399C);
                break;
            case 4:
                state = func_801347A0(mode, (s32)buf);
                break;
            case 5:
                state = ((s32 (*)(void *))func_80135260)(buf);
                break;
            case 6:
                state = func_801F5A0C(heap, (s32)&D_801B399C);
                break;
            case 7:
            {
                s32 fresh = 1;

                if (D_801C34EC->unk7D8 == 1 || D_801C34EC->unk7D8 == 3)
                {
                    fresh = 0;
                    D_801C3470 = 0;
                }
                if (D_801B3960.linked == 2)
                {
                    fresh = 0;
                }
                state = func_801F8F70(fresh, heap, (s32)&D_801B399C);
                break;
            }
            case 8:
                state = func_80135A84(mode[0]);
                break;
            case 10:
                state = func_80134DF4((s32)buf);
                break;
            case 9:
                state = func_8013689C();
                break;
            case 13:
                state = func_801355CC();
                break;
            case 12:
                break;
            default:
                state = 1;
                break;
            }
        }
        ((void (*)(s32))func_80136EA4)(mode[0]);
        track = 9;
        switch (D_801B3960.level)
        {
        case 0:
            track = 2;
            break;
        case 1:
            track = 3;
            break;
        case 2:
            track = 4;
            break;
        case 3:
            if (func_80133040() && isAbove(&D_801C34EC->players[0].unk1E4))
            {
                track = 14;
            }
            else
            {
                track = 5;
            }
            break;
        case 4:
            track = 16;
            break;
        case 5:
            track = 7;
            if (D_801B3960.unkA != 0)
            {
                track = 15;
            }
            break;
        case 6:
            track = 8;
            break;
        case 7:
            track = 9;
            break;
        case 8:
            track = 10;
            break;
        case 9:
            track = 11;
            break;
        case 10:
            track = 12;
            break;
        case 11:
            track = 13;
            if (D_801B3960.unkB != 0)
            {
                track = 15;
            }
            break;
        }
        SsSetMVol(95, 95);
        if (track == 15)
        {
            set_sfx_volume(func_8013B584() * func_8013C958(D_801C34F4, 13) / 127);
            set_music_volume(func_8013B594() * func_8013C98C(D_801C34F4, 13) / 127);
        }
        else if (track == 14)
        {
            set_sfx_volume(func_8013B584() * func_8013C958(D_801C34F4, 12) / 127);
            set_music_volume(func_8013B594() * func_8013C98C(D_801C34F4, 12) / 127);
        }
        else
        {
            set_sfx_volume(func_8013B584() * func_8013C958(D_801C34F4, D_801B3960.level) / 127);
            set_music_volume(func_8013B594() * func_8013C98C(D_801C34F4, D_801B3960.level) / 127);
        }
        D_801C34F8->play(track);
        state = 12;
        func_80132EBC();
        while (state == 12)
        {
            s32 end;

            D_801C32F8 = 1;
            D_801C32FC = 0;
            end = func_80132090();
            D_801C32F8 = 0;
            state = func_801387F0(end);
        }
        func_8013BED8(D_801C34F4, 0);
        if (state != 11)
        {
            func_8013B5A4(1);
        }
        D_801C34F8->stop(2);
        set_music_volume(0);
        func_8013B928((SoundBank *)D_801C34F4);
        func_80170388(D_801C34E8);
    }
}

s32 func_801345EC(s32 a0)
{
    s32 ret;

    func_8013841C((u32 *)a0, "SHELL\\MAIN.TMS", D_801B39B0);
    func_8013841C((u32 *)PSX_RAM(0x800BECE0), "SHELL\\LITS.TMS", D_801B3A14);
    SetDispMask(1);
    D_801C3840 = 16;
    D_801C383C = 0;
    D_801C3834 = 11;
    D_801C3830 = 0;
    if (D_801C32EC != 0)
    {
        func_8012D130();
    }
    switch (func_801F7D80(0))
    {
    case 0:
        ret = 2;
        goto load;
    case 1:
        ret = 3;
    load:;
        func_80166D2C((void *)PSX_RAM(0x800201D0), "SHELL\\CARS.TMS");
        shellTextureInit((u32 *)PSX_RAM(0x800201D0));
        break;
    case 2:
        ret = 5;
        break;
    case 3:
        ret = 6;
        break;
    case 15:
    {
        MatchState *gs = &D_801B3960;
        Game *g = D_801C34EC;
        g->unk7D8 = 0;
        g->unk12688 = D_801B3960.level;
        D_801B399C.lock = 1;
        gs->unk5 = 1;
        D_801B3960.unk6 = 1;
    }
        D_801B38E4[0] = rand() % D_801C3834;
        ret = 11;
        func_8013B478(0, 80);
        break;
    default:;
        ret = 1;
        break;
    }
    D_801C34FC += D_801B394C[D_801C34FC] = 1;
    return ret;
}

const MenuList D_800F39F8 = {{61, 94, 127, 0}};
const MenuList D_800F3A08 = {{74, 105, 138, 0}};

static inline void reset_players(void)
{
    s32 i;

    for (i = 0; i < 4; i++)
    {
        D_801B3960.lives[i] = 1;
        D_801DFF40[i] = 0;
    }
}

s32 func_801347A0(s32 *mode, s32 a1)
{
    MenuList a;
    MenuList b;
    char buf[16];
    s32 flag;
    LinkMsg msg;
    s32 ret;
    s32 waiting;
    s32 shown;
    s32 n;
    s32 i;
    s32 *map2;
    s32 *map3;
    char *t;

    ret = 7;
    a = D_800F39F8;
    b = D_800F3A08;
    flag = 1;
    D_801B399C.lock = 0;
    reset_players();
    D_801B3960.unk5 = 0;
    screenDisplayImage(1, D_801B39B0[0], 32, 0);
    if (((s32 (*)(s32))func_8012CF84)(0x1FA400) == 0)
    {
        for (n = 0; n < 180; n++)
        {
            func_80139F20("LINK CABLE NOT CONNECTED", 48, 196, &flag);
            VSync(0);
        }
        return *(D_801B394C + --D_801C34FC);
    }
    while (func_8012D058() < 0)
    {
        ret = func_80139DB8(60, "WAITING FOR LINK CONNECTION", 48, 196, &flag);
        if (ret != 0)
        {
            func_8012D130();
            return ret;
        }
    }
    if (D_801C32E8 != 0)
    {
        D_801B3960.linked = 1;
        *(s32 *)mode = func_801F8420(0, &a, &b, D_801B378C);
        ret = 7;
        switch (*mode)
        {
        case 0:
            D_801B3960.unk6 = 2;
            D_801C34EC->unk7D8 = 2;
            break;
        case 1:
            D_801C34EC->unk7D8 = 5;
            D_801B3960.unk6 = 3;
            break;
        case 2:
            D_801C34EC->unk7D8 = 5;
            D_801B3960.unk6 = 4;
            break;
        case 16:
            func_801351F4(0);
            return *(D_801B394C + --D_801C34FC);
        case 17:
            func_801351F4(1);
            return 1;
        }
        msg.m.op = 1;
        msg.m.arg = D_801B3960.unk6;
        func_8012D1AC(&msg, 4);
    }
    else
    {
        waiting = 1;
        shown = 0;
        func_8013841C((u32 *)a1, "SHELL\\MP.TMS", D_801B39B0);
        flag = 1;
        while (1)
        {
            if (waiting == 0)
            {
                break;
            }
            screenDisplayImage(1, D_801B39B0[0], 32, 0);
            map2 = func_8016C088(2);
            map3 = func_8016C088(3);
            if (shown <= 0)
            {
                fontPrintXY(1, 48, 196, "WAITING FOR OTHER PS SELECTIONS");
            }
            else
            {
                fontPrintXY(1, 48, 196, buf);
                shown--;
            }
            if (func_8012D290(msg.b, 4) == 0)
            {
                continue;
            }
            switch (msg.m.op)
            {
            case 0:
                DrawSync(0);
                VSync(0);
                screenDisplayImage(1, D_801B39B0[0], 0, 0);
                for (n = 0; n < 180; n++)
                {
                    {
                        t = "OTHER PS HAS ABORTED, EXITING";
                        func_80139F20(t, 48, 196, &flag);
                    }
                    VSync(0);
                }
                D_801C34FC--;
                func_8012D130();
                if (msg.m.arg != 0)
                {
                    return 1;
                }
                return D_801B394C[D_801C34FC];
            case 1:
                D_801B3960.unk6 = msg.m.arg;
                *mode = msg.m.arg - 2;
                sprintf(buf, "PLAYERS: %d", D_801B3960.unk6);
                shown = 10;
                if (D_801B3960.unk6 == 4)
                {
                    D_801C34EC->unk7D8 = 5;
                }
                else
                {
                    D_801C34EC->unk7D8 = 2;
                }
                break;
            case 2:
                D_801C3470 = msg.m.arg;
                sprintf(buf, "LEVEL #: %d", D_801C3470 + 1);
                shown = 10;
                break;
            case 3:
                for (i = 0; i < D_801B3960.unk6; i++)
                {
                    if (D_801B38E4[i] == msg.m.arg2)
                    {
                        D_801B38F4[D_801B38E4[i]] = 1;
                        D_801B393C[i] = 1;
                    }
                }
                D_801B38E4[msg.m.arg] = msg.m.arg2;
                sprintf(buf, "PLAYER %d", msg.m.arg + 1);
                shown = 10;
                break;
            case 6:
                if (msg.m.arg == 2)
                {
                    map2[msg.map.idx] = msg.map.val;
                }
                else
                {
                    map3[msg.map.idx] = msg.map.val;
                }
                func_8016C070(1, msg.m.arg);
                break;
            case 4:
                D_801B3960.linked = 2;
                ret = 7;
                waiting = 0;
                break;
            default:;
                printf("BAD PACKET OPCODE FROM MASTER %d \n", msg.m.op);
                break;
            }
        }
    }
    *mode += 3;
    return ret;
}

s32 func_80134DF4(s32 a0)
{
    char buf[16];
    LinkMsg msg;
    s32 flag;
    s32 waiting;
    s32 shown;
    s32 port;
    s32 n;
    s32 i;
    s32 *map;
    s32 *map2;
    s32 *map3;

    waiting = 1;
    shown = 0;
    flag = 1;
    func_80133658();
    func_8013841C((u32 *)a0, "SHELL\\MP.TMS", D_801B39B0);
    port = 0;
    while (1)
    {
        if (port >= 2)
        {
            break;
        }
        if (func_8016C0F0(port) != 0)
        {
            map = func_8016C088(port);
            msg.m.op = 6;
            msg.m.arg = port + 2;
            for (n = 0; n < 8; n++)
            {
                msg.map.idx = n;
                msg.map.val = map[n];
                func_8012D1AC(&msg, 4);
                VSync(0);
            }
        }
        port++;
    }
    msg.m.op = 4;
    func_8012D1AC(&msg, 4);
    while (1)
    {
        if (waiting == 0)
        {
            break;
        }
        screenDisplayImage(1, D_801B39B0[0], 32, 0);
        map2 = func_8016C088(2);
        map3 = func_8016C088(3);
        if (shown <= 0)
        {
            fontPrintXY(1, 48, 196, "WAITING FOR OTHER PS SELECTIONS");
        }
        else
        {
            fontPrintXY(1, 48, 196, buf);
            shown--;
        }
        if (func_8012D290(msg.b, 4) == 0)
        {
            continue;
        }
        switch ((s32)msg.m.op)
        {
        case 0:
            DrawSync(0);
            VSync(0);
            screenDisplayImage(1, D_801B39B0[0], 32, 0);
            for (n = 0; n < 180; n++)
            {
                func_80139F20("OTHER PS TERMINATED LINK, EXITING", 48, 196, &flag);
                VSync(0);
            }
            D_801C34FC--;
            func_8012D130();
            if (msg.m.arg == 0)
            {
                return D_801B394C[D_801C34FC];
            }
            return 1;
        case 3:
            for (i = 0; i < D_801B3960.unk6; i++)
            {
                if (D_801B38E4[i] == msg.m.arg2)
                {
                    D_801B38F4[D_801B38E4[i]] = 1;
                    D_801B393C[i] = 1;
                }
            }
            D_801B38E4[msg.m.arg] = msg.m.arg2;
            sprintf(buf, "PLAYER %d", msg.m.arg + 1);
            shown = 10;
            break;
        case 6:
            if (msg.m.arg == 2)
            {
                map2[msg.map.idx] = msg.map.val;
            }
            else
            {
                map3[msg.map.idx] = msg.map.val;
            }
            func_8016C070(1, msg.m.arg);
            break;
        case 4:
            waiting = 0;
            break;
        default:;
            printf("BAD PACKET OPCODE FROM SLAVE %d \n", msg.m.op);
            break;
        }
    }
    func_8013B478(0, 100);
    return 11;
}

const ThreeWords D_800F3B30 = {{66, 139, 210}};

void func_801351F4(u8 c)
{
    LinkWord w;

    w.unk1 = 0;
    w.unk2 = c;
    func_8012D1AC(&w, 4);
    VSync(0);
    VSync(0);
    func_8012D130();
    D_801B3960.linked = 0;
}

s32 func_80135260(void)
{
    func_8013B5A4(2);
    if (func_801F725C(D_801B2F1C, D_801C34EC, 0))
    {
        func_80133658();
        func_8013B478(0, 100);
        return 11;
    }
    func_8013B5A4(1);
    return 1;
}

s32 func_801352C4(s32 count, s32 pad, s32 image, s32 sel)
{
    char text[8];
    ThreeWords xs = D_800F3B30;
    s32 done = 0;
    s32 i;

    func_8016BB58();
    screenDisplayImage(1, D_801B39B0[0], 0, 0);
    screenDisplayImage(1, D_801B39B0[image], 73, 12);
    for (i = 0; i <= D_801C3838; i++)
    {
        if (i != D_801B3960.level)
        {
            func_801670B4(1);
        }
        else
        {
            screenDisplayImage(1, D_801B39B0[1], i * 20 + 40, 158);
        }
        sprintf(text, "%d", i + 1);
        fontPrintXY(1, i * 20 + 48, 168, text);
    }
    while (!done)
    {
        s32 x;

        DrawSync(0);
        func_8016BB9C();
        func_80139FC4(1);
        for (i = 0; D_801B3818[i] != 0; i++)
        {
            x = i == 0 ? 69 : i == 1 ? 130
                                     : 214;
            if (i == sel)
            {
                fontPrintXY(1, x, 197, D_801B3818[sel]);
            }
            else
            {
                func_801670B4(1);
                fontPrintXY(1, x, 197, D_801B3818[i]);
            }
        }
        if (func_8016B6DC(0x2000, pad))
        {
            func_8013AF34(44);
            if (++sel == count)
            {
                sel = 0;
            }
        }
        if (func_8016B6DC(0x8000, pad))
        {
            func_8013AF34(44);
            if (--sel < 0)
            {
                sel = count - 1;
            }
        }
        if (func_8016B6DC(0x40, pad))
        {
            done = 1;
        }
        if (func_8016B6DC(0x800, pad))
        {
            done = 1;
        }
        if (done == 1)
        {
            func_8013AF34(45);
            for (x = 0; x < 30; x++)
            {
                VSync(0);
                screenDisplayImage(1, D_801B39B0[2], xs.v[sel], 185);
            }
        }
        func_8017DE0C();
    }
    return sel;
}

static inline void setLevel(Game *g, s32 v) { g->unk12688 = v; }
static inline s32 carKind3(Player *p) { return p->unk7C0; }
s32 func_801355CC(void)
{
    char text[8];
    s32 ret = 0;
    s32 back = 0;
    s32 pic = 0;
    s32 skip = 0;
    s32 i, buf;

    func_8013841C((u32 *)PSX_RAM(0x800BECE0), "SHELL\\LITS.TMS", D_801B3A14);
    if (D_801B3960.level == 5 && D_801B3960.unkA == 0 && carKind3(&D_801C34EC->players[0]) != 224)
    {
        if (D_801B3960.unk6 < 2 || carKind3(&D_801C34EC->players[1]) != 224)
        {
            skip = 1;
            D_801B3960.unkA = 1;
        }
    }
    else if (D_801B3960.level == 11 && D_801B3960.unkB == 0)
    {
        skip = 1;
        D_801B3960.unkB = 1;
    }
    while (ret == 0)
    {
        DrawSync(0);
        VSync(0);
        func_80133658();
        if (D_801B3960.level < 6)
        {
            func_8013841C((u32 *)PSX_RAM(0x800201D0), "SHELL\\LVLTR.TMS", D_801B39B0);
            pic = D_801B3960.level + 4;
        }
        else
        {
            func_8013841C((u32 *)PSX_RAM(0x800201D0), "SHELL\\LVLTR1.TMS", D_801B39B0);
            pic = D_801B3960.level - 2;
        }
        ret = func_801352C4(3, D_801B3960.unk6 < 2 ? 0 : 5, pic, back);
        if (ret == 0)
        {
            if (!skip)
            {
                D_801B3960.level++;
            }
            func_8013B5A4(2);
            func_801F5864(D_801B2F1C, D_801C34EC, D_801B3960.unk6 < 2 ? 0 : 5);
            func_8013B5A4(1);
            back = 1;
            if (!skip)
            {
                D_801B3960.level--;
            }
        }
        else if (ret == 2)
        {
            if (func_8013A440(D_801B3960.unk6 < 2 ? 0 : 5, 0) == 0)
            {
                ret = 0;
            }
        }
    }
    if (ret == 2)
    {
        func_80139D54();
        return 1;
    }
    if (skip)
    {
        func_80138F34();
    }
    else
    {
        D_801B3960.level++;
        screenDisplayImage(1, D_801B39B0[0], 0, 0);
        func_80139FC4(1);
        screenDisplayImage(1, D_801B39B0[pic + 1], 73, 12);
        if (D_801B3960.level == 4 || D_801B3960.level == 10)
        {
            buf = 0;
            for (i = 0; i < 220; i++)
            {
                VSync(0);
                buf = buf == 0;
                PutDrawEnv(func_80133934(buf));
                PutDispEnv((DISPENV *)func_80133958(buf));
                screenDisplayImage(buf, D_801B39B0[0], 0, 0);
                screenDisplayImage(buf, D_801B39B0[pic + 1], 73, 12);
                screenDisplayImage(buf, D_801B39B0[3], 42, i + 19);
            }
            func_80133658();
            screenDisplayImage(1, D_801B39B0[0], 0, 0);
            screenDisplayImage(1, D_801B39B0[pic + 1], 73, 12);
        }
        screenDisplayImage(1, D_801B39B0[1], D_801B3960.level * 20 + 40, 158);
        func_8013AF34(47);
        for (i = 0; i <= D_801C3838; i++)
        {
            if (i != D_801B3960.level)
            {
                func_801670B4(1);
            }
            sprintf(text, "%d", i + 1);
            fontPrintXY(1, i * 20 + 48, 168, text);
        }
    }
    setLevel(D_801C34EC, D_801B3960.level);
    func_8013B478(0, 170);
    return 11;
}

const CarModels D_800F3B60 = {{9000, 10300, 10000, 8300, 8300, 8300, 8300, 8600, 9000, 9000, 8300, 8300, 10600, 11000, 38000, 9000, 10000}};

static inline void play_sound(s32 ch)
{
    D_801C31CC.id = ch;
    D_801C31CC.idx = ch;
    func_8013BDCC((s32 *)D_801C34F4, 0, 0);
}

static inline void stop_sound(s32 ch)
{
    D_801C31CC.id = ch;
    D_801C31CC.idx = ch;
    func_8013BEA8(D_801C34F4);
}

static inline void set_sound_volume(s32 ch, s32 vol)
{
    D_801C31CC.id = ch;
    D_801C31CC.idx = ch;
    D_801C31CC.unk18 = vol;
    func_8013BDCC((s32 *)D_801C34F4, 0, 0);
}

s32 func_80135A84(s32 a0)
{
    CarModels tbl;
    char buf[24];
    Node *parts[51];
    char mat[32];
    s32 s168;
    s32 turnl;
    s32 turnr;
    s32 state;
    LinkMsg msg;
    Node *obj;
    Node *sub;
    Node *kid;
    Node *part;
    SpriteSource *dp;
    Node **p;
    Node **q;
    Car *view;
    s32 model;
    s32 nloop;
    s32 autonext;
    s32 ret;
    s32 music;
    s32 i;
    s32 j;
    s32 k;
    s32 car;
    s32 player;
    s32 pl;
    s32 done;
    s32 sel;
    s32 v;
    s32 size;
    s32 idx;
    s32 port;
    s32 m;
    s32 vol;
    u32 np;
    u32 t;
    s32 *map;

    tbl = D_800F3B60;
    autonext = 0;
    ret = 9;
    music = 0;
    turnr = 0;
    turnl = 0;
    state = 0;
    DrawSync(0);
    VSync(0);
    size = func_80166D2C((void *)PSX_RAM(0x800201D0), "SHELL\\CARS.DMD");
#ifdef PLATFORM_PC
    rt_model_relocate((void *)PSX_RAM(0x800201D0)); /* it is not at the address it was made for */
#endif
    func_8013841C((u32 *)((s32)((s32 *)PSX_RAM(0x800201DC) + size / 4)), "SHELL\\CARSEL.TMS", D_801B39B0);
    model = (s32)func_80132ED4();
    obj = *(Node **)PSX_RAM(0x800201F4);
    sub = obj->parts[0];
    func_8012700C();
    if ((obj->count & 0x7F) >= 2)
    {
        dp = (SpriteSource *)obj->parts[1];
        func_80127148((*(u16 *)((u8 *)dp) >> 4) - 4020, dp);
        if ((obj->count & 0x7F) >= 3)
        {
            dp = (SpriteSource *)obj->parts[2];
            func_80127148((*(u16 *)((u8 *)dp) >> 4) - 4020, dp);
        }
    }
    for (car = 0; car < (sub->count & 0x7F); car++)
    {
        idx = car * 3;
        kid = sub->kids[car];
        for (j = 0; j < (kid->count & 0x7F) && j < 3; j++)
        {
            part = kid->parts[j];
            t = part->type >> 4;
            if (t < 4012)
            {
                if (t >= 4010)
                {
                    parts[idx++] = part;
                    continue;
                }
            }
            parts[idx++] = 0;
            j = kid->count & 0x7F;
        }
    }
    obj->count = (obj->count & 0x80) | 1;
    car = 0;
    func_8016428C();
    func_80178CB8();
    func_8016CDEC();
    func_8016F564();
    func_8016F064();
#ifdef PLATFORM_PC
    viewWide(0);
#endif
    viewCreate((ViewEnv *)model, 0, 0);
    func_8016CE78(8);
    view = csAlloc();
    view->obj = (Obj *)obj;
    func_80164168(view);
    view->pos.vz = -600;
    player = 0;
    if (D_801B3960.linked != 0)
    {
        np = D_801B3960.unk6;
        nloop = np >> 1;
        if ((*(s32 *)((u8 *)&D_801B3960 + 4) & 0xFFFF0000) == 0x01030000)
        {
            nloop = 2;
        }
        if (D_801B3960.linked == 2)
        {
            player = np - 1;
            if (np == 4)
            {
                player = 2;
            }
            ret = 11;
            autonext = 1;
        }
        else
        {
            ret = 10;
        }
    }
    else
    {
        nloop = 1;
        if (a0 >= 3)
        {
            nloop = 2;
        }
    }
    pl = 0;
    while (1)
    {
        if (pl >= nloop)
        {
            break;
        }
        done = 0;
        func_8016BB58();
        func_8016BB9C();
        state = 0;
        while (1)
        {
            if (done != 0)
            {
                break;
            }
            view->rot.vz += 10;
            view->rot.vy = -rsin(view->rot.vz) >> 5;
            view->rot.vx = -rcos(view->rot.vz) >> 5;
            RotMatrixYXZ(&view->rot, &view->mat);
            if (func_8016B6DC(0x10, pl) != 0)
            {
                if (state != 0)
                {
                    func_8013AF34(45);
                    state = 0;
                }
                else if (D_801B3960.linked != 2)
                {
                    D_801C34FC--;
                    func_8013AF34(45);
                    return D_801B394C[D_801C34FC];
                }
            }
            else if (func_8016B6DC(0x80, pl) != 0)
            {
                if (D_801B3960.linked != 0)
                {
                    func_801351F4(1);
                }
                func_8013AF34(45);
                return 1;
            }
            else if (func_8016B6DC(0x20, pl) != 0)
            {
                func_8013AF34(44);
                if (state == 0)
                {
                    state = 2;
                }
            }
            else if (func_8016B6DC(0x2000, pl) != 0 || autonext != 0)
            {
                car++;
                do
                {
                    sel = car > 16;
                    if (func_80136718(player, car) != 0)
                    {
                        sel = 1;
                    }
                    if (sel != 0)
                    {
                        if (car < 17)
                        {
                            car++;
                        }
                        else
                        {
                            car = 0;
                        }
                    }
                } while (sel != 0);
                sub->car = car;
                turnr = 6;
                if (state == 1)
                {
                    state = 2;
                }
                if (autonext == 0)
                {
                    func_8013AF34(46);
                }
                autonext = 0;
            }
            else if (func_8016B6DC(0x8000, pl) != 0)
            {
                car--;
                do
                {
                    sel = car < 0;
                    if (func_80136718(player, car) != 0)
                    {
                        sel = 1;
                    }
                    if (sel != 0)
                    {
                        if (car < 0)
                        {
                            car = 16;
                        }
                        else
                        {
                            car--;
                        }
                    }
                } while (sel != 0);
                sub->car = car;
                turnl = 6;
                if (state == 1)
                {
                    state = 2;
                }
                func_8013AF34(46);
            }
            else
            {
                sel = 0;
                if (func_8016B6DC(0x1000, pl) != 0)
                {
                    sel = 1;
                }
                else if (func_8016B6DC(0x4000, pl) != 0)
                {
                    sel = 1;
                }
                if (sel != 0 && state == 0)
                {
                    do
                    {
                        car = rand() % 16;
                    } while (func_80136718(player, car) != 0);
                    sub->car = car;
                    if (state == 1)
                    {
                        state = 2;
                    }
                    func_8013AF34(44);
                }
            }
            sel = 0;
            view->pos.vy = tbl.v[car];
            if (func_8016B6DC(0x40, pl) != 0)
            {
                sel = 1;
            }
            else if (func_8016B6DC(0x800, pl) != 0)
            {
                sel = 1;
            }
            if (sel != 0)
            {
                done = 1;
                func_8013AF34(45);
            }
            if (state == 0)
            {
                sprintf(buf, "PLAYER %d", player + 1);
                func_801670B4(0);
                fontPrintCenteredXY(0, 120, 38, buf);
                func_801670B4(1);
                func_80167104(1);
                fontPrintCenteredXY(1, 160, 200, D_801B37D0[car]);
            }
            func_80138494((RenderFrame *)model, (RenderFrame **)&s168, &turnl, &turnr, car, &state);
            k = 0;
            func_8017DE0C();
            idx = car * 3;
            TransposeMatrix(&view->mat, (MATRIX *)mat);
            for (; k < 3; k++)
            {
                dp = (SpriteSource *)parts[idx];
                if (dp == 0)
                {
                    break;
                }
                func_801274CC((SpriteObj *)dp, (MATRIX *)mat);
                idx++;
            }
        }
        if (D_801B3960.linked != 0)
        {
            msg.m.op = 3;
            msg.m.arg2 = car;
            msg.m.arg = player;
            func_8012D1AC(&msg, 4);
        }
        for (i = 0; i < D_801B3960.unk6; i++)
        {
            if (D_801B38E4[i] == car)
            {
                D_801B38F4[car] = 1;
                D_801B393C[i] = 1;
            }
        }
        D_801B38E4[player++] = car;
        autonext = 1;
        done = 0;
        func_8016BB58();
        do
        {
            sel = 0;
            func_8016BB9C();
            func_8017DE0C();
            if (func_8016B6DC(0x40, 0) != 0)
            {
                sel = 1;
            }
            else if (func_8016B6DC(0x40, 1) != 0)
            {
                sel = 1;
            }
            if (sel != 0)
            {
                done = 1;
            }
            sel = 0;
            if (func_8017D580(45) > 0)
            {
                sel = 1;
            }
            else if (func_8017D580(44) > 0)
            {
                sel = 1;
            }
            else if (func_8017D580(46) > 0)
            {
                sel = 1;
            }
        } while (sel != 0);
        if (done == 0)
        {
            func_8013C120((SoundBank *)D_801C34F4, 30, D_801B3A50[car]);
            if (music == 0)
            {
                set_sfx_volume(D_801C36C0 * 2 / 3);
                play_sound(49);
                set_sfx_volume(D_801B399C.sfx);
                func_8017DE0C();
                music = 1;
            }
            play_sound(109);
            do
            {
                sel = 0;
                func_8016BB9C();
                func_8017DE0C();
                if (func_8016B6DC(0x40, 0) == 0)
                {
                    if (func_8016B6DC(0x40, 1) == 0)
                    {
                        sel = func_8017D580(109) > 0;
                    }
                }
            } while (sel != 0);
            if (func_8017D580(109) > 0)
            {
                vol = 127;
                while (1)
                {
                    if (vol == 0)
                    {
                        break;
                    }
                    vol--;
                    set_sound_volume(109, vol);
                    func_8017DE0C();
                }
                stop_sound(109);
            }
        }
        pl++;
    }
    if (D_801B3960.linked == 2)
    {
        port = 2;
        while (1)
        {
            if (port >= 4)
            {
                break;
            }
            if (func_8016C0F0(port) != 0)
            {
                map = func_8016C088(port);
                msg.m.op = 6;
                msg.m.arg = port + 2;
                for (m = 0; m < 8; m++)
                {
                    msg.map.idx = m;
                    msg.map.val = map[m];
                    func_8012D1AC(&msg, 4);
                    VSync(0);
                }
            }
            port++;
        }
        msg.m.op = 4;
        func_8012D1AC(&msg, 4);
        func_80133658();
        func_8013B478(0, 100);
    }
    D_801B394C[D_801C34FC] = 8;
    D_801C34FC++;
    return ret;
}

s32 func_80136718(s32 player, s32 car)
{
    s32 i;
    CarOptions *opt;
    s32 bonus;

    if (car == 11)
    {
        goto taken;
    }
    if (car >= 12)
    {
        opt = &D_801B399C;
        bonus = car - 12;
        if (opt->unlocked[bonus] == 0)
        {
            goto taken;
        }
        if (bonus == 2)
        {
            if (D_801B3960.level != 11)
            {
                goto taken;
            }
            if (D_801B399C.lock == 1)
            {
                goto taken;
            }
            if (D_801B3960.linked != 0)
            {
            taken:;
                return 1;
            }
            for (i = 0; i < D_801B3960.unk6; i++)
            {
                if (i != player && D_801B38E4[i] == car)
                {
                    goto taken;
                }
            }
        }
    }
    for (i = 0; i < D_801B3960.unk6; i++)
    {
        if (i != player && car == D_801B38E4[i])
        {
            return D_801B38F4[car] != 0;
        }
    }
    return 0;
}

void func_80136840(void)
{
    for (s32 i = 0; i < 4; i++)
    {
        D_801B38E4[i] = -1;
        D_801B393C[i] = 0;
    }
    for (s32 j = 0; j < 18; j++)
    {
        D_801B38F4[j] = 0;
    }
}

s32 func_8013689C(void)
{
    if (D_801B3960.level == 0 && (D_801C34EC->unk7D8 == 1 || D_801C34EC->unk7D8 == 3))
    {
        func_8013BED8(D_801C34F4, 0);
        D_801C3508 = 1;
#ifdef PLATFORM_PC
        if (!rt_booting)
#endif
        func_8013B28C("\\\\MOVIES\\TUTOR15.STR;1", 645, 1, func_8013B1FC);
        SetDispMask(0);
        func_801369BC(PSX_RAM(0x800201D0), "SHELL\\LOADAP.TIM");
        DrawSync(0);
        VSync(0);
        PutDrawEnv(func_80133934(1));
        PutDrawEnv(func_80133934(0));
        screenDisplayImage(0, (u_long *)PSX_RAM(0x800201D0), 0, 0);
        VSync(0);
        SetDispMask(1);
        func_8013B478(0, 170);
    }
    else
    {
        screenLostALife();
        func_8013B478(0, 80);
    }
    return 11;
}

void func_801369BC(u32 buf, char *name)
{
    func_80133658();
    DrawSync(0);
    VSync(0);
    func_80166D2C((void *)buf, name);
    screenDisplayImage(1, (u_long *)buf, 0, 0);
}

/* upload a TIM image (and its CLUT, if it has one) to VRAM */
void timIntoVRAM(u_long *tim)
{
    RECT rect;
    GsIMAGE img;

    GsGetTimInfo(tim + 1, &img);
    rect.x = img.px;
    rect.y = img.py;
    rect.w = img.pw;
    rect.h = img.ph;
    LoadImage(&rect, img.pixel);
    if ((img.pmode >> 3) & 1)
    {
        rect.x = img.cx;
        rect.y = img.cy;
        rect.w = img.cw;
        rect.h = img.ch;
        LoadImage(&rect, img.clut);
    }
}

u32 shellTextureInit(u32 *data)
{
    u32 size;
    u32 result;
    s32 count;
    s32 i;

    if (data == 0)
    {
        return 0;
    }
    if (*data != 0x50535854)
    { /* "TXSP" */
        printf("Error: %s isn't a valid TMS file\n", func_80136C10());
        exit(-1);
    }
    data++;
    if (*data != 0x43)
    {
        printf("Error: %s isn't the current version\n", func_80136C10());
        printf("       (the file is version %d, current version is %d)\n", *data, 0x43);
        exit(-1);
    }
    data++;
    result = *data++;
    count = *data++;
    data += count;
    size = *data;
    for (i = 0; i < count; i++)
    {
        data++;
        timIntoVRAM((u_long *)data);
        data += size >> 2;
        size = *data;
    }
    return result;
}

char *func_80136BC8(void)
{
    sprintf(D_801CC6B0, "%s.%s", "DMD\\", "DMD");
    return D_801CC6B0;
}

char *func_80136C10(void)
{
    sprintf(D_801CC6D0, "%s.%s", "DMD\\", "TMS");
    return D_801CC6D0;
}

/* start the hardware and the engine */
void func_80136C58(void)
{
    void *a;

    SetVideoMode(MODE_NTSC);
    SetDispMask(0);
    ResetCallback();
    ResetGraph(0);
    SetGraphDebug(0);
    InitGeom();
    a = func_80132F8C();
    fileioInit((s32)a, (s32)func_80132F98());
    func_80178810();
    func_8013B5A4(2);
    func_801F57E4(D_801B2F1C);
    func_8013B5A4(1);
    func_8016B614();
    func_80132FA4();
    func_801F59F8();
}

#ifdef NON_MATCHING
static inline void set_sfx_volume2(s32 v)
{
    D_801C36CC = v < D_801C36D8 ? v : D_801C36D8;
    D_801C36CC = v < D_801C36DC ? D_801C36DC : v;
}
static inline void set_music_volume2(s32 v)
{
    D_801C36C0 = v < D_801C36D8 ? v : D_801C36D8;
    D_801C36C0 = v < D_801C36DC ? D_801C36DC : v;
    ((void (*)(s32, s32, s32))SsSetSerialVol)(0, (s16)D_801C36C0, (s16)D_801C36C0);
}
void func_80136CFC(void)
{
    s32 i;

    func_8011EDA0(D_801C34EC);
    func_8017A470();
    func_8013B928((SoundBank *)D_801C34F4);
    func_8017CA2C();
    D_801C34F8->off();
    func_80170388(D_801C34E8);
    func_80167844(func_80132F8C(), "SHELL\\FONT.TIM");
    D_801B399C.music = 88;
    D_801B399C.sfx = 57;
    D_801B399C.unk0 = 1;
    D_801B399C.pad[0] = 1;
    D_801B399C.pad[1] = 1;
    set_music_volume2(88);
    set_sfx_volume2(D_801B399C.sfx);
    for (i = 1; i >= 0; i--)
    {
        D_801B399C.unkA[i] = 0;
    }
    for (i = 4; i >= 0; i--)
    {
        (&D_801B399C)->unlocked[i] = 0;
    }
    D_801B399C.unk4[0] = 0;
    D_801B399C.unk4[1] = 0;
    D_801B399C.unk4[2] = 0;
    D_801B399C.unk4[3] = 0;
}
#else
extern const char D_800F3C78[] = "SHELL\\FONT.TIM";
INCLUDE_ASM("asm/main/nonmatchings/game_main", func_80136CFC);
#endif

static inline s32 mode_1_or_3(void)
{
    return D_801C34EC->unk7D8 == 1 || D_801C34EC->unk7D8 == 3;
}

static inline s32 mode_2_plain(void)
{
    return D_801C34EC->unk7D8 == 2 && D_801C34EC->unk127E5 == 0;
}

static inline void set_nplayers(s32 n)
{
    D_801C34EC->unk12728 = n;
}

static inline void car_voice(s32 car)
{
    if (car < 11)
    {
        func_8013C120((SoundBank *)D_801C34F4, car + 3, (char *)D_801B3828[car]);
    }
    else if (car >= 12 && car < 15)
    {
        func_8013C120((SoundBank *)D_801C34F4, car + 2, (char *)D_801B3828[car]);
    }
}

static inline void set_player_pad(Player *pl, s32 i)
{
    pl->unk8B5 = D_801B399C.pad[i];
}

void func_80136EA4(void)
{
    char path[56];
    char track[56];
    s32 extra[12];
    s32 nextra = 0;
    s32 tex = 1;
    s32 want13 = 0;
    s32 want12 = 0;
    s32 want14;
    s32 tpage;
    s32 i;
    s32 j;
    s32 k;
    s32 n;
    s32 m;
    s32 e;
    s32 c;
    s32 ok;
    s32 car;
    s32 size;
    s32 base;
    s32 model;

    func_8013B5A4(nextra);
    D_801C34EC->unk7D4 = D_801B399C.unk0;
    set_nplayers(D_801B3960.unk6);
    func_80120288(D_801C34EC);
    func_80131AC4();
    func_801161F8(0);
    func_8013B478(10, 0);
    sprintf(path, "%s%s.%s", "TMS\\", D_801B379C[D_801B3960.level], "TMS");
    func_80166D2C((void *)PSX_RAM(0x800201D0), path);
    tpage = bitmapParseContainer((u32 *)PSX_RAM(0x800201D0), 0);
    func_8013B478(20, 0);
    want14 = 0;
    if (D_801B399C.lock != 0)
    {
        D_801C34EC->unk127E5 = 1;
    }
    else
    {
        D_801C34EC->unk127E5 = 0;
    }
    if (func_80126E2C(D_801C34EC, D_801B3960.level) != 0)
    {
        D_801C34EC->unk127E5 = 0;
        func_80126E7C(D_801C34EC);
        D_801C3848[0] = 0;
        D_801C3848[1] = 0;
    }
    else if (D_801B3960.level == 4 || D_801B3960.level == 10 || (D_801B3960.unkA != 0 && D_801B3960.level == 5))
    {
        D_801C34EC->unk127E5 = 0;
    }
    else if (D_801B3960.unkB != 0 && D_801B3960.level == 11)
    {
        D_801C34EC->unk127E5 = 0;
    }
    if (D_801C34EC->unk127E5 != 0)
    {
        if (D_801B3960.unkF > 0)
        {
            D_801C3474 = D_801B3960.unkF - 1;
        }
        else
        {
            D_801C3474 = rand() & 3;
        }
        sprintf(track, "TOURIST%d", D_801C3474);
        sprintf(path, "%s%s.%s", "TMS\\", track, "TMS");
        func_80166D2C((void *)PSX_RAM(0x800201D0), path);
        tpage = bitmapParseContainer((u32 *)PSX_RAM(0x800201D0), tex++);
    }
    for (i = 0; i < D_801B3960.unk6; i++)
    {
        sprintf(path, "%s%s.%s", "TMS\\", D_801B3828[D_801B38E4[i]], "TMS");
        func_80166D2C((void *)PSX_RAM(0x800201D0), path);
        tpage = bitmapParseContainer((u32 *)PSX_RAM(0x800201D0), tex++);
    }
    func_8013B478(30, 0);
    if (D_801B3960.unk5 != 0)
    {
        if (D_801C34EC->unk7D8 == 0)
        {
            nextra = 4;
        }
        else if (D_801B3960.level == 4 && func_80126E2C(D_801C34EC, D_801B3960.level) != 0)
        {
            nextra = 0;
        }
        else if (D_801B38E4[0] == 14)
        {
            nextra = 2;
        }
        else
        {
            nextra = D_801B386C[D_801B3960.level];
        }
        if (D_801C34EC->unk7D8 == 3 && D_801B3960.level != 4)
        {
            nextra--;
        }
        for (k = 0; k <= nextra; k++)
        {
            extra[k] = -1;
        }
        if (D_801B3960.unk9 == 0 && mode_1_or_3() && (D_801B3960.level == 2 || D_801B3960.level == 3))
        {
            if (D_801B38E4[0] != 208 && D_801B38E4[1] != 208 && (D_801B3960.level != 2 || (rand() & 1) != 0))
            {
            give12:;
                want12 = 1;
            }
        }
        else if (D_801B3960.unkA != 0 && mode_1_or_3() && D_801B3960.level == 5)
        {
            nextra = 1;
            want13 = 1;
        }
        else if (D_801B3960.unkB != 0 && mode_1_or_3() && D_801B3960.level == 11)
        {
            nextra = 1;
            want14 = 1;
        }
        else if (mode_2_plain())
        {
            if (D_801B3960.unkC != 0 && D_801B3960.level == 11 && D_801B38E4[0] != 14)
            {
                nextra = 1;
                want14 = 1;
            }
            else if (D_801B3960.unkD != 0 && D_801B38E4[0] != 12)
            {
                nextra = 2;
                goto give12;
            }
            else if (D_801B3960.unkE != 0 && D_801B38E4[0] != 13)
            {
                nextra = 1;
                want13 = 1;
            }
        }
        i = 0;
        while (1)
        {
            if (!(i < nextra))
            {
                break;
            }
            ok = 0;
            while (1)
            {
                if (ok)
                {
                    break;
                }
                if (want12)
                {
                    want12 = 0;
                    car = 12;
                    D_801B3960.unk9 = 1;
                }
                else if (want13)
                {
                    car = 13;
                }
                else if (want14)
                {
                    car = 14;
                }
                else if (D_801B38E4[0] == 14)
                {
                    if (i == 0)
                    {
                        car = 12;
                    }
                    else
                    {
                        car = 13;
                    }
                }
                else
                {
                    car = rand() % D_801C3834;
                }
                if (car != D_801B38E4[0] && car != D_801B38E4[1])
                {
                    ok = 1;
                    extra[i] = car;
                    for (j = 0; j < i; j++)
                    {
                        if (car == extra[j])
                        {
                            ok = 0;
                            break;
                        }
                    }
                    if (ok)
                    {
                        sprintf(path, "%s%s.%s", "TMS\\", D_801B3828[car], "TMS");
                        func_80166D2C((void *)PSX_RAM(0x800201D0), path);
                        tpage = bitmapParseContainer((u32 *)PSX_RAM(0x800201D0), tex++);
                    }
                }
            }
            i++;
        }
        func_8013B478(45, 0);
    }
    func_8013C120((SoundBank *)D_801C34F4, 0, (char *)D_801C34AC);
    if (D_801B3960.level == 0 || D_801B3960.level == 3 || D_801B3960.level == 4 || D_801B3960.level == 5 || D_801B3960.level == 7 || D_801B3960.level == 9 || D_801B3960.level == 10)
    {
        func_8013C120((SoundBank *)D_801C34F4, D_801B3960.level + 17, D_801B379C[D_801B3960.level]);
    }
    if (D_801C34EC->unk127E5 != 0)
    {
        func_8013C120((SoundBank *)D_801C34F4, 2, track);
    }
    for (i = 0; i < D_801B3960.unk6; i++)
    {
        if (D_801B38E4[i] < 11)
        {
            func_8013C120((SoundBank *)D_801C34F4, D_801B38E4[i] + 3, (char *)D_801B3828[D_801B38E4[i]]);
        }
        else if (D_801B38E4[i] >= 12 && D_801B38E4[i] < 15)
        {
            func_8013C120((SoundBank *)D_801C34F4, D_801B38E4[i] + 2, (char *)D_801B3828[D_801B38E4[i]]);
        }
    }
    if (D_801B3960.unk5 != 0)
    {
        for (i = 0; i < nextra; i++)
        {
            if (extra[i] < 11)
            {
                func_8013C120((SoundBank *)D_801C34F4, extra[i] + 3, (char *)D_801B3828[extra[i]]);
            }
            else if (extra[i] >= 12 && extra[i] < 15)
            {
                func_8013C120((SoundBank *)D_801C34F4, extra[i] + 2, (char *)D_801B3828[extra[i]]);
            }
        }
    }
    func_8013B478(60, 0);
    sprintf(path, "%s%s.%s", "DMD\\", D_801B379C[D_801B3960.level], "DMD");
    size = func_80166D2C((void *)PSX_RAM(0x800201D0), path);
#ifdef PLATFORM_PC
    rt_model_relocate((void *)PSX_RAM(0x800201D0)); /* it is not at the address it was made for */
#endif
    while (size & 3)
    {
        size++;
    }
    func_8013B478(70, 0);
    func_8011425C(tpage, 0);
    tex = 1;
    if (D_801C34EC->unk127E5 != 0)
    {
        base = size;
        sprintf(path, "%s%s.%s", "DMD\\", track, "DMD");
        size = base + func_80166D2C((void *)(base + PSX_RAM(0x800201D0)), path);
        while (size & 3)
        {
            size++;
        }
        func_801313FC((s32 *)(base + PSX_RAM(0x800201D0)), tex++);
    }
    n = 0;
    while (1)
    {
        if (!(n < D_801B3960.unk6))
        {
            break;
        }
        base = size;
        sprintf(path, "%s%s.%s", "DMD\\", D_801B3828[D_801B38E4[n]], "DMD");
        size = base + func_80166D2C((void *)(base + PSX_RAM(0x800201D0)), path);
        while (size & 3)
        {
            size++;
        }
        func_801161F8(D_801B393C[n]);
        func_801313FC((s32 *)(base + PSX_RAM(0x800201D0)), tex++);
        if (D_801B38E4[n] == 14)
        {
            D_801C34EC->unk127E5 = 0;
        }
        n++;
    }
    func_8013B478(80, 0);
    func_801161F8(0);
    if (D_801B3960.unk5 != 0)
    {
        for (m = 0; m < nextra; m++)
        {
            base = size;
            sprintf(path, "%s%s.%s", "DMD\\", D_801B3828[extra[m]], "DMD");
            size = base + func_80166D2C((void *)(base + PSX_RAM(0x800201D0)), path);
            while (size & 3)
            {
                size++;
            }
            func_801313FC((s32 *)(base + PSX_RAM(0x800201D0)), tex++);
        }
    }
    func_8013B478(90, 0);
    func_80131B34();
    func_80120B68(D_801C34EC);
    model = (D_801B38E4[0] + 1) * 16;
    func_8013B478(100, 0);
    if (D_801B3960.linked == 0)
    {
        set_nplayers(D_801B3960.unk6);
        func_80121008(D_801C34EC, 0, model, 0, D_801B393C[0]);
        set_player_pad(D_801C34EC->players, 0);
        func_801382EC(0);
        func_8016BD94(0, 0);
        if (D_801B3960.unk6 >= 2)
        {
            func_80121008(D_801C34EC, 1, (D_801B38E4[1] + 1) * 16, 1, D_801B393C[1]);
            set_player_pad(&D_801C34EC->players[1], 1);
            func_801382EC(1);
            func_8016BD94(1, 1);
        }
        D_801C34EC->unk12750 = 0;
        if (D_801B3960.unk5 != 0)
        {
            D_801C34EC->unk12750 = nextra;
            e = 0;
            while (1)
            {
                if (!(e < nextra))
                {
                    break;
                }
                model = (extra[e] + 1) * 16;
                if (model == 240)
                {
                    D_801C34EC->unk1106D = 1;
                    D_801C34EC->unk12750 = 0;
                }
                else
                {
                    func_801211B4(D_801C34EC, e, model);
                }
                e++;
            }
        }
    }
    else
    {
        for (c = 0; c < D_801B3960.unk6; c++)
        {
            D_801B3960.unk10[c] = 0;
        }
        set_nplayers(D_801B3960.unk6);
        if (D_801B3960.linked == 1)
        {
            if (D_801B3960.unk6 == 2)
            {
                func_8012D7B8(1, 1, 0, 0);
                func_8016BD94(0, 0);
                func_8016BD94(1, 2);
                func_80121008(D_801C34EC, 0, (D_801B38E4[0] + 1) * 16, 0, D_801B393C[0]);
                func_80121008(D_801C34EC, 1, (D_801B38E4[1] + 1) * 16, -1, D_801B393C[1]);
                set_player_pad(D_801C34EC->players, 0);
            }
            else if (D_801B3960.unk6 == 3)
            {
                func_8012D7B8(2, 1, 0, 1);
                func_8016BD94(0, 0);
                func_8016BD94(1, 1);
                func_8016BD94(2, 2);
                func_80121008(D_801C34EC, 0, (D_801B38E4[0] + 1) * 16, 0, D_801B393C[0]);
                func_80121008(D_801C34EC, 1, (D_801B38E4[1] + 1) * 16, 1, D_801B393C[1]);
                func_80121008(D_801C34EC, 2, (D_801B38E4[2] + 1) * 16, -1, D_801B393C[2]);
                set_player_pad(D_801C34EC->players, 0);
                set_player_pad(&D_801C34EC->players[1], 1);
            }
            else if (D_801B3960.unk6 == 4)
            {
                func_8012D7B8(2, 2, 0, 1);
                func_8016BD94(0, 0);
                func_8016BD94(1, 1);
                func_8016BD94(2, 2);
                func_8016BD94(3, 3);
                func_80121008(D_801C34EC, 0, (D_801B38E4[0] + 1) * 16, 0, D_801B393C[0]);
                func_80121008(D_801C34EC, 1, (D_801B38E4[1] + 1) * 16, 1, D_801B393C[1]);
                func_80121008(D_801C34EC, 2, (D_801B38E4[2] + 1) * 16, -1, D_801B393C[2]);
                func_80121008(D_801C34EC, 3, (D_801B38E4[3] + 1) * 16, -1, D_801B393C[3]);
                set_player_pad(D_801C34EC->players, 0);
                set_player_pad(&D_801C34EC->players[1], 1);
            }
        }
        else if (D_801B3960.linked == 2)
        {
            if (D_801B3960.unk6 == 2)
            {
                func_8016BD94(0, 2);
                func_8016BD94(1, 0);
                func_8012D7B8(1, 1, 1, 0);
                func_80121008(D_801C34EC, 0, (D_801B38E4[0] + 1) * 16, -1, D_801B393C[0]);
                func_80121008(D_801C34EC, 1, (D_801B38E4[1] + 1) * 16, 0, D_801B393C[1]);
                set_player_pad(&D_801C34EC->players[1], 1);
            }
            else if (D_801B3960.unk6 == 3)
            {
                func_8016BD94(0, 2);
                func_8016BD94(1, 3);
                func_8016BD94(2, 0);
                func_8012D7B8(1, 2, 2, 0);
                func_80121008(D_801C34EC, 0, (D_801B38E4[0] + 1) * 16, -1, D_801B393C[0]);
                func_80121008(D_801C34EC, 1, (D_801B38E4[1] + 1) * 16, -1, D_801B393C[1]);
                func_80121008(D_801C34EC, 2, (D_801B38E4[2] + 1) * 16, 0, D_801B393C[2]);
                set_player_pad(&D_801C34EC->ais[0].p, 0);
            }
            else if (D_801B3960.unk6 == 4)
            {
                func_8016BD94(0, 2);
                func_8016BD94(1, 3);
                func_8016BD94(2, 0);
                func_8016BD94(3, 1);
                func_8012D7B8(2, 2, 2, 3);
                func_80121008(D_801C34EC, 0, (D_801B38E4[0] + 1) * 16, -1, D_801B393C[0]);
                func_80121008(D_801C34EC, 1, (D_801B38E4[1] + 1) * 16, -1, D_801B393C[1]);
                func_80121008(D_801C34EC, 2, (D_801B38E4[2] + 1) * 16, 0, D_801B393C[2]);
                func_80121008(D_801C34EC, 3, (D_801B38E4[3] + 1) * 16, 1, D_801B393C[3]);
                set_player_pad(&D_801C34EC->ais[0].p, 0);
                set_player_pad((Player *)((u8 *)D_801C34EC + 0xD1B0), 1);
            }
        }
        for (i = 0; i < D_801B3960.unk6; i++)
        {
            func_801382EC(i);
        }
    }
}

char D_801C34AC[4] = {0};

void func_801382EC(s32 i)
{
    u8 *k = (u8 *)&D_801B399C;

    (D_801C34EC->players + i)->unk196 = k[7];
    (D_801C34EC->players + i)->unk198 = k[6];
    (D_801C34EC->players + i)->unk19A = k[4];
    (D_801C34EC->players + i)->unk199 = k[5];
}

void func_80138368(void)
{
}

/* upload a TIM image, without its CLUT, to (x, y) of the left or right display buffer */
void screenDisplayImage(s32 right, u_long *tim, s32 x, s32 y)
{
    DrawSync(0);
    GsGetTimInfo(tim + 1, &D_801CC6F0);
    D_801C3828.w = D_801CC6F0.pw;
    D_801C3828.h = D_801CC6F0.ph;
    D_801C3828.x = x;
    if (right)
    {
        D_801C3828.x += 320;
    }
    D_801C3828.y = y;
#ifdef PLATFORM_PC
    if (rt_wide_frozen != 0)
    {
        s32 bx, by;

        psx_wide_buffer(right != 0, &bx, &by);
        D_801C3828.x = bx + AT_MIDDLE(x);
        D_801C3828.y = by + y;
    }
#endif
    LoadImage(&D_801C3828, D_801CC6F0.pixel);
    DrawSync(0);
}

#ifdef NON_MATCHING
void func_8013841C(u32 *buf, char *name, u_long **out)
{
    s32 i, n;
    u32 len;

    func_80166D2C((void *)(s32)buf, name);
    buf += 3;
    n = *buf++;
    for (i = 0, len = *buf++; i < n; i++, len = *buf++)
    {
        out[i] = (u_long *)buf;
        buf += len / 4;
    }
}
#else
INCLUDE_ASM("asm/main/nonmatchings/game_main", func_8013841C);
#endif

void func_80138494(RenderFrame *base, RenderFrame **cur, s32 *l, s32 *r, s32 n, s32 *state)
{
    char name[32];
    void *tim = func_80132F8C();
    s32 right, on;

    *cur = *cur == base ? base + 1 : base;
    (*cur)->unk8 = (s32)(*cur)->prims;
    ClearOTagR((u_long *)(*cur)->ot, 0x600);
    if (*state == 0)
    {
        func_80179064(0);
        renderFlipFrame();
        func_8016DA7C(*cur, 0);
    }
    DrawSync(0);
    func_8016BB9C();
    PutDrawEnv(&(*cur)->draw);
    PutDispEnv(&(*cur)->disp);
    right = *cur != base;
    if (*state == 2)
    {
        on = *l <= 0 && *r <= 0;
        if (on)
        {
            sprintf(name, "SHELL\\BIOS\\BIO%d.TIM", (n + 1) * 16);
            func_80166D2C(tim, name);
            *state = 1;
        }
        screenDisplayImage(right, (u_long *)tim, 0, 0);
    }
    else if (*state == 1)
    {
        screenDisplayImage(right, (u_long *)tim, 0, 0);
    }
    else if (*state == 0)
    {
        screenDisplayImage(right, D_801B39B0[0], 32, 0);
        screenDisplayImage(right, D_801B39B0[n + 3], 202, 10);
        if (D_801B3960.linked == 2)
        {
            screenDisplayImage(right, D_801B39B0[20], 148, 211);
        }
    }
    if (*l > 0)
    {
        if (*state == 0)
        {
            screenDisplayImage(right, D_801B39B0[2], 85, 196);
        }
        else
        {
            screenDisplayImage(right, D_801B39B0[21], 34, 212);
        }
        (*l)--;
    }
    if (*r > 0)
    {
        if (*state == 0)
        {
            screenDisplayImage(right, D_801B39B0[1], 222, 195);
        }
        else
        {
            screenDisplayImage(right, D_801B39B0[22], 270, 212);
        }
        (*r)--;
    }
    func_80139FC4(right);
    DrawOTag((u_long *)(*cur)->ot + 0x5FF);
}

/* show a line of text for some frames */
void func_80138788(s32 frames, char *text)
{
    while (frames > 0)
    {
        DrawSync(0);
        VSync(0);
        func_80167104(0);
        fontPrintCenteredXY(0, 160, 40, text);
        frames--;
    }
}

static inline s32 life_lost(Game *g)
{
    return g->unk12754 != 0 || g->unk12750 == 0;
}

static inline s32 extra_life(Game *g)
{
    return g->unk12750 != 0 && g->unk12754 == 0;
}

static inline s32 rec_82A(Player *p)
{
    return p->unk82A;
}

static inline s32 any_82A(void)
{
    return rec_82A(&D_801C34EC->players[0]) || rec_82A(&D_801C34EC->players[1]);
}

s32 func_801387F0(s32 ev)
{
    char buf[32];
    Game *g;
    MatchState *s;
    Hud *v;

    func_8013BED8(D_801C34F4, 1);
    g = D_801C34EC;
    if (g->unk7D8 == 0)
    {
        screenLostALife();
        fontSetColor(0, 255, 50, 50);
        fontPrintCenteredXY(0, 160, 120, "DEMO COMPLETE");
        DrawSync(0);
        VSync(0);
        if (++D_801B3960.level >= 12)
        {
            D_801C3508 = 1;
            func_8013B28C("\\\\MOVIES\\OPENMOV.STR;1", 2009, 1, func_8013B1FC);
            D_801B3960.level = 0;
        }
        return 1;
    }
    if (ev == 3)
    {
        goto out;
    }
    if (ev == 9)
    {
        func_80139D54();
        screenLostALife();
        func_80138788(300, "LINK CONNECTION LOST");
        return 1;
    }
    switch (g->unk7D8)
    {
    case 1:
        if (ev == 1 || ev == 8)
        {
            if (D_801B3960.level == 10 || D_801B3960.level == 4)
            {
                goto over;
            }
            if (--D_801B3960.lives[0] == 0)
            {
                func_80139D54();
                screenLostALife();
                func_80138788(240, "GAME OVER");
                return 1;
            }
            if (life_lost(g))
            {
                func_80147784(D_801C34EC->players);
                return 12;
            }
        }
        if (ev == 4 || extra_life(D_801C34EC))
        {
            goto check;
        }
        goto out;
    case 3:
        if (ev == 1 || ev == 2 || ev == 8)
        {
            if (D_801B3960.level == 10 || D_801B3960.level == 4)
            {
                goto over;
            }
            D_801B3960.lives[0]--;
            D_801B3960.lives[1]--;
            if (D_801B3960.lives[0] == 0)
            {
                screenLostALife();
                func_80138788(240, "GAME OVER");
                return 1;
            }
            if (life_lost(g))
            {
                if (ev == 1)
                {
                    func_80147784(D_801C34EC->players);
                }
                if (ev == 2)
                {
                    func_80147784(&D_801C34EC->players[1]);
                }
                return 12;
            }
        }
        if (ev == 4 || ev == 5 || D_801C34EC->unk12754 == 0)
        {
        check:;
            if (func_80138DB8() == 0)
            {
            over:;
                func_80138F8C();
                return 13;
            }
        }
        goto out;
    case 2:
        if (D_801B3960.linked == 0)
        {
            screenLostALife();
            if (func_8013A654(0, ev) != 0)
            {
                func_8013B478(0, 100);
                return 11;
            }
        }
        goto out;
    case 5:
        s = &D_801B3960;
        if (s->linked == 0)
        {
            screenLostALife();
            if (ev == 1)
            {
                D_801B3960.vs[0].unk2++;
                D_801B3960.vs[1].unk0++;
            }
            else if (ev == 2)
            {
                D_801B3960.vs[1].unk2++;
                D_801B3960.vs[0].unk0++;
            }
            if ((v = (Hud *)&D_801C34EC->unk6220)->unk3A8 == 2)
            {
                sprintf(buf, "WINS %d   LOSSES %d", D_801B3960.vs[0].unk0, D_801B3960.vs[0].unk2);
                func_80167104(0);
                fontPrintCenteredXY(0, 160, 60, buf);
                sprintf(buf, "WINS %d   LOSSES %d", D_801B3960.vs[1].unk0, D_801B3960.vs[1].unk2);
                func_80167104(0);
                fontPrintCenteredXY(0, 160, 180, buf);
            }
            else
            {
                sprintf(buf, "WINS %d  LOSSES %d", D_801B3960.vs[0].unk0, D_801B3960.vs[0].unk2);
                fontPrintCenteredXY(1, 80, 80, buf);
                sprintf(buf, "WINS %d  LOSSES %d", D_801B3960.vs[1].unk0, D_801B3960.vs[1].unk2);
                fontPrintCenteredXY(1, 240, 80, buf);
            }
            func_80138788(300, D_801C34AC);
            if (D_801C34EC->unk127E5 != 0)
            {
                func_80125AF8(D_801C34EC);
                if (any_82A())
                {
                    func_80125DA4(D_801C34EC);
                }
                func_80126FA4(D_801C34EC);
            }
            func_80147784(D_801C34EC->players);
            func_80147784(&D_801C34EC->players[1]);
            return 12;
        }
        goto out;
    }
out:;
    func_80139D54();
    return 1;
}

s32 func_80138DB8(void)
{
    s32 done = 0;
    s32 blink = 0;

#ifdef PLATFORM_PC
    /* he cannot meet himself as the last boss, which the menus never let happen: the next load would not end */
    if (D_801B3960.level == D_801C3838 && D_801B38E4[0] == 14)
    {
        D_801B3960.unkB = 1;
    }
#endif
    if (D_801B3960.level == D_801C3838 && D_801B3960.unkB != 0)
    {
        screenLostALife();
        func_8013AFF8();
        func_80139D54();
        return 1;
    }
    if (D_801B3960.level == 5 && D_801B3960.unkA != 0 && D_801B399C.unk0 == 0)
    {
        screenLostALife();
        func_801369BC(PSX_RAM(0x800201D0), "SHELL\\CONTSTOP.TIM");
        while (!done)
        {
            DrawSync(0);
            func_80139F20("HIT X TO CONTINUE", 110, 200, &blink);
            func_8016BB9C();
            u8 ok = func_8016B6DC(0x40, 0);

            if (ok)
            {
                func_8013AF7C(74, 1);
                done = 1;
            }
            if (D_801C34EC->unk7D8 == 3)
            {
                if (func_8016B6DC(0x40, 1))
                {
                    func_8013AF7C(74, 1);
                    done = 1;
                }
            }
            func_8017DE0C();
        }
        while (func_8017D580(25) > 0)
        {
            func_8017DE0C();
        }
        return 1;
    }
    return 0;
}

void func_80138F34(void)
{
    screenLostALife();
    if (D_801B3960.level == 5)
    {
        func_801369BC(PSX_RAM(0x800201D0), "SHELL\\BOSS2.TIM");
    }
    else
    {
        func_801369BC(PSX_RAM(0x800201D0), "SHELL\\BOSS3.TIM");
    }
}

static inline s32 statsMode(Game *g)
{
    Stats *s = &g->unk6220;
    return s->vals[0xEA];
}
void func_80138F8C(void)
{
    POLY_F4 poly;
    char text[8];
    s32 tick;
    s32 done;
    s32 x;
    s32 i;

    done = 0;
    x = 0;
    tick = 0;
    screenLostALife();
    if (D_801B3960.level == 4)
    {
        func_801395EC();
        func_80126F0C(D_801C34EC);
    }
    else if (D_801B3960.level == 10)
    {
        func_801397B0();
        func_80126F0C(D_801C34EC);
    }
    else
    {
        func_80139994();
    }
    for (i = 0; i < D_801B3960.unk6; i++)
    {
        Player *p = &D_801C34EC->players[i];
        s32 money = p->score;
        if (money >= 30000)
        {
            if (D_801C34EC->unk7D8 == 1)
            {
                s32 rest;
                fontSetColor(0, 0x9F, 0x23, 0x23);
                fontPrintCenteredXY(0, 160, 150, "EXTRA LIFE AWARDED");
                fontSetColor(1, 0x9F, 0x23, 0x23);
                fontPrintCenteredXY(1, 160, 165, "$30000 DEDUCTED");
                rest = money - 30000;
                p->score = rest;
                D_801B3960.lives[0]++;
                setPolyF4(&poly);
                setXY4(&poly, FROZEN_RIGHT(299), 150, FROZEN_RIGHT(305), 150, FROZEN_RIGHT(299), 165, FROZEN_RIGHT(305), 165);
                setRGB0(&poly, 10, 10, 10);
                DrawPrim(&poly);
                sprintf(text, "%d", D_801B3960.lives[0] - 1);
                fontPrintXY(1, FROZEN_RIGHT(301), 153, text);
                setXY4(&poly, FROZEN_LEFT(16), 206, FROZEN_LEFT(56), 206, FROZEN_LEFT(16), 215, FROZEN_LEFT(56), 215);
                setRGB0(&poly, 10, 10, 10);
                DrawPrim(&poly);
                sprintf(text, "$%d", rest);
                fontPrintXY(1, FROZEN_LEFT(16), 208, text);
            }
            else if (D_801C34EC->unk7D8 == 3)
            {
                s32 y = 190;
                s32 rest;
                if (i == 0)
                {
                    y = 90;
                }
                if (statsMode(D_801C34EC) == 1)
                {
                    x = -10;
                    if (i != 0)
                    {
                        x = 10;
                        y = 160;
                    }
                }
                fontSetColor(1, 200, 200, 50);
                fontPrintXY(1, x + 20, y, "EXTRA LIFE");
                rest = money - 30000;
                p->score = rest;
                setPolyF4(&poly);
                D_801B3960.lives[0]++;
                D_801B3960.lives[1]++;
                if (statsMode(D_801C34EC) != 1)
                {
                    setRGB0(&poly, 10, 10, 10);
                    setXY4(&poly, FROZEN_RIGHT(299), 48, FROZEN_RIGHT(305), 48, FROZEN_RIGHT(299), 63, FROZEN_RIGHT(305), 63);
                    DrawPrim(&poly);
                    sprintf(text, "%d", D_801B3960.lives[1] - 1);
                    fontPrintXY(1, FROZEN_RIGHT(301), 48, text);
                    setXY4(&poly, FROZEN_RIGHT(299), 154, FROZEN_RIGHT(305), 154, FROZEN_RIGHT(299), 169, FROZEN_RIGHT(305), 169);
                    setRGB0(&poly, 10, 10, 10);
                    DrawPrim(&poly);
                    sprintf(text, "%d", D_801B3960.lives[0] - 1);
                    fontPrintXY(1, FROZEN_RIGHT(301), 156, text);
                    if (i == 1)
                    {
                        y += 8;
                    }
                    setXY4(&poly, FROZEN_LEFT(13), y + 16, FROZEN_LEFT(51), y + 16, FROZEN_LEFT(13), y + 25, FROZEN_LEFT(51), y + 25);
                    setRGB0(&poly, 10, 10, 10);
                    DrawPrim(&poly);
                    sprintf(text, "$%d", rest);
                    fontPrintXY(1, FROZEN_LEFT(16), y + 17, text);
                }
                else
                {
                    s32 left;
                    setRGB0(&poly, 10, 10, 10);
                    setXY4(&poly, FROZEN_RIGHT(299), 150, FROZEN_RIGHT(305), 150, FROZEN_RIGHT(299), 165, FROZEN_RIGHT(305), 165);
                    DrawPrim(&poly);
                    sprintf(text, "%d", D_801B3960.lives[1] - 1);
                    left = 11;
                    fontPrintXY(1, FROZEN_RIGHT(301), 153, text);
                    if (i == 1)
                    {
                        left = 171;
                    }
                    setXY4(&poly, left, 213, left + 40, 213, left, 222, left + 40, 222);
                    setRGB0(&poly, 10, 10, 10);
                    DrawPrim(&poly);
                    sprintf(text, "$%d", rest);
                    fontPrintXY(1, left, 213, text);
                }
            }
        }
    }
    func_8016BB58();
    while (!done)
    {
        u8 hit;

        DrawSync(0);
        func_80139F20("HIT X TO CONTINUE", 110, 200, &tick);
        func_8016BB9C();
        hit = func_8016B6DC(0x40, 0);
        if (hit)
        {
            func_8013AF7C(0x4A, 1);
            done = 1;
        }
        if (D_801C34EC->unk7D8 == 3)
        {
            if (func_8016B6DC(0x40, 1))
            {
                func_8013AF7C(0x4A, 1);
                done = 1;
            }
        }
        func_8017DE0C();
    }
    while (func_8017D580(25) > 0)
    {
        func_8017DE0C();
    }
}

static inline s32 viewMode(Hud *v) { return v->unk3A8; }

void func_801395EC(void)
{
    char buf[56];
    s32 dx = 0;
    s32 i;

    func_80167104(0);
    fontPrintCenteredXY(0, FROZEN_TITLE(200), 30, "TIME EXPIRED");
    for (i = 0; i < D_801B3960.unk6; i++)
    {
        s32 x;
        s32 y = 75;

        if (i == 1)
        {
            y = 140;
        }
        if (D_801B3960.unk6 > 1)
        {
            if (viewMode((Hud *)&D_801C34EC->unk6220) == 1)
            {
                dx = 10;
                if (i == 0)
                {
                    dx = -10;
                }
            }
        }
        func_8013A898(dx + 47, y - 5, 220, 18);
        fontSetColor(1, 159, 35, 35);
        sprintf(buf, "$%d OUT OF $%d CASH COLLECTED", func_801F56DC(i), 20900);
        x = dx + 160;
        fontPrintCenteredXY(1, x, y, buf);
        if (func_801F56DC(i) >= 20900)
        {
            fontSetColor(1, 159, 35, 35);
            fontPrintCenteredXY(1, x, y + 20, "CASH BONUS $10000");
            GamePlayer(D_801C34EC, i)->score += 10000;
        }
    }
}

void func_8013978C(s32 i, s32 v)
{
    D_801C3848[i] += v;
}

void func_801397B0(void)
{
    char buf[56];
    s32 dx = 0;
    s32 i;

    func_80167104(0);
    fontPrintCenteredXY(0, FROZEN_TITLE(200), 30, "BONUS OVER");
    for (i = 0; i < D_801B3960.unk6; i++)
    {
        s32 x;
        s32 score;
        s32 y = 75;

        if (i == 1)
        {
            y = 140;
        }
        if (D_801B3960.unk6 > 1)
        {
            if (viewMode((Hud *)&D_801C34EC->unk6220) == 1)
            {
                dx = 10;
                if (i == 0)
                {
                    dx = -10;
                }
            }
        }
        score = D_801C34EC->unk12750 * 2500;
        func_8013A898(dx + 52, y - 5, 214, 37);
        fontSetColor(1, 159, 35, 35);
        sprintf(buf, "$%d OUT OF $%d FOR CASH KILLS", D_801C3848[i], score);
        x = dx + 160;
        fontPrintCenteredXY(1, x, y, buf);
        if (D_801C34EC->unk12754 == 0)
        {
            fontSetColor(1, 159, 35, 35);
            fontPrintCenteredXY(1, x, y + 20, "CASH BONUS $10000");
            GamePlayer(D_801C34EC, i)->score += 10000;
        }
    }
}

static inline s32 hitDamage(Player *p) { return p->unk7F0 / p->unk7E4; }
static inline s32 photoCount(Player *p) { return p->unk80C; }
void func_80139994(void)
{
    char buf[56];
    s32 h, m, s;
    s32 n = 1;
    s32 i, dx;

    func_80167104(0);
    fontPrintCenteredXY(0, FROZEN_TITLE(200), 30, "LEVEL COMPLETE");
    dx = 0;
    func_8013AECC(func_80132EC8(), &h, &m, &s);
    if (h != 0)
    {
        sprintf(buf, "TIME: %ld HOUR%c %ld MINUTE%c %ld SECOND%c", h, h == 1 ? ' ' : 'S', m, m == 1 ? ' ' : 'S', s, s == 1 ? ' ' : 'S');
    }
    else if (m != 0)
    {
        sprintf(buf, "TIME: %ld MINUTE%c %ld SECOND%c", m, m == 1 ? ' ' : 'S', s, s == 1 ? ' ' : 'S');
    }
    else
    {
        sprintf(buf, "TIME: %ld SECOND%c", s, s == 1 ? ' ' : 'S');
    }
    fontPrintCenteredXY(1, FROZEN_TITLE(200), 50, buf);
    if (D_801C34EC->unk7D8 == 3)
    {
        n = 2;
    }
    for (i = 0; i < n; i++)
    {
        s32 y = 75;
        s32 v, x;
        Player *q;

        if (i == 1)
        {
            y = 140;
        }
        if (n > 1)
        {
            if (viewMode((Hud *)&D_801C34EC->unk6220) == 1)
            {
                dx = 10;
                if (i == 0)
                {
                    dx = -10;
                }
            }
        }
        q = (Player *)(i * 0x8B8 + (s32)D_801C34EC + 0xB788);
        v = 0;
        if (q->unk7E8 != 0)
        {
            v = q->unk7E4 * 100 / q->unk7E8;
        }
        func_8013A898(dx + 84, y - 5, 150, 47);
        fontSetColor(1, 159, 35, 35);
        sprintf(buf, "HIT RATIO: %ld%%", v);
        x = dx + 160;
        fontPrintCenteredXY(1, x, y, buf);
        if (v != 0)
        {
            v = hitDamage(&D_801C34EC->players[i]);
        }
        fontSetColor(1, 159, 35, 35);
        sprintf(buf, "DAMAGE PER HIT: %ld", v);
        fontPrintCenteredXY(1, x, y + 15, buf);
        if (D_801C34EC->unk127E5)
        {
            fontSetColor(1, 159, 35, 35);
            sprintf(buf, "%d OUT OF %d PHOTOS TAKEN", photoCount(&D_801C34EC->players[i]), 6);
            fontPrintCenteredXY(1, x, y + 30, buf);
        }
    }
}

char *D_801B389C[3] = {"RESUME GAME", "QUIT GAME", 0};
char *D_801B38A8[3] = {"NO", "YES", 0};
s32 D_801B38B4[12] = {1, 0, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1};

static inline void GameSet127AE(Game *g, s32 i, s32 v)
{
    g->unk127AE[i] = v;
}

void func_80139D54(void)
{
    s32 i;

    memset(&D_801B3960, 0, 0x3C);
    for (i = 0; i < 4; i++)
    {
        GameSet127AE(D_801C34EC, i, 1);
    }
}

s32 func_80139DB8(s32 frames, char *s, s32 x, s32 y, s32 *blink)
{
    s32 r = 0;
    s32 done = 0;

    for (; !done; frames--)
    {
        if (frames <= 0)
        {
            break;
        }
        if (*blink > 0)
        {
            if (s != 0)
            {
                func_80139F20(s, x, y, blink);
            }
        }
        else if (s != 0)
        {
            fontPrintXY(1, x, y, s);
        }
        func_8016BB9C();
        if ((u8)func_8016B6DC(0x40, 0))
        {
            done = 1;
        }
        if ((u8)func_8016B6DC(0x800, 0))
        {
            done = 1;
        }
        if ((u8)func_8016B6DC(0x10, 0))
        {
            r = D_801B394C[--D_801C34FC];
            done = 1;
        }
        if ((u8)func_8016B6DC(0x80, 0))
        {
            done = 1;
            r = 1;
        }
        VSync(0);
    }
    return r;
}

/* blinking text */
void func_80139F20(char *text, s32 x, s32 y, s32 *tick)
{
    *tick = *tick + 1;
    if (*tick > 30)
    {
        *tick = 1;
    }
    if (*tick > 15)
    {
        func_801670B4(1);
        fontPrintXY(1, x, y, text);
    }
    else if (*tick < 16)
    {
        fontPrintXY(1, x, y, text);
    }
}

/* an animated screen: 6 frames in two halves */
void func_80139FC4(s32 right)
{
    if (--D_801C3840 < 0)
    {
        D_801C383C++;
        if (D_801C383C >= 6)
        {
            D_801C383C = 0;
        }
        D_801C3840 = 16;
    }
    screenDisplayImage(right, D_801B3A14[D_801C383C], 0, 0);
    screenDisplayImage(right, D_801B3A14[D_801C383C + 6], 0x11F, 0);
}

s32 func_8013A06C(void)
{
    return D_801B3960.linked;
}

s32 func_8013A07C(s32 player, s32 allowed)
{
    char buf[32];
    s32 sel = 0;
    s32 done = 0;
    s32 port;
    s32 v;
    s32 y;
    s32 n;
    s8 **items;
    s8 **item;

    D_801C32F8 = 0;
    D_801C32FC = 0;
    screenLostALife();
    func_80120F68(D_801C34EC);
    if (func_8013A06C() != 0)
    {
        if (func_8016BDA8(player) == 0)
        {
            s32 r;
            fontPrintCenteredXY(sel, 160, 70, "OTHER PS PAUSE");
            r = -1;
            do
            {
                func_8012D45C();
                if (func_8012DBB0() != 0)
                {
                    r = 0;
                }
                else if (func_8012DB94() != 0)
                {
                    r = 1;
                }
            } while (r == -1);
            func_8012DBBC();
            func_8012D3D0();
            D_801C32F8 = 1;
            D_801C32FC = 0;
            return r;
        }
    }
    func_8016BE08(0);
    port = func_8016BE60(player);
    while (!done)
    {
        y = 100;
        func_8016BB9C();
        func_8013A898(70, 70, 180, 80);
        if (func_8016C10C(port) != 0)
        {
            v = -1;
        }
        else
        {
            v = port;
        }
        if (v >= 0)
        {
            sprintf(buf, "CONTROLLER %d REMOVED", func_8016BE60(player) + 1);
            ((void (*)(s32, s32, s32, void *))fontPrintCenteredXY)(1, 160, 75, buf);
        }
        else
        {
            sprintf(buf, "PLAYER %d PAUSE", player + 1);
            ((void (*)(s32, s32, s32, void *))fontPrintCenteredXY)(0, 160, 75, buf);
        }
        for (n = 0; D_801B389C[n] != 0; n++)
        {
            if (n == sel)
            {
                func_80167104(1);
                ((void (*)(s32, s32, s32, void *))fontPrintCenteredXY)(1, 160, y, D_801B389C[sel]);
            }
            else
            {
                func_801670B4(1);
                ((void (*)(s32, s32, s32, void *))fontPrintCenteredXY)(1, 160, y, D_801B389C[n]);
            }
            y += 15;
        }
        y += 8;
        fontSetColor(1, 200, 200, 50);
        fontPrintCenteredXY(1, 160, y, "HIT X TO SELECT");
        if (func_8016B6DC(0x4000, port))
        {
            func_8013AF7C(72, 0);
            if (++sel == n)
            {
                sel = 0;
            }
        }
        if (func_8016B6DC(0x1000, port))
        {
            func_8013AF7C(72, 0);
            if (--sel < 0)
            {
                sel = n - 1;
            }
        }
        if (func_8016B6DC(0x40, port))
        {
            func_8013AF7C(74, 0);
            done = 1;
        }
        func_8017DE0C();
    }
    if (sel == 1)
    {
        sel = func_8013A440(port, 1);
    }
    if (func_8013A06C() != 0)
    {
        if (func_8016BDA8(player) != 0)
        {
            if (sel == 0 || sel == 2)
            {
                func_8012DBA0();
            }
            else if (sel == 1)
            {
                func_8012DB84();
            }
            func_8012D80C();
            func_8012D78C();
        }
    }
    if (*(u8 *)((u8 *)&D_801B3960 + 7) != 0)
    {
        func_8012DBBC();
        func_8012D3D0();
        D_801C32F8 = 1;
        D_801C32FC = 0;
    }
    func_8016BB58();
    func_8016BE08(1);
    return sel;
}

s32 func_8013A440(s32 a, s32 b)
{
    s32 done = 0;
    s32 sel = 0;
    s32 i, y;

    do
    {
        y = 120;
        func_8016BB9C();
        func_8013A898(80, 85, 160, 70);
        fontSetColor(0, 130, 130, 20);
        fontPrintCenteredXY(0, 160, 90, "QUIT GAME?");
        for (i = 0; D_801B38A8[i] != 0; i++)
        {
            if (i == sel)
            {
                fontSetColor(1, 200, 200, 50);
                fontPrintCenteredXY(1, 160, y, D_801B38A8[sel]);
            }
            else
            {
                fontSetColor(1, 80, 80, 50);
                fontPrintCenteredXY(1, 160, y, D_801B38A8[i]);
            }
            y += 15;
        }
        if (func_8016B6DC(0x4000, a) & 0xFF)
        {
            if (b != 0)
            {
                func_8013AF7C(72, 0);
            }
            else
            {
                func_8013AF34(44);
            }
            sel++;
            if (sel == i)
            {
                sel = 0;
            }
        }
        if (func_8016B6DC(0x1000, a) & 0xFF)
        {
            if (b != 0)
            {
                func_8013AF7C(72, 0);
            }
            else
            {
                func_8013AF34(44);
            }
            sel--;
            if (sel < 0)
            {
                sel = i - 1;
            }
        }
        if (func_8016B6DC(0x40, a) & 0xFF)
        {
            if (b != 0)
            {
                func_8013AF7C(74, 0);
            }
            else
            {
                func_8013AF34(45);
            }
            done = 1;
        }
        func_8017DE0C();
    } while (done == 0);
    return sel;
}

s32 func_8013A654(s32 a, s32 b)
{
    s32 done = 0;
    s32 sel = 1;
    s32 i, y;

    do
    {
        y = 120;
        func_8016BB9C();
        func_8013A898(70, 80, 180, 70);
        func_80167104(0);
        if (b == 1)
        {
            fontPrintCenteredXY(0, 160, 85, "SORRY");
        }
        else if (b == 4)
        {
            fontPrintCenteredXY(0, 160, 85, " CONGRATULATIONS");
        }
        fontSetColor(1, 100, 100, 20);
        fontPrintCenteredXY(1, 160, y - 15, "PLAY AGAIN?");
        for (i = 0; D_801B38A8[i] != 0; i++)
        {
            if (i == sel)
            {
                fontSetColor(1, 200, 200, 50);
                fontPrintCenteredXY(1, 160, y, D_801B38A8[sel]);
            }
            else
            {
                fontSetColor(1, 80, 80, 50);
                fontPrintCenteredXY(1, 160, y, D_801B38A8[i]);
            }
            y += 15;
        }
        if (func_8016B6DC(0x4000, a) & 0xFF)
        {
            sel++;
            if (sel == i)
            {
                sel = 0;
            }
            func_8013AF7C(72, 1);
        }
        if (func_8016B6DC(0x1000, a) & 0xFF)
        {
            sel--;
            if (sel < 0)
            {
                sel = i - 1;
            }
            func_8013AF7C(72, 1);
        }
        if (func_8016B6DC(0x40, a) & 0xFF)
        {
            done = 1;
            func_8013AF7C(74, 1);
        }
        func_8017DE0C();
    } while (done == 0);
    while (func_8017D580(25) > 0)
    {
        func_8017DE0C();
    }
    return sel;
}

void func_8013A898(s32 x, s32 y, s32 w, s32 h)
{
    POLY_F4 p;
    LINE_F2 l;
    s32 x2 = x + w;
    s32 y2 = y + h;

    setPolyF4(&p);
    setLineF2(&l);
    setRGB0(&l, 120, 50, 20);
    setXY4(&p, x, y, x2, y, x, y2, x2, y2);
    setRGB0(&p, 10, 10, 10);
    DrawPrim(&p);
    setXY2(&l, x, y, x2, y);
    DrawPrim(&l);
    setXY2(&l, x2, y, x2, y2);
    DrawPrim(&l);
    setXY2(&l, x2, y2, x, y2);
    DrawPrim(&l);
    setXY2(&l, x, y2, x, y);
    DrawPrim(&l);
}

s32 func_8013A9CC(void)
{
    return (s32)D_801B379C[D_801B3960.level];
}

u8 func_8013A9F0(s32 i)
{
    return D_801B3960.lives[i];
}

static inline Player *crec2(Game *g, s32 i)
{
    return (g->players + i);
}

void func_8013AA08(s32 view, RenderFrame *db)
{
    char buf[16];
    s32 x;
    s32 y;
    s32 w;
    s32 h;
    s32 i;
    s32 dy;
    s32 money;
    POLY_F4 *p;
    MatchState *gs;

    i = 0;
    gs = &D_801B3960;
    while (1)
    {
        if (!(i < gs->unk6))
        {
            break;
        }
        if (crec2(D_801C34EC, i)->unk7CC == view)
        {
            if (func_8016BDA8(i))
            {
                func_801796BC(view, &x, &y, &w, &h);
                if (*(i + gs->unk10) && D_801DFF50[i] < 0)
                {
                    fontSetColor(1, 200, 200, 50);
                    func_80167620(1, w >> 1, h / 2 - 15, "50 POINTS DEDUCTED", (TextPrims *)db);
                    fontSetColor(0, 255, 50, 50);
                    func_80167620(0, w >> 1, h / 2 - 5, "PRESS X", (TextPrims *)db);
                    fontSetColor(0, 255, 50, 50);
                    func_80167620(0, w >> 1, h / 2 + 10, "TO CONTINUE", (TextPrims *)db);
                    goto next;
                }
                dy = 0;
                if (view == 1)
                {
                    Hud *v = (Hud *)&D_801C34EC->unk6220;
                    dy = (v->unk3A8 != 1) << 3;
                }
                money = (D_801C34EC->players + i)->unk7F4 + D_801DFF40[i];
                sprintf(buf, "SCORE:%ld", money);
                func_80167620(1, w - 39, 22 - dy, buf, (TextPrims *)db);
                p = (POLY_F4 *)db->unk8;
                *(u8 *)((u8 *)p + 3) = 5;
                p->code = 0x28;
                setRGB0(p, 0, 0, 0);
                setXY0(p, w - 74, 21 - dy);
                p->x1 = w - 4;
                p->y1 = 21 - dy;
                p->x2 = w - 74;
                p->y2 = 33 - dy;
                p->x3 = w - 4;
                p->y3 = 33 - dy;
                AddPrim(db->ot, p);
                db->unk8 = (s32)((POLY_F4 *)db->unk8 + 4);
            }
        }
    next:;
        i++;
    }
}

void func_8013ACCC(void)
{
    s32 i;

    i = 0;
    while (1)
    {
        if (!(i < D_801B3960.unk6))
        {
            break;
        }
        if (D_801B3960.unk10[i])
        {
            if (func_8016BDA8(i))
            {
                if (--D_801DFF50[i] < 0)
                {
                    if (func_8016B6DC(0x40, i))
                    {
                        if ((D_801DFF40[i] += (D_801C34EC->players + i)->unk7F4 - 50) < 0)
                        {
                            D_801DFF40[i] = 0;
                        }
                        func_80147784((Player *)crec2(D_801C34EC, i));
                        D_801B3960.unk10[i] = 0;
                        func_801382EC(i);
                    }
                }
            }
            else if (crec2(D_801C34EC, i)->unk10C > 0)
            {
                func_80147784((Player *)crec2(D_801C34EC, i));
                D_801B3960.unk10[i] = 0;
                func_801382EC(i);
            }
        }
        else if (crec2(D_801C34EC, i)->unk8C)
        {
            D_801B3960.unk10[i] = 1;
            D_801B3960.vs[i].unk2++;
            D_801DFF50[i] = 60;
            if (D_801B3960.unk6 == 2)
            {
                if (i == 0)
                {
                    D_801B3960.vs[1].unk0++;
                }
                else
                {
                    D_801B3960.vs[0].unk0++;
                }
            }
        }
        i++;
    }
}

/* seconds to hours, minutes and seconds */
void func_8013AECC(u32 frames, s32 *h, s32 *m, s32 *s)
{
    u32 secs = frames / 60;
    u32 mins = secs / 60;
    u32 hours = mins / 60;

    *h = hours;
    *m = mins - hours * 60;
    *s = secs - mins * 60;
}

void func_8013AF34(s32 id)
{
    s32 idx;

    D_801C31CC.id = id;
    idx = D_801C3844++;
    D_801C31CC.idx = idx;
    func_8013BDCC((s32 *)D_801C34F4, 0, 0);
}

void func_8013AF7C(s32 a, s32 loud)
{
    s32 id = 25;

    D_801C31CC.id = id;
    D_801C31CC.idx = rand();
    D_801C31CC.unk14 = a;
    D_801C31CC.unk10 = -1;
    if (loud)
    {
        D_801C31CC.unk18 = 100;
    }
    else
    {
        D_801C31CC.unk18 = 50;
    }
    func_8013BDCC((s32 *)D_801C34F4, 0, 0);
}

#ifdef PLATFORM_PC
/* The credits had no music: the drive could not play it and read the pictures. The disc has their song, though, as
 * its last track, which nothing plays (MUSIC\BLANK.DA; CREDIT.DA is what Funtopia plays). It is longer than the
 * credits, and fades out with the last picture */
#define CREDITS_TRACK 17
#define CREDITS_FADE 4590 /* in vertical blanks, of the 4800 that the credits take */

static void creditsVolume(s32 tick)
{
    s32 left = tick < CREDITS_FADE ? 200 : tick < CREDITS_FADE + 200 ? CREDITS_FADE + 200 - tick : 0;

    set_music_volume(func_8013B594() * left / 200);
}
#endif

static inline void movie(char *path, s32 end, s32 hires) { func_8013B28C(path, end, hires, func_8013B1FC); }
void func_8013AFF8(void)
{
    char path[40];
    u_long *image = (u_long *)PSX_RAM(0x800201D0);
    s32 ends[17] = {
        488, 487, 479, 504, 498, 486, 486, 504, 490, 515, 472, 120, 338, 338, 338, 338, 338};
    s32 i;

    D_801C3508 = 0;
    for (i = 0; i < D_801C34EC->unk12728; i++)
    {
        s32 playing;

        if (D_801B38E4[i] >= 12)
        {
            sprintf(path, "\\\\MOVIES\\BOSSEND.STR;1");
        }
        else
        {
            sprintf(path, "\\\\MOVIES\\END%d.STR;1", (D_801B38E4[i] + 1) * 16);
        }
        movie(path, ends[D_801B38E4[i]] - 2, 1);
        playing = 1;
        while (playing)
        {
            func_8016BB9C();
            if (func_8016B6DC(0x40, i))
            {
                func_8013AF7C(74, 0);
                playing = 0;
            }
        }
    }
    func_80166D2C(image, "SHELL\\CR\\CREND1.TIM");
    func_80133658();
    screenDisplayImage(0, image, 0, 0);
    screenDisplayImage(1, image, 0, 0);
#ifdef PLATFORM_PC
    if (rt_credits_music())
    {
        creditsVolume(0);
        D_801C34F8->play(CREDITS_TRACK);
    }
#endif
    for (i = 0; i < 8; i++)
    {
        s32 wait;

        for (wait = 600; wait > 0; wait--)
        {
            DrawSync(0);
            VSync(0);
            screenDisplayImage(1, image, 0, 0);
#ifdef PLATFORM_PC
            if (rt_credits_music() && i * 600 + 600 - wait >= CREDITS_FADE)
            {
                creditsVolume(i * 600 + 600 - wait);
            }
#endif
        }
        if (i != 7)
        {
#ifdef PLATFORM_PC
            /* past the drive, which is playing */
            sprintf(path, "\\SHELL\\CR\\CREND%d.TIM;1", i + 2);
            if (psx_read_disc_file(path, 0, image, 153620))
            {
                continue;
            }
#endif
            sprintf(path, "SHELL\\CR\\CREND%d.TIM", i + 2);
            func_80166D2C(image, path);
        }
    }
#ifdef PLATFORM_PC
    D_801C34F8->stop(2);
    set_music_volume(0);
#endif
}

s32 func_8013B1FC(s32 frames, u32 end, s32 c)
{
    s32 r;

    D_801C3850 = 0;
    if (D_801C3508)
    {
        if (frames >= 35)
        {
            if (func_8016B6DC(0x800, 5))
            {
                D_801C3850 = 0x800;
            }
            r = 0;
            if (func_8016B6DC(0x40, 5))
            {
                r = 1;
            }
            else if (func_8016B6DC(0x800, 5))
            {
                r = 1;
            }
            return r;
        }
    }
    return 0;
}

s32 func_8013B28C(char *name, u32 end, s32 hires, s32 (*func)(s32, u32, s32))
{
    u8 id = 1;
    s32 w = 320;
    s32 h;

    func_8016BE08(1);
    VSync(0);
    h = 240;
    DrawSync(0);
    if (hires)
    {
        w = 480;
        SetDefDispEnv(&D_801CC7D0[0], 0, 0, 320, h);
        SetDefDispEnv(&D_801CC7D0[1], 480, 0, 320, h);
        D_801CC7D0[0].isrgb24 = 1;
        D_801CC7D0[1].isrgb24 = 1;
        PutDispEnv(&D_801CC7D0[1]);
        SetDefDrawEnv(&D_801CC710[0], 0, 0, 480, 256);
        SetDefDrawEnv(&D_801CC710[1], 480, 0, 480, 256);
        D_801CC710[0].isbg = 1;
        D_801CC710[1].isbg = 1;
        PutDrawEnv(&D_801CC710[1]);
    }
    else
    {
        SetDefDispEnv(&D_801CC7D0[0], 0, 0, 320, h);
        SetDefDispEnv(&D_801CC7D0[1], 320, 0, 320, h);
    }
    moviePlay(name, func, 0, hires, end, 0, 0, w, 0, 320, h, D_801CC7D0, &id);
    DrawSync(0);
    VSync(0);
    VSync(0);
    VSync(0);
    func_8016BE08(0);
    return D_801C3850;
}

/* the loading bar, a percent full */
void func_8013B478(s32 a, s32 y)
{
    u_long *buf = (u_long *)((u8 *)func_80132F8C() + 25000);

    if (y != 0)
    {
        D_801C3830 = y;
        func_80166D2C(buf, "SHELL\\LOADING.TIM");
    }
    screenDisplayImage(1, buf, 120, D_801C3830);
    setPolyF4(&D_801CC800);
    setXY4(&D_801CC800, 128, D_801C3830 + 34, a * 74 / 100 + 128, D_801C3830 + 34, 128, D_801C3830 + 41, a * 74 / 100 + 128, D_801C3830 + 41);
    setRGB0(&D_801CC800, 120, 50, 20);
    DrawPrim(&D_801CC800);
    DrawSync(0);
}

u8 func_8013B584(void)
{
    return D_801B399C.sfx;
}

u8 func_8013B594(void)
{
    return D_801B399C.music;
}

void func_8013B5A4(s32 v)
{
    char name[40];

    if (v == 1)
    {
        sprintf(name, "%s%s.%s", "OVR\\", "SHELL", "BIN");
    }
    else if (v == 2)
    {
        sprintf(name, "%s%s.%s", "OVR\\", "MEMC", "BIN");
    }
    else if (D_801B38B4[D_801B3960.level] != 0)
    {
        sprintf(name, "%s%s.%s", "OVR\\", D_801B379C[D_801B3960.level], "BIN");
    }
    else
    {
        return;
    }
#ifdef PLATFORM_PC
    rt_overlay_load(name);
#else
    func_80166D2C((void *)D_800F4580, name);
#endif
}

s32 func_8013B690(void)
{
    return D_801C3474;
}

s32 func_8013B69C(void)
{
    return D_801B3960.unk6;
}

/* destructor of the memory card object, which is in an overlay. The compiler made these two for a global
   C++ object; their addresses are in ctors.cpp */
void func_8013B6AC(void)
{
    func_801F57BC(D_801B2F1C, 2);
}

/* constructor of the memory card object */
s32 func_8013B6D4(void)
{
    return func_801F5794(D_801B2F1C);
}

} /* extern "C" */
