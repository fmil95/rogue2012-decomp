#ifndef MAIN_H
#define MAIN_H

#include "game.h" /* types shared with the overlays: Car, Vec3, ... */
#include <stdlib.h>
#include <stdio.h>
#include <libgpu.h>
#include <libgs.h>
#include <libcd.h>
#include <libpress.h>
#include <libapi.h>
#include <libsnd.h>
#include <libmcrd.h>

/* SLUS_006.43: types, prototypes and external globals.
 * Engine code shared with Twisted Metal 2 takes its names and field meanings from TM2-Decomp
 * (docs/TM2_CARRYOVER.md); layouts are Rogue Trip's own, read from its code. */

/* ---- movie streaming (Sony's movie sample: DECENV and the strNext/strSync loop) ---- */

typedef struct DECENV {
    u_long *vlcbuf[2]; /* 0x00 VLC buffers, one per frame */
    s32 vlcid;         /* 0x08 the one being decoded into */
    u_short *imgbuf;   /* 0x0C */
    RECT rect[2];      /* 0x10 VRAM areas the frame goes to */
    s32 rectid;        /* 0x20 */
    RECT slice;        /* 0x24 the strip being transferred */
    s32 isdone;        /* 0x2C the whole frame is decoded */
} DECENV;

u_long *movieStrNext(DECENV *dec, u32 end);

/* ---- VRAM bitmaps: TIM images and their containers ---- */

s32 bitmapIsFree(s32 y, s32 x);
void bitmapMarkRect(s32 x, s32 y, s32 w, s32 h);
s32 bitmapAddRecord(GsIMAGE *info, s32 index, s32 flag);
void bitmapSetKeyTable(u32 *keys);
void vramPlaceTexture(GsIMAGE *info, s32 index, s32 flag);
s32 bitmapRegisterTim(u_long *tim, s32 flag, s32 index);

/* ---- coordinate systems ---- */

/* csAlloc and dbInitCsForAModel are declared in game.h */
void func_80164168(Car *cs);             /* TM2 csListAdd */
void func_80164274(Car *cs, Obj *model); /* TM2 csSetModel */

/* ---- palette (CLUT) animation ---- */

typedef struct ClutDef {
    u16 id;    /* 0x00 object id */
    u16 sub;   /* 0x02 */
    s32 type;  /* 0x04 */
    s32 x;     /* 0x08 CLUT position in VRAM */
    s32 y;     /* 0x0C */
    s32 count; /* 0x10 colours */
} ClutDef;

/* a running palette animation; Rogue Trip's buffers hold 10 colours (TM2's 256) */
typedef struct ClutAnim {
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

extern ClutAnim D_801ECB48[7]; /* running palette animations */

/* the 4 slots func_801652BC hands out */
typedef struct Slot218 {
    s32 active;
    u8 pad4[0x218 - 0x4];
} Slot218;

extern Slot218 D_801F25E0[4];

/* ---- CD file I/O ---- */

extern CdlFILE D_801F2E60;   /* the open file */
extern char D_801C3630[];    /* file name format */
void fileioWaitCdSync(void);
s32 func_8015828C(s32 sectors, void *buf, s32 mode); /* CdRead (an older build than the SDK's) */

/* ---- VRAM uploads ---- */

u16 func_8015B5E8(s32 x, s32 y); /* GetClut in TM2 */
void gpuLoadImageLine(void *p, s32 x, s32 y, s32 w);
s32 grutilsParseSpriteRects(void *source, u8 *records, u32 requested);

/* ---- hit detection ---- */

/* the global hit plane: normal, distance and what a hit reports */
typedef struct HdpPlane {
    s16 x, y, z, pad;
    s32 d;
    u8 unkC, unkD;
    u16 unkE;
} HdpPlane;

/* one hit point's result (32 bytes) */
typedef struct HdpPoint {
    s32 hit;
    s32 nx, ny, nz;
    s32 depth;
    s32 unk14;
    s16 unk18, unk1A;
    s16 unk1C, unk1E;
} HdpPoint;

/* an object's hit points, after one leading word */
typedef struct HdpPoints {
    s32 unk0;
    HdpPoint pts[1];
} HdpPoints;

extern HdpPlane D_801BC1F8;

/* ---- texture animation (layout as TM2's; the fields used so far are checked) ---- */

typedef struct Anim {
    u8 type;            /* 0x00 */
    u8 pad01[4];
    u8 trigger_frame;   /* 0x05 */
    u16 period;         /* 0x06 */
    u8 first_frame;     /* 0x08 */
    u8 last_frame;      /* 0x09 */
    u8 mode;            /* 0x0A 0 loop, 1 ping-pong, 2 random, 3 weighted random */
    u8 frames;          /* 0x0B */
    u8 frame;           /* 0x0C */
    u8 pad0D;
    u16 elapsed;        /* 0x0E */
    u8 done[2];         /* 0x10 */
    u8 manual;          /* 0x12 */
    u8 child_frame;     /* 0x13 */
    u16 min_on;         /* 0x14 */
    u16 max_on;         /* 0x16 */
    u16 min_off;        /* 0x18 */
    u16 max_off;        /* 0x1A */
    struct Anim *child; /* 0x1C */
} Anim;

/* ---- vector maths (4.12 fixed point) ---- */

void mathMulTransVecShort(MATRIX *m, SVECTOR *in, VECTOR *out);

/* ---- small wrappers (TM2 has a function of the same shape, a different callee) ---- */

void func_801652F4(void);
void func_800EFA28(void);
void func_801669CC(void);
void func_80166E54(void);
void func_801723EC(void); /* libsnd SsUtReverbOff (one of two copies) */

/* ---- timers ---- */

extern u32 D_801C2DF0; /* ticks counted by the root counter interrupt */

/* ---- CD player ---- */

typedef struct CdPlayer {
    s32 unk0;
    s32 track;    /* 0x04 */
    void **vtbl;  /* 0x08 */
} CdPlayer;

extern void *D_800F54F4[]; /* its function table */

/* ---- game settings ---- */

extern u8 D_801B2F1C[]; /* session settings */
s32 func_801F5794(void *settings); /* in the loaded overlay (MEMC.BIN has a function there) */

#endif /* MAIN_H */
