#include "main.h"

extern "C" {

/* this file's own variables: defined here, so reached through $gp */
s32 D_801C3370;
s32 D_801C3374;
s32 D_801C3378;
s32 D_801C3388;
RenderFrame *D_801C380C;
RenderFrame *D_801C3810;
RECT D_801C3820;

void func_80132060(void) {
    func_8016D08C();
    func_8017942C();
    func_8016BE08(0);
}

INCLUDE_ASM("asm/main/nonmatchings/game_mode", func_80132090);

INCLUDE_ASM("asm/main/nonmatchings/game_mode", func_801327B8);

s32 func_80132C78(s32 a, s32 b) {
    if (func_8013A06C()) {
        if (func_8012DB48(a)) {
            return 1;
        }
        if (func_8016BDA8(a) && b) {
            func_8012DA78(a);
        }
    } else if (b) {
        return 1;
    }
    return 0;
}

void func_80132CF4(s32 value, s32 time) {
    s32 n;

    func_80124B80(D_801C34EC, value);
    n = D_801C3370;
    if (n < 4) {
        D_801CBB58[n].value = value;
        D_801CBB58[n].time = time;
        D_801C3370 = n + 1;
    }
}

void rtClearScheduledEvents(void) {
    s32 i;

    for (i = 0; i < 4; i++) {
        D_801CBB58[D_801C3370].value = 0;
        D_801CBB58[D_801C3370].time = -1;
    }
    D_801C3370 = 0;
    D_801C3374 = 0;
}

s32 rtUpdateScheduledEvents(void) {
    s32 fired;
    s32 i;

    if (!D_801C3370) {
        return 0;
    }
    fired = -1;
    for (i = 0; i < D_801C3370; i++) {
        D_801CBB58[i].time -= (s16)timerGetFrameTicks();
        if (D_801CBB58[i].time < 0) {
            fired = i;
        }
    }
    if (fired == -1) {
        return 0;
    }
    D_801C3374 = D_801CBB58[fired].value;
    for (i = fired + 1; i < D_801C3370; i++) {
        D_801CBB58[i - 1].value = D_801CBB58[i].value;
        D_801CBB58[i - 1].time = D_801CBB58[i].time;
    }
    D_801C3370--;
    return 1;
}

void func_80132EA4(s32 v) {
    D_801C3388 += v;
}

void func_80132EBC(void) {
    D_801C3388 = 0;
}

s32 func_80132EC8(void) {
    return D_801C3388;
}

RenderFrame *func_80132ED4(void) {
    return D_801CBB78;
}

s32 func_80132EE0(void) {
    return D_801C380C == D_801CBB78;
}

s32 func_80132EF8(void) {
    return D_801C380C != D_801CBB78;
}

RenderFrame *func_80132F10(void) {
    return D_801C380C;
}

RenderFrame *func_80132F1C(void) {
    return D_801CBC78;
}

RenderFrame *func_80132F28(void) {
    return D_801C3810;
}

void renderSelectFrame(s32 second) {
    D_801C380C = D_801CBB78;
    if (second) {
        D_801C380C = &D_801CBB78[1];
    }
}

void renderSelectFrame1(s32 second) {
    D_801C3810 = D_801CBC78;
    if (second) {
        D_801C3810 = &D_801CBC78[1];
    }
}

s32 func_80132F74(void) {
    return D_801C380C != D_801CBB78;
}

void *func_80132F8C(void) {
    return D_80184D7C;
}

void *func_80132F98(void) {
    return D_801ACE1C;
}

void func_80132FA4(void) {
    s32 n = 0x14000;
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

RenderFrame *func_80133034(void) {
    return D_801CBC78;
}

s32 func_80133040(void) {
    return D_801C3378;
}

void func_8013304C(s32 v) {
    D_801C3378 = v;
}

void func_80133058(void) {
}

void renderSyncView1Frame(void) {
    if (D_801C380C == D_801CBB78) {
        D_801C3810 = &D_801CBC78[1];
    } else {
        D_801C3810 = D_801CBC78;
    }
}

void func_80133098(void) {
    sprintf(D_801B2E1C, D_801C3394, D_801C339C, func_8013A9CC(), D_801C33A4);
}

INCLUDE_ASM("asm/main/nonmatchings/game_mode", func_801330E4);

INCLUDE_ASM("asm/main/nonmatchings/game_mode", func_801333BC);

void func_80133658(void) {
    SetDefDrawEnv((DRAWENV *)&D_801B2E3C[0], 320, 0, 320, 240);
    SetDefDrawEnv((DRAWENV *)&D_801B2E3C[1], 0, 0, 320, 240);
    SetDefDispEnv((DISPENV *)&D_801B2EF4[0], 320, 0, 320, 240);
    SetDefDispEnv((DISPENV *)&D_801B2EF4[1], 0, 0, 320, 240);
    PutDrawEnv((DRAWENV *)&D_801B2E3C[0]);
    PutDispEnv((DISPENV *)&D_801B2EF4[0]);
}

void screenLostALife(void) {
    POLY_F4 poly;
    DRAWENV env;

    DrawSync(0);
    VSync(0);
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

INCLUDE_ASM("asm/main/nonmatchings/game_mode", func_80133808);

INCLUDE_ASM("asm/main/nonmatchings/game_mode", func_801338D4);

Unk5C *func_80133934(s32 i) {
    return &D_801B2E3C[i];
}

Rec14 *func_80133958(s32 i) {
    return &D_801B2EF4[i];
}

void func_80133974(void) {
    s32 i, j;

    for (i = 0; i < 18; i++) {
        for (j = 0; j < 2; j++) {
            D_801CC590[i][j] = 0;
        }
    }
}

INCLUDE_ASM("asm/main/nonmatchings/game_mode", func_801339B8);

s32 func_80133AE0(s32 port, s32 i) {
    port >>= 4;
    return D_801CC620[port][i];
}

INCLUDE_ASM("asm/main/nonmatchings/game_mode", func_80133B08);

} /* extern "C" */
