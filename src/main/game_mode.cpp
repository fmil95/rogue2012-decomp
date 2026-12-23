#include "game_mode.h"
#include "camera.h"
#include "debris.h"
#include "engine_a.h"
#include "engine_anim.h"
#include "engine_c.h"
#include "engine_draw.h"
#include "engine_font.h"
#include "engine_hit.h"
#include "engine_interp.h"
#include "engine_math.h"
#include "engine_render.h"
#include "game_c.h"
#include "game_main.h"
#include "hud.h"
#include "link_events.h"
#include "link_packet.h"
#include "link_session.h"
#include "overlay.h"
#include "particles.h"
#include "sdk.h"
#include "timer.h"
#include "trails.h"
#include "view.h"
#include "world.h"

#ifdef PLATFORM_PC
#include "rt_tween.h"
#endif

extern "C"
{

s32 D_801C3370 = 0;
s32 D_801C3374 = 0;
s32 D_801C3378 = 0;
s32 D_801C337C = 20;

#ifdef PLATFORM_PC
FrameMemory rt_frame_memory;
#else
s32 D_80184D7C[20500];
s32 D_80198DCC[20500];
s32 D_801ACE1C[1536];
s32 D_801AE61C[1536];
s32 D_801AFE1C[1536];
s32 D_801B161C[1536];
#endif
char D_801B2E1C[32];
DRAWENV D_801B2E3C[2];
Rec14 D_801B2EF4[2];

static RenderFrame *D_801C380C;
static RenderFrame *D_801C3810;
static s32 D_801C3814;
static s32 D_801C3818;
static s32 D_801C381C;
static s16 D_801C3820;    /* the RECT that is copied between buffers */
static s16 D_801C3822;
static s16 D_801C3824;
static s16 D_801C3826;
static RtEvent D_801CBB58[4];
static RenderFrame D_801CBB78[2];
static RenderFrame D_801CBC78[2];
static char D_801CBD78[24];
static LightFile D_801CBD90;
static Car *D_801CC590[18][2];
static s32 D_801CC620[18][2];

void func_80132060(void)
{
    func_8016D08C();
    func_8017942C();
    func_8016BE08(0);
}

s32 func_80132090(void)
{
    char state[16];
    LinkMsg msg;
    s32 count;
    s32 frame;
    s32 link;
    s32 blink;
    s32 t0;
    s32 mode;
    RenderFrame *db;
    RenderFrame *p;
    Game *g;
    Stats *e;

    memset(state, 0, 16);
    frame = 1;
    link = func_8013A06C();
    blink = 16;
    count = 0;
    D_801C3818 = 0;
    D_801C381C = 20;
    func_8016BE08(1);
    t0 = GetCurTics();
    D_801C380C = D_801CBB78;
    if (D_801C3378 != 0)
    {
        D_801C3810 = D_801CBC78;
    }
    rtClearScheduledEvents();
    func_80178A80(1);
    func_8011EE48(D_801C34EC);
    func_8016D098();
    if (link != 0)
    {
        D_801C32F8 = 0;
        if (link == 1)
        {
            msg.m.op = 4;
            func_8012D1AC(&msg, 4);
            func_8012D290(msg.b, 4);
        }
        else
        {
            func_8012D290(msg.b, 4);
            msg.m.op = 4;
            func_8012D1AC(&msg, 4);
        }
        D_801C32F8 = 1;
    }
    if (D_801C34EC->unk7D8 == 3)
    {
        D_801C337C = 15;
    }
    else
    {
        D_801C337C = 20;
    }
    while (rtUpdateScheduledEvents() == 0)
    {
        p = D_801CBB78;
        if (D_801C380C == p)
        {
            p++;
        }
        db = p;
        db->unk8 = (s32)db->prims;
        D_801C380C = db;
        ClearOTagR((u_long *)db->ot, 0x600);
        func_8016BB9C();
        if (link != 0)
        {
            func_8012D80C();
            func_8013ACCC();
            func_8013AA08(0, db);
        }
        if (D_801C3818 != 0)
        {
            if (D_801C3378 != 0 && (e = &D_801C34EC->unk6220)->vals[0xEA] == 1)
            {
                fontSetColor(1, 200, 200, 50);
                func_80167620(1, 80, 100, D_801CBD78, (TextPrims *)D_801C380C);
            }
            else
            {
                fontSetColor(0, 200, 200, 50);
                func_80167620(0, AT_MIDDLE(160), 100, D_801CBD78, (TextPrims *)D_801C380C);
            }
            D_801C3818 = 0;
        }
        func_8011EE48(D_801C34EC);
        D_801C3814 = SetSp(PSX_SPAD(0x1F8003FC));
        func_80164EA0();
        func_8011DDD0(timerGetFrameTicks());
        func_8011305C();
        func_80140564();
        func_80176E9C(timerGetFrameTicks());
#ifdef PLATFORM_PC
        rtStingerStep(timerGetFrameTicks());
#endif
        func_8013ED18();
        func_801277B4();
        mode = D_801C34EC->unk12688;
        switch (mode)
        {
        case 7:
            func_801F8374(timerGetFrameTicks());
            break;
        case 4:
            ((void (*)(s32))func_801F550C)(timerGetFrameTicks());
            break;
        }
        func_80179064(0);
#ifdef PLATFORM_PC
        rtTweenHud(db, 0);
#endif
        func_8010B5BC((Hud *)&D_801C34EC->unk6220, 0);
#ifdef PLATFORM_PC
        rtTweenHud(db, 1);
#endif
        debrisDraw((s32)db, 0);
        SetSp(D_801C3814);
        func_801667BC(0);
        func_80127F18(0);
        func_8011E990(db);
        func_80140720(db);
        func_80113D0C(db);
        g = D_801C34EC;
        func_80129E1C((Zap *)g->unk12380, 0, db);
        func_80129E1C((Zap *)&g->unk12380[1], 0, db);
        func_8013E2D0(db);
        renderFlipFrame();
#ifdef PLATFORM_PC
        if (D_801C3378 == 0)
        {
            rtTweenStep();
        }
        if (!rtTweenModels(db))
#endif
        func_8016DA7C(db, 0);
        func_8012E7D4();
        if (D_801C3378 != 0)
        {
            {
                RenderFrame *q = D_801CBC78;
                if (D_801C3810 == q)
                {
                    q++;
                }
                D_801C3810 = q;
                ClearOTagR((u_long *)q->ot, 0x600);
            }
            D_801C3814 = SetSp(PSX_SPAD(0x1F8003FC));
            func_80179064(1);
            D_801C3810->unk8 = db->unk8;
            if (func_8013A06C() != 0)
            {
                func_8013AA08(1, D_801C3810);
            }
            func_8010B5BC((Hud *)&D_801C34EC->unk6220, 1);
            debrisDraw((s32)D_801C3810, 1);
            SetSp(D_801C3814);
            func_801667BC(1);
            func_80127F18(1);
            func_8011E990(D_801C3810);
            func_80140720(D_801C3810);
            func_80113D0C(D_801C3810);
            {
                Game *g2 = D_801C34EC;
                RenderFrame *d2 = D_801C3810;
                func_80129E1C((Zap *)g2->unk12380, 1, d2);
                func_80129E1C((Zap *)&g2->unk12380[1], 1, d2);
            }
            func_8013E2D0(D_801C3810);
            func_8016DA7C(D_801C3810, 1);
        }
        if (D_801C34EC->unk7D8 == 0)
        {
            if (--blink <= 0)
            {
                blink = 16;
            }
            if (blink < 8)
            {
                fontSetColor(0, 255, 50, 50);
            }
            else
            {
                fontSetColor(0, 100, 50, 50);
            }
            func_80167620(0, AT_MIDDLE(160), 40, "DEMO", (TextPrims *)db);
        }
        if (link != 0)
        {
            if (frame < 4)
            {
                frame++;
            }
            else
            {
                frame = -4000;
            }
            if (link == 1)
            {
                func_8012D78C();
                func_8012D45C();
            }
            else
            {
                func_8012D45C();
                func_8012D78C();
            }
        }
        DrawSync(0);
        func_801701E4(timerGetFrameTicks());
        GetCurTics();
        if (D_801C34EC->unk7D8 != 0)
        {
            func_801327B8(&count, (s32 *)state);
        }
#ifdef PLATFORM_PC
        rtTweenShow(db, t0, D_801C337C);
#endif
        VSync(0);
        if (link != 0 && frame == 3)
        {
            func_8012D3D0();
        }
        goto pace;
        do
        {
            VSync(0);
        pace:;
        } while (D_801C337C < timerTicsToFrameRate(GetCurTics() - t0));
        func_80132EA4(timerGetFrameTicks());
        func_80178910();
        t0 = GetCurTics();
        func_8011AE24();
        func_80163B54();
#ifdef PLATFORM_PC
        if (rt_tween_on)
        {
            psx_show(&db->draw, &db->disp, (u_long *)db->ot + 0x5FF, 1);
            continue;
        }
#endif
        PutDrawEnv(&db->draw);
        PutDispEnv(&db->disp);
        DrawOTag((u_long *)db->ot + 0x5FF);
        switch (D_801C3378)
        {
        case 0:
            break;
        case 1:
            PutDrawEnv(&D_801C3810->draw);
            DrawOTag((u_long *)D_801C3810->ot + 0x5FF);
            break;
        case 2:
            PutDrawEnv(&D_801C3810->draw);
            DrawOTag((u_long *)D_801C3810->ot + 0x5FF);
            break;
        }
    }
#ifdef PLATFORM_PC
    rtTweenStop();
#endif
    func_80120F68(D_801C34EC);
    func_80132060();
    return D_801C3374;
}

s32 D_801C3388 = 0;
s32 D_801C338C = 0;
s32 D_801C3390 = 0;

static inline void set_music_volume(s32 v)
{
    D_801C36C0 = v < D_801C36D8 ? v : D_801C36D8;
    D_801C36C0 = v < D_801C36DC ? D_801C36DC : v;
    ((void (*)(s32, s32, s32))SsSetSerialVol)(0, (s16)D_801C36C0, (s16)D_801C36C0);
}

void func_801327B8(s32 *result, s32 *start)
{
    s32 held[4];
    s32 res;
    s32 i;
    s32 want;
    s32 off;
    u32 dt;
    s32 v;
    u8 vb;

    memset(held, 0, 16);
    res = -1;
    s32 ok[4] = {-1, -1, -1, -1};
    i = 0;
    while (1)
    {
        if (i >= D_801C34EC->unk12728)
        {
            break;
        }
        off = i * 0x8B8 + 0xB788;
        if (*(u8 *)((u8 *)D_801C34EC + off + 140) != 0)
        {
            i++;
            continue;
        }
        if (func_8016C10C(i) == 0)
        {
            want = 0;
            if (func_8013A06C() == 2)
            {
                want = (u32)func_80132EC8() < 20;
            }
            if (want == 0)
            {
                ok[i] = 1;
                held[i] = 1;
            }
            i++;
            continue;
        }
        if (D_801C381C <= 0)
        {
            held[i] = func_8016B6DC(0x800, i);
        }
        else
        {
            D_801C381C--;
        }
        if (func_8016B6DC(0x100, i) != 0 && held[i] != 0)
        {
            held[i] = 0;
            if (start[i] == 0)
            {
                start[i] = GetCurTics();
            }
            else if ((u32)(GetCurTics() - start[i]) > 12000000)
            {
                func_80132060();
                func_80132CF4(3, 0);
            }
            else
            {
                dt = GetCurTics() - start[i];
                sprintf(D_801CBD78, "Reset in %ld second(s)", (12000000 - dt) / 4000000 + 1);
                D_801C3818 = 1;
            }
        }
        else
        {
            start[i] = 0;
        }
        i++;
    }
    i = 0;
    while (1)
    {
        if (i >= D_801C34EC->unk12728)
        {
            break;
        }
        if (res >= 0)
        {
            break;
        }
        want = 0;
        if (func_80132C78(i, held[i]) != 0)
        {
            want = *result == 0;
        }
        if (want != 0)
        {
#ifdef PLATFORM_PC
            psx_draw_finish(); /* the menu uses both buffers */
#endif
            func_8013BED8(D_801C34F4, 0);
            D_801C34F8->stop(0);
            set_music_volume(0);
            res = func_8013A07C(i, ok[i]);
            D_801C381C = 10;
            if (func_8013A06C() != 0)
            {
                func_8012DB5C();
            }
        }
        i++;
    }
    if (res == 0)
    {
        D_801C34F8->resume(0);
        vb = func_8013B594();
        v = D_801C34EC->unk12688;
        set_music_volume(vb * func_8013C98C(D_801C34F4, v) / 127);
    }
    if (res == 1)
    {
        func_80132060();
        func_80132CF4(3, 0);
    }
    else if (res == 2)
    {
        *result = 1;
    }
}

s32 func_80132C78(s32 a, s32 b)
{
    if (func_8013A06C())
    {
        if (func_8012DB48(a))
        {
            return 1;
        }
        if (func_8016BDA8(a) && b)
        {
            func_8012DA78(a);
        }
    }
    else if (b)
    {
        return 1;
    }
    return 0;
}

void func_80132CF4(s32 value, s32 time)
{
    s32 n;

    func_80124B80(D_801C34EC, value);
    n = D_801C3370;
    if (n < 4)
    {
        D_801CBB58[n].value = value;
        D_801CBB58[n].time = time;
        D_801C3370 = n + 1;
    }
}

void rtClearScheduledEvents(void)
{
    s32 i;

    for (i = 0; i < 4; i++)
    {
        D_801CBB58[D_801C3370].value = 0;
        D_801CBB58[D_801C3370].time = -1;
    }
    D_801C3370 = 0;
    D_801C3374 = 0;
}

s32 rtUpdateScheduledEvents(void)
{
    s32 fired;
    s32 i;

    if (!D_801C3370)
    {
        return 0;
    }
    fired = -1;
    for (i = 0; i < D_801C3370; i++)
    {
        D_801CBB58[i].time -= (s16)timerGetFrameTicks();
        if (D_801CBB58[i].time < 0)
        {
            fired = i;
        }
    }
    if (fired == -1)
    {
        return 0;
    }
    D_801C3374 = D_801CBB58[fired].value;
    for (i = fired + 1; i < D_801C3370; i++)
    {
        D_801CBB58[i - 1].value = D_801CBB58[i].value;
        D_801CBB58[i - 1].time = D_801CBB58[i].time;
    }
    D_801C3370--;
    return 1;
}

void func_80132EA4(s32 v)
{
    D_801C3388 += v;
}

void func_80132EBC(void)
{
    D_801C3388 = 0;
}

s32 func_80132EC8(void)
{
    return D_801C3388;
}

RenderFrame *func_80132ED4(void)
{
    return D_801CBB78;
}

s32 func_80132EE0(void)
{
    return D_801C380C == D_801CBB78;
}

s32 func_80132EF8(void)
{
    return D_801C380C != D_801CBB78;
}

RenderFrame *func_80132F10(void)
{
    return D_801C380C;
}

RenderFrame *func_80132F1C(void)
{
    return D_801CBC78;
}

RenderFrame *func_80132F28(void)
{
    return D_801C3810;
}

void renderSelectFrame(s32 second)
{
    D_801C380C = D_801CBB78;
    if (second)
    {
        D_801C380C = &D_801CBB78[1];
    }
}

void renderSelectFrame1(s32 second)
{
    D_801C3810 = D_801CBC78;
    if (second)
    {
        D_801C3810 = &D_801CBC78[1];
    }
}

s32 func_80132F74(void)
{
    return D_801C380C != D_801CBB78;
}

void *func_80132F8C(void)
{
    return D_80184D7C;
}

void *func_80132F98(void)
{
    return D_801ACE1C;
}

void func_80132FA4(void)
{
#ifdef PLATFORM_PC
    s32 n = FRAME_PRIMS;
#else
    s32 n = 0x14000;
#endif
    u8 *a, *b;

    D_801CBB78[0].prims = a = (u8 *)D_80184D7C;
    D_801CBB78[1].prims = b = (u8 *)D_80198DCC;
    D_801CBB78[0].ot = D_801ACE1C;
    D_801CBB78[1].ot = D_801AE61C;
    D_801CBB78[0].end = a + n;
    D_801CBB78[1].end = b + n;
    D_801C380C = D_801CBB78;
    D_801CBC78[0].ot = D_801AFE1C;
    D_801CBC78[1].ot = D_801B161C;
    D_801CBC78[0].prims = a;
    D_801CBC78[1].prims = b;
    D_801CBC78[0].end = a + n;
    D_801CBC78[1].end = b + n;
    D_801C3810 = D_801CBC78;
}

RenderFrame *func_80133034(void)
{
    return D_801CBC78;
}

s32 func_80133040(void)
{
    return D_801C3378;
}

void func_8013304C(s32 v)
{
    D_801C3378 = v;
}

void func_80133058(void)
{
}

void renderSyncView1Frame(void)
{
    if (D_801C380C == D_801CBB78)
    {
        D_801C3810 = &D_801CBC78[1];
    }
    else
    {
        D_801C3810 = D_801CBC78;
    }
}

void func_80133098(void)
{
    sprintf(D_801B2E1C, "%s%s.%s", "PTS\\", func_8013A9CC(), "RST");
}

void func_801330E4(void)
{
    s32 i;
    Player *p;
    Vec3 *v;

    if (D_801C338C != 0)
    {
        v = (Vec3 *)func_8016F168(0);
        D_801CBD90.a.back[0].word = v->vx;
        D_801CBD90.a.back[1].word = v->vy;
        D_801CBD90.a.back[2].word = v->vz;
        v = (Vec3 *)func_8016F168(1);
        D_801CBD90.b.back[0].word = v->vx;
        D_801CBD90.b.back[1].word = v->vy;
        D_801CBD90.b.back[2].word = v->vz;
        v = (Vec3 *)func_8016F168(2);
        D_801CBD90.c.back[0].word = v->vx;
        D_801CBD90.c.back[1].word = v->vy;
        D_801CBD90.c.back[2].word = v->vz;
        for (i = 0; i < 3; i++)
        {
            v = (Vec3 *)func_8016F184(0, i);
            D_801CBD90.a.dir[i][0].word = v->vx;
            D_801CBD90.a.dir[i][1].word = v->vy;
            D_801CBD90.a.dir[i][2].word = v->vz;
            v = (Vec3 *)func_8016F184(1, i);
            D_801CBD90.b.dir[i][0].word = v->vx;
            D_801CBD90.b.dir[i][1].word = v->vy;
            D_801CBD90.b.dir[i][2].word = v->vz;
            v = (Vec3 *)func_8016F184(2, i);
            D_801CBD90.c.dir[i][0].word = v->vx;
            D_801CBD90.c.dir[i][1].word = v->vy;
            D_801CBD90.c.dir[i][2].word = v->vz;
        }
        for (i = 0; i < 3; i++)
        {
            v = (Vec3 *)func_8016F1B0(0, i);
            D_801CBD90.a.color[i][0].word = v->vx;
            D_801CBD90.a.color[i][1].word = v->vy;
            D_801CBD90.a.color[i][2].word = v->vz;
            v = (Vec3 *)func_8016F1B0(1, i);
            D_801CBD90.b.color[i][0].word = v->vx;
            D_801CBD90.b.color[i][1].word = v->vy;
            D_801CBD90.b.color[i][2].word = v->vz;
            v = (Vec3 *)func_8016F1B0(2, i);
            D_801CBD90.c.color[i][0].word = v->vx;
            D_801CBD90.c.color[i][1].word = v->vy;
            D_801CBD90.c.color[i][2].word = v->vz;
        }
        func_80179610(&D_801CBD90.bg[0], &D_801CBD90.bg[1], &D_801CBD90.bg[2]);
        {
            Player *p = &D_801C34EC->players[0];
            Vec3 *from = (Vec3 *)&p->unk1E4;
            Vec3 *rot = (Vec3 *)&p->unk1F0;

            D_801CBD90.pos.vx = from->vx;
            D_801CBD90.pos.vy = from->vy;
            D_801CBD90.pos.vz = from->vz;
            D_801CBD90.rot.vx = rot->vx;
            D_801CBD90.rot.vy = rot->vy;
            D_801CBD90.rot.vz = rot->vz;
        }
        {
            Player *p = &D_801C34EC->players[1];
            Vec3 *from = (Vec3 *)&p->unk1E4;
            Vec3 *rot = (Vec3 *)&p->unk1F0;

            D_801CBD90.pos2.vx = from->vx;
            D_801CBD90.pos2.vy = from->vy;
            D_801CBD90.pos2.vz = from->vz;
            D_801CBD90.rot2.vx = rot->vx;
            D_801CBD90.rot2.vy = rot->vy;
            D_801CBD90.rot2.vz = rot->vz;
        }
        D_801C338C = 0;
    }
    else if (D_801C3390 != 0)
    {
        func_801333BC(D_801B2E1C);
        D_801C3390 = 0;
    }
}

static inline void lightSetPos(Player *p, Vec3 *v)
{
    p->unk1E4.vx = v->vx;
    p->unk1E4.vy = v->vy;
    p->unk1E4.vz = v->vz;
}

static inline void lightSetRot(Player *p, Vec3 *v)
{
    p->unk1F0 = v->vx;
    p->unk1F4 = v->vy;
    p->unk1F8 = v->vz;
}

void func_801333BC(char *name)
{
    s32 size;
    Vec3 v;
    s32 i, j;
    Player *p, *q;
    s32 h = fileioOpenFile(name, &size);

    if (size < 10)
    {
        func_80166D24(h);
        return;
    }
    func_80166D24(h);
    func_80166D2C(&D_801CBD90, name);
    func_8016F018(0, D_801CBD90.a.back[0].half, D_801CBD90.a.back[1].half, D_801CBD90.a.back[2].half);
    func_8016F018(1, D_801CBD90.b.back[0].half, D_801CBD90.b.back[1].half, D_801CBD90.b.back[2].half);
    func_8016F018(2, D_801CBD90.c.back[0].half, D_801CBD90.c.back[1].half, D_801CBD90.c.back[2].half);
    for (i = 0; i < 3; i++)
    {
        lightSetEnvDirection(0, i, D_801CBD90.a.dir[i][2].half, D_801CBD90.a.dir[i][0].half);
        lightSetEnvDirection(1, i, D_801CBD90.b.dir[i][2].half, D_801CBD90.b.dir[i][0].half);
        lightSetEnvDirection(2, i, D_801CBD90.c.dir[i][2].half, D_801CBD90.c.dir[i][0].half);
    }
    for (j = 0; j < 3; j++)
    {
        func_8016EFC0(0, j, D_801CBD90.a.color[j][0].half, D_801CBD90.a.color[j][1].half, D_801CBD90.a.color[j][2].half);
        func_8016EFC0(1, j, D_801CBD90.b.color[j][0].half, D_801CBD90.b.color[j][1].half, D_801CBD90.b.color[j][2].half);
        func_8016EFC0(2, j, D_801CBD90.c.color[j][0].half, D_801CBD90.c.color[j][1].half, D_801CBD90.c.color[j][2].half);
    }
    func_8016F490(0);
    viewSetBgColor(D_801CBD90.bg[0], D_801CBD90.bg[1], D_801CBD90.bg[2]);
    p = &D_801C34EC->players[0];
    func_801254DC(&v, D_801CBD90.pos.vx, D_801CBD90.pos.vy, D_801CBD90.pos.vz);
    lightSetPos(p, &v);
    func_801254DC(&v, D_801CBD90.rot.vx, D_801CBD90.rot.vy, D_801CBD90.rot.vz);
    lightSetRot(p, &v);
    q = &D_801C34EC->players[1];
    func_801254DC(&v, D_801CBD90.pos2.vx, D_801CBD90.pos2.vy, D_801CBD90.pos2.vz);
    lightSetPos(q, &v);
    func_801254DC(&v, D_801CBD90.rot2.vx, D_801CBD90.rot2.vy, D_801CBD90.rot2.vz);
    lightSetRot(q, &v);
}

#ifdef PLATFORM_PC
/* where both buffers are, and what goes over a level's last frame: with 320 pixels in the middle as the screen */
static void frozenEnvs(void)
{
    s32 i, x, y;

    rt_wide_frozen = rt_wide_extra;
    for (i = 0; i < 2; i++)
    {
        psx_wide_buffer(i ^ 1, &x, &y);
        SetDefDrawEnv(&D_801B2E3C[i], x, y, SCREEN_W, 240);
        D_801B2E3C[i].ofs[0] = AT_MIDDLE(x);
        SetDefDispEnv((DISPENV *)&D_801B2EF4[i], x, y, SCREEN_W, 240);
    }
    PutDrawEnv(&D_801B2E3C[0]);
    PutDispEnv((DISPENV *)&D_801B2EF4[0]);
}

/* a level's frame is on the screen, and it is a wide one: the same as screenLostALife. Returns whether */
static s32 freezeWide(void)
{
    DISPENV shown;
    POLY_F4 poly;
    DR_TPAGE mode;
    RECT rc[2];
    s32 i, x, y;

    GetDispEnv(&shown);
    if (rt_wide_extra == 0 || shown.disp.w != SCREEN_W)
    {
        return 0;
    }
    for (i = 0; i < 2; i++)
    {
        psx_wide_buffer(i, &x, &y);
        setRECT(&rc[i], x, y, SCREEN_W, 240);
    }
    frozenEnvs();
    MoveImage(&rc[1], rc[0].x, rc[0].y);
    PutDrawEnv(&D_801B2E3C[1]);
    setDrawTPage(&mode, 1, 1, GetTPage(0, 0, 0, 0));
    DrawPrim(&mode);
    setPolyF4(&poly);
    SetSemiTrans(&poly, 1);
    setXY4(&poly, FROZEN_LEFT(0), 0, FROZEN_RIGHT(320), 0, FROZEN_LEFT(0), 240, FROZEN_RIGHT(320), 240);
    setRGB0(&poly, 0, 0, 0);
    DrawPrim(&poly);
    DrawSync(0);
    VSync(0);
    frozenEnvs();
    MoveImage(&rc[0], rc[1].x, rc[1].y);
    return 1;
}
#endif

void func_80133658(void)
{
#ifdef PLATFORM_PC
    rt_wide_frozen = 0;
#endif
    SetDefDrawEnv(&D_801B2E3C[0], 320, 0, 320, 240);
    SetDefDrawEnv(&D_801B2E3C[1], 0, 0, 320, 240);
    SetDefDispEnv((DISPENV *)&D_801B2EF4[0], 320, 0, 320, 240);
    SetDefDispEnv((DISPENV *)&D_801B2EF4[1], 0, 0, 320, 240);
    PutDrawEnv(&D_801B2E3C[0]);
    PutDispEnv((DISPENV *)&D_801B2EF4[0]);
}

void screenLostALife(void)
{
    POLY_F4 poly;
    DRAWENV env;

    DrawSync(0);
    VSync(0);
#ifdef PLATFORM_PC
    if (freezeWide())
    {
        return;
    }
#endif
    func_80133658();
    func_801338D4(1, 0);
    setPolyF4(&poly);
    SetSemiTrans(&poly, 1);
    setXY4(&poly, 0, 0, 320, 0, 0, 240, 320, 240);
    setRGB0(&poly, 0, 0, 0);
    SetDefDrawEnv(&env, 0, 0, 320, 240);
    env.tpage = GetTPage(0, 0, 0, 0);
    PutDrawEnv(&env);
    DrawPrim(&poly);
    DrawSync(0);
    VSync(0);
    func_80133658();
    func_801338D4(0, 1);
}

void func_80133808(s32 v)
{
    POLY_F4 poly;
    DR_TPAGE mode;

    setDrawTPage(&mode, D_801B2E3C[0].dfe, D_801B2E3C[0].dtd, 0x40);
    DrawPrim(&mode);
    DrawSync(0);
    setPolyF4(&poly);
    SetSemiTrans(&poly, 1);
    setXY4(&poly, 0, 0, 320, 0, 0, 240, 320, 240);
    setRGB0(&poly, v, v, v);
    DrawPrim(&poly);
}

void func_801338D4(s32 right, s32 unused)
{
    s32 x, y;

    if (right == 0)
    {
        x = 320;
        D_801C3820 = 0;
        y = 0;
        D_801C3822 = 0;
    }
    else
    {
        x = 0;
        y = 0;
        D_801C3820 = 320;
        D_801C3822 = 0;
    }
    D_801C3824 = 320;
    D_801C3826 = 240;
    MoveImage((RECT *)&D_801C3820, x, y);
}

DRAWENV *func_80133934(s32 i)
{
    return &D_801B2E3C[i];
}

Rec14 *func_80133958(s32 i)
{
    return &D_801B2EF4[i];
}

void func_80133974(void)
{
    s32 i, j;

    for (i = 0; i < 18; i++)
    {
        for (j = 0; j < 2; j++)
        {
            D_801CC590[i][j] = 0;
        }
    }
}

void func_801339B8(s32 a, Obj *o, s32 c)
{
    if (D_801CC590[a][c] == 0)
    {
        Car *cs = csAlloc();

        cs->unkC = 0;
        cs->unkD = 0;
        cs->obj = o;
        cs->obj->unk10 = (Obj *)800;
        func_80164168(cs);
        D_801CC590[a][c] = cs;
        cs->unk48 = 7;
        func_80125518(&cs->unk4C, 0, 0, -64);
        func_80125518(&cs->unk54, 0, 0, -128);
        func_80125518(&cs->unk5C, 0, 0, -192);
        func_80125518(&cs->unk64, 0, 0, -256);
        func_80125518(&cs->unk6C, 0, 0, -320);
        func_80125518(&cs->unk74, 0, 0, -384);
        func_80125518(&cs->unk7C, 0, 0, -448);
    }
    else
    {
        D_801CC590[a][c]->obj = o;
    }
}

s32 func_80133AE0(s32 port, s32 i)
{
    port >>= 4;
    return D_801CC620[port][i];
}

static inline s32 isHidden(Player *p)
{
    s32 hide = 0;

    if (p->unk9D)
    {
        hide = 1;
    }
    else if (p->unk829 == 0)
    {
        hide = 1;
    }
    return hide;
}
void func_80133B08(Player *p)
{
    s32 kind = p->unk7C0 >> 4;
    HdpPoint *h = 0;
    s32 i, z, dz, a;
    Car *cs;
    SVECTOR rot;
    VECTOR t;
    struct
    {
        s32 unk0;
        HdpPoint pts[12];
    } hp;

    D_801CC620[kind][p->unk78] = p->unk1E4.vz - 0x1C0;
    if (D_801CC590[kind][p->unk78])
    {
        cs = D_801CC590[kind][p->unk78];
        if (isHidden(p))
        {
            goto hide;
        }
        if (p->unk91)
        {
            cs->pos.vx = p->unk1E4.vx;
            cs->pos.vy = p->unk1E4.vy;
            cs->pos.vz = p->unk1E4.vz;
            t.vx = cs->pos.vx;
            t.vy = cs->pos.vy;
            t.vz = cs->pos.vz + 0x1C0;
            cs->rot.vz = 0;
            cs->rot.vx = 0;
            cs->rot.vy = 0;
            RotMatrixYXZ(&cs->rot, &cs->mat);
            dz = 0;
            func_801683EC(cs, (HdpPoints *)&hp, 1, (s32)&cs->mat, (s32)&t);
            for (i = 0; h == 0 && i < cs->unk48; i++)
            {
                if (hp.pts[i].hit)
                {
                    h = &hp.pts[i];
                }
                dz -= 0x40;
            }
            if (h && h->nz < -2400)
            {
                if (h->nz > 0)
                {
                    h->nz = -h->nz;
                    h->depth -= 0x60;
                    if (h->depth < 0)
                    {
                        h->depth = 0;
                    }
                }
                func_80125130((VECTOR *)&h->nx, &t);
                t.vx -= 0x400;
                a = t.vz - p->unk1F8;
                rot.vx = rcos(a) * t.vx >> 12;
                rot.vy = -rsin(a) * t.vx >> 12;
                rot.vz = p->unk1F8;
                cs->pos.vz = p->unk1E4.vz - (-dz - h->depth);
                cs->pos.vz += 8;
                D_801CC620[kind][p->unk78] = cs->pos.vz;
                RotMatrixYXZ(&rot, &cs->mat);
                *(s32 *)&cs->unk8 = *(s32 *)&p->unk738->unk8;
                cs->unkC = 1;
            }
            else
            {
            hide:
                cs->unkC = 0;
            }
        }
        else
        {
            cs->unkC = 1;
            z = ((p->wheels[0].pos.vz + p->wheels[3].pos.vz >> 1) + (p->wheels[1].pos.vz + p->wheels[2].pos.vz >> 1)) >> 1;
            rot.vx = p->unk1F0;
            rot.vy = p->unk1F4;
            rot.vz = p->unk1F8;
            RotMatrixYXZ(&rot, &cs->mat);
            cs->pos.vx = p->unk1E4.vx;
            cs->pos.vy = p->unk1E4.vy;
            cs->pos.vz = z;
            D_801CC620[kind][p->unk78] = cs->pos.vz;
            *(s32 *)&cs->unk8 = *(s32 *)&p->unk738->unk8;
        }
    }
}

} /* extern "C" */
