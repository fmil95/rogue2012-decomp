#include "main.h"

extern "C" {

/* this file's own variables: defined here, so reached through $gp */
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

INCLUDE_ASM("asm/main/nonmatchings/link_session", func_8012D130);

INCLUDE_ASM("asm/main/nonmatchings/link_session", func_8012D1AC);

INCLUDE_ASM("asm/main/nonmatchings/link_session", func_8012D290);

INCLUDE_ASM("asm/main/nonmatchings/link_session", func_8012D3D0);

} /* extern "C" */
