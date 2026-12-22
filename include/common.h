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

typedef signed char s8;
typedef unsigned char u8;
typedef signed short s16;
typedef unsigned short u16;
typedef signed int s32;
typedef unsigned int u32;

#endif
