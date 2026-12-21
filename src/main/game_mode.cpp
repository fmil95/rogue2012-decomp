#include "main.h"

extern "C" {

/* this file's own variables: defined here, so reached through $gp */
s32 D_801C3370;
s32 D_801C3374;
RenderFrame *D_801C380C;
RenderFrame *D_801C3810;

void func_80132060(void) {
    func_8016D08C();
    func_8017942C();
    func_8016BE08(0);
}

INCLUDE_ASM("asm/main/nonmatchings/game_mode", func_80132090);

INCLUDE_ASM("asm/main/nonmatchings/game_mode", func_801327B8);

INCLUDE_ASM("asm/main/nonmatchings/game_mode", func_80132C78);

INCLUDE_ASM("asm/main/nonmatchings/game_mode", func_80132CF4);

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

INCLUDE_ASM("asm/main/nonmatchings/game_mode", func_80132EA4);

INCLUDE_ASM("asm/main/nonmatchings/game_mode", func_80132EBC);

INCLUDE_ASM("asm/main/nonmatchings/game_mode", func_80132EC8);

INCLUDE_ASM("asm/main/nonmatchings/game_mode", func_80132ED4);

INCLUDE_ASM("asm/main/nonmatchings/game_mode", func_80132EE0);

INCLUDE_ASM("asm/main/nonmatchings/game_mode", func_80132EF8);

INCLUDE_ASM("asm/main/nonmatchings/game_mode", func_80132F10);

INCLUDE_ASM("asm/main/nonmatchings/game_mode", func_80132F1C);

INCLUDE_ASM("asm/main/nonmatchings/game_mode", func_80132F28);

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

INCLUDE_ASM("asm/main/nonmatchings/game_mode", func_80132F74);

INCLUDE_ASM("asm/main/nonmatchings/game_mode", func_80132F8C);

INCLUDE_ASM("asm/main/nonmatchings/game_mode", func_80132F98);

INCLUDE_ASM("asm/main/nonmatchings/game_mode", func_80132FA4);

INCLUDE_ASM("asm/main/nonmatchings/game_mode", func_80133034);

INCLUDE_ASM("asm/main/nonmatchings/game_mode", func_80133040);

INCLUDE_ASM("asm/main/nonmatchings/game_mode", func_8013304C);

void func_80133058(void) {
}

void renderSyncView1Frame(void) {
    if (D_801C380C == D_801CBB78) {
        D_801C3810 = &D_801CBC78[1];
    } else {
        D_801C3810 = D_801CBC78;
    }
}

INCLUDE_ASM("asm/main/nonmatchings/game_mode", func_80133098);

INCLUDE_ASM("asm/main/nonmatchings/game_mode", func_801330E4);

INCLUDE_ASM("asm/main/nonmatchings/game_mode", func_801333BC);

INCLUDE_ASM("asm/main/nonmatchings/game_mode", func_80133658);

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

INCLUDE_ASM("asm/main/nonmatchings/game_mode", func_80133958);

INCLUDE_ASM("asm/main/nonmatchings/game_mode", func_80133974);

INCLUDE_ASM("asm/main/nonmatchings/game_mode", func_801339B8);

INCLUDE_ASM("asm/main/nonmatchings/game_mode", func_80133AE0);

INCLUDE_ASM("asm/main/nonmatchings/game_mode", func_80133B08);

} /* extern "C" */
