#include "main.h"

extern "C" {

/* this file's own variables: defined here, so reached through $gp */
s32 D_801C32E0;
s32 D_801C32E4;
s32 D_801C32E8;
s32 D_801C32EC;
u32 D_801C32F0;
s32 D_801C32F4;
s32 D_801C32F8;
s32 D_801C37C8;

/* 0 once the time has run out */
s32 func_8012CF24(void) {
    if (D_801C32F8) {
        if (GetCurTics() - D_801C32F0 > (u32)(3000000 << D_801C37C8)) {
            D_801C32F4 = 1;
            return 0;
        }
        D_801C32F4 = 0;
    }
    return 1;
}

INCLUDE_ASM("asm/main/nonmatchings/link_session", func_8012CF84);

INCLUDE_ASM("asm/main/nonmatchings/link_session", func_8012D058);

/* close the link cable */
void func_8012D130(void) {
    D_801C32EC = 0;
    D_801C32E8 = 0;
    D_801C32F0 = GetCurTics();
    _comb_control(4, 0, 0);
    if (D_801C32E4) {
        close(D_801C32E4);
        D_801C32E4 = 0;
    }
    if (D_801C32E0) {
        close(D_801C32E0);
        D_801C32E0 = 0;
    }
    DelCOMB();
}

INCLUDE_ASM("asm/main/nonmatchings/link_session", func_8012D1AC);

INCLUDE_ASM("asm/main/nonmatchings/link_session", func_8012D290);

void func_8012D3D0(void) {
    D_801C32F0 = GetCurTics();
    ResetGraph(1);
    _comb_control(3, 0, 1);
    while (_comb_control(3, 1, 0)) {
    }
    SetDispMask(0);
    _comb_control(5, 0, 0);
    _comb_control(3, 0, 0);
    VSync(0);
    SetDispMask(1);
}

} /* extern "C" */
