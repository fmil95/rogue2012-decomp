#ifndef ENGINE_C_H
#define ENGINE_C_H

/* engine_c.cpp: SingleTrac engine (animation players, sound driver) */
#include "main.h"

#ifdef __cplusplus
extern "C"
{
#endif

/* in this order, by address: the file lays its variables out in the order of their first declaration */
extern s32 D_801C36A0;
extern s32 D_801C36A4;
extern s32 D_801C36A8;
extern s32 D_801C36AC;
extern s32 D_801C36B0;
extern s32 D_801C36B4;
extern s32 D_801C36B8;
extern s32 D_801C36BC;
extern s32 D_801C36C0;
extern s32 D_801C36C4;
extern s32 D_801C36C8;
extern s32 D_801C36CC;
extern s32 D_801C36D0;
extern s32 D_801C36D4;
extern s32 D_801C36D8;
extern s32 D_801C36DC;
extern s32 D_801C36E0;
extern s32 D_801C36E4;
extern s32 D_801C36E8;
extern s32 D_801C36EC;
extern s32 D_801C36F0;
extern s32 D_801C36F4;
extern s32 D_801C36F8;
extern SndVolume D_801C36FC;

void func_801798E0(s32 *p, s32 v);
void func_80179904(AnimPlayer *a);
void func_801799C0(AnimPlayer *a, s32 n);
void func_80179B68(AnimPlayer *a, s32 b, s32 c, s32 d);
void func_80179BC0(AnimPlayer *a, s32);
void func_80179C1C(AnimPlayer *a, s32 b, s32 c, s32 d);
void func_80179C74(U1C *p, s32 base);
void func_80179CF8(AnimPlayer *a, u8 v);
void func_80179D08(void *unused, MATRIX *out, MATRIX *a, MATRIX *b, u32 t);
void func_80179F30(AnimPlayer *a, s32);
void func_80179F3C(AnimPlayer *a, s32 frame, s32 sub);
s32 func_80179F50(AnimPlayer *a);
void func_8017A458(AnimPlayer *a, u8);
void func_8017A470(void);
void func_8017A54C(void);

#ifdef __cplusplus
}
#endif

#endif /* ENGINE_C_H */
