#ifndef SDK_H
#define SDK_H

/* Sony library functions and variables that the SDK's headers do not declare (or that belong to an older
 * build than the SDK's), by address */
#include "main.h"

typedef struct U46
{
    s32 unk0;
    s32 unk4;
    s32 unk8;
    u8 padC[0x14 - 0xC];
    s32 unk14;
    s32 unk18;
    u8 pad1C[0x28 - 0x1C];
    u8 *unk28;
    u8 *unk2C;
    u8 pad30[0x34 - 0x30];
    u8 unk34;
    u8 unk35;
    u8 unk36;
    u8 pad37[0x45 - 0x37];
    u8 unk45;
    u8 unk46;
    u8 pad47[0x49 - 0x47];
    u8 unk49;
    u8 pad4A[0x57 - 0x4A];
    u8 unk57[6];
    u8 unk5D[6];
    u8 pad63[0xE3 - 0x63];
    u8 unkE3;
    u8 unkE4;
    u8 padE5[0xE6 - 0xE5];
    s16 unkE6;
    u8 padE8;
    u8 unkE9;
    u8 unkEA;
} U46;

typedef struct SioRegs
{
    u8 pad0[0xA];
    s16 unkA;
} SioRegs;

#ifdef __cplusplus
extern "C"
{
#endif

extern u8 D_801F3338[2][0xF0];
extern void (*D_801EC9CC)(void);
extern s32 (*D_801EC9E4)(U46 *p);
extern s16 D_801F4AD8;
extern u_long StCdIntrFlag; /* libcd */
extern s32 D_801BC104, D_801BC108, D_801BC118;
extern SioRegs *D_801BC2A8;

s32 __main(void);
void exit(...) __attribute__((noreturn));
s32 strcpy(void *a, void *b);
void *memcpy(void *to, void *from, int size);
void *memset(void *a, s32 b, s32 c);
s32 func_8015828C(s32 sectors, void *buf, s32 mode); /* CdRead (an older build than the SDK's) */
void func_80158454(void (*fn)(void));
void func_80158468(s32 v);
s32 func_80159C9C(s32 a, s32 *b, u32 c, s32 d);
u16 func_8015B5E8(s32 x, s32 y); /* GetClut in TM2 */
void func_8015B7B4(SPRT *p, s32 tge);
void func_80162000(void);
s32 func_80162974(u8 *p);
s32 func_80166E90(void);
void func_80166F14(u_char, u_char *);
void func_80166F3C(u_char, u_char *);
void func_80166F64(void);
void func_8016C150(PadRec *a, PadRec *b);
s32 func_8016C308(s32 v);
s32 func_8016C3E0(U46 *p);
void func_8016C7A4(void);
void func_8016C86C(u8 *p);
void func_8016CAD0(u8 *p, s32 v);
s32 func_8016CBA8(U46 *p);
void func_801723EC(void); /* libsnd SsUtReverbOff (one of two copies) */
void func_8017240C(void);

#ifdef __cplusplus
}
#endif

#endif /* SDK_H */
