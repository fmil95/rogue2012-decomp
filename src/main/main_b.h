#ifndef MAIN_B_H
#define MAIN_B_H

/* main_b.cpp: the polygon renderers (hand-written; C under NON_MATCHING) */
#include "render.h"

/* the packet and the code of a primitive of each type */
typedef struct PrimType
{
    u32 code;
    u32 flags;
} PrimType;

typedef struct UvPrim
{
    /* 0x00 */ u32 flags;
    /* 0x04 */ s32 pad4[12];
    /* 0x34 */ u32 code;
    /* 0x38 */ u8 u0, v0;
    u16 clut;
    /* 0x3C */ u8 u1, v1;
    u16 tpage;
    /* 0x40 */ u8 u2, v2;
    /* 0x42 */ u8 u3, v3;
} UvPrim;

#define UV_FLIP_X 1
#define UV_FLIP_Y 2
#define UV_TURN   4

typedef struct PolyModel
{
    /* 0x00 */ s32 unk0;
    /* 0x04 */ SVECTOR *verts;
    /* 0x08 */ SVECTOR *norms;
    /* 0x0C */ u32 *polys;
    /* 0x10 */ s16 otz;       /* where in the ordering table, 0: by depth */
    /* 0x12 */ u8 numPolys;
    /* 0x13 */ s8 flags;      /* negative: polygons too near go through the clipper */
} PolyModel;

typedef struct ModelLight
{
    s32 unk0;
    struct
    {
        Vec3 back;
        MATRIX color;
    } *env;
    u32 scale;                /* a byte for each axis, 0x80: 1.0 */
} ModelLight;

/* what to draw: two, five or six words */
#ifdef PLATFORM_PC
#define REC_OTHER_SIDE 0x100 /* in `len`: it is on the side of a place (NodeSplit) that the camera is not on */
#define REC_PARTLY     0x200 /* some of its polygons are left out (walkLeftOut) */
#define REC_WORLD      0x400 /* of the level, not of a car or another object */
extern "C" u32 *walkLeftOut(void *rec); /* a bit for each */
extern "C" void walkForget(void);       /* when a level ends */
#endif
typedef struct ModelRec
{
    /* 0x00 */ PolyModel *model;
    /* 0x04 */ u16 len;       /* bit 2: has a place, bit 1: has a light */
#ifdef PLATFORM_PC
    /* 0x06 */ u16 shift : 4, matrix : 12;
#else
    /* 0x06 */ u8 shift;
    /* 0x07 */ u8 matrix;
#endif
    /* 0x08 */ Vec3 pos;
    /* 0x14 */ ModelLight *light;
} ModelRec;

#define SCALE_ONE 0x808080

/* a polygon left for the clipper (near_pass.s) */
typedef struct NearRec
{
    u32 *poly;
    u32 *packet;
    s16 tpage;
    s16 otz;
} NearRec;

/* the scratchpad while the models are drawn */
typedef struct PolySpad
{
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

#define SPAD     ((PolySpad *)PSX_SPAD(0x1F800000))
#define MAX_NEAR 200

/* a grid of corners: rows * cols of them, drawn as it goes with the last two rows at hand */
typedef struct Mesh
{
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

typedef struct MeshModel
{
    /* 0x00 */ s32 unk0;
    /* 0x04 */ SVECTOR *verts;
    /* 0x08 */ SVECTOR *norms;
    /* 0x0C */ Mesh *mesh;
    /* 0x10 */ s16 otz;
} MeshModel;

/* a corner already on the screen */
typedef struct MeshPoint
{
    Point s;
    union
    {
        struct
        {
            u16 uv;
#ifdef PLATFORM_PC
            u16 z; /* as the GTE has it. In full detail there are grids so far that it was negative, and not drawn */
#else
            s16 z;
#endif
        } w;
        struct
        {
            u8 u, v;
        } b;
        u32 uvz;
    };
    u32 color;
} MeshPoint;

/* the scratchpad while the grids are drawn */
typedef struct MeshSpad
{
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

#define MSPAD ((MeshSpad *)PSX_SPAD(0x1F800000))

/* the corners of a cell, on the row before and on this one. A grid's own uvs come in the same order */
enum
{
    CORNER_A,
    CORNER_B,
    CORNER_D,
    CORNER_C
};

#ifdef __cplusplus
extern "C"
{
#endif

void func_800F029C(void *a, u8 b, u8 c, u8 d, s32 e, s32 f);
void func_800F0318(void *spad, s32 b);
void func_800F03B8(struct RenderFrame *f, struct ModelRec *rec, s32 num, MATRIX *mats, MATRIX *lights);
void func_800F1684(struct RenderFrame *f, struct ModelRec *rec, s32 num, MATRIX *mats, MATRIX *lights);

#ifdef __cplusplus
}
#endif

#endif /* MAIN_B_H */
