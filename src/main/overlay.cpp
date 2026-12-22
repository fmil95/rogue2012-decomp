#include "main.h"

extern "C" {

extern u8 D_801F5410[]; /* the end of .bss, given by the linker */

/* where the overlays are loaded: the first address after .bss */
extern const u32 D_800F4580 = (u32)D_801F5410;

} /* extern "C" */
