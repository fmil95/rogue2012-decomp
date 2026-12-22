#include "main.h"

extern "C" {

/* this file's own variables: defined here, so reached through $gp */
Game *D_801C34EC;
s32 D_801C34F4;
s32 D_801C3508;

INCLUDE_ASM("asm/main/nonmatchings/game_main", main);

INCLUDE_ASM("asm/main/nonmatchings/game_main", func_801345EC);

INCLUDE_ASM("asm/main/nonmatchings/game_main", func_801347A0);

INCLUDE_ASM("asm/main/nonmatchings/game_main", func_80134DF4);

void func_801351F4(u8 c) {
    LinkWord w;

    w.unk1 = 0;
    w.unk2 = c;
    func_8012D1AC(&w, 4);
    VSync(0);
    VSync(0);
    func_8012D130();
    D_801B3960[7] = 0;
}

s32 func_80135260(void) {
    func_8013B5A4(2);
    if (func_801F725C(D_801B2F1C, D_801C34EC, 0)) {
        func_80133658();
        func_8013B478(0, 100);
        return 11;
    }
    func_8013B5A4(1);
    return 1;
}

INCLUDE_ASM("asm/main/nonmatchings/game_main", func_801352C4);

INCLUDE_ASM("asm/main/nonmatchings/game_main", func_801355CC);

INCLUDE_ASM("asm/main/nonmatchings/game_main", func_80135A84);

INCLUDE_ASM("asm/main/nonmatchings/game_main", func_80136718);

void func_80136840(void) {
    for (s32 i = 0; i < 4; i++) {
        D_801B38E4[i] = -1;
        D_801B393C[i] = 0;
    }
    for (s32 j = 0; j < 18; j++) {
        D_801B38F4[j] = 0;
    }
}

s32 func_8013689C(void) {
    if (D_801B3960[4] == 0 && (D_801C34EC->unk7D8 == 1 || D_801C34EC->unk7D8 == 3)) {
        func_8013BED8(D_801C34F4, 0);
        D_801C3508 = 1;
        func_8013B28C(D_800F3BC8, 645, 1, func_8013B1FC);
        SetDispMask(0);
        func_801369BC(0x800201D0, D_800F3BE0);
        DrawSync(0);
        VSync(0);
        PutDrawEnv(func_80133934(1));
        PutDrawEnv(func_80133934(0));
        screenDisplayImage(0, (u_long *)0x800201D0, 0, 0);
        VSync(0);
        SetDispMask(1);
        func_8013B478(0, 170);
    } else {
        screenLostALife();
        func_8013B478(0, 80);
    }
    return 11;
}

void func_801369BC(u32 buf, char *name) {
    func_80133658();
    DrawSync(0);
    VSync(0);
    func_80166D2C(buf, name);
    screenDisplayImage(1, (u_long *)buf, 0, 0);
}

} /* extern "C" */
