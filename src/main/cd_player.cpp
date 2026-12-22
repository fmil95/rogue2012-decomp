#include "main.h"

extern "C" {

extern const const CdVEntry D_800F54F4[5] = {
    {0, 0, 0},
    {0, 0, (CdFn)func_8017D4E4},
    {0, 0, (CdFn)func_8017D4E4},
    {0, 0, (CdFn)func_8017D4E4},
    {0, 0, (CdFn)func_8017D4E4},
};

void func_8017D4BC(void) {
}

/* TM2's cdPlayerBaseCtor has this shape, with the table pointer first */
CdPlayer *cdPlayerBaseCtor(CdPlayer *p) {
    p->vtbl = (void **)D_800F54F4;
    p->track = -1;
    return p;
}

#ifdef NON_MATCHING
/* stops in the debugger: a lone break instruction */
void func_8017D4E4(void) {
}
#else
INCLUDE_ASM("asm/main/nonmatchings/cd_player", func_8017D4E4);
#endif

} /* extern "C" */
