#ifndef TIMER_H
#define TIMER_H

/* timer.cpp: timers: root counter, frame time (built with -G0) */
#include "main.h"

#ifdef __cplusplus
extern "C"
{
#endif

/* in this order, by address: the file lays its variables out in the order of their first declaration */
extern s16 D_801C2DD8;
extern s16 D_801C2DDA;
extern u32 D_801C2DDC;

void func_80178810(void);
void func_801788A0(void);
u32 GetCurTics(void);
void func_80178910(void);
u32 func_80178A00(void);
void func_80178A10(s16 v);
s16 timerGetFrameTicks(void);
s32 func_80178A2C(void);
u32 timerGetFrameUsec(void);
u32 func_80178A70(void);
void func_80178A80(u32 v);
void func_80178A8C(void);
void func_80178AB0(void);
s32 timerTicsToFrameRate(s32 tics);

#ifdef __cplusplus
}
#endif

#endif /* TIMER_H */
