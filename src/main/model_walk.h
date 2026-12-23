#ifndef MODEL_WALK_H
#define MODEL_WALK_H

/* the model tree (hdp) as the walkers see it. A level, a car and every other object is one of these trees */
#include "main.h"

/* a node's first word: bits 0-3 its kind, 4-15 a number and 16-23 a surface for what is below it
 * (when the number is not 0), 24-30 how many children it has */
#define NODE_KIND(h)    ((h) & 0xF)
#define NODE_ID(h)      ((h) >> 4 & 0xFFF)
#define NODE_SURFACE(h) ((h) >> 16 & 0xFF)
#define NODE_COUNT(h)   ((h) >> 24 & 0x7F)

typedef enum NodeKind
{
    NODE_MODEL = 0,   /* a model to draw */
    NODE_GROUP = 1,   /* a sphere around its children */
    NODE_DETAIL = 2,  /* one child or another, by distance */
    NODE_ANIM = 3,    /* the child of the current frame */
    NODE_MOVE = 4,    /* its children are somewhere else */
    NODE_TURN = 5,    /* the same, and turned */
    NODE_FAR = 7,     /* a child that shows from a distance on */
    NODE_HULL = 8,    /* something solid */
    NODE_SWITCH = 9,  /* the child that the game chooses */
    NODE_GLOW = 10,   /* a model to draw after the others */
    NODE_SPLIT = 11,  /* one child or another, by side */
    NODE_SCALE = 12,  /* its children have coordinates of another size */
    NODE_GROUND = 15  /* a grid of heights */
} NodeKind;

typedef struct WalkNode
{
    u32 head;
} WalkNode;

typedef struct NodeModel
{
    u32 head;
    u8 pad4[0x13 - 0x4];
    u8 flags;       /* 0x13 1: do not check whether it is in the picture */
    Vec3 center;    /* 0x14 */
    s32 radius;     /* 0x20 */
} NodeModel;

#define GROUP_SHOWN  1
#define GROUP_SOLID  2
#define GROUP_ALWAYS 8 /* do not check the sphere */
typedef struct NodeGroup
{
    u32 head;
    Vec3 center;
    s32 radius;     /* 0x10 */
    u8 flags;       /* 0x14 */
    u8 pad15[3];
    WalkNode *child[1];
} NodeGroup;

typedef struct NodeDetail
{
    u32 head;
    Vec3 center;
    struct
    {
        u32 max, min; /* squared distances */
        WalkNode *child;
    } band[1];
} NodeDetail;

typedef struct NodeFar
{
    u32 head;
    Vec3 center;
    s32 dist;       /* 0x10 squared */
    WalkNode *child;
} NodeFar;

/* the walkers' view of Anim */
typedef struct NodeAnim
{
    u32 head;
    u8 pad4[0xC - 0x4];
    u8 frame;       /* 0x0C */
    u8 padD[0x12 - 0xD];
    u8 manual;      /* 0x12 */
    u8 pad13[0x20 - 0x13];
    WalkNode *child[1];
} NodeAnim;

typedef struct NodeMove
{
    u32 head;
    Vec3 pos;
    WalkNode *child[1];
} NodeMove;

typedef struct NodeTurn
{
    u32 head;
    s16 m[3][3];
    Vec3 pos;       /* 0x18 */
    WalkNode *child[1];
} NodeTurn;

/* three faces of a hull: their normals and distances */
typedef struct HullBlock
{
    s16 m[3][3];
    Vec3 d;         /* 0x14 */
} HullBlock;

typedef struct NodeHull
{
    u32 head;
    u32 solid : 1;
    u32 : 3;
    u32 hidden : 12; /* a bit for each face that nothing can come through */
    u32 kind : 8;
    s32 face : 8;    /* the only face to push things out of, or -1 */
    HullBlock block[1];
} NodeHull;

typedef struct NodeSwitch
{
    u32 head;
    u8 which;
    u8 pad5[0xC - 0x5];
    WalkNode *child[1];
} NodeSwitch;

typedef struct HullSet
{
    u8 n;           /* faces */
    u8 both;        /* draw both sides */
    u16 size;       /* bytes of `block` */
    HullBlock block[1];
} HullSet;

typedef struct NodeSplit
{
    u32 head;
    WalkNode *out;
    WalkNode *in;
    HullSet hulls[1]; /* one after another, each of its own size */
} NodeSplit;

typedef struct NodeScale
{
    u32 head;
    s32 shift;
    WalkNode *child[1];
} NodeScale;

typedef struct NodeGround
{
    u32 head;
    u8 pad4[0xC - 0x4]; /* see ObjRef */
    WalkNode *child[1];
} NodeGround;

/* a camera */
typedef struct DrawView
{
    WalkNode *node; /* the world */
    Car *car;       /* an object that moves with it */
    Vec3 pos;
    MATRIX mat;
} DrawView;

/* the scratchpad during the first walk (D_801C3648) */
typedef struct Walk1Spad
{
    /* 0x00 */ void *stack;
    /* 0x04 */ HdpKindFn *kinds;
    /* 0x08 */ Car *car;
    /* 0x0C */ s32 range;       /* squared radius of the car */
    /* 0x10 */ u16 count;       /* corners */
    /* 0x12 */ u16 shift;
    /* 0x14 */ SVECTOR *pts;
    /* 0x18 */ HdpPoint *hits;
    /* 0x1C */ DrawView *world;
    /* 0x20 */ s16 (**turns)[3]; /* the matrices it is under */
    /* 0x24 */ s32 nodeShift;   /* when it starts: the car is off the grid */
    /* 0x28 */ s32 top;
    /* 0x2C */ s32 unk2C;
    /* 0x30 */ s32 id;
    /* 0x34 */ s32 surface;
    /* 0x38 */ u8 pad38[0xA4 - 0x38];
    /* 0xA4 */ MATRIX *oldMat;
    /* 0xA8 */ Vec3 *oldPos;
    /* 0xAC */ Car *hitCar;     /* what is being walked: a car, or 0 for the world */
    /* 0xB0 */ s32 unkB0;
    /* 0xB4 */ s32 *unkB4;
    /* 0xB8 */ u16 all;
    /* 0xBA */ u16 left;
    /* 0xBC */ u32 idMask;
    /* 0xC0 */ s32 radius;
    /* 0xC4 */ u8 padC4[0xD0 - 0xC4];
    /* 0xD0 */ u32 headMask;
    /* 0xD4 */ s32 unkD4;
    /* 0xD8 */ Car *cars;
} Walk1Spad;
#define WALK1 ((Walk1Spad *)PSX_SPAD(0x1F800000))

typedef struct PointHit
{
    union
    {
        u32 word;       /* 1, the surface and the number */
        u8 hit;
    };
    s32 depth;
    u8 pad8[0x14 - 0x8];
    Car *car;           /* 0x14 */
    s32 kind;           /* 0x18 */
} PointHit;

/* during the second (see HdpSpad) */
typedef struct Walk2Spad
{
    /* 0x00 */ void *stack;
    /* 0x04 */ HdpKindFn *kinds;
    /* 0x08 */ PointHit *hit;
    /* 0x0C */ s32 range;
    /* 0x10 */ s32 offGrid;
    /* 0x14 */ s32 shift;
    /* 0x18 */ void *saved;
    /* 0x1C */ DrawView *world;
    /* 0x20 */ Car *cars;
    /* 0x24 */ u8 pad24[0x30 - 0x24];
    /* 0x30 */ s32 skipId;
    /* 0x34 */ s32 skipSurface;
    /* 0x38 */ Vec3 point;
    /* 0x44 */ s32 carRange;
    /* 0x48 */ Vec3 nodePos;
} Walk2Spad;
#define WALK2 ((Walk2Spad *)PSX_SPAD(0x1F800000))

typedef struct MatrixPair
{
    MATRIX *view;
    MATRIX *light;
} MatrixPair;

/* what the last model of a list had */
typedef struct LastModel
{
    u16 node;
    u16 matrix;
} LastModel;

/* during the third (see RenderSpad) */
typedef struct Walk3Spad
{
    /* 0x00 */ void *stack;
    /* 0x04 */ MatrixPair *matrix;
    /* 0x08 */ s32 unk8;
    /* 0x0C */ s32 *saved;
    /* 0x10 */ s32 scene;
    /* 0x14 */ u16 numGlow;
    /* 0x16 */ u16 numLit;
    /* 0x18 */ MATRIX *views;
    /* 0x1C */ MATRIX *lights;
    /* 0x20 */ s32 *lit;
    /* 0x24 */ u8 fullDetail;
    /* 0x25 */ u8 noCull;
    /* 0x26 */ u8 shift;
    /* 0x27 */ u8 showAll;
    /* 0x28 */ s32 *litEnd;
    /* 0x2C */ HdpKindFn *kinds;
    /* 0x30 */ Car *root;       /* what is being walked, for its light */
    /* 0x34 */ s32 *glowEnd;
    /* 0x38 */ u16 moves;       /* nodes that moved something, so far */
    /* 0x3A */ u16 unk3A;
    /* 0x3C */ LastModel lastLit;
    /* 0x40 */ LastModel lastGlow;
    /* 0x44 */ s32 *glow;
    /* 0x48 */ u8 pad48[0x58 - 0x48];
    /* 0x58 */ DrawView *view;
    /* 0x5C */ s32 matrices;    /* the last one in use */
    /* 0x60 */ s32 unk60;
    /* 0x64 */ Vec3 pos;
    /* 0x70 */ Car *cars;
} Walk3Spad;
#define WALK3 ((Walk3Spad *)PSX_SPAD(0x1F800000))

extern "C" void hdpWalkCar(Car *car);

#define WALK_DEPTH 200 /* nodes waiting; the ones that do not fit are left out */
#define FAR_RADIUS 0xB504 /* its square does not fit in 32 bits */

typedef struct WalkEntry
{
    WalkNode *node;
    Vec3 pos;
    u32 tag;
#ifdef PLATFORM_PC
    float part[3]; /* the rest of pos (rt_tween.h) */
    struct WalkSide *side; /* of a place with an inside, or 0 */
    float place[3], radius; /* the group that it is in, from the camera, when `placed` */
    s32 placed;
#endif
} WalkEntry;

typedef struct WalkStack
{
    s32 n;
    WalkEntry e[WALK_DEPTH];
} WalkStack;

/* its tag: bits 0-3 the shift of the coordinates, 4-15 the object's number, 16-23 its surface,
 * 24-31 how many matrices it is under */
#define TAG_SHIFT(t)   ((t) & 0xF)
#define TAG_ID(t)      ((t) >> 4 & 0xFFF)
#define TAG_SURFACE(t) ((t) >> 16 & 0xFF)
#define TAG_TOP(t)     ((t) >> 24)

/* its tag: bits 4-15 the object's number, 16-23 its surface, 24-31 the shift of the coordinates */
#define TAG2_SHIFT(t) ((t) >> 24)

/* its tag: bits 0-15 the number of the node that moved it, 16-23 the shift of the coordinates,
 * 24-31 its matrix */
#define TAG3_NODE(t)   ((t) & 0xFFFF)
#ifdef PLATFORM_PC
/* more matrices than 8 bits can tell apart: 4 bits for the shift, 12 for them (as in ModelRec) */
#define TAG3_SHIFT(t)        ((t) >> 16 & 0xF)
#define TAG3_MATRIX(t)       ((t) >> 20)
#define TAG3_MOVED(shift, m) ((shift) << 16 | (u32)(m) << 20)
#define MAX_MATRICES         (RENDER_MATRICES - 2)
#else
#define TAG3_SHIFT(t)        ((t) >> 16 & 0xFF)
#define TAG3_MATRIX(t)       ((t) >> 24)
#define TAG3_MOVED(shift, m) ((shift) << 16 | ((m) & 0xFF) << 24)
#define MAX_MATRICES         198
#endif

/* where a walk is; it goes on from one object to the next */
typedef struct DrawWalk
{
    WalkNode *node;
    Vec3 pos;
    s32 *lit;
    s32 *glow;
} DrawWalk;

/* the walkers and the handlers of each kind of node, in hdp_walk*.s */
#ifdef __cplusplus
extern "C"
{
#endif

void hdpWalkCar(Car *car);
void hdpKind0(void);
void hdpKind1(void);
void hdpKind2(void);
void hdpKind3(void);
void hdpKind4(void);
void hdpKind5(void);
void hdpKind6(void);
void hdpKind7(void);
void hdpKind8(void);
void hdpKind9(void);
void hdpKind10(void);
void hdpKind11(void);
void hdpKind12(void);
void hdpKind13(void);
void hdpKind14(void);
void hdpKind15(void);
void func_80169BB8(Car *cs, HdpPoints *hp, s32 a, s32 b, s32 c);
void hdp2Kind0(void);
void hdp2Kind1(void);
void hdp2Kind2(void);
void hdp2Kind3(void);
void hdp2Kind4(void);
void hdp2Kind5(void);
void hdp2Kind6(void);
void hdp2Kind7(void);
void hdp2Kind8(void);
void hdp2Kind9(void);
void hdp2Kind10(void);
void hdp2Kind11(void);
void hdp2Kind12(void);
void hdp2Kind13(void);
void hdp2Kind14(void);
void hdp2Kind15(void);
void func_8016AE78(s32 a, s32 b, s32 *pos);
void func_8016DC60(void);
s32 func_8016DE54(void);
void hdp3Kind8(void);
void hdp3Kind9(void);
void hdp3Kind10(void);
void hdp3Kind11(void);
void hdp3Kind0(void);
void hdp3Kind1(void);
void hdp3Kind2(void);
void hdp3Kind3(void);
void hdp3Kind4(void);
void hdp3Kind5(void);
void hdp3Kind6(void);
void hdp3Kind7(void);
void hdp3Kind12(void);
void hdp3Kind13(void);
void hdp3Kind14(void);
void hdp3Kind15(void);

#ifdef __cplusplus
}
#endif

#endif
