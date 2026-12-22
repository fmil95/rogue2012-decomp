#ifndef MAIN_H
#define MAIN_H

#include "game.h" /* types shared with the overlays: Car, Vec3, ... */
#include <stdlib.h>
#include <stdio.h>
#include <libetc.h>
#include <libgpu.h>
#include <libgs.h>
#include <libcd.h>
#include <libpress.h>
#include <kernel.h>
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

/* the 4 slots func_801652BC hands out */
typedef struct Slot218 {
    s32 active;
    u8 pad4[0x218 - 0x4];
} Slot218;

/* ---- hit detection ---- */

/* the global hit plane: normal, distance and what a hit reports */
typedef struct HdpPlane {
    s16 x, y, z, pad;
    s32 d;
    u8 unkC, unkD; /* unkC: 2 for a sphere */
    u16 unkE;
    s32 cx, cy, cz; /* 0x10 sphere: centre and squared radius */
    s32 r2;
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

/* ---- texture animation (layout as TM2's; the fields used so far are checked) ---- */

typedef union AnimHdr {
    u32 word;
    struct {
        u32 kind : 4; /* 3 timed frames, 9 step list */
        u32 type : 12;
        u8 unk2;
        u32 count : 7; /* frames */
        u32 unk3_7 : 1;
    } f;
} AnimHdr;

typedef struct Anim {
    AnimHdr hdr;        /* 0x00 as every level object's */
    u8 pad4;
    u8 trigger_frame;   /* 0x05 */
    u16 period;         /* 0x06 */
    u8 first_frame;     /* 0x08 */
    u8 last_frame;      /* 0x09 */
    u8 mode;            /* 0x0A 0 loop, 1 ping-pong, 2 random, 3 weighted random */
    u8 padB;
    u8 frame;           /* 0x0C */
    s8 direction;       /* 0x0D ping-pong: 1 or -1 */
    u16 elapsed;        /* 0x0E */
    u8 done[2];         /* 0x10 updated, by frame parity */
    u8 manual;          /* 0x12 */
    u8 child_frame;     /* 0x13 */
    u16 min_on;         /* 0x14 */
    u16 max_on;         /* 0x16 */
    u16 min_off;        /* 0x18 */
    u16 max_off;        /* 0x1A */
    struct Anim *child; /* 0x1C */
} Anim;

/* a step list (kind 9) */
typedef struct AnimSteps {
    AnimHdr hdr;
    u8 cur;             /* 0x04 */
    u8 child_frame;     /* 0x05 */
    u8 trigger;         /* 0x06 */
    u8 pad7;
    struct Anim *child; /* 0x08 */
} AnimSteps;

/* ---- CD player ---- */

typedef struct CdPlayer {
    s32 unk0;
    s32 track;    /* 0x04 */
    void **vtbl;  /* 0x08 */
} CdPlayer;

/* ---- game settings ---- */

typedef struct U1122D0 {
    s32 unk0;
    s32 unk4;
    s32 unk8;
    s32 unkC;
    s32 unk10;
    u8 pad14[0x24 - 0x14];
    u8 unk24[7];
    u8 pad2B;
    u8 unk2C;
    u8 unk2D[9];
    u8 unk36[8];
    u8 unk3E[8];
    u8 pad46[0x4A - 0x46];
    u8 unk4A;
    u8 unk4B;
} U1122D0;

/* one buffer of a double-buffered view */
typedef struct RenderFrame {
    void *ot;     /* 0x00 ordering table */
    void *prims;  /* 0x04 primitive buffer and its end */
    s32 unk8;
    void *end;
    DRAWENV draw; /* 0x10 */
    DISPENV disp; /* 0x6C */
} RenderFrame;

typedef struct UnkB4 {
    Player *unk0;
    s32 unk4;
    s32 unk8;
    s32 unkC;
    u8 pad10[0x1C - 0x10];
    s16 unk1C;
    s16 unk1E;
    s16 unk20;
    u8 pad22[0xAC - 0x22];
    s16 unkAC;
    u8 unkAE;
    u8 unkAF;
    u8 padB0[2];
    u8 unkB2;
    u8 unkB3;
} UnkB4;

typedef struct ViewMode {
    s32 projH;        /* 0x00 */
    s32 unk4;
    s32 geomScreen;   /* 0x08 */
    s32 unkC;
    s32 dispW, dispH; /* 0x10 */
    s32 w, h;         /* 0x18 */
    s32 x, y;         /* 0x20 */
    u8 pad28[0x60 - 0x28];
} ViewMode;

typedef struct View {
    s32 unk0;
    Car *unk4;
    Vec3 unk8;
    Vec3 unk14;
    u8 pad20[0x34-0x20];
} View;

typedef struct ViewEnv {
    RenderFrame b[2];
} ViewEnv;

typedef struct SfxSlot {
    s32 id;
    s32 unk4;
} SfxSlot;

typedef struct RtEvent {
    s32 time, value;
} RtEvent;

/* where a texture went in VRAM: its page, its place and its CLUT's */
typedef struct TexSlot {
    s32 tpage;
    s32 x, y;
    s32 clutX, clutY;
} TexSlot;

typedef struct BitmapRecord {
    u32 key;
    TexSlot slot;
} BitmapRecord;

typedef struct DebrisChunk {
    u8 pad0[0x14];
    Car *cs;
    s32 active;
    u8 pad1C[8];
} DebrisChunk;

typedef struct Cs {
    u8 pad[0xAC];
} Cs;

typedef struct DbScanRec {
    s32 a, b;
    Vec3 v;
    s32 c, d;
} DbScanRec;

typedef struct Unk5C {
    u8 pad0[0x5C];
} Unk5C;

typedef struct Unk3798 {
    u8 pad0[2];
    u8 unk2;
    u8 pad3;
    u8 unk4;
} Unk3798;

typedef struct FontSprite {
    u8 pad0[4];
    u8 r, g, b;
    u8 pad7[0x28 - 7];
} FontSprite;

typedef struct U428E4 {
    s32 unk0;
    u8 unk4;
    Vec3 pos;
    s32 unk14;
} U428E4;

/* a point to test against the nested objects */
typedef struct HdpProbe {
    s32 unk0;
    Vec3 pos;      /* 0x04 */
    AnimHdr tag;   /* 0x10 type and unk2 are what a hit reports */
    s32 shift;     /* 0x14 */
} HdpProbe;

typedef struct HdpBand {
    u32 max, min;
    void *hit;
} HdpBand;

/* objects by distance (levels of detail) */
typedef struct HdpBands {
    AnimHdr hdr;
    Vec3 pos;      /* 0x04 */
    HdpBand band[1]; /* 0x10 */
} HdpBands;

/* one of the 5 light environments */
typedef struct LightEnv {
    s32 unk0[3];
    MATRIX color;      /* 0x0C a light per column */
    MATRIX light;      /* 0x2C a direction per row */
    s32 angles[3][3];  /* 0x4C elevation, 0, azimuth */
} LightEnv;

/* a primitive: its packet follows a 12-byte head, whose second byte holds the length in words */
typedef struct SpriteSource {
    u32 kind;
    s32 unk4;
    s32 unk8;
    u8 *prims;    /* 0x0C */
    u8 pad10[2];
    u8 count;     /* 0x12 */
} SpriteSource;

typedef struct SpriteRect {
    u8 u, v, w, h;
    u16 tpage, clut;
    u32 unk8;
} SpriteRect;

typedef void (*HdpKindFn)(void);

typedef struct U74 {
    s32 unk0;
    s32 unk4;
    u8 pad8[0x74 - 0x8];
    s32 unk74;
    s32 unk78;
    s32 unk7C;
} U74;

typedef struct U6C {
    u8 pad0[0x24];
    s32 unk24;
    s32 unk28;
    s32 unk2C;
    u8 pad30[0x38 - 0x30];
    s32 unk38;
    u8 pad3C[0x40 - 0x3C];
    s32 unk40;
    u8 pad44[0x50 - 0x44];
    s32 unk50;
    u8 pad54[0x6C - 0x54];
    u8 unk6C;
} U6C;

typedef struct U33 {
    u8 pad0[4];
    s32 unk4;
    u8 pad8[0x33 - 0x8];
    u8 unk33;
} U33;

/* 88-byte records at D_801C7580 */
typedef struct Rec58 {
    u8 pad0[0x24 - 0x0];
    u16 unk24;
    u8 pad26[0x4E - 0x26];
    u8 unk4E;
    u8 pad4F[0x55 - 0x4F];
    u8 unk55;
    u8 pad56[0x58 - 0x56];
} Rec58;

typedef struct Rec14 {
    s32 unk0[5];
} Rec14;

typedef struct U18 {
    s32 unk0;
    u8 pad4[0x10 - 0x4];
    s32 unk10;
    s32 unk14;
    s16 unk18;
} U18;

typedef struct UCar8 {
    u8 pad0[8];
    Obj *unk8;
} UCar8;

typedef struct U1460 {
    u8 pad0[0x1460];
    u8 unk1460[2];
} U1460;

typedef struct U5E {
    u8 pad0[0x18];
    s32 unk18;
    u8 pad1C[0x2C - 0x1C];
    s32 unk2C;
    u8 pad30[0x5E - 0x30];
    u8 unk5E;
} U5E;

typedef struct FontState {
    u8 w, h;     /* 0x00 */
    u8 unk2;
    u8 cellW;    /* 0x03 */
    u8 r, g, b;  /* 0x04 */
    u8 v0;       /* 0x07 */
    SPRT sprite; /* 0x08 */
    u8 pad1C[0x28 - 0x1C];
} FontState;

/* an animation being played */
typedef struct AnimPlayer {
    Anim *anim;       /* 0x00 */
    u8 pad4[0x1EC - 0x4];
    s32 unk1EC;
    s32 unk1F0;
    s32 time;         /* 0x1F4 frame << 3 */
    s32 unk1F8;
    s32 unk1FC;
    u8 pad200[0x20C - 0x200];
    s32 unk20C;       /* the previous unk1F0 */
} AnimPlayer;

typedef struct Rec198 {
    u8 pad0[0x100];
    s32 unk100;
    u8 pad104[0x198 - 0x104];
} Rec198;

typedef struct U3EE {
    u8 pad0[0x98];
    Rec198 unk98[2];
    u8 pad3C8[4];
    s32 unk3CC;
    u8 pad3D0[0x3EC - 0x3D0];
    u8 unk3EC[2];
    u8 unk3EE[2];
} U3EE;

typedef struct U20 {
    u8 pad0[0x20];
    s32 unk20;
} U20;

typedef struct U2 {
    u8 pad0[2];
    u8 unk2;
    u8 pad3;
    u8 unk4;
} U2;

/* a stretch of a path: position and size */
typedef struct PathNode {
    s32 x, y, z;
    s32 w, h;
    u8 pad14[0x4C - 0x14];
    s16 unk4C;
} PathNode;

typedef struct Rec4 {
    u8 pad0[2];
    u8 unk2;
    u8 pad3;
} Rec4;

typedef struct U78 {
    u8 pad0[4];
    Rec4 *unk4;
    u8 pad8[0x78 - 0x8];
    s32 unk78;
} U78;

typedef struct Rec20 {
    u8 pad0[0x1C];
    u8 unk1C;
    u8 pad1D[3];
} Rec20;

typedef struct Rec84 {
    u8 pad0[0x14];
    s16 unk14[27];
    s16 unk4A;
    s16 unk4C;
    s8 unk4E[27];
    u8 pad69[0x84 - 0x69];
} Rec84;

typedef struct U24 {
    u8 pad0[0x24];
    s32 unk24;
} U24;

typedef struct U309 {
    u8 pad0[0x38];
    U24 *unk38;
    u8 pad3C[0x2AC - 0x3C];
    s32 unk2AC;
    s32 unk2B0;
    s32 unk2B4;
    s32 unk2B8;
    u8 pad2BC[0x2E6 - 0x2BC];
    s16 unk2E6;
    u8 pad2E8[0x309 - 0x2E8];
    u8 unk309;
} U309;

typedef struct Rec110 {
    u8 pad0[0xF8];
    s16 unkF8;
    s16 unkFA;
    s16 unkFC;
    s16 unkFE;
    u8 pad100[3];
    u8 unk103;
    u8 pad104[0x110 - 0x104];
} Rec110;

typedef struct IdPair {
    u16 id;
    u16 sub;
} IdPair;

typedef struct Rec12 {
    s32 unk0;
    s32 unk4;
    s32 unk8;
} Rec12;

/* a primitive of a sprite: length in words in the upper half of its second byte */
typedef struct SpritePrim {
    u8 pad0;
    u8 len;
    u8 pad2[0xE - 0x2];
    u16 unkE;
    u8 pad10[2];
    u16 unk12;
} SpritePrim;

typedef struct Marker {
    s32 unk0;
    Vec3 pos;
    u8 unk10;
    u8 pad11[5];
    s16 unk16;
    s32 unk18;
} Marker;

typedef struct U7D0 {
    s32 *unk0[250];
    s32 unk3E8[250];
    s32 unk7D0;
} U7D0;

typedef struct Window8 {
    s16 x, y, w, h;
    u8 unk8;
} Window8;

typedef struct Rec28 {
    Car *cs;
    Obj *obj;
    s32 unk8;
    u8 padC[0x24 - 0xC];
    s32 unk24;
} Rec28;

/* raw data of a controller port */
typedef union PadRec {
    s32 w[9];
    u8 b[36];
} PadRec;

typedef struct U46 {
    s32 unk0;
    s32 unk4;
    s32 unk8;
    u8 padC[0x14 - 0xC];
    s32 unk14;
    s32 unk18;
    u8 pad1C[0x46 - 0x1C];
    u8 unk46;
    u8 pad47[0x49 - 0x47];
    u8 unk49;
    u8 pad4A[0x5D - 0x4A];
    u8 unk5D[6];
    u8 pad63[0xE3 - 0x63];
    u8 unkE3;
    u8 unkE4;
    u8 padE5[0xE6 - 0xE5];
    s16 unkE6;
    u8 padE8;
    u8 unkE9;
    u8 unkEA;
} U46;

typedef struct Rec18 {
    s32 unk0;
    s32 unk4;
    s32 unk8;
    s32 unkC;
    s16 unk10;
    u8 pad12[0x14 - 0x12];
    s32 unk14;
} Rec18;

typedef struct Rec8 {
    s16 unk0, unk2, unk4, unk6;
} Rec8;

typedef struct VoiceSet {
    u8 pad0[8];
    s32 unk8[24];
} VoiceSet;

typedef struct CdVEntry {
    s16 delta;
    s16 index;
    void (*fn)(void *p, s32 a, s32 b, s32 c);
} CdVEntry;

typedef struct UDEC {
    u8 pad0[0x4 - 0x0];
    s32 unk4;
    u8 pad8[0xC - 0x8];
    u8 unkC[0x10];
    u8 pad1C[0x20 - 0x1C];
    s16 unk20;
    u8 pad22[0x34 - 0x22];
    Vec3 *unk34;
    u8 pad38[0x3C - 0x38];
    Car *unk3C;
    s32 unk40;
    GamePath *unk44;
    u8 pad48[0x58 - 0x48];
    s32 unk58;
    s16 unk5C;
    u8 pad5E[0x6E - 0x5E];
    u8 unk6E;
    u8 pad6F[0xAD - 0x6F];
    u8 unkAD;
    u8 padAE[0x1E4 - 0xAE];
    Vec3 unk1E4;
    u8 pad1F0[0x77C - 0x1F0];
    s32 unk77C;
    u8 pad780[0x7DC - 0x780];
    s32 score;
    u8 pad7E0[0x822 - 0x7E0];
    u8 unk822;
    u8 unk823;
    u8 unk824[5];
    u8 pad829[0x858 - 0x829];
    s32 unk858;
    u8 pad85C[0x86C - 0x85C];
    s32 unk86C;
    u8 pad870[0x874 - 0x870];
    s32 unk874;
    u8 pad878[0x88C - 0x878];
    s32 unk88C;
    u8 pad890[0x89C - 0x890];
    s32 unk89C;
    u8 pad8A0[0x8C4 - 0x8A0];
    s32 unk8C4;
    u8 pad8C8[0x8CC - 0x8C8];
    s32 unk8CC;
    u8 pad8D0[0x8EC - 0x8D0];
    s32 unk8EC;
    u8 pad8F0[0x924 - 0x8F0];
    s32 unk924;
    u8 pad928[0x931 - 0x928];
    u8 unk931;
    u8 pad932[0x934 - 0x932];
    u8 unk934;
    u8 pad935[0x941 - 0x935];
    u8 unk941;
    u8 pad942[0x954 - 0x942];
    u8 unk954;
    u8 pad955[0xDEC - 0x955];
    s32 unkDEC;
} UDEC;

typedef struct U47C {
    Rec18 unk0[24];
    Rec8 unk240[(0x370 - 0x240) / 8];
    s32 unk370[24];
    s32 unk3D0;
    u8 pad3D4[0x3DC - 0x3D4];
    s32 unk3DC[40];
    s32 unk47C;
} U47C;

typedef struct U17DC {
    u8 pad0[0x1064];
    Car *unk1064;
    u8 pad1068[0x1478 - 0x1068];
    struct {
        u8 unk0;
        u8 pad1[0xF];
    } unk1478[30];
    s32 unk1658[28][2];
    s32 unk1738;
    u8 pad173C[0x1760 - 0x173C];
    u8 unk1760;
    s32 unk1764;
    Car *unk1768;
    u8 unk176C;
    Rec12 unk1770[4];
    Car *unk17A0[4];
    u8 unk17B0[2];
    s8 unk17B2[2];
    u8 unk17B4[2];
    u8 unk17B6[2];
    Car *unk17B8[8];
    u8 pad17D8[0x17DA - 0x17D8];
    u8 unk17DA[2];
    u8 unk17DC[2];
    u8 pad17DE[0x17E8 - 0x17DE];
    Car *unk17E8[4];
    u8 pad17F8[2];
    u8 unk17FA[2];
    u8 unk17FC[2];
    u8 pad17FE[0x1820 - 0x17FE];
    Car *unk1820[4][2];
    s16 unk1840[2];
    u8 pad1844[0x1854 - 0x1844];
    Car *unk1854[6];
    s16 unk186C[6];
    u8 pad1878[0x1884 - 0x1878];
    Car *unk1884[6];
    s16 unk189C[4];
    Car *unk18A4[2];
    s16 unk18AC[2];
    u8 unk18B0[2];
    u8 unk18B2[2];
} U17DC;

typedef struct U4C {
    u8 pad0[8];
    s32 unk8;
    u8 padC[0x34 - 0xC];
    s16 unk34;
    s16 unk36;
    s16 unk38;
    s16 unk3A;
    s16 unk3C;
    u8 pad3E[0x4A - 0x3E];
    s16 unk4A;
    u8 unk4C;
} U4C;

typedef struct UPl18 {
    Player *player;
    u8 pad4[0x18 - 0x4];
    s32 unk18;
} UPl18;

typedef struct U25C {
    u8 pad0[0x254];
    s32 unk254;
    s32 unk258;
    s32 unk25C;
    s32 unk260;
} U25C;

/* a plane: normal and distance */
typedef struct Plane20 {
    u8 pad0[8];
    Vec3 n;
    s32 d;
    u8 pad18[8];
} Plane20;

typedef struct LinkWord {
    u32 unk0 : 8;
    u32 unk1 : 8;
    u32 unk2 : 8;
    u32 unk3 : 8;
} LinkWord;

typedef struct U14 {
    s32 unk0;
    s32 unk4;
    s32 unk8;
    s32 unkC;
    s32 unk10;
} U14;

typedef struct U12 {
    SVECTOR unk0;
    s16 unk8;
    s16 unkA;
    s16 unkC;
    u8 unkE;
    u8 unkF;
    u8 unk10;
    u8 unk11;
} U12;

typedef struct ObjRec18 {
    s32 unk0;
    u8 unk4;
    u8 pad5[3];
    Obj *obj;  /* 0x08 */
    Vec3 pos;  /* 0x0C */
} ObjRec18;

typedef struct Rec32 {
    s32 unk0;
    Vec3 pos;
    Obj *obj;   /* 0x10 */
    Obj *unk14;
    s32 unk18;
    s16 unk1C;
    s16 unk1E;
} Rec32;

/* the head of a primitive's packet, in a sprite */
typedef struct PrimHead {
    u32 unk0 : 12;
    u32 len : 4; /* in words */
    u32 unk2 : 12;
    u32 order : 3;
    u32 unk3_7 : 1;
} PrimHead;

typedef struct U1C {
    u8 pad0[8];
    s32 unk8;
    s32 unkC;
    u8 pad10[3];
    u8 count;     /* 0x13 */
    s32 unk14;
    s32 unk18[1];
} U1C;

typedef struct U14B {
    u8 unk0;
    u8 unk1;
    s16 unk2;
    u8 pad4[0x14 - 4];
    s32 unk14;
} U14B;

typedef struct PathDir {
    u8 pad0[0x10];
    s32 dist;
    u8 pad14[4];
    s16 yaw;
    s16 pitch;
} PathDir;

typedef struct Rec4B {
    s16 unk0;
    u8 unk2;
    u8 pad3;
} Rec4B;

/* something that follows a path */
typedef struct UDEC2 {
    u8 pad0[0x30];
    s32 unk30;
    u8 pad34[4];
    Car *car;       /* 0x38 */
    u8 pad3C[4];
    GamePath *path; /* 0x40 */
    u8 pad44[0x58 - 0x44];
    s16 unk58;
    s16 unk5A;
} UDEC2;

typedef struct U3F4 {
    s32 unk0[0xE8];
    Player *players[2]; /* 0x3A0 */
    u8 pad3A8[0x3F4 - 0x3A8];
    u8 unk3F4[2];
} U3F4;

typedef struct U3D {
    u8 pad0[0x3D];
    s8 slot;
} U3D;

typedef struct UNear {
    s32 unk0;
    Vec3 pos;
    s32 dist;  /* 0x10 */
    s32 unk14;
    s16 id;    /* 0x18 */
} UNear;

typedef struct U5C {
    u8 pad0[0x14];
    Car *cs;
    u8 pad18[4];
    s32 unk1C;
    s32 unk20;
    s32 unk24;
    s32 unk28;
    u8 pad2C[0x48 - 0x2C];
    s16 unk48;
    u8 pad4A[4];
    s16 unk4E;
    u8 pad50[0x5C - 0x50];
    s16 unk5C;
} U5C;

typedef struct U15C {
    u8 pad0[0x88];
    u8 unk88;
    u8 pad89[0x13C - 0x89];
    Car *cs;
    u8 pad140[0x158 - 0x140];
    U3D *unk158;
} U15C;

typedef struct Rec4C {
    u8 unk0;
    u8 pad1[3];
} Rec4C;

/* ==== end of types ==== */

#ifdef __cplusplus
extern "C" {
#endif

/* externals and prototypes, by the file that first needed them */

/* ---- movie streaming (Sony's movie sample: DECENV and the strNext/strSync loop) ---- */

u_long *movieStrNext(DECENV *dec, u32 end);

/* ---- VRAM bitmaps: TIM images and their containers ---- */

s32 bitmapIsFree(s32 y, s32 x);
void bitmapMarkRect(s32 x, s32 y, s32 w, s32 h);
s32 bitmapAddRecord(GsIMAGE *info, s32 index, s32 flag);
void bitmapSetKeyTable(u32 *keys);
s32 vramPlaceTexture(GsIMAGE *info, s32 col, s32 row);
BitmapRecord *bitmapFindRecord(u32 key);
s32 bitmapRegisterTim(u_long *tim, s32 flag, s32 index);

/* ---- coordinate systems ---- */

/* csAlloc and dbInitCsForAModel are declared in game.h */
void func_80164168(Car *cs);             /* TM2 csListAdd */
void func_80164274(Car *cs, Obj *model); /* TM2 csSetModel */

/* ---- palette (CLUT) animation ---- */

extern ClutAnim D_801ECB48[7]; /* running palette animations */
extern Slot218 D_801F25E0[4];

/* ---- CD file I/O ---- */

extern CdlFILE D_801F2E60;   /* the open file */
extern char D_801C3630[];    /* file name format */
void fileioWaitCdSync(void);
s32 func_8015828C(s32 sectors, void *buf, s32 mode); /* CdRead (an older build than the SDK's) */

/* ---- VRAM uploads ---- */

u16 func_8015B5E8(s32 x, s32 y); /* GetClut in TM2 */
void gpuLoadImageLine(void *p, s32 x, s32 y, s32 w);

/* ---- hit detection ---- */

extern HdpPlane D_801BC1F8;

/* ---- vector maths (4.12 fixed point) ---- */

void mathMulTransVecShort(MATRIX *m, SVECTOR *in, VECTOR *out);

/* ---- small wrappers (TM2 has a function of the same shape, a different callee) ---- */

void func_801652F4(void);
void func_800EFA28(void);
s32 fileioOpenFile(char *name, s32 *size);
s32 func_80166E54(void);
void func_801723EC(void); /* libsnd SsUtReverbOff (one of two copies) */

/* ---- timers ---- */

extern u32 D_801C2DF0; /* ticks counted by the root counter interrupt */

/* ---- CD player ---- */

extern void *D_800F54F4[]; /* its function table */

/* ---- game settings ---- */

extern u8 D_801B2F1C[]; /* session settings */
s32 func_801F5794(void *settings); /* in the loaded overlay (MEMC.BIN has a function there) */

/* ---- game_mode.c ---- */
extern s32 D_80198DCC[], D_801AE61C[], D_801AFE1C[], D_801B161C[];
extern Rec4C D_801CB990[];
extern s32 D_801CC590[18][2];
extern char D_801B2E1C[], D_801C3394[], D_801C339C[], D_801C33A4[];
extern s32 D_80184D7C[];
extern s32 D_801ACE1C[];
extern Rec14 D_801B2EF4[];
extern s32 D_801CC620[][2];
void func_80132060(void);
void rtClearScheduledEvents(void);
void renderSelectFrame(s32 second);
void renderSelectFrame1(s32 second);
void func_80133058(void);
void renderSyncView1Frame(void);
extern RenderFrame D_801CBB78[2], D_801CBC78[2];
extern RtEvent D_801CBB58[4];
extern Unk5C D_801B2E3C[];
void func_8016D08C(void);
void func_8017942C(void);
void func_8016BE08(s32);
void func_80133658(void);
void func_801338D4(s32 right, s32 unused);
void screenLostALife(void);
s32 rtUpdateScheduledEvents(void);

/* ---- game_c.c ---- */
s32 func_8013B6F8(u8 c);
s32 func_8013B770(u16 raw);
s32 func_8013C568(s32 unused, Vec3 *pos);
extern Rec12 D_801E24E0[200], D_801E2E40[200];
extern s32 D_801C3854, D_801C3858;
extern s16 D_801E37A0[200];
void func_8014F1BC(void *unused, FocusTarget *p);
extern u16 D_801B3A44[][2];
void func_80140444(UnkB4 *p);
void func_8014002C(UnkB4 *p);
void func_80144EC0(Player *p);
void func_800FE458(Player *p, s32 on);
u8 func_80124A30(Game *g, s32 id, s32 *out);
extern ObjRec18 D_8018462C[];
s32 func_8013A06C(void);
extern s32 D_801B432C[15];
extern s32 D_801B4364[15];
extern Rec28 D_801E3F78[16];
extern char D_801CBA80[], D_801CBAF0[], D_801C3360[], D_801C3368[];
void func_80144150(Player *p);
void func_8014EAA8(U17DC *p, s32 v);
void func_8017DB4C(void);
s32 func_8016BDA8(s32 i);
extern u8 D_801B3966;
extern s32 D_801B48D0[];
void func_8013B6AC(void);
s32 func_8013B6D4(void);
s32 func_801426A0(Camera *p);
s32 func_801426D0(Camera *p);
s32 func_80142700(Camera *p);
void func_801428E4(U428E4 *p, Vec3 *v);
extern UnkB4 D_801B454C[5];
s32 func_801F57BC(void *settings, s32);
s32 func_8013B690(Camera *);

/* ---- engine_a.c ---- */
extern Car D_801F2480, D_801F2530;
void *memcpy(void *to, void *from, int size);
void exit(...) __attribute__((noreturn));
extern u8 D_801BC150[]; /* the identity matrix */
extern s32 D_801F2E50[4];
extern char D_800F51B4[];
void func_80166F14(u_char, u_char *);
void func_80166F3C(u_char, u_char *);
void func_80166F64(void);
void func_80158454(void (*fn)(void));
void func_80158468(s32 v);
extern s32 D_801F3758[4], D_801F3768[4][3], D_801F3798[4][3];
s16 func_80171500(Rec18 *p, SoundReq req);
void func_80171790(U47C *p);
s32 func_801716DC(U47C *p, s32 i);
void func_8017173C(U47C *p, s16 i);
s32 func_80166D24(...);
extern s32 D_801C38BC[2], D_801C38C4[2], D_801C38CC[2];
extern HdpKindFn D_801C2438[];
extern Vec3 D_801F3748;
s32 func_801718D8(void *p, s16 v);
void func_80171658(U47C *p);
void func_801685F8(s32 v);
extern PadRec D_801BC218[2];
extern HdpKindFn D_801F3108[16];
extern U47C *D_801C34E8;
void func_8016FDC4(void *p, Vec3 *v);
s32 func_8016FEA4(Vec3 *a, Vec3 *b);
void func_801718EC(U47C *p, s16 i);
void func_8017240C(void);
s32 func_80177D5C(s32 list, s32 a, s32 *b);
extern s32 D_801BC170[];
extern FontState D_801BC180[];
extern u8 D_801BC204[];
extern u8 D_801C38B4[];
extern s32 D_801F3298[];
extern u8 D_801F3338[2][0xF0];
extern void (*D_801EC9CC)(void);
extern s32 (*D_801EC9E4)(U46 *p);
extern u32 D_801BC2B8[], D_801BF968[];
void func_8016C7A4(void);
s32 func_8016CBA8(U46 *p);
void func_80167434(s32 font, u8 c);
s32 grutilsParse2DSprite(SpriteSource *source, SpriteRect *rec, s32 requested);
void clutAnimInit(void);
void clutAnimStartSweep(s32 id, s32 sub, s32 rate);
void clutAnimStepCycle(ClutAnim *a);
void mathBoundVector(VECTOR *v);
void dbscanPush(s32 a, s32 b, Vec3 *v, s32 c, s32 d);
s32 dbscanPop(DbScanRec *out);
void debrisClear(void);
void func_80164EA0(void);
void debrisDraw(s32 a, s32 b);
void func_8016679C(void);
s32 func_801668E0(s32 unused, s32 i);
s32 func_80166B20(char *name, s32 *size);
s32 fileioSeek(s32 fd, s32 off, s32 whence);
s32 fileioSeekToFile(char *name);
s32 fileioReadFileAsync(s32 fd, void *buf, s32 size);
s32 fileioAsyncReadCompleted(void);
void fileioInit(s32 a, s32 b);
char *fileioFormatName(char *buf, char *name);
void func_80166E34(void);
s32 fontPrintCenteredXY(s32 font, s32 x, s32 y, char *text);
void fontSetColor(s32 i, s32 r, s32 g, s32 b);
void fontPrintXY(s32 font, s32 x, s32 y, char *text);
s32 func_80167620(s32 font, s32 x, s32 y, char *text, s32 e);
u16 Load4BitClut(u_long *clut, s32 x, s32 y);
void hdpSetPlane(s16 *normal, s32 d, u8 unkD, u16 unkE);
void hdpTestPlane(Car *car, s32 *pos, HdpPoints *hp);
void func_8016A390(void *p);
void func_8016A630(void);
s32 func_8016C0A4(s32 i, s32 j);
void func_8016C0CC(s32 i, s32 j, s32 v);
void animClearList(void);
void animRegister(Anim *a);
void animStepLoop(Anim *a);
void renderFlipFrame(void);
void func_8016F064(void);
void mathMulVec(MATRIX *m, VECTOR *in, VECTOR *out);
void mathMulTransVec(MATRIX *m, VECTOR *in, VECTOR *out);
void mathMulVec2(MATRIX *m, VECTOR *in, VECTOR *out);
void mathNormalizeVec(VECTOR *in, VECTOR *out);
void memCopyWords(s32 *dst, s32 *src, s32 n);
void func_801719F8(void);
s32 timerGetFrameTicks(void);
extern ClutDef D_801ECA18[15];
ClutAnim *clutAnimFreeSlot(void);
void gpuStoreImageLine(void *p, s32 x, s32 y, s32 w);
s32 fontStringWidth(s32 font, char *text);
s32 fontPrint(s32 font, char *text);
s32 func_80167698(s32 font, char *text, s32);
extern DebrisChunk D_801F2360[8];
void csSetDrawEnable(Car *cs, s32 on);
void func_80165438(s32 a, Slot218 *s, s32 b);
extern Cs D_801ECD60[128];
void csReset(Car *cs);
extern char D_800F50A0[], D_800F50D4[], D_800F5370[];
extern Anim *D_801F35B8[100];
extern s32 D_801F3208[4][9];
extern u8 *D_801F2E40[4];
extern HdpKindFn D_801F3188[16];
extern GsIMAGE D_801CC6F0;
extern FontSprite D_801BC188[];
void func_8016F088(s32);
s32 func_80166E90(void);
extern char D_801C3628[8];
void timIntoVRAM2(u_long *tim);
void animPickPeriod(Anim *a, s32 on);
void animControl(void *p, s32 mode);
extern LightEnv D_801F37C8[5];
void grutilsUvBounds(u8 *uv, u16 *x0, u16 *y0, u16 *x1, u16 *y1);
s32 fileioReadFile(s32 fd, void *buf, s32 size);
u32 bitmapParseContainer2(u32 *data);
static inline s32 animStepsAtTrigger(AnimSteps *s);
void animStepPingPong(Anim *a);
void animStepRandom(Anim *a);
void animStepWeightedRandom(Anim *a);
void animUpdateOne(Anim *a);
void animUpdateAll(void);
void lightSetEnvDirection(s32 env, s32 l, s16 az, s16 el);
s32 grutilsParseSpriteRects(SpriteSource *source, SpriteRect *rec, s32 requested);

/* ---- view.c ---- */
extern s32 D_801C3910[2];
void func_8017935C(Vec3 *pos, s32 i);
void func_801794E4(Vec3 *pos, s32 i);
void viewSetBgColor(s32 r, s32 g, s32 b);
void viewGetCentre(s32 i, s32 *x, s32 *y);
s32 viewGetProjH(s32 i);
void viewGetDisplaySize(s32 *w, s32 *h);
void memCopyWords2(s32 *dst, s32 *src, s32 n);
extern ViewMode D_801C2E34[];
extern Car *D_801C38F8[2];
extern View D_801F5090[];
extern ViewEnv *D_801C3900[2];
extern s32 D_801C30D4[3];
extern char D_800F5438[];
void viewLoadMode(s32 mode);
void viewCreate(ViewEnv *env, s32 mode, s32 i);

/* ---- cd_audio.c ---- */
extern s16 D_801C36C0;
extern CdlLOC D_801C3714;
void cdAudioReadyCallback(u8 intr, u8 *result);
void func_8017D234(void);
void func_8017D4BC(void);
extern void *D_800F5484[];
CdPlayer *cdPlayerBaseCtor(CdPlayer *p);
void cdAudioRestart(s32);
s32 func_8017CD30(s32 mode, u_char *result);
void cdAudioVSyncPoll(void);

/* ---- game_a.c ---- */
s32 func_80125094(Vec3 *a, Vec3 *b);
s32 func_801250C8(Vec3 *a, Vec3 *b);
s32 func_8012340C(Game *g, s32 id);
Player *func_801244FC(Game *g, s32 i);
Vec3 *func_80123488(Vec3 (*tab)[8], s32 i, s32 j);
s32 func_8011BC6C(Vec3 *pos, Vec3 *vel, s32 size, s32 kind, s32 e, s32 f);
void func_80164F34(Obj *o, Vec3 *pos, SVECTOR *rot, s32 a, s32 b);
void func_8013CAE0(s32 a, s32 id, Vec3 *pos);
void func_8011D5A0(Vec3 *pos, s32, s32, s32, s32, s32, s32, s32, s32, s32);
void func_800FF4C8(GamePath *path, s16 i, void *out, s32 v);
void func_800FECB4(GamePath *path, Vec3 *pos, s16 i, void *out);
void func_80144FF8(UDEC *p, s16 v);
s32 func_80147B88(UDEC *p);
s32 func_80100C5C(Rec20 *p);
s32 func_80100C88(SVECTOR *p);
void func_800FF004(U78 *p);
s16 func_800FF040(GamePath *path, s16 a, s16 b);
void func_801011E4(s32 *p, s32 i, s32 v, s32 d);
void func_8013FD30(Player *p, s32 a, s32 b, s32 c);
s32 func_801003CC(UDEC2 *p, s32 a, s32 b, s32 c);
void func_8011A308(Rec32 *r, Obj *o, void *b);
void func_8012BFD0(Weapons *w);
void func_8012BCB0(Weapons *w, s8 n);
void func_8012B084(Weapons *w, s32 i);
void func_8012B094(Weapons *w, s32 v);
void func_801446AC(Player *p, s32 v);
void func_80112368(Player *p);
void func_80153E34(U17DC *p, Player *pl, s32 on, s32 v);
u8 func_8016B6DC(s32 button, s32 v);
s32 func_8012DB48(s32 v);
void func_8012DA78(s32 i);
s32 func_8012EAEC(UCar8 *p);
void func_8011B994(U3D *p);
s32 func_8012A0B8(U7D0 *p, s32 a, s32 *b, s32 c);
RenderFrame *func_80133034(void);
RenderFrame *func_80132ED4(void);
s32 func_80124A94(Game *g, s32 id, s32 *out);
void func_8016B4CC(Rec12 *p, s32 n, s32 *last);
extern U2 *D_801C3C78[][2];
extern Obj *D_801C3BE8[][2];
extern Rec12 D_80180B3C[20], D_80180C2C[20], D_80183200[20], D_801832F0[20];
extern s32 D_801C32A8, D_801C32AC, D_801C3790, D_801C3794;
void func_80112388(void);
void func_800F90BC(UDEC *p, U20 *q);
extern Obj *D_801C3D08[][2];
extern s32 D_801C3F98[][2];
extern U14 D_801C3FA8;
extern U12 D_80180D1C;
extern Rec32 D_80180D30[];
extern Rec12 D_801823F0[], D_80182AF8[];
extern s32 D_801C3788, D_801C378C;
extern u8 D_8018456C[][18];
void func_801339B8(s32 a, s32 b, s32 c);
void func_801072E0(Player *p, void *b);
void func_801057B8(Player *p, void *b);
void func_80103CE4(Player *p, void *b);
s32 func_80133040(void);
void func_80125518(SVECTOR *v, s16 x, s16 y, s16 z);
void func_8011A430(Rec32 *r, Obj *o, Vec3 *pos, s16 c, u16 d, s32 e);
void func_8016B574(Rec12 *p, s32 i, s32 *head);
void func_8016B504(Rec12 *p, s32 i, s32 *head);
void func_8012EEA0(Player *p);
void func_80121E70(Game *g, Player *p, s32 v);
s32 func_800FF2B0(GamePath *path, Vec3 *pos, s32 i);
void func_8014936C(Player *p);
void func_80140BBC(Camera *cam, GamePath *path);
void func_8012BD20(Weapons *w, s32 i, s32 n);
u32 func_80178A70(void);
extern Rec110 D_801C7030[5];
extern IdPair D_801833E0[];
extern Rec12 D_801834D8[];
extern U2 *D_801C3918[][2];
s32 func_800FF594(GamePath *path, Vec3 *pos);
void func_801122A0(U1122D0 *p);
void func_80112308(U1122D0 *p);
void func_80112338(U1122D0 *p);
void func_80125050(Vec3 *from, Vec3 *to, Vec3 *out);
void func_801253C8(Vec3 *dst, Vec3 *src);
void func_801254DC(Vec3 *v, s32 x, s32 y, s32 z);
void func_80129AAC(Marker *m);
extern Rec58 D_801C7580[];
s32 func_800FED80(void *p, s32 v);
void func_800F7E84(UDEC *p);
void func_800FF868(UDEC *p);
void func_801122D0(U1122D0 *p);
void func_801143B0(void);
void func_8011A1D4(void);
void func_8011B918(u8 v, s32 i);
void func_8011FE2C(void);
void func_801251C0(void *a, void *b);
void func_8012538C(void *a, void *b);
void func_8012A120(s32 **tab, s32 i, s32 *p, s32 v);
void func_80125420(VECTOR *out, void *a);
void func_80125214(VECTOR *in, void *b);
void func_80125130(VECTOR *in, VECTOR *out);
void func_801253F4(void *b, VECTOR *in);
extern Unk3798 *D_801C3798[2];
void func_800F7EA8(UDEC *p);
void func_8011ADE4(void);
s32 func_80100CBC(UDEC *p);

/* ---- engine_sfx.c ---- */
void func_8017DDC8(void);
void func_8017DD9C(s32 i);
void func_80171998(U47C *p, s32 v);
s32 func_8017D580(s32 id);
extern SfxSlot D_801C310C[24];

/* ---- vram.c ---- */
void bitmapSetupStorage(void);
s32 bitmapIsFreeXY(s32 x, s32 y);
void bitmapMarkUsed(s32 y, s32 x);
s32 bitmapParseContainer(u32 *data, s32 flag);
void *func_8016CE50(void);
void *func_80132F8C(void);
void *func_80132F98(void);
s32 vramUploadClut(s32 w, s32 h, u_long *img, s32 col, s32 row);

/* ---- timer.c ---- */
extern s32 D_801F5088;
extern s16 D_801C2DD8;
extern s16 D_801C2DDA;
extern u32 D_801C2DDC;
extern u32 D_801C2DE0;
u32 timerGetFrameUsec(void);
void func_80178A8C(void);
s32 timerTicsToFrameRate(s32 tics);
void func_80178CB0(void);
extern u32 D_801F508C;
extern u32 D_801C2DE4, D_801C2DE8;
u32 GetCurTics(void);

/* ---- engine_c.c ---- */
extern s16 D_801F4AD8;
void func_801798E0(s32 *p, s32 v);
void func_80179B68(AnimPlayer *a, s32 b, s32 c, s32 d);
void func_80179C1C(AnimPlayer *a, s32 b, s32 c, s32 d);
void func_8017A54C(void);
void func_80179F30(AnimPlayer *a, s32);
void func_8017A458(AnimPlayer *a, u8);
void func_801799C0(AnimPlayer *a, s32);
void func_80179BC0(AnimPlayer *a, s32);
void func_80179904(s32 *p);

/* ---- movie.c ---- */

void movieStrKickCd(CdlLOC *loc);
extern char D_800F3830[];
s32 func_80166D2C(u32 buf, char *name);
extern DECENV D_801CB960;
void func_8012E380(void);
void movieBuffersInit(DECENV *dec, s32 id, s32 x, s32 y, s32 x2, s32 y2, s32 x3, s32 y3);
void movieStrInit(CdlLOC *loc, void (*callback)());
s32 movieStrNextVlc(DECENV *dec, u32 end);
void movieStrSync(DECENV *dec, s32 mode);
void movieStrCallback(void);
s32 moviePlay(char *name, s32 (*func)(s32, u32, s32), u8 loop, u8 rgb24, u32 end, s32 x, s32 y, s32 x2, s32 y2, s32 x3, s32 y3, DISPENV *disp, u8 *id);

/* ---- game_main.c ---- */
void func_80178810(void);
void func_801F57E4(void *settings); /* in the loaded overlay */
void func_8016B614(void);
void func_80132FA4(void);
void func_801F59F8(void); /* in the loaded overlay */
extern u8 D_801B399C[];
extern u_long *D_801B3A14[12];
void func_801670B4(s32 font);
void func_80178AB0(void);
extern s32 D_801C3908[2];
extern s32 D_801B38E4[4], D_801B393C[4], D_801B38F4[18];
extern char D_800F3D30[], D_800F3D40[];
void func_8012D130(void);
void func_8013B5A4(s32 v);
void func_8013B478(s32 a, s32 b);
s32 func_801F725C(void *settings, Game *g, s32 v); /* in the loaded overlay */
void func_801369BC(u32 buf, char *name);
void func_80167104(s32 font);
void func_80124B80(Game *g, s32 v);
extern char D_801CC6B0[], D_801CC6D0[], D_801C3484[], D_801C348C[], D_801C3494[], D_801C3498[];
void func_8013BDCC(s32 a, s32 b, s32 c);
extern s32 D_801C3848[2];
extern u8 D_801B3960[];
extern u8 D_801B3967;
extern u8 D_801B399D;
extern u8 D_801B399E;
void func_80138368(void);
s32 func_8013A9CC(void);
extern s32 D_801B379C[];
extern u8 D_801B3964;
char *func_80136C10(void);
extern char D_800F3BF4[], D_800F3C18[], D_800F3C40[];
void timIntoVRAM(u_long *tim);
u32 shellTextureInit(u32 *data);

/* ---- link_packet.c ---- */
extern s32 D_801C32E8;
extern s32 D_8018461C[4];
void func_8012D78C(void);
extern u8 D_8018459C[];
void func_8012D1AC(void *, s32);

/* ---- engine_interp.c ---- */
s32 func_80176CBC(s32 a, s32 b, s32 t);
s32 func_80176CF0(s32, s32, s32, s32);

/* ---- other ---- */

extern u_long StCdIntrFlag; /* libcd */

/* ---- engine_b.c ---- */
s32 hdpIsPtInSphere(s32 *p, s32 r, s32 *c);
void hdpPush(void *hit, Vec3 *pos, u32 type, u8 unk2, s32 shift);
void hdpTestSphereBands(HdpBands *node, HdpProbe *pr);

ClutDef *clutAnimFindDef(s32 id, s32 sub);

/* engine_hdp.cpp, engine_anim.cpp, engine_math.cpp: set-up of the hand-written hdp walkers */
void hdpInitKindTable(HdpKindFn *table);
void hdpInitKindTable2(HdpKindFn *table);
void hdpInitKindTable3(HdpKindFn *table);
void hdpKind0(void); void hdpKind1(void); void hdpKind2(void); void hdpKind3(void);
void hdpKind4(void); void hdpKind5(void); void hdpKind6(void); void hdpKind7(void);
void hdpKind8(void); void hdpKind9(void); void hdpKind10(void); void hdpKind11(void);
void hdpKind12(void); void hdpKind13(void); void hdpKind14(void); void hdpKind15(void);
void hdp2Kind0(void); void hdp2Kind1(void); void hdp2Kind2(void); void hdp2Kind3(void);
void hdp2Kind4(void); void hdp2Kind5(void); void hdp2Kind6(void); void hdp2Kind7(void);
void hdp2Kind8(void); void hdp2Kind9(void); void hdp2Kind10(void); void hdp2Kind11(void);
void hdp2Kind12(void); void hdp2Kind13(void); void hdp2Kind14(void); void hdp2Kind15(void);
void hdp3Kind0(void); void hdp3Kind1(void); void hdp3Kind2(void); void hdp3Kind3(void);
void hdp3Kind4(void); void hdp3Kind5(void); void hdp3Kind6(void); void hdp3Kind7(void);
void hdp3Kind8(void); void hdp3Kind9(void); void hdp3Kind10(void); void hdp3Kind11(void);
void hdp3Kind12(void); void hdp3Kind13(void); void hdp3Kind14(void); void hdp3Kind15(void);
void func_80147724(Player *car);
void func_80147764(Player *car, s32 frames);
void screenDisplayImage(s32 right, u_long *tim, s32 x, s32 y);

#ifdef __cplusplus
}
#endif

#endif /* MAIN_H */
