#ifndef GAME_C_H
#define GAME_C_H

/* game_c.cpp: text codes, sounds */
#include "main.h"

typedef struct VoiceSet
{
    u8 pad0[8];
    s32 unk8[24];
} VoiceSet;

typedef struct SfxDef
{
    s32 unk0;
    s16 unk4;
    s16 unk6;
    s32 unk8;
    s32 unkC;
    s32 unk10;
} SfxDef;

typedef struct U214
{
    u8 pad0[0x1D0];
    Cycle unk1D0[8];
    u8 pad210[4];
    s32 unk214;
} U214;

#ifdef __cplusplus
extern "C"
{
#endif

/* in this order, by address: the file lays its variables out in the order of their first declaration */
extern u16 D_801B3A44[][2];
extern char *D_801B3A50[];
extern SfxDef D_801B3A94[];
extern s32 D_801B432C[14];
extern s32 D_801B4364[14];

s32 func_8013B6F8(u8 c);
s32 func_8013B770(u16 raw);
void func_8013B7F8(u8 *dst, u8 *src);
void func_8013B8AC(u8 *dst, u16 *src);
void func_8013B928(SoundBank *b);
void func_8013BB4C(SoundBank *b);
void func_8013BDCC(s32 *bank, s32 vary, s32 c);
void func_8013BEA8(s32 unused);
void func_8013BED8(s32 bank, s32 a);
void func_8013C120(SoundBank *b, s32 i, char *name);
void func_8013C530(VoiceSet *p, s32 i);
s32 func_8013C568(s32 unused, Vec3 *pos);
void func_8013C61C(s32 *arg0, s32 arg1, Vec3 *arg2, s32 arg3);
void func_8013C824(s32 *bank, s32 id, Vec3 *pos, s32 d);
s32 func_8013C918(void *b, s32 kind);
s32 func_8013C958(s32 a, s32 b);
s32 func_8013C98C(s32 a, s32 b);
void func_8013C9C0(U298 *p, s32 id, Vec3 *pos, s32 vol);
void func_8013CAE0(SoundBank *b, s32 id, Vec3 *pos);
void func_8013CD5C(U25C *p, s32 v, Vec3 *pos, s32 d);
void func_8013CDD4(U298 *p, Vec3 *pos);
void func_8013CEA0(U18 *p, s32 v);
void func_8013CEBC(SfxDue *s, Vec3 *pos, s32 v);
void func_8013CF68(SfxDue *s);

#ifdef __cplusplus
}
#endif

#endif /* GAME_C_H */
