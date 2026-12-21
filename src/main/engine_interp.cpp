#include "main.h"

extern "C" {

/* this file's own variables: defined here, so reached through $gp */
s16 D_801C38F0;

INCLUDE_ASM("asm/main/nonmatchings/engine_interp", func_80176C1C);

s32 func_80176CBC(s32 a, s32 b, s32 t) {
    return func_80176CF0(b - a, a, b, t);
}

INCLUDE_ASM("asm/main/nonmatchings/engine_interp", func_80176CF0);

void func_80176DCC(void) {
    D_801C38F0 = 0;
}

INCLUDE_ASM("asm/main/nonmatchings/engine_interp", func_80176DD8);

INCLUDE_ASM("asm/main/nonmatchings/engine_interp", func_80176E9C);

} /* extern "C" */
