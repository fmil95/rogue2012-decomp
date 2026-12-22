#ifndef ENGINE_A_H
#define ENGINE_A_H

/* engine_a.cpp: SingleTrac engine (clut animation, csystem) */
#include "main.h"

typedef struct ClutDef
{
    u16 id;    /* 0x00 object id */
    u16 sub;   /* 0x02 */
    s32 type;  /* 0x04 */
    s32 x;     /* 0x08 CLUT position in VRAM */
    s32 y;     /* 0x0C */
    s32 count; /* 0x10 colours */
} ClutDef;

/* a running palette animation; Rogue Trip's buffers hold 10 colours (TM2's 256) */
typedef struct ClutAnim
{
    s32 active;   /* 0x00 */
    s32 pos;      /* 0x04 */
    s32 pos2;     /* 0x08 */
    s32 tick;     /* 0x0C */
    s32 unk10;    /* 0x10 */
    s32 rate;     /* 0x14 frames per step */
    s32 toggle;   /* 0x18 which buffer is shown */
    s32 last;     /* 0x1C index of the last colour */
    ClutDef *def; /* 0x20 */
    u16 cur[10];  /* 0x24 */
    u16 orig[10]; /* 0x38 */
} ClutAnim;

typedef struct Cs
{
    u8 pad[0xAC];
} Cs;

typedef struct DbScanRec
{
    s32 a, b;
    Vec3 v;
    s32 c, d;
} DbScanRec;

/* a node of the level's tree, by the kind in its header */
typedef struct DbNode
{
    AnimHdr hdr;
    union
    {
        struct
        {
            u8 pad[0x14];
            void *child[1];
        } parts;                   /* 1 */
        struct
        {
            u8 pad[0x14];
            struct
            {
                void *child;
                s32 pad[2];
            } of[1];
        } levels; /* 2 */
        struct
        {
            u8 pad[0x1C];
            void *child[1];
        } frames;                  /* 3, an Anim */
        struct
        {
            Vec3 at;
            void *child[1];
        } moved;                        /* 4 */
        struct
        {
            MATRIX mat;
            void *child[1];
        } turned;                    /* 5 */
        struct
        {
            u8 pad[8];
            void *child[1];
        } group;                      /* 9, 15 */
        struct
        {
            void *child[2];
        } pair;                                  /* 11 */
        struct
        {
            s32 shift;
            void *child[1];
        } scaled;                     /* 12 */
        struct
        {
            u8 pad[0x4C];
            Vec3 at;
        } light;                          /* 13 */
        void *child;                                                      /* 14 */
    } u;
} DbNode;

#ifdef __cplusplus
extern "C"
{
#endif

extern u8 D_801BC150[];

void clutAnimInit(void);
void clutAnimStartSweep(s32 id, s32 sub, s32 rate);
void func_80163A60(ClutSrc *d, u32 rate);
void func_80163B54(void);
void clutAnimStepCycle(ClutAnim *a);
ClutDef *clutAnimNewDef(s32 id, s32 sub);
ClutDef *clutAnimFindDef(s32 id, s32 sub);
ClutAnim *clutAnimFreeSlot(void);
void mathBoundVector(VECTOR *v);
Car *func_8016415C(void);
/* csAlloc and dbInitCsForAModel are declared in game.h */
void func_80164168(Car *cs);             /* TM2 csListAdd */
void csReset(Car *cs);
void func_80164274(Car *cs, Obj *model); /* TM2 csSetModel */
void func_80164280(s32 v);
void func_8016428C(void);
void csSetDrawEnable(Car *cs, s32 on);
void dbscanPush(s32 a, s32 b, Vec3 *v, s32 c, s32 d);
s32 dbscanPop(DbScanRec *out);
void func_801643F8(Obj *o, s32 a, void (*fn)(...));

#ifdef __cplusplus
}
#endif

#endif /* ENGINE_A_H */
