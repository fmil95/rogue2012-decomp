#ifndef ENGINE_HDP_H
#define ENGINE_HDP_H

/* engine_hdp.cpp: SingleTrac engine (hit detection, continued) */
#include "main.h"

/* how far a point is in front of a plane (its normal in 4.12, its distance in pad) */
#define PLANE_DIST(p, v) ((((p).vx * (v)->vx + (p).vy * (v)->vy + (p).vz * (v)->vz) >> 12) + (p).pad)

#ifdef __cplusplus
extern "C"
{
#endif

void hdpInitKindTable(HdpKindFn *table);
s32 func_80169F08(void *a, Vec3 *v, s32 shift, SVECTOR *p, SVECTOR *q);
void func_8016A274(s32 a, s32 b, s32 *pos, s32 range, U14B *out);
void func_8016A390(void *p);
void func_8016A3B8(s32 v);
s32 func_8016A3C4(ObjRef *a, s32 shift, s32 id, s32 kind);
void func_8016A5A0(s32 *pos, U14B *out);
void func_8016A630(void);

#ifdef __cplusplus
}
#endif

#endif /* ENGINE_HDP_H */
