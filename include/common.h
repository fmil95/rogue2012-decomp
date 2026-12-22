#ifndef COMMON_H
#define COMMON_H

#include "include_asm.h"

/* cc1plpsx writes a file's strings (and INCLUDE_RODATA) first, then its functions with their jump
 * tables. LATE_INCLUDE_RODATA places rodata among the functions instead: right before an INCLUDE_ASM. */
#if !defined(M2CTX) && !defined(PERMUTER)
#define LATE_INCLUDE_RODATA(FOLDER, NAME) \
    void __maspsx_include_asm_hack_##NAME() { \
        __asm__( \
            ".section .rodata # maspsx-keep\n" \
            "    .include \"" FOLDER "/" #NAME ".s\" # maspsx-keep\n" \
            ".text # maspsx-keep\n" \
        ); \
    }
#else
#define LATE_INCLUDE_RODATA(FOLDER, NAME)
#endif

/* Fixed addresses: low RAM below the executable, and the scratchpad. A port gives them buffers of its own
 * (PLATFORM_PC: port/include/rt_pc.h). */
#ifndef PLATFORM_PC
/* gcc's case ranges, and its abs() */
#define CASE_2(a) case a ... (a) + 1
#define CASE_3(a) case a ... (a) + 2
#define CASE_4(a) case a ... (a) + 3
#define CASE_5(a) case a ... (a) + 4
#define CASE_12(a) case a ... (a) + 11
/* the parameters of a callback of any type: () does for gcc 2.x */
#define ANYARGS
/* in a condition, before a read through a pointer that can be null: the PS1 has memory there */
#define NOT_NULL(p)
#define PSX_RAM(addr)  addr
#define PSX_SPAD(addr) addr
#endif

typedef signed char s8;
typedef unsigned char u8;
typedef signed short s16;
typedef unsigned short u16;
typedef signed int s32;
typedef unsigned int u32;

#endif
