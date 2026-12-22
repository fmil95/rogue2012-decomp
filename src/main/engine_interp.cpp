#include "main.h"

extern "C" {

/* this file's own variables: defined here, so reached through $gp */
s16 D_801C38F0;

/* between two angles, the short way round */
s32 func_80176C1C(s32 a, s32 b, s32 t) {
    s32 d = b - a;
    s32 r;

    mathBoundAngle(&d);
    if ((a > 0x400 && b < -0x400) || (a < -0x400 && b > 0x400)) {
        b = a + d;
    }
    r = func_80176CF0(d, a, b, t);
    mathBoundAngle(&r);
    return r;
}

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
