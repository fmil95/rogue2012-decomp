/* C version of the hand-written pass that splits the polygons nearest to the camera (near_pass.s).
 * Like model_walk.cpp, only NON_MATCHING compiles it.
 *
 * A texture on a big polygon bends, so each of these is cut in four along the middle of its sides. The
 * packet that is there already becomes one of the quarters, and three more go into the frame's buffer. */
#include "near_split.h"
#include "render.h"

#ifdef NON_MATCHING
extern "C"
{

/* the middle of two corners. The halves are added as unsigned numbers, so between a negative one and a
 * positive one the result is off by half the range: the original does the same */
static inline u32 midPoint(u32 a, u32 b)
{
    return ((a & 0xFFFF) + (b & 0xFFFF)) >> 1 | ((a >> 16) + (b >> 16)) >> 1 << 16;
}

static inline u32 midUv(u32 a, u32 b)
{
    return ((a & 0xFF) + (b & 0xFF)) >> 1 | ((a >> 8 & 0xFF) + (b >> 8 & 0xFF)) >> 1 << 8;
}

static inline u32 midColor(u32 a, u32 b)
{
    return midUv(a, b) | ((a >> 16 & 0xFF) + (b >> 16 & 0xFF)) >> 1 << 16;
}

/* one word of each corner, for the four parts of a triangle. m01: the middle of corners 0 and 1... */
static void splitTri(u32 *p[4], s32 at, s32 stride, u32 m01, u32 m12, u32 m20)
{
    u32 *c0 = p[0] + at;
    u32 *c1 = c0 + stride;
    u32 *c2 = c1 + stride;
    u32 v1 = *c1;
    u32 v2 = *c2;
    u32 *q;

    q = p[1] + at;
    q[0] = m12;
    q[stride] = v1;
    q[stride * 2] = m01;
    q = p[2] + at;
    q[0] = m12;
    q[stride] = m20;
    q[stride * 2] = v2;
    q = p[3] + at;
    q[0] = m12;
    q[stride] = m20;
    q[stride * 2] = m01;
    *c1 = m20;
    *c2 = m01;
}

static void splitQuad(u32 *p[4], s32 at, s32 stride, u32 m02, u32 m01, u32 m13, u32 m23, u32 mid)
{
    u32 *c0 = p[0] + at;
    u32 *c1 = c0 + stride;
    u32 *c2 = c1 + stride;
    u32 *c3 = c2 + stride;
    u32 v1 = *c1;
    u32 v2 = *c2;
    u32 v3 = *c3;
    u32 *q;

    q = p[1] + at;
    q[0] = m02;
    q[stride] = mid;
    q[stride * 2] = v2;
    q[stride * 3] = m23;
    q = p[2] + at;
    q[0] = m01;
    q[stride] = v1;
    q[stride * 2] = mid;
    q[stride * 3] = m13;
    q = p[3] + at;
    q[0] = mid;
    q[stride] = m13;
    q[stride * 2] = m23;
    q[stride * 3] = v3;
    *c1 = m01;
    *c2 = m02;
    *c3 = mid;
}

void renderNearPolys(void *frame, u32 *rest, s32 count)
{
    RenderFrame *f = (RenderFrame *)frame;
    u32 tpage = 0; /* of the last one with a texture (the original starts with what the scratchpad had) */
    s32 i;

    for (i = 0; i < count; i++)
    {
        NearPoly *near_ = i < NEAR_IN_SPAD ? &NEAR_SPAD[i] : (NearPoly *)rest + (i - NEAR_IN_SPAD);
        u32 flags = *near_->src;
        s32 stride = PRIM_STRIDE(flags);
        s32 quad = flags & 1;
        s32 len = PRIM_LEN(flags) + 1;
        u32 *p[4]; /* the packets */
        u32 *ot, *next;
        u32 *c0, *c1, *c2, *c3;
        s32 k;
        s32 parts = 4;

        p[0] = near_->packet;
        p[1] = (u32 *)f->unk8;
        p[2] = p[1] + len;
        p[3] = p[2] + len;
        if ((u32)f->end < (u32)(p[3] + 40))
        {
            return;
        }

        c0 = p[0] + 2;
        c1 = c0 + stride;
        c2 = c1 + stride;
        c3 = c2 + stride;
#ifdef PLATFORM_PC
        /* with stable geometry its texture does not bend: it stays whole */
        if (psx_exact_has(c0) && psx_exact_has(c1) && psx_exact_has(c2) && (!quad || psx_exact_has(c3)))
        {
            if (flags & PRIM_TEXTURED)
            {
                tpage = c1[1] >> 16;
            }
            parts = 1;
            p[3] = p[0];
            next = p[1];
            goto link;
        }
#endif
        if (quad)
        {
            u32 m02 = midPoint(*c0, *c2);
            u32 m13 = midPoint(*c1, *c3);

            splitQuad(p, 2, stride, m02, midPoint(*c0, *c1), m13, midPoint(*c2, *c3), midPoint(m02, m13));
        }
        else
        {
            splitTri(p, 2, stride, midPoint(*c0, *c1), midPoint(*c1, *c2), midPoint(*c2, *c0));
        }

        if (flags & PRIM_TEXTURED)
        {
            u32 clut;

            c0++, c1++, c2++, c3++;
            clut = *c0 & 0xFFFF0000;
            tpage = *c1 >> 16;
            if (quad)
            {
                u32 m02 = midUv(*c0, *c2);
                u32 m13 = midUv(*c1, *c3);

                splitQuad(p, 3, stride, clut | m02, tpage << 16 | midUv(*c0, *c1), tpage << 16 | m13,
                    midUv(*c2, *c3), tpage << 16 | midUv(m02, m13));
                ((u16 *)&p[2][3])[1] = clut >> 16;
                ((u16 *)&p[3][3])[1] = clut >> 16;
            }
            else
            {
                splitTri(p, 3, stride, midUv(*c0, *c1), clut | midUv(*c1, *c2), tpage << 16 | midUv(*c2, *c0));
            }
        }

        c0 = p[0] + 1;
        if (flags & 0x60000)
        { /* a color for each corner */
            c1 = c0 + stride;
            c2 = c1 + stride;
            c3 = c2 + stride;
            if (quad)
            {
                u32 code = *c0 & 0xFF000000;
                u32 m02 = midColor(*c0, *c2);
                u32 m13 = midColor(*c1, *c3);

                splitQuad(p, 1, stride, code | m02, code | midColor(*c0, *c1), m13, midColor(*c2, *c3),
                    code | midColor(m02, m13));
            }
            else
            {
                /* the original takes the packet's code from the third corner */
                splitTri(p, 1, stride, midColor(*c0, *c1), (*c2 & 0xFF000000) | midColor(*c1, *c2), midColor(*c2, *c0));
            }
        }
        else
        {
            p[1][1] = p[2][1] = p[3][1] = *c0;
        }

        next = p[3] + len;
#ifdef PLATFORM_PC
    link:
#endif
        /* the last one linked is the first one drawn */
        ot = (u32 *)f->ot + near_->z;
        if (flags & PRIM_WINDOW)
        { /* back to the frame's own window after it */
            *(DR_MODE *)next = DRAW_SPAD->plain;
            linkPrim(ot, next, 2);
            next += 3;
        }
        for (k = 0; k < parts; k++)
        {
            linkPrim(ot, p[k], len - 1);
        }
        if (flags & PRIM_WINDOW)
        {
            *(DR_MODE *)next = DRAW_SPAD->plain;
            next[2] = near_->src[PRIM_NEXT(flags) - 1];
            *(u8 *)&next[1] = tpage;
            linkPrim(ot, next, 2);
            next += 3;
        }
        if ((p[3][1] & CODE_SEMI) && !(flags & PRIM_TEXTURED))
        { /* how it blends */
            next[0] = ((u32 *)&DRAW_SPAD->unk6C)[0];
            next[1] = ((u32 *)&DRAW_SPAD->unk6C)[1];
            *(u8 *)&next[1] = flags >> 14; /* bits 19-20: the blending mode */
            linkPrim(ot, next, 1);
            next += 2;
        }
        f->unk8 = (s32)next;
    }
}

} /* extern "C" */
#endif
