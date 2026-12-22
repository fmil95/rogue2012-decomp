#ifndef NEAR_SPLIT_H
#define NEAR_SPLIT_H

/* near_split.cpp: the near-polygon pass (near_pass.s) in C, under NON_MATCHING */
#include "main.h"

typedef struct NearPoly
{
    u32 *src;    /* the primitive in the model */
    u32 *packet;
    s16 unk8;
    s16 z;       /* its place in the ordering table */
} NearPoly;

#define NEAR_IN_SPAD 70 /* so many are in the scratchpad, the others in the caller's buffer */
#define NEAR_SPAD    ((NearPoly *)PSX_SPAD(0x1F8000B0))

#ifdef __cplusplus
extern "C"
{
#endif

void renderNearPolys(void *a, u32 *b, s32 c);

#ifdef __cplusplus
}
#endif

#endif /* NEAR_SPLIT_H */
