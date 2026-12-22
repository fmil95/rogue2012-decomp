#include "common.h"

#ifdef NON_MATCHING
#include "render.h"
#endif

extern "C" {

#ifdef NON_MATCHING
typedef struct PrimCtx {
    u32 *ot;
    s32 unk4;
    u32 *next;  /* where the next packet goes */
    u32 *end;
} PrimCtx;

/* a primitive in world coordinates, filled in by funcs_a */
typedef struct WorldPrim {
    /* 0x00 */ u32 flags;
    /* 0x04 */ Vec3 pos[4]; /* a sprite's or a beam's second one is its size */
    /* 0x34 */ u32 color;
    /* 0x38 */ u32 extra[1]; /* three words of uvs, then the other corners' colors */
} WorldPrim;

/* the part of the scratchpad that holds for every primitive */
typedef struct PrimSpad {
    /* 0x3B0 */ s32 sxy;
    /* 0x3B4 */ Vec3 ofs;
    /* 0x3C0 */ s32 shift;
    /* 0x3C4 */ u32 tpage[2]; /* DR_TPAGE for the semi-transparent ones */
} PrimSpad;
#define PSPAD ((PrimSpad *)0x1F8003B0)

static inline void setVert(SVECTOR *v, Vec3 *pos) {
    v->vx = pos->vx + PSPAD->ofs.vx;
    v->vy = pos->vy + PSPAD->ofs.vy;
    v->vz = pos->vz + PSPAD->ofs.vz;
}

/* the original doesn't cut x to 16 bits: left of the screen it spills over y */
#define BEAM_XY(x, y) ((x) | ((y) << 16))

/* draws one primitive */
void func_800EFA28(PrimCtx *ctx, WorldPrim *prim) {
    SVECTOR v[4];
    s32 z[3];
    u32 flags = prim->flags;
    u32 *p = ctx->next;
    s32 stride = PRIM_STRIDE(flags);
    u32 *xy = p + 2;
    u32 *q;
    u32 *extra;
    u32 *ot;
    s32 otz;
    s32 screen;

    if (ctx->end < p) {
        return;
    }
    setVert(&v[0], &prim->pos[0]);
    setVert(&v[1], &prim->pos[1]);
    switch (PRIM_KIND(flags)) {
    case KIND_QUAD: {
        Point s[4];
        s32 w, h, mac;

        setVert(&v[2], &prim->pos[2]);
        setVert(&v[3], &prim->pos[3]);
        gte_ldv0(&v[0]);
        gte_ldv1(&v[1]);
        gte_ldv2(&v[2]);
        gte_rtpt();
        gte_stsz3(&z[0], &z[1], &z[2]);
        gte_stsxy3(&s[0], &s[1], &s[2]);
        gte_nclip();
        gte_stopz(&mac);
        otz = max3(z[0], z[1], z[2]);
        if (otz <= 0 || (!PRIM_TWO_SIDED(flags) && mac < 0)) {
            return;
        }
        gte_ldv0(&v[3]);
        gte_rtps();
        gte_stsxy(&s[3]);
        screenSize(&w, &h);
        if (max2(max3(s[0].c.x, s[1].c.x, s[2].c.x), s[3].c.x) < 0 || min2(min3(s[0].c.x, s[1].c.x, s[2].c.x), s[3].c.x) > w) {
            return;
        }
        xy[0] = s[0].xy;
        xy[stride] = s[1].xy;
        xy[stride * 2] = s[2].xy;
        xy[stride * 3] = s[3].xy;
        otz = otIndex(otz >> PSPAD->shift, flags);
        break;
    }
    case KIND_SPRITE: {
        s32 w, h, x, y;
        Point s;

        gte_ReadGeomScreen(&screen);
        gte_ldv0(&v[0]);
        gte_rtps();
        gte_stsz(&z[0]);
        gte_stsxy(&s);
        if (z[0] <= 0) {
            return;
        }
        otz = otIndex(z[0] >> PSPAD->shift, flags);
        w = spriteSize(prim->pos[1].vx, screen, z[0]);
        h = spriteSize(prim->pos[1].vy, screen, z[0]);
        x = s.c.x - w;
        y = s.c.y - h;
        setXY0((POLY_F3 *)(xy - 2), x, y);
        setXY0((POLY_F3 *)(xy + stride - 2), x + w * 2, y);
        setXY0((POLY_F3 *)(xy + stride * 2 - 2), x, y + h * 2);
        setXY0((POLY_F3 *)(xy + stride * 3 - 2), x + w * 2, y + h * 2);
        break;
    }
    case KIND_BEAM: {
        Point s[2];
        s32 size = prim->pos[1].vx;
        s32 r = prim->pos[1].vy;
        s32 w, a, dx, dy;

        /* the original adds the height to x and leaves that in z. It also reads the color through a
         * register it has only just asked back from memory, one instruction too early */
        v[1].vx = v[0].vx;
        v[1].vy = v[0].vy;
        v[1].vz = (u16)v[0].vx - r;
        v[0].vz = (u16)v[0].vx + r;
        gte_ReadGeomScreen(&screen);
        gte_ldv0(&v[0]);
        gte_ldv1(&v[1]);
        gte_ldv2(&v[1]);
        gte_rtpt();
        gte_stsz3(&z[0], &z[1], &z[2]);
        gte_stsxy01(&s[0], &s[1]);
        if (z[0] <= 0) {
            return;
        }
        otz = otIndex(z[0] >> PSPAD->shift, flags);
        a = ratan2(s[0].c.y - s[1].c.y, s[0].c.x - s[1].c.x);
        w = beamWidth(size, screen, z[0]);
        dx = w * rsin(a) / 4096;
        dy = w * rcos(a) / 4096;
        xy[0] = BEAM_XY(s[0].c.x + dx, s[0].c.y - dy);
        xy[stride] = BEAM_XY(s[0].c.x - dx, s[0].c.y + dy);
        xy[stride * 2] = BEAM_XY(s[1].c.x + dx, s[1].c.y - dy);
        xy[stride * 3] = BEAM_XY(s[1].c.x - dx, s[1].c.y + dy);
        break;
    }
    case KIND_LINE: {
        u32 s[2];

        gte_ldv0(&v[0]);
        gte_ldv1(&v[1]);
        gte_ldv2(&v[1]);
        gte_rtpt();
        gte_stsz3(&z[0], &z[1], &z[2]);
        gte_stsxy01(&s[0], &s[1]);
        otz = max2(z[0], z[1]);
        if (otz <= 0) {
            return;
        }
        xy[0] = s[0];
        xy[stride] = s[1];
        otz = otIndex(otz >> PSPAD->shift, flags);
        break;
    }
    default:
        return;
    }

    extra = prim->extra;
    if (flags & PRIM_TEXTURED) {
        q = p + 3;
        q[0] = extra[0];
        q[stride] = extra[1];
        q[stride * 2] = extra[2] >> 16;
        q[stride * 3] = extra[2];
        extra += 3;
    }
    p[1] = prim->color;
    switch (PRIM_SHADE(flags)) {
    case 0:
        break;
    case 2:
        q = p + 1;
        q[stride] = extra[0];
        q[stride * 2] = extra[1];
        q[stride * 3] = extra[2];
        break;
    default:
        return;
    }
    ot = &ctx->ot[otz];
    linkPrim(ot, p, PRIM_LEN(flags));
    q = p + PRIM_LEN(flags) + 1;
    if ((p[1] & CODE_SEMI) && !(flags & PRIM_TEXTURED)) {
        q[1] = PSPAD->tpage[1];
        ((u8 *)q)[4] = flags >> 14;
        linkPrim(ot, q, 1);
        q += 2;
    }
    ctx->next = q;
}
#else
INCLUDE_ASM("asm/main/nonmatchings/main_a", func_800EFA28);

/* otIndex() in render.h, with its arguments in registers of its own */
INCLUDE_ASM("asm/main/nonmatchings/main_a", func_800F00E0);
#endif

} /* extern "C" */
