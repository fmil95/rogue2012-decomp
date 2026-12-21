#include "main.h"

extern "C" {

INCLUDE_ASM("asm/main/nonmatchings/engine_sfx", func_8017D4E8);

INCLUDE_ASM("asm/main/nonmatchings/engine_sfx", func_8017D534);

s32 func_8017D580(s32 id) {
    s32 i;
    s32 n = 0;

    for (i = 0; i < 24; i++) {
        if (D_801C310C[i].id == id) {
            n++;
        }
    }
    return n;
}

INCLUDE_ASM("asm/main/nonmatchings/engine_sfx", func_8017D5BC);

INCLUDE_ASM("asm/main/nonmatchings/engine_sfx", func_8017D6E4);

INCLUDE_ASM("asm/main/nonmatchings/engine_sfx", func_8017DB4C);

INCLUDE_ASM("asm/main/nonmatchings/engine_sfx", func_8017DD9C);

INCLUDE_ASM("asm/main/nonmatchings/engine_sfx", func_8017DDC8);

INCLUDE_ASM("asm/main/nonmatchings/engine_sfx", func_8017DE0C);

INCLUDE_ASM("asm/main/nonmatchings/engine_sfx", func_8017DE94);

} /* extern "C" */
