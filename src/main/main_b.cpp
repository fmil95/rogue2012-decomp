#include "common.h"

#ifdef NON_MATCHING
#include "render.h"
#endif

extern "C" {

#ifdef NON_MATCHING
/* the packet and the code of a primitive of each type */
typedef struct PrimType { u32 code; u32 flags; } PrimType;

typedef struct UvPrim {
    /* 0x00 */ u32 flags;
    /* 0x04 */ s32 pad4[12];
    /* 0x34 */ u32 code;
    /* 0x38 */ u8 u0, v0; u16 clut;
    /* 0x3C */ u8 u1, v1; u16 tpage;
    /* 0x40 */ u8 u2, v2;
    /* 0x42 */ u8 u3, v3;
} UvPrim;

#define UV_FLIP_X 1
#define UV_FLIP_Y 2
#define UV_TURN   4

/* the texture's rectangle, mirrored or turned a quarter */
void func_800F029C(void *spad, u8 flags, u8 x, u8 y, s32 w, s32 h) {
    UvPrim *p = (UvPrim *)spad;
    s32 x0 = x;
    s32 y0 = y;
    s32 x1 = x + w;
    s32 y1 = y + h;
    s32 t;

    if (flags & UV_FLIP_X) {
        t = x0;
        x0 = x1;
        x1 = t;
    }
    if (flags & UV_FLIP_Y) {
        t = y0;
        y0 = y1;
        y1 = t;
    }
    p->v0 = y0;
    p->u1 = x1;
    p->v2 = y1;
    p->u3 = x0;
    if (flags & UV_TURN) {
        p->u0 = x1;
        p->v1 = y1;
        p->u2 = x0;
        p->v3 = y0;
    } else {
        p->u0 = x0;
        p->v1 = y0;
        p->u2 = x1;
        p->v3 = y1;
    }
}

/* the original jumps into a row of assignments, twelve bytes for each type */
void func_800F0318(void *spad, s32 type) {
    UvPrim *p = (UvPrim *)spad;
    static const PrimType types[10] = {
        { 0x40000000, 0x31D }, { 0x50000000, 0x6031D },
        { 0x20000000, 0x410 }, { 0x28000000, 0x513 },
        { 0x24000000, 0x760 }, { 0x2C000000, 0x963 },
        { 0x30000000, 0x60620 }, { 0x38000000, 0x60823 },
        { 0x34000000, 0x60970 }, { 0x3C000000, 0x60C73 },
    };

    p->code = types[type].code;
    p->flags = types[type].flags;
}

typedef struct PolyModel {
    /* 0x00 */ s32 unk0;
    /* 0x04 */ SVECTOR *verts;
    /* 0x08 */ SVECTOR *norms;
    /* 0x0C */ u32 *polys;
    /* 0x10 */ s16 otz;       /* where in the ordering table, 0: by depth */
    /* 0x12 */ u8 numPolys;
    /* 0x13 */ s8 flags;      /* negative: polygons too near go through the clipper */
} PolyModel;

typedef struct ModelLight {
    s32 unk0;
    struct { Vec3 back; MATRIX color; } *env;
    u32 scale;                /* a byte for each axis, 0x80: 1.0 */
} ModelLight;

/* what to draw: two, five or six words */
typedef struct ModelRec {
    /* 0x00 */ PolyModel *model;
    /* 0x04 */ u16 len;       /* bit 2: has a place, bit 1: has a light */
    /* 0x06 */ u8 shift;
    /* 0x07 */ u8 matrix;
    /* 0x08 */ Vec3 pos;
    /* 0x14 */ ModelLight *light;
} ModelRec;

#define SCALE_ONE 0x808080

/* a polygon left for the clipper (near_pass.s) */
typedef struct NearRec {
    u32 *poly;
    u32 *packet;
    s16 tpage;
    s16 otz;
} NearRec;

/* the scratchpad while the models are drawn */
typedef struct PolySpad {
    /* 0x00 */ u32 uv[3];     /* the textured polygon's own uvs */
    /* 0x0C */ u32 color;
    /* 0x10 */ s32 unk10;
    /* 0x14 */ u8 pad14[0x30 - 0x14];
    /* 0x30 */ MATRIX *lights;
    /* 0x34 */ s32 matrix;    /* the one in the GTE */
    /* 0x38 */ s32 numNear;
    /* 0x3C */ u32 *end;
    /* 0x40 */ u32 *ot;
    /* 0x44 */ s32 unk44;
    /* 0x48 */ SVECTOR *norms;
    /* 0x4C */ NearRec *nearMore;  /* where the clipper's list goes on once the scratchpad is full */
    /* 0x50 */ s32 len;
    /* 0x54 */ u8 pad54[0x60 - 0x54];
    /* 0x60 */ u32 window[3]; /* DR_MODE with the frame's own texture window */
    /* 0x6C */ u32 tpage[2];  /* DR_TPAGE for the semi-transparent ones */
    /* 0x74 */ u8 pad74[0x7C - 0x74];
    /* 0x7C */ s32 otz;
    /* 0x80 */ s32 shift;
    /* 0x84 */ s32 flags;
    /* 0x88 */ s32 numDrawn;
    /* 0x8C */ u8 pad8C[0xAC - 0x8C];
    /* 0xAC */ NearRec *near_;
    /* 0xB0 */ NearRec nearFirst[70];
} PolySpad;
#define SPAD ((PolySpad *)0x1F800000)

#define MAX_NEAR 200

static inline void setModelMatrix(MATRIX *mats, MATRIX *lights, s32 i) {
    gte_SetRotMatrix(&mats[i]);
    gte_SetLightMatrix(&lights[i]);
}

static inline void setModelLight(ModelLight *l) {
    gte_SetBackColor(l->env->back.vx, l->env->back.vy, l->env->back.vz);
    gte_SetColorMatrix(&l->env->color);
}

/* scales the GTE's rotation matrix. It stays that way for the next model with the same matrix */
static inline void scaleModel(u32 scale) {
    SVECTOR v[3];
    SVECTOR r[3];
    MATRIX m;
    s32 i;

    v[0].vx = (scale & 0xFF) << 5;
    v[0].vy = v[0].vz = 0;
    v[1].vy = (scale >> 8 & 0xFF) << 5;
    v[1].vx = v[1].vz = 0;
    v[2].vz = (scale >> 16 & 0xFF) << 5;
    v[2].vx = v[2].vy = 0;
    for (i = 0; i < 3; i++) {
        gte_ldv0(&v[i]);
        gte_rtv0();
        gte_stsv(&r[i]);
    }
    for (i = 0; i < 3; i++) {
        m.m[0][i] = r[i].vx;
        m.m[1][i] = r[i].vy;
        m.m[2][i] = r[i].vz;
    }
    gte_SetRotMatrix(&m);
}

/* a color lit by a normal */
static inline u32 lit(SVECTOR *n, u32 color) {
    u32 r;

    gte_ldv0(n);
    gte_ldrgb(&color);
    gte_nccs();
    gte_strgb(&r);
    return r;
}

/* false: off the screen */
static inline s32 onScreen(s32 lo, s32 hi, s32 size) {
    return hi >= 0 && lo <= size;
}

/* draws the polygons of num models */
void func_800F03B8(RenderFrame *f, ModelRec *rec, s32 num, MATRIX *mats, MATRIX *lights) {
    u32 *p = (u32 *)f->unk8;
    s32 w, h, screen;

    SPAD->numNear = 0;
    SPAD->matrix = -1;
    SPAD->end = (u32 *)f->end;
    SPAD->ot = (u32 *)f->ot;
    SPAD->near_ = SPAD->nearFirst;
    SPAD->lights = lights;
    SPAD->unk10 = 0;
    screenSize(&w, &h);
    gte_ReadGeomScreen(&screen);

    for (; num > 0; num--, rec = (ModelRec *)((u32 *)rec + SPAD->len)) {
        PolyModel *model = rec->model;
        SVECTOR *verts;
        u32 *poly;
        u32 flags;
        s32 n;

        SPAD->shift = rec->shift;
        if (rec->len & 4) {
            if (rec->matrix != SPAD->matrix) {
                SPAD->matrix = rec->matrix;
                setModelMatrix(mats, lights, rec->matrix);
            }
            {
                MATRIX *m = &mats[rec->matrix];
                Vec3 *v = &rec->pos;

                gte_ldtr((m->m[0][0] * v->vx + m->m[0][1] * v->vy + m->m[0][2] * v->vz) / 4096,
                         (m->m[1][0] * v->vx + m->m[1][1] * v->vy + m->m[1][2] * v->vz) / 4096,
                         (m->m[2][0] * v->vx + m->m[2][1] * v->vy + m->m[2][2] * v->vz) / 4096);
            }
            if (rec->len & 2) {
                setModelLight(rec->light);
                if (rec->light->scale != SCALE_ONE) {
                    scaleModel(rec->light->scale);
                }
            }
        }
        SPAD->len = rec->len;
        SPAD->otz = (u16)model->otz;
        SPAD->flags = *(s32 *)&model->otz;
        SPAD->norms = model->norms;
        verts = model->verts;
        poly = model->polys;

        for (n = model->numPolys; n > 0; n--, poly += PRIM_NEXT(flags)) {
            s32 z[3];
            Point s[4];
            s32 stride;
            s32 otz;
            u32 *extra;
            u32 *colors;
            u32 *q;
            u32 *ot;

            if (SPAD->end < p) {
                goto end;
            }
            flags = poly[0];
            stride = PRIM_STRIDE(flags);
            if (flags & PRIM_TEXTURED) {
                SPAD->uv[0] = poly[3];
                SPAD->uv[1] = poly[4];
                SPAD->uv[2] = poly[5];
                SPAD->color = poly[6];
                extra = poly + 7;
            } else {
                SPAD->color = poly[3];
                extra = poly + 4;
            }

            if (!(flags & 1) || PRIM_KIND(flags) == KIND_QUAD) {
                s32 mac;

                gte_ldv0(&verts[(flags & 1) ? (s16)poly[1] : (u16)poly[1]]);
                gte_ldv1(&verts[(s32)poly[1] >> 16]);
                gte_ldv2(&verts[(s16)poly[2]]);
                gte_rtpt();
                gte_stsz3(&z[0], &z[1], &z[2]);
                gte_stsxy3(&s[0], &s[1], &s[2]);
                otz = max3(z[0], z[1], z[2]);
                if (!PRIM_TWO_SIDED(flags)) {
                    gte_nclip();
                    gte_stopz(&mac);
                    if (mac < 0) {
                        continue;
                    }
                }
                if (flags & 1) {
                    gte_ldv0(&verts[(s32)poly[2] >> 16]);
                    gte_rtps();
                    gte_stsz(&z[0]);
                    gte_stsxy(&s[3]);
                    otz = max2(otz, z[0]);
                } else {
                    s[3] = s[2];
                }
                if (otz <= 0
                    || !onScreen(min2(min3(s[0].c.x, s[1].c.x, s[2].c.x), s[3].c.x), max2(max3(s[0].c.x, s[1].c.x, s[2].c.x), s[3].c.x), w)
                    || !onScreen(min2(min3(s[0].c.y, s[1].c.y, s[2].c.y), s[3].c.y), max2(max3(s[0].c.y, s[1].c.y, s[2].c.y), s[3].c.y), h)) {
                    continue;
                }
                otz = otIndex(otz >> SPAD->shift, flags);
            } else if (PRIM_KIND(flags) == KIND_BEAM) {
                SVECTOR v[2];
                SVECTOR *c = &verts[poly[1] & 0xFFFF];
                s32 size = (s32)poly[1] >> 16;
                s32 r = (s16)poly[2];
                s32 a, dx, dy, bw;

                v[0].vx = v[1].vx = c->vx;
                v[0].vy = v[1].vy = c->vy;
                v[0].vz = c->vz + r;
                v[1].vz = c->vz - r;
                gte_ldv0(&v[0]);
                gte_ldv1(&v[1]);
                gte_ldv2(&v[1]);
                gte_rtpt();
                gte_stsz3(&z[0], &z[1], &z[2]);
                gte_stsxy01(&s[0], &s[1]);
                otz = otIndex(max2(z[0], z[1]) >> SPAD->shift, flags);
                if (otz < 2 || otz > 0xFFF) {
                    continue;
                }
                a = ratan2(s[0].c.y - s[1].c.y, s[0].c.x - s[1].c.x);
                bw = beamWidth(size, screen, z[0]);
                dx = bw * rsin(a) / 4096;
                dy = bw * rcos(a) / 4096;
                s[2].c.x = s[1].c.x + dx;
                s[2].c.y = s[1].c.y - dy;
                s[3].c.x = s[1].c.x - dx;
                s[3].c.y = s[1].c.y + dy;
                s[1].c.x = s[0].c.x - dx;
                s[1].c.y = s[0].c.y + dy;
                s[0].c.x = s[0].c.x + dx;
                s[0].c.y = s[0].c.y - dy;
            } else {
                s32 sw, sh;

                gte_ldv0(&verts[poly[1] & 0xFFFF]);
                gte_rtps();
                gte_stsz(&z[0]);
                gte_stsxy(&s[3]);
                if (z[0] == 0) {
                    continue;
                }
                otz = otIndex(z[0] >> SPAD->shift, flags);
                if (otz < 2 || otz > 0xFFF) {
                    continue;
                }
                sw = spriteSize((s32)poly[1] >> 16, screen, z[0]);
                sh = spriteSize((s16)poly[2], screen, z[0]);
                s[0].c.x = s[2].c.x = s[3].c.x - sw;
                s[0].c.y = s[1].c.y = s[3].c.y - sh;
                s[1].c.x = s[3].c.x = s[0].c.x + sw * 2;
                s[2].c.y = s[3].c.y = s[0].c.y + sh * 2;
            }

            q = p + 2;
            q[0] = s[0].xy;
            q[stride] = s[1].xy;
            q[stride * 2] = s[2].xy;
            if (flags & 1) {
                q[stride * 3] = s[3].xy;
            }
            if (flags & PRIM_TEXTURED) {
                q = p + 3;
                q[0] = SPAD->uv[0];
                q[stride] = SPAD->uv[1];
                q[stride * 2] = SPAD->uv[2];
                if (flags & 1) {
                    q[stride * 3] = SPAD->uv[2] >> 16;
                }
            }

            q = p + 1;
            q[0] = SPAD->color;
            if (PRIM_SHADE(flags) == 2) {
                q[stride] = extra[0];
                q[stride * 2] = extra[1];
                extra += 2;
                if (flags & 1) {
                    q[stride * 3] = *extra++;
                }
            } else if (PRIM_SHADE(flags) != 0) {
                u16 *norm;

                colors = NULL;
                if (flags & PRIM_COLORS) {
                    colors = extra;
                    extra += (flags & 1) ? 3 : 2;
                }
                norm = (u16 *)extra;
                if (PRIM_SHADE(flags) == 1) {
                    SVECTOR *nv = &SPAD->norms[*(s16 *)norm];

                    q[0] = lit(nv, SPAD->color);
                    extra++;
                    if (colors != NULL) {
                        q[stride] = lit(nv, colors[0]);
                        q[stride * 2] = lit(nv, colors[1]);
                        if (flags & 1) {
                            q[stride * 3] = lit(nv, colors[2]);
                        }
                    }
                } else {
                    q[0] = lit(&SPAD->norms[norm[0]], SPAD->color);
                    q[stride] = lit(&SPAD->norms[norm[1]], colors != NULL ? colors[0] : SPAD->color);
                    q[stride * 2] = lit(&SPAD->norms[norm[2]], colors != NULL ? colors[1] : SPAD->color);
                    if (flags & 1) {
                        q[stride * 3] = lit(&SPAD->norms[norm[3]], colors != NULL ? colors[2] : SPAD->color);
                    }
                    extra += 2;
                }
            }

            if (otz < 70 && SPAD->flags < 0 && SPAD->numNear < MAX_NEAR) {
                NearRec *r = SPAD->numNear < 70 ? SPAD->near_ : SPAD->nearMore;

                r->tpage = SPAD->uv[1] >> 16;
                r->poly = poly;
                r->packet = p;
                r->otz = SPAD->otz != 0 ? SPAD->otz : otz;
                SPAD->near_ = r + 1;
                if (SPAD->numNear >= 70) {
                    SPAD->nearMore = r + 1;
                }
                SPAD->numNear++;
                p += PRIM_LEN(flags) + 1;
                continue;
            }

            if (SPAD->otz != 0) {
                otz = SPAD->otz;
            }
            ot = &SPAD->ot[otz];
            q = p + PRIM_LEN(flags) + 1;
            if (flags & PRIM_WINDOW) {
                /* linked last to first: the polygon's window, the polygon, the frame's own window */
                q[1] = SPAD->window[1];
                q[2] = SPAD->window[2];
                linkPrim(ot, q, 2);
                q += 3;
                linkPrim(ot, p, PRIM_LEN(flags));
                q[1] = SPAD->window[1];
                ((u8 *)q)[4] = SPAD->uv[1] >> 16;
                q[2] = extra[0];
                linkPrim(ot, q, 2);
                q += 3;
                SPAD->numDrawn++;
            } else {
                linkPrim(ot, p, PRIM_LEN(flags));
                SPAD->numDrawn++;
                if ((p[1] & CODE_SEMI) && !(flags & PRIM_TEXTURED)) {
                    q[1] = SPAD->tpage[1];
                    ((u8 *)q)[4] = flags >> 14;
                    linkPrim(ot, q, 1);
                    q += 2;
                }
            }
            p = q;
        }
    }
end:
    f->unk8 = (s32)p;
}

/* a grid of corners: rows * cols of them, drawn as it goes with the last two rows at hand */
typedef struct Mesh {
    /* 0x00 */ u32 flags;
    /* 0x04 */ u8 cols;
    /* 0x05 */ u8 rows;
    /* 0x06 */ u8 corners;    /* words from here to them */
    /* 0x07 */ u8 visible : 5; /* words from here to a bit for each polygon, 0: all of them show */
    u8 uvMode : 2;
    u8 oneColor : 1;
    /* 0x08 */ u32 *colors;   /* one for each cell, or the only one itself */
    /* 0x0C */ u32 extra[1];  /* normals, clut and page, uvs, the way each cell is cut */
} Mesh;

typedef struct MeshModel {
    /* 0x00 */ s32 unk0;
    /* 0x04 */ SVECTOR *verts;
    /* 0x08 */ SVECTOR *norms;
    /* 0x0C */ Mesh *mesh;
    /* 0x10 */ s16 otz;
} MeshModel;

/* a corner already on the screen */
typedef struct MeshPoint {
    Point s;
    union {
        struct { u16 uv; s16 z; } w;
        struct { u8 u, v; } b;
        u32 uvz;
    };
    u32 color;
} MeshPoint;

/* the scratchpad while the grids are drawn */
typedef struct MeshSpad {
    /* 0x00 */ u8 pad0[0x44];
    /* 0x44 */ s16 tpage;
    /* 0x46 */ s16 clut;
    /* 0x48 */ u8 pad48[0x60 - 0x48];
    /* 0x60 */ s32 matrix;
    /* 0x64 */ s32 shift;
    /* 0x68 */ u8 pad68[0x88 - 0x68];
    /* 0x88 */ s32 numDrawn;
    /* 0x8C */ u8 pad8C[0xA4 - 0x8C];
    /* 0xA4 */ u32 semi[2];   /* DR_TPAGE for the semi-transparent ones */
    /* 0xAC */ u32 padAC;
    /* 0xB0 */ MeshPoint rows[2][35];
} MeshSpad;
#define MSPAD ((MeshSpad *)0x1F800000)

static inline s32 testBit(u32 *bits, s32 i) {
    return bits[i >> 5] >> (i & 0x1F) & 1;
}

static inline s32 zmax(MeshPoint *a, MeshPoint *b, MeshPoint *c) {
    return max3(a->w.z, b->w.z, c->w.z);
}

/* the corners of a cell, on the row before and on this one. A grid's own uvs come in the same order */
enum { CORNER_A, CORNER_B, CORNER_D, CORNER_C };

/* the uvs of a cell's corner: its own, the grid's, or one coordinate from each */
static inline s32 cornerUv(MeshPoint *c, u16 *grid, u32 flags, s32 mode) {
    if (!(flags & PRIM_WINDOW)) {
        return c->w.uv;
    }
    switch (mode) {
    case 3:
        return *grid;
    case 1:
        return ((u8 *)grid)[0] | c->b.v << 8;
    default:
        return c->b.u | ((u8 *)grid)[1] << 8;
    }
}

/* draws num grids of polygons */
void func_800F1684(RenderFrame *f, ModelRec *rec, s32 num, MATRIX *mats, MATRIX *lights) {
    u32 *p = (u32 *)f->unk8;
    u32 *end = (u32 *)f->end;
    s32 w, h;
    s32 len;

    MSPAD->matrix = -1;
    screenSize(&w, &h);
    for (; num > 0; num--, rec = (ModelRec *)((u32 *)rec + len)) {
        MeshModel *model = (MeshModel *)rec->model;
        Mesh *mesh;
        SVECTOR *verts;
        u32 *in;      /* the corners */
        u32 *extra;
        s16 *norms;
        u16 *uvs;
        u32 *visible;
        u32 *cuts;
        MeshPoint *last;
        MeshPoint *cur;
        u32 flags;
        s32 stride, shade, left, row, cell, i, k;
        s16 gteZ; /* the z left in the GTE's first vertex */

        MSPAD->shift = rec->shift;
        if (rec->len & 4) {
            if (rec->matrix != MSPAD->matrix) {
                MSPAD->matrix = rec->matrix;
                setModelMatrix(mats, lights, rec->matrix);
            }
            {
                VECTOR hi, lo;

                /* in two halves, as ApplyMatrixLV does */
                hi.vx = rec->pos.vx / 0x8000;
                hi.vy = rec->pos.vy / 0x8000;
                hi.vz = rec->pos.vz / 0x8000;
                lo.vx = rec->pos.vx % 0x8000;
                lo.vy = rec->pos.vy % 0x8000;
                lo.vz = rec->pos.vz % 0x8000;
                gte_ldlvl(&hi);
                gte_rtir_sf0();
                gte_stlvnl(&hi);
                gte_ldlvl(&lo);
                gte_rtir();
                gte_stlvnl(&lo);
                gte_ldtr(lo.vx + hi.vx * 8, lo.vy + hi.vy * 8, lo.vz + hi.vz * 8);
            }
            if (rec->len & 2) {
                setModelLight(rec->light);
            }
        }
        len = rec->len & 0xFF;
        verts = model->verts;
        mesh = model->mesh;
        flags = mesh->flags;
        stride = PRIM_STRIDE(flags);
        shade = PRIM_SHADE(flags);
        in = (u32 *)mesh + mesh->corners;
        visible = mesh->visible != 0 ? (u32 *)mesh + mesh->visible : NULL;
        extra = mesh->extra;
        norms = (s16 *)extra[0];
        if (shade == 1) {
            extra++;
        }
        *(u32 *)&MSPAD->tpage = *extra;
        uvs = NULL;
        if (flags & PRIM_TEXTURED) {
            extra++;
            if (flags & PRIM_WINDOW) {
                uvs = (u16 *)(extra - 1) + 2;
                extra += 2;
            }
        }
        cuts = extra;

        /* the corners go through the GTE three at a time; those too many are the next row's first */
        cur = MSPAD->rows[0];
        last = MSPAD->rows[1];
        left = 0;
        cell = 0;
        for (row = mesh->rows; row > 0; row--) {
            i = left;
            do {
                SVECTOR *v[3];

                for (k = 0; k < 3; k++) {
                    MeshPoint *c = &cur[i + k];

                    /* past the end of the last row there are no colors to read */
                    c->uvz = in[0];
                    v[k] = &verts[in[0] >> 16];
                    if (shade == 3) {
                        if (row != 1 || k == 0 || i + k < mesh->cols) {
                            c->color = lit(&model->norms[*(s16 *)&in[2]], in[1]);
                        }
                        in += 3;
                    } else if (shade == 2) {
                        c->color = in[1];
                        in += 2;
                    } else {
                        in++;
                    }
                }
                gte_ldv0(v[0]);
                gte_ldv1(v[1]);
                gte_ldv2(v[2]);
                gte_rtpt();
                gteZ = v[0]->vz;
                gte_stsxy3(&cur[i].s, &cur[i + 1].s, &cur[i + 2].s);
                {
                    s32 z[3];

                    gte_stsz3(&z[0], &z[1], &z[2]);
                    cur[i].w.z = z[0];
                    cur[i + 1].w.z = z[1];
                    cur[i + 2].w.z = z[2];
                }
                i += 3;
            } while (i < mesh->cols);
            left = i - mesh->cols;

            if (row != mesh->rows) {
                for (i = 0; i < mesh->cols - 1; i++, cell++) {
                    MeshPoint *pt[4];
                    MeshPoint *a, *b, *c, *d;
                    s32 t[4]; /* the packet's corners, in its order */
                    u32 *q;
                    u32 *ot;
                    s32 parts, n, cut, z, zA, zB, mac, x0, x1;

                    a = pt[CORNER_A] = &last[i];
                    b = pt[CORNER_B] = &last[i + 1];
                    c = pt[CORNER_C] = &cur[i];
                    d = pt[CORNER_D] = &cur[i + 1];
                    if (flags & 1) {
                        if (visible != NULL && !testBit(visible, cell)) {
                            continue;
                        }
                        if (!PRIM_TWO_SIDED(flags)) {
                            gte_ldsxy3(c->s.xy, d->s.xy, b->s.xy);
                            gte_nclip();
                            gte_stopz(&mac);
                            if (mac <= 0) {
                                continue;
                            }
                        }
                        z = max2(zmax(c, a, d), b->w.z) >> MSPAD->shift;
                        if (z <= 0) {
                            continue;
                        }
                        parts = 3;
                        cut = 1;
                    } else {
                        /* two triangles, cut from a to d or from c to b. For one-sided cells cut the second
                         * way the original asks for b's depth one instruction before it is loaded */
                        parts = 3;
                        if (visible != NULL) {
                            parts = testBit(visible, cell * 2) | testBit(visible, cell * 2 + 1) << 1;
                            if (parts == 0) {
                                continue;
                            }
                        }
                        cut = testBit(cuts, cell);
                        zA = zmax(a, b, cut ? d : c) >> MSPAD->shift;
                        zB = zmax(c, d, cut ? a : b) >> MSPAD->shift;
                        if (!PRIM_TWO_SIDED(flags)) {
                            gte_ldsxy3(a->s.xy, (cut ? d : c)->s.xy, b->s.xy);
                            gte_nclip();
                            gte_stopz(&mac);
                            if (mac <= 0) {
                                parts &= 2;
                            }
                            gte_ldsxy3(c->s.xy, d->s.xy, (cut ? a : b)->s.xy);
                            gte_nclip();
                            gte_stopz(&mac);
                            if (mac <= 0) {
                                parts &= 1;
                            }
                        }
                        if (zA <= 0) {
                            parts &= 2;
                        }
                        if (zB <= 0) {
                            parts &= 1;
                        }
                        if (parts == 0) {
                            continue;
                        }
                        if (parts == 3) {
                            z = max2(zA, zB);
                        } else {
                            z = parts == 1 ? zA : zB;
                        }
                    }

                    n = 3;
                    if (parts == 3) {
                        n = 4;
                        if (cut) {
                            t[0] = CORNER_C, t[1] = CORNER_D, t[2] = CORNER_A, t[3] = CORNER_B;
                        } else {
                            t[0] = CORNER_A, t[1] = CORNER_C, t[2] = CORNER_B, t[3] = CORNER_D;
                        }
                    } else if (parts == 1) {
                        t[0] = CORNER_A, t[1] = cut ? CORNER_D : CORNER_C, t[2] = CORNER_B;
                    } else {
                        t[0] = CORNER_C, t[1] = CORNER_D, t[2] = cut ? CORNER_A : CORNER_B;
                    }
                    /* only left and right */
                    x0 = min3(pt[t[0]]->s.c.x, pt[t[1]]->s.c.x, pt[t[2]]->s.c.x);
                    x1 = max3(pt[t[0]]->s.c.x, pt[t[1]]->s.c.x, pt[t[2]]->s.c.x);
                    if (n == 4) {
                        x0 = min2(x0, pt[t[3]]->s.c.x);
                        x1 = max2(x1, pt[t[3]]->s.c.x);
                    }
                    if (x1 < 0 || x0 >= w) {
                        continue;
                    }
                    z = otIndex(z, flags);

                    q = p + 2;
                    for (k = 0; k < n; k++, q += stride) {
                        *q = pt[t[k]]->s.xy;
                    }
                    if (flags & PRIM_TEXTURED) {
                        s32 mode = mesh->uvMode;

                        q = p + 3;
                        if (n == 4) {
                            q[0] = MSPAD->clut << 16 | cornerUv(pt[t[0]], uvs + t[0], flags, mode);
                            q[stride] = MSPAD->tpage << 16 | cornerUv(pt[t[1]], uvs + t[1], flags, mode);
                            q[stride * 2] = cornerUv(pt[t[2]], uvs + t[2], flags, mode);
                            q[stride * 3] = cornerUv(pt[t[3]], uvs + t[3], flags, mode);
                        } else {
                            s32 u0, u1, u2;

                            /* the original tests the wrong register: a lone triangle never takes
                             * mode 1, and mode 0 mixes up two of its corners */
                            if (mode == 1) {
                                mode = 0;
                            }
                            u0 = cornerUv(pt[t[0]], uvs + t[0], flags, mode);
                            u1 = cornerUv(pt[t[1]], uvs + t[1], flags, mode);
                            u2 = cornerUv(pt[t[2]], uvs + t[2], flags, mode);
                            if ((flags & PRIM_WINDOW) && mode != 3) {
                                if (parts == 1) {
                                    u0 = b->b.u;
                                    u2 = ((u8 *)(uvs + CORNER_B))[1] << 8 | a->b.u;
                                } else {
                                    u0 = u0 << 8 | d->b.u;
                                    u1 = ((u8 *)(uvs + CORNER_D))[1];
                                }
                            }
                            q[0] = MSPAD->clut << 16 | u0;
                            q[stride] = MSPAD->tpage << 16 | u1;
                            q[stride * 2] = u2;
                        }
                    }

                    q = p + 1;
                    if (shade < 2) {
                        u32 color = mesh->oneColor ? (u32)mesh->colors : mesh->colors[cell];

                        if (shade == 1) {
                            SVECTOR *nv = &model->norms[norms[cell]];

                            if (n == 4) {
                                color = lit(nv, color);
                                gteZ = nv->vz;
                            } else {
                                /* the original loads both words of the normal into the first register: z
                                 * goes where x should, and z itself is what the GTE had before */
                                SVECTOR wrong;

                                wrong.vx = nv->vz;
                                wrong.vy = nv->pad;
                                wrong.vz = gteZ;
                                color = lit(&wrong, color);
                            }
                        }
                        q[0] = n == 3 ? color & ~CODE_QUAD : color;
                    } else {
                        q[0] = n == 3 ? pt[t[0]]->color & ~CODE_QUAD : pt[t[0]]->color;
                        for (k = 1; k < n; k++) {
                            q[stride * k] = pt[t[k]]->color;
                        }
                    }

                    ot = (u32 *)f->ot + (model->otz != 0 ? model->otz : z);
                    k = PRIM_LEN(flags);
                    if (n == 3) {
                        k -= stride;
                    }
                    linkPrim(ot, p, k);
                    q = p;
                    p += k + 1;
                    if (end < p) {
                        goto end;
                    }
                    MSPAD->numDrawn++;
                    if ((q[1] & CODE_SEMI) && !(flags & PRIM_TEXTURED)) {
                        p[1] = MSPAD->semi[1];
                        ((u8 *)p)[4] = flags >> 14;
                        linkPrim(ot, p, 1);
                        p += 2;
                    }
                }
            }

            for (i = 0; i < left; i++) {
                /* with rows of two corners there may be three left, and the original loses its place */
                MeshPoint *from = &cur[mesh->cols + left - min2(left, 2) + i];

                last[i].s.xy = from->s.xy;
                last[i].uvz = from->uvz;
                last[i].color = from->color;
            }
            {
                MeshPoint *t = last;

                last = cur;
                cur = t;
            }
        }
    }
end:
    f->unk8 = (s32)p;
}
#else
INCLUDE_ASM("asm/main/nonmatchings/main_b", func_800F029C);

INCLUDE_ASM("asm/main/nonmatchings/main_b", func_800F0318);

INCLUDE_ASM("asm/main/nonmatchings/main_b", func_800F03B8);

INCLUDE_ASM("asm/main/nonmatchings/main_b", func_800F14C4);

INCLUDE_ASM("asm/main/nonmatchings/main_b", func_800F1510);

INCLUDE_ASM("asm/main/nonmatchings/main_b", func_800F1544);

INCLUDE_ASM("asm/main/nonmatchings/main_b", func_800F1590);

INCLUDE_ASM("asm/main/nonmatchings/main_b", func_800F1684);

INCLUDE_ASM("asm/main/nonmatchings/main_b", func_800F24A4);

INCLUDE_ASM("asm/main/nonmatchings/main_b", func_800F2688);
#endif

} /* extern "C" */
