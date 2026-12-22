#ifndef ENGINE_B_H
#define ENGINE_B_H

/* engine_b.cpp: SingleTrac engine (view, sound lists) */
#include "main.h"

/* a point to test against the nested objects */
typedef struct HdpProbe
{
    s32 unk0;
    Vec3 pos;      /* 0x04 */
    AnimHdr tag;   /* 0x10 type and unk2 are what a hit reports */
    s32 shift;     /* 0x14 */
} HdpProbe;

/* a shape still to be tested against a point */
typedef struct HdpEntry
{
    void *hit;
    Vec3 pos;
    u16 unk10 : 4;
    u16 type : 12;
    u8 unk12;
    u8 pad13;
    s32 shift;
} HdpEntry;

typedef struct HdpWork
{
    HdpSplit *node;
    Vec3 pos;
    s32 unk10;
    s32 shift;
} HdpWork;

typedef struct PlaneBox
{
    s32 unk0;
    u8 count;
    u8 pad5[0x6 - 0x5];
    u8 unk6;
    u8 pad7[0x8 - 0x7];
    void *unk8;
    s32 unkC;
    MATRIX mat[2];
} PlaneBox;

/* hits found by the walker, and the nodes it goes through */
typedef struct HitList
{
    s32 count;
    struct
    {
        s16 type;
        s16 unk2;
        s32 unk4;
    } hits[1];
} HitList;

#ifdef __cplusplus
extern "C"
{
#endif

void hdpPush(void *hit, Vec3 *pos, u32 type, s32 unk2, s32 shift);
s32 func_80177C2C(HdpEntry **out);
void func_80177C7C(s32 *type, s32 *sub, HdpProbe *pr, s32 a, s32 b);
s32 hdpIsPtInSphere(s32 *p, s32 r, s32 *c);
void func_80177D5C(s32 list, s32 a, s32 *b);
void hdpTestSphereBands(HdpBands *node, HdpProbe *pr);
s32 func_801784A8(PlaneBox *b, Vec3 *pos);
void func_801785C4(HdpWork *w, u32 type, s32 b);
s32 func_801786C8(PlaneSet *s, Vec3 *pos);
void func_801787CC(s32 v);
void func_801787D8(s32 a, s32 *b);

#ifdef __cplusplus
}
#endif

#endif /* ENGINE_B_H */
