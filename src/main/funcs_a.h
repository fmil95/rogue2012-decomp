#ifndef FUNCS_A_H
#define FUNCS_A_H

/* funcs_a.cpp: setters of a primitive that is being built */
#include "main.h"

typedef struct Prim
{
    /* 0x00 */ u8 b0;
    /* 0x01 */ u8 pad1;
    /* 0x02 */ u16 h2;
    /* 0x04 */ s32 w04;
    /* 0x08 */ s32 w08;
    /* 0x0C */ s32 w0C;
    /* 0x10 */ s32 w10;
    /* 0x14 */ s32 w14;
    /* 0x18 */ s32 w18;
    /* 0x1C */ s32 w1C;
    /* 0x20 */ s32 w20;
    /* 0x24 */ s32 w24;
    /* 0x28 */ s32 w28;
    /* 0x2C */ s32 w2C;
    /* 0x30 */ s32 w30;
    /* 0x34 */ u8 pad34[2];
    /* 0x36 */ u16 h36;
    /* 0x38 */ u8 b38;
    /* 0x39 */ u8 b39;
    /* 0x3A */ s16 h3A;
    /* 0x3C */ u8 b3C;
    /* 0x3D */ u8 b3D;
    /* 0x3E */ s16 h3E;
    /* 0x40 */ u8 b40;
    /* 0x41 */ u8 b41;
    /* 0x42 */ u8 b42;
    /* 0x43 */ u8 b43;
    /* 0x44 */ s32 w44;
    /* 0x48 */ s32 w48;
    /* 0x4C */ s32 w4C;
} Prim;

#ifdef __cplusplus
extern "C"
{
#endif

void func_800F012C(Prim *spad, s32 color);
void func_800F013C(Prim *spad, s32 v);
void func_800F0144(Prim *spad, s32 v);
void func_800F014C(Prim *spad, s32 v);
void func_800F0154(Prim *spad, s32 i, Vec3 *pos);
void func_800F0180(Prim *spad, s32 a, s32 b, s32 c);
void func_800F0190(Prim *spad, s32 a, s32 b, s32 c);
void func_800F01A0(Prim *spad, s32 a, s32 b, s32 c);
void func_800F01B0(Prim *spad, s32 a, s32 b, s32 c);
void func_800F01C0(Prim *spad, u16 a, u16 b);
void func_800F01CC(Prim *p, s32 v);
void func_800F01E8(Prim *spad, s32 unused, s32 v);
void func_800F0204(Prim *p, s32 on);
void func_800F0220(Prim *p, s32 on);
void func_800F023C(Prim *spad, u8 a, u8 b);
void func_800F0248(Prim *spad, u8 a, u8 b);
void func_800F0254(Prim *spad, u8 a, u8 b);
void func_800F0260(Prim *spad, u8 a, u8 b);
void func_800F026C(Prim *p, u8 x, u8 y, s32 w, s32 h);

#ifdef __cplusplus
}
#endif

#endif /* FUNCS_A_H */
