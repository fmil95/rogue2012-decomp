#ifndef ENGINE_RENDER_H
#define ENGINE_RENDER_H

/* engine_render.cpp: SingleTrac engine (render lists, animation) */
#include "main.h"

/* the scratchpad while the node tree is drawn */
typedef struct RenderSpad
{
    /* 0x00 */ u32 *polys;     /* the frame's triangles */
    /* 0x04 */ s32 *stack;
    /* 0x08 */ u8 pad8[4];
    /* 0x0C */ s32 *unkC;
    /* 0x10 */ s32 scene;
    /* 0x14 */ u16 numGlow;
    /* 0x16 */ u16 numLit;
    /* 0x18 */ MATRIX *mats;
    /* 0x1C */ s32 *colors;
    /* 0x20 */ LightRec *lit;
    /* 0x24 */ s32 flags;
    /* 0x28 */ LightRec *litEnd;
    /* 0x2C */ HdpKindFn *kinds;
    /* 0x30 */ Car *root;
    /* 0x34 */ LightRec *glowEnd;
    /* 0x38 */ s32 numNear;
    /* 0x3C */ s32 unk3C;
    /* 0x40 */ s32 unk40;
    /* 0x44 */ LightRec *glow;
    /* 0x48 */ s32 unk48;
    /* 0x4C */ u32 *unk4C;
    /* 0x50 */ s32 unk50;
    /* 0x54 */ s32 *saved;     /* registers of the walker's caller */
    /* 0x58 */ View *view;
    /* 0x5C */ s32 unk5C;
    /* 0x60 */ DR_MODE plain;  /* the frame's own texture window */
    /* 0x6C */ union
    {
        DR_TPAGE litMode;
        Car *car[2];        /* [1]: the car being drawn, until the mode takes its place */
    };
    /* 0x74 */ u8 pad74[0x88 - 0x74];
    /* 0x88 */ s32 unk88;
    /* 0x8C */ u8 pad8C[0xA4 - 0x8C];
    /* 0xA4 */ DR_TPAGE glowMode;
} RenderSpad;

#ifdef __cplusplus
extern "C"
{
#endif

/* in this order, by address: the file lays its variables out in the order of their first declaration */
#ifdef PLATFORM_PC
/* one block: while a level loads, the stack for scanning its models is over
 * the first three */
typedef struct RenderLists
{
    u32 nearby[1100];
    LightRec models[4000]; /* 240 on the PS1: a wider view has more in it, and full detail much more */
    LightRec glows[4000];
    MATRIX mats[RENDER_MATRICES];
} RenderLists;
extern RenderLists rt_render_lists;
#define D_801BC2B8 rt_render_lists.nearby
#define D_801BD3E8 rt_render_lists.models
#define D_801BE6A8 rt_render_lists.glows
#define D_801BF968 rt_render_lists.mats
#define LAST_MODEL 3999
#else
#define LAST_MODEL 239
extern u32 D_801BC2B8[];
extern LightRec D_801BD3E8[240];
extern LightRec D_801BE6A8[240];
extern MATRIX D_801BF968[];
#endif

void func_8016CBE0(RenderFrame *f, Car *car, s32 near_);
void func_8016CD60(Car *cs);
void func_8016CDEC(void);
void *func_8016CE50(void);
void *func_8016CE5C(void);
void func_8016CE68(s32 v);
void func_8016CE78(s32 v);
s32 func_8016CE84(void);
void func_8016CE90(void);
void animClearList(void);
void animUpdateAll(void);
void animRegister(Anim *a);
void func_8016D08C(void);
void func_8016D098(void);
void animUpdateOne(Anim *a);
void animStepLoop(Anim *a);
void animStepPingPong(Anim *a);
void animStepRandom(Anim *a);
void animStepWeightedRandom(Anim *a);
void animPickPeriod(Anim *a, s32 on);
void func_8016D6BC(AnimSteps *s, u32 n);
void animControl(void *p, s32 mode);
void renderFlipFrame(void);
void func_8016D9A0(s32 a);
void func_8016DA7C(RenderFrame *f, s32 v);
void func_8016DBFC(s32 v);

#ifdef __cplusplus
}
#endif

#endif /* ENGINE_RENDER_H */
