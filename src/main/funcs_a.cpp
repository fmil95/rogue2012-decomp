#include "common.h"

extern "C" {

typedef struct Prim {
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

INCLUDE_ASM("asm/main/nonmatchings/funcs_a", func_800F012C);

void func_800F013C(Prim *p, s32 v) {
    p->w44 = v;
}

void func_800F0144(Prim *p, s32 v) {
    p->w48 = v;
}

void func_800F014C(Prim *p, s32 v) {
    p->w4C = v;
}

INCLUDE_ASM("asm/main/nonmatchings/funcs_a", func_800F0154);

void func_800F0180(Prim *p, s32 a, s32 b, s32 c) {
    p->w04 = a;
    p->w08 = b;
    p->w0C = c;
}

void func_800F0190(Prim *p, s32 a, s32 b, s32 c) {
    p->w10 = a;
    p->w14 = b;
    p->w18 = c;
}

void func_800F01A0(Prim *p, s32 a, s32 b, s32 c) {
    p->w1C = a;
    p->w20 = b;
    p->w24 = c;
}

void func_800F01B0(Prim *p, s32 a, s32 b, s32 c) {
    p->w28 = a;
    p->w2C = b;
    p->w30 = c;
}

void func_800F01C0(Prim *p, s16 a, s16 b) {
    p->h3A = b;
    p->h3E = a;
}

void func_800F01CC(Prim *p, s32 v) {
    p->b0 = (p->b0 & 0xF1) | ((v & 7) << 1);
}

void func_800F01E8(Prim *p, s32 unused, s32 v) {
    p->h2 = (p->h2 & 0xF01F) | ((v & 0x7F) << 5);
}

INCLUDE_ASM("asm/main/nonmatchings/funcs_a", func_800F0204);

INCLUDE_ASM("asm/main/nonmatchings/funcs_a", func_800F0220);

void func_800F023C(Prim *p, u8 a, u8 b) {
    p->b38 = a;
    p->b39 = b;
}

void func_800F0248(Prim *p, u8 a, u8 b) {
    p->b3C = a;
    p->b3D = b;
}

void func_800F0254(Prim *p, u8 a, u8 b) {
    p->b40 = a;
    p->b41 = b;
}

void func_800F0260(Prim *p, u8 a, u8 b) {
    p->b42 = a;
    p->b43 = b;
}

INCLUDE_ASM("asm/main/nonmatchings/funcs_a", func_800F026C);

} /* extern "C" */
