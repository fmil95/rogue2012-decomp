#ifndef ENGINE_ANIM_H
#define ENGINE_ANIM_H

/* engine_anim.cpp: SingleTrac engine (free lists, pads) */
#include "main.h"

#ifdef __cplusplus
extern "C"
{
#endif

void hdpInitKindTable2(HdpKindFn *table);
void func_8016B1F0(s32 *p);
s32 func_8016B320(s32 x, s32 y, s32 z);
s32 func_8016B374(s32 x, s32 y, s32 z);
void func_8016B4CC(Rec12 *p, s32 n, s32 *last);
void func_8016B504(Rec12 *p, s32 i, s32 *head);
void func_8016B574(Rec12 *p, s32 i, s32 *head);
void func_8016B614(void);
u8 func_8016B6DC(s32 button, s32 v);
s32 func_8016B9B8(s32 button, s32 pad);
void func_8016BB58(void);
void func_8016BB9C(void);
void func_8016BCB4(s32 w, s32 player);
void func_8016BCEC(s32 w, s32 player);
s32 func_8016BD24(s32 i);
s32 func_8016BD5C(s32 i);
void func_8016BD94(s32 i, u8 v);
s32 func_8016BDA8(s32 i);
s32 func_8016BDC0(s32 i);
void func_8016BE08(s32);
s32 func_8016BE60(s32 i);
u8 func_8016BE78(s16 axis, s16 p);
s32 func_8016BF3C(s32 i);
void func_8016C064(s32 v);
void func_8016C070(s32 v, s32 i);
s32 *func_8016C088(s32 i);
s32 func_8016C0A4(s32 i, s32 j);
void func_8016C0CC(s32 i, s32 j, s32 v);
s32 func_8016C0F0(s32 i);
s32 func_8016C10C(s32 i);

#ifdef __cplusplus
}
#endif

#endif /* ENGINE_ANIM_H */
