#ifndef RENDER_H
#define RENDER_H

/* C versions of the hand-written polygon renderers (main_a, main_b). They only build with
 * NON_MATCHING: the originals are assembly, so no C source can give the same bytes.
 * The gte_* macros need DMPSX to run on a PlayStation. */
#include "main.h"
#include <libgte.h>
#include <inline_c.h>

#define PRIM_KIND(f)      ((f) & 0xF)        /* bit 0: four corners */
#define PRIM_STRIDE(f)    (((f) >> 4) & 3)   /* words from one corner to the next */
#define PRIM_TEXTURED     0x40
#define PRIM_WINDOW       0x80               /* 03B8: with a texture window; 1684: with uvs of its own */
#define PRIM_LEN(f)       (((f) >> 8) & 0xF) /* words in the packet, without the tag */
#define PRIM_NEXT(f)      (((f) >> 12) & 0xF) /* words in the record */
#define PRIM_SHADE(f)     (((f) >> 16) & 3)
#define PRIM_COLORS       0x40000            /* a color for each corner */
#define PRIM_TWO_SIDED(f) ((s32)(f) < 0)

#define KIND_QUAD   3
#define KIND_SPRITE 5
#define KIND_BEAM   7
#define KIND_LINE   0xD

#define CODE_SEMI 0x02000000 /* the semi-transparency bit of a packet's first word */
#define CODE_QUAD 0x08000000

/* a corner on the screen */
typedef union Point
{
    struct
    {
        s16 x, y;
    } c;
    u32 xy;
} Point;

/* A corner on its way from the GTE to a packet. The PC build can draw polygons from where their corners
 * are before rounding (stable geometry), and has to know about each copy. */
#ifdef PLATFORM_PC
#define COPY_XY(to, p)     ((to) = (p).xy, psx_exact_copy(&(to), &(p)))
#define MOVED_XY(to, p)    psx_exact_moved(&(to), &(p)) /* `to` was made from p by moving it */
#define LOAD_SXY3(a, b, c) psx_exact_ldsxy3(&(a), &(b), &(c))
#else
#define COPY_XY(to, p)     ((to) = (p).xy)
#define MOVED_XY(to, p)
#define LOAD_SXY3(a, b, c) gte_ldsxy3((a).xy, (b).xy, (c).xy)
#endif

static inline s32 max2(s32 a, s32 b) { return a < b ? b : a; }
static inline s32 min2(s32 a, s32 b) { return a < b ? a : b; }
static inline s32 max3(s32 a, s32 b, s32 c) { return max2(max2(a, b), c); }
static inline s32 min3(s32 a, s32 b, s32 c) { return min2(min2(a, b), c); }

/* the ordering table's entry for a depth: finer the nearer it is, moved by the primitive's own bias */
static inline s32 otIndex(s32 z, u32 flags)
{
    if (z >= 0x400)
    {
        if (z < 0x1000)
        {
            z = (z >> 3) + 0x380;
        }
        else
        {
            z = (z >> 8) + 0x570;
        }
    }
    if (z > 0)
    {
        z += (s32)(flags << 4) >> 25;
        if (z <= 0)
        {
            z = 1;
        }
    }
    return z;
}

static inline void linkPrim(u32 *ot, u32 *p, s32 len)
{
    setlen(p, len);
    addPrim(ot, p);
}

/* half the size of a sprite on the screen */
static inline s32 spriteSize(s32 size, s32 screen, s32 z)
{
    s32 r = size * screen / z;

    if (r <= 0)
    {
        r = 1;
    }
    else if (r > 500)
    {
        r = 500;
    }
    return r;
}

#ifdef PLATFORM_PC
#define SMALLEST 0.3f /* pixels: a light can still be seen */

/* The same, but not in whole pixels. A far light is a small square in a round glow: in whole pixels, and
 * never less than one, the square is as big as the glow and hides it */
static inline float exactSize(s32 size, s32 screen, s32 z)
{
    float r = (float)size * screen / z;

    return r < SMALLEST ? SMALLEST : r > 500 ? 500 : r;
}

/* order.cpp: PSX_EXACT_FIXED in a level whose walls and roofs stand so near each other that they took turns on
 * top, or 0. Only for what is REC_WORLD: a car's wheels are inside it, and on top. */
extern "C" int rtFixed(void);
/* ground of the level that has a depth, though its place in the ordering table is a fixed one */
extern "C" int rtFarGround(const void *model);

/* the exact corners of a sprite, w and h from its middle */
static inline void exactSprite(void *a, void *b, void *c, void *d, void *middle, float w, float h)
{
    psx_exact_moved_by(a, middle, -w, -h);
    psx_exact_moved_by(b, middle, w, -h);
    psx_exact_moved_by(c, middle, -w, h);
    psx_exact_moved_by(d, middle, w, h);
}
#endif

/* the width of a beam on the screen */
static inline s32 beamWidth(s32 size, s32 screen, s32 z)
{
    s32 r = z != 0 ? size * screen / z - 1 : 0;

    if (r <= 0)
    {
        r = 1;
    }
    r++;
    if (r >= size * 2)
    {
        r = size * 2;
    }
    return r;
}

static inline void screenSize(s32 *w, s32 *h)
{
    gte_ReadGeomOffset(w, h);
    *w *= 2;
    *h *= 2;
}

#endif
