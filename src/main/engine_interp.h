#ifndef ENGINE_INTERP_H
#define ENGINE_INTERP_H

/* engine_interp.cpp: SingleTrac engine (angle and value interpolation) */
#include "main.h"

typedef struct InterpState
{
    InterpVal *p;
    s32 unk4;
    s32 unk8;
    s32 unkC;
    s32 unk10;
    s16 unk14;
    s16 pad16;
    s32 unk18;
} InterpState;

#ifdef __cplusplus
extern "C"
{
#endif

s32 func_80176C1C(s32 a, s32 b, s32 t);
s32 func_80176CBC(s32 a, s32 b, s32 t);
s32 func_80176CF0(s32 v, s32 from, s32 to, s32 speed);
void func_80176DCC(void);
void func_80176DD8(s32 v, Interp *p);
void func_80176E9C(s32 n);

#ifdef __cplusplus
}
#endif

#endif /* ENGINE_INTERP_H */
