#ifndef ENGINE_HIT_H
#define ENGINE_HIT_H

/* engine_hit.cpp: SingleTrac engine (hit detection) */
#include "main.h"

/* the 4 slots func_801652BC hands out */
typedef struct Slot218
{
    s32 active;
    s32 count;  /* 0x04 */
    s32 unk8;
    s32 unkC;
    Vec3 vel[8]; /* 0x10 */
    Vec3 pos[8]; /* 0x70 */
    s16 unkD0;
    s16 unkD2;
    s16 unkD4;
    u8 padD6[2];
    struct
    {
        s32 unk0;
        Vec3 pos;
        s32 unk10;
    } unkD8[16];
} Slot218;

typedef struct DebrisChunk
{
    u8 pad0[0x14];
    Car *cs;
    s32 active;
    u8 pad1C[8];
} DebrisChunk;

/* the head of a primitive's packet, in a sprite */
typedef struct PrimHead
{
    u32 unk0 : 12;
    u32 len : 4; /* in words */
    u32 unk2 : 12;
    u32 order : 3;
    u32 unk3_7 : 1;
} PrimHead;

typedef struct ObjPos
{
    AnimHdr hdr;
    Vec3 pos;
} ObjPos;

typedef struct LightList
{
    s32 unk0;
    s32 count;
    u8 pad8[0xD8 - 8];
    struct
    {
        s32 unk0;
        Vec3 dir;
        s32 unk10;
    } ent[16];
} LightList;

/* a polygon of a model: 4 bytes, the numbers of its corners, then texture and colours */
typedef struct ModelPoly
{
    u32 kind : 4;   /* 0 triangle, 3 quad, 5 and 7 sprites */
    u32 stride : 2; /* words per corner of the primitive */
    u32 unk0_6 : 2;
    u32 words : 4;  /* length of the primitive */
    u32 len : 4;    /* length of this record in words */
    u32 shade : 2;  /* 0 one colour, 1 one normal, 2 a colour per corner, 3 a normal per corner */
    u32 unk2_2 : 10;
    u32 piece : 3;
    u32 unk3_7 : 1;
    u16 idx[4];
    s32 data[1];    /* 0x0C */
} ModelPoly;

#define POLY_FLAGS(r) (*(u32 *)(r))
#define POLY_QUAD     1
#define POLY_TEXTURED 0x40
#define POLY_WINDOW   0x80 /* set the texture window around it */
#define POLY_COLORS   0x40000 /* a colour per corner */
#define LARGER(a, b)  ((a) < (b) ? (b) : (a))

#define PIECE_CORNER(v, n)      \
    (v).vx = verts[(n)].vx + x; \
    (v).vy = verts[(n)].vy + y; \
    (v).vz = verts[(n)].vz + z

#ifdef __cplusplus
extern "C"
{
#endif

void func_80164D98(void);
void debrisClear(void);
void func_80164EA0(void);
void debrisDraw(s32 a, s32 b);
void func_80164F34(Obj *o, Vec3 *pos, SVECTOR *rot, s32 a, s32 b);
void func_80164FEC(Car *cs, SVECTOR *rot, s32 a, s32 b);
Slot218 *func_801652BC(void);
void func_801652F4(void);
void func_80165438(RenderFrame *f, Slot218 *s, s32 b);
void func_801661D4(s32 *p);
void func_80166234(LightRec *r, s32 n, MATRIX *m);
void func_80166340(SpriteSource *source);

#ifdef __cplusplus
}
#endif

#endif /* ENGINE_HIT_H */
