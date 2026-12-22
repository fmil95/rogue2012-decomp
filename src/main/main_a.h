#ifndef MAIN_A_H
#define MAIN_A_H

/* main_a.cpp: the beam renderer (hand-written; C under NON_MATCHING) */
#include "main.h"

typedef struct PrimCtx
{
    u32 *ot;
    s32 unk4;
    u32 *next;  /* where the next packet goes */
    u32 *end;
} PrimCtx;

/* a primitive in world coordinates, filled in by funcs_a */
typedef struct WorldPrim
{
    /* 0x00 */ u32 flags;
    /* 0x04 */ Vec3 pos[4]; /* a sprite's or a beam's second one is its size */
    /* 0x34 */ u32 color;
    /* 0x38 */ u32 extra[1]; /* three words of uvs, then the other corners' colors */
} WorldPrim;

/* the part of the scratchpad that holds for every primitive */
typedef struct PrimSpad
{
    /* 0x3B0 */ s32 sxy;
    /* 0x3B4 */ Vec3 ofs;
    /* 0x3C0 */ s32 shift;
    /* 0x3C4 */ u32 tpage[2]; /* DR_TPAGE for the semi-transparent ones */
} PrimSpad;

#define PSPAD ((PrimSpad *)PSX_SPAD(0x1F8003B0))

/* the original doesn't cut x to 16 bits: left of the screen it spills over y */
#define BEAM_XY(x, y) ((x) | ((y) << 16))

#ifdef __cplusplus
extern "C"
{
#endif

void func_800EFA28(struct PrimCtx *ctx, struct WorldPrim *prim);

#ifdef __cplusplus
}
#endif

#endif /* MAIN_A_H */
