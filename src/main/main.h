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
#include <libspu.h>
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
    s32 count;  /* 0x04 */
    s32 unk8;
    s32 unkC;
    Vec3 vel[8]; /* 0x10 */
    Vec3 pos[8]; /* 0x70 */
    s16 unkD0;
    s16 unkD2;
    s16 unkD4;
    u8 padD6[2];
    struct {
        s32 unk0;
        Vec3 pos;
        s32 unk10;
    } unkD8[16];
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
    s32 unk14;
    u32 unk18;
    u32 unk1C;
    u32 unk20;
    u8 unk24[7];
    u8 unk2B;
    u8 unk2C;
    u8 unk2D[9];
    u8 unk36[8];
    u8 unk3E[8];
    u8 unk46;
    u8 unk47;
    u8 unk48;
    u8 unk49;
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
    Car *unk4;
    Player *unk8;
    Car *unkC;
    Vec3 unk10;
    s16 unk1C;
    s16 unk1E;
    s16 unk20;
    u8 pad22[0xA4 - 0x22];
    s16 unkA4;
    s16 unkA6;
    s16 unkA8;
    u8 padAA[0xAC - 0xAA];
    s16 unkAC;
    u8 unkAE;
    u8 unkAF;
    u8 unkB0;
    u8 unkB1;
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
    s16 unk28;
    s16 unk2A;
    s16 unk2C;
    u8 pad2E[0x60 - 0x2E];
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

/* a node of the level's tree, by the kind in its header */
typedef struct DbNode {
    AnimHdr hdr;
    union {
        struct { u8 pad[0x14]; void *child[1]; } parts;                   /* 1 */
        struct { u8 pad[0x14]; struct { void *child; s32 pad[2]; } of[1]; } levels; /* 2 */
        struct { u8 pad[0x1C]; void *child[1]; } frames;                  /* 3, an Anim */
        struct { Vec3 at; void *child[1]; } moved;                        /* 4 */
        struct { MATRIX mat; void *child[1]; } turned;                    /* 5 */
        struct { u8 pad[8]; void *child[1]; } group;                      /* 9, 15 */
        struct { void *child[2]; } pair;                                  /* 11 */
        struct { s32 shift; void *child[1]; } scaled;                     /* 12 */
        struct { u8 pad[0x4C]; Vec3 at; } light;                          /* 13 */
        void *child;                                                      /* 14 */
    } u;
} DbNode;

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
    u8 pad7[0x8 - 0x7];
    s16 unk8;
    s16 unkA;
    s16 unkC;
    s16 unkE;
    s16 unk10;
    s16 unk12;
    s16 unk14;
    s16 unk16;
    u8 pad18[0x28 - 0x18];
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
    u16 depth;    /* 0x10 fixed place in the ordering table, or 0 */
    u8 count;     /* 0x12 */
} SpriteSource;

typedef struct SpriteRect {
    u8 u, v, w, h;
    u16 tpage, clut;
    u8 r, g, b, pad;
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

/* a sprite of a smoke, fire, spark... (88 bytes) */
typedef struct Rec58 {
    Vec3 pos;
    union {
        s16 vel[3];
        struct {
            struct Car *car; /* flag 0x100: at a point of this car */
            s8 at[4];
        } on;
    } u;
    u32 unk14;
    s32 unk18;
    s16 unk1C;
    s16 unk1E;
    s16 unk20;
    u8 pad22[0x24 - 0x22];
    u16 unk24;
    u16 unk26;
    u16 unk28;
    u8 pad2A[0x2C - 0x2A];
    s32 unk2C;
    s32 floor;
    u32 unk34;
    u16 unk38;
    u16 unk3A;
    u16 unk3C;
    s16 unk3E;
    s16 unk40;
    s16 unk42;
    u16 unk44;
    u8 unk46;
    u8 unk47;
    u8 unk48;
    u8 unk49;
    u8 unk4A;
    u8 unk4B;
    u8 unk4C;
    u8 unk4D;
    u8 unk4E;
    u8 unk4F;
    u8 unk50;
    s8 unk51;
    u8 unk52;
    u8 unk53;
    u8 unk54;
    s8 unk55;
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

typedef struct U5E {
    u8 pad0[0x14 - 0x0];
    void *unk14;
    s32 unk18;
    u8 pad1C[0x24 - 0x1C];
    s32 unk24;
    u8 pad28[0x2C - 0x28];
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
    u8 unk1C[4];
    u_long unk20;
    u8 pad24[0x28 - 0x24];
} FontState;

/* where func_80167698 adds a string: the ordering table entry and the next free primitive */
typedef struct TextPrims {
    u_long *ot;
    s32 unk4;
    u8 *prim;
} TextPrims;

/* an animation being played */
typedef struct AnimPlayer {
    Anim *anim;       /* 0x00 */
    s32 unk4;
    s32 unk8;
    u8 padC[0x1EC - 0xC];
    s32 unk1EC;
    s32 unk1F0;
    s32 time;         /* 0x1F4 frame << 3 */
    s32 unk1F8;
    s32 unk1FC;
    s32 unk200;
    s32 unk204;
    u8 pad208[0x20C - 0x208];
    s32 unk20C;       /* the previous unk1F0 */
} AnimPlayer;
/* the figure a camera moves comes right behind it */
#define CAMERA_ANIM(c) ((AnimPlayer *)((c) + 1))
#define CAMERA_SMOKE(kind)                                       \
    func_80124CF4(&at, &c->unk320->pos, 127, 127, 127);          \
    func_8013CDD4((U298 *)D_801C34F4, &at);                      \
    func_8011BC6C(&at, 0, 30, (kind), 0, 0)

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
    s16 exits[28];  /* 0x14 the point of this node that leads to node i */
    s16 unk4C;
    s8 via[28];     /* 0x4E the node it goes through, or -1 */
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

typedef struct ObjHead { u8 pad0[2]; u8 unk2; u8 pad3[0xC - 3]; s32 *prims; u8 pad10[2]; u8 unk12; u8 pad13[0x24 - 0x13]; } ObjHead;
typedef struct ObjNode { u8 pad0[3]; u8 unk3; u8 unk4; u8 pad5[0x18 - 5]; s32 *unk18; } ObjNode;

typedef struct Rec110 {
    s32 words[0x34];
    ObjHead head;  /* 0xD0 */
    ObjNode *unkF4;
    s16 unkF8;
    u16 unkFA;
    u16 unkFC;
    u16 unkFE;
    u8 unk100;
    u8 unk101;
    u8 unk102;
    u8 unk103;
    Vec3 pos;      /* 0x104 */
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
    s8 unk11;
    s8 unk12;
    s8 unk13;
    u8 pad14[0x16 - 0x14];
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
    struct Particle *unk8;
    Vec3 vel;
    SVECTOR rot;
    s16 unk20;
    u8 unk22;
    u8 unk23;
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
    u8 pad1C[0x28 - 0x1C];
    u8 *unk28;
    u8 *unk2C;
    u8 pad30[0x34 - 0x30];
    u8 unk34;
    u8 unk35;
    u8 unk36;
    u8 pad37[0x45 - 0x37];
    u8 unk45;
    u8 unk46;
    u8 pad47[0x49 - 0x47];
    u8 unk49;
    u8 pad4A[0x57 - 0x4A];
    u8 unk57[6];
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
    s16 unk12;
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

/* the way to a point of a path */
typedef struct PathStep {
    Vec3 ofs;
    s32 dist; /* 0x0C */
    s32 unk10;
    s16 yaw, pitch; /* 0x14 */
} PathStep;

typedef struct UDEC {
    u8 pad0[0x4 - 0x0];
    s32 unk4;
    s32 unk8;
    PathStep step; /* 0x0C */
    u16 unk24;
    u8 pad26[0x28 - 0x26];
    s32 unk28;
    s32 unk2C;
    s32 unk30;
    Vec3 *unk34;
    Vec3 *unk38;
    Car *unk3C;
    s32 unk40;
    GamePath *unk44;
    u8 pad48[0x4C - 0x48];
    s32 unk4C;
    u8 pad50[0x58 - 0x50];
    s32 unk58;
    s16 unk5C;
    s16 unk5E;
    s16 unk60;
    s16 unk62;
    s16 unk64;
    s16 unk66;
    u8 unk68;
    u8 unk69;
    u8 unk6A;
    u8 unk6B;
    u8 pad6C[0x6D - 0x6C];
    u8 unk6D;
    u8 unk6E;
    u8 unk6F;
    u8 unk70;
    u8 unk71;
    u8 pad72[0x73 - 0x72];
    u8 unk73;
    u8 unk74;
    u8 unk75;
    u8 pad76[0x78 - 0x76];
    s32 unk78;
    u8 pad7C[0x7D - 0x7C];
    u8 unk7D;
    u8 pad7E[0x7F - 0x7E];
    u8 unk7F;
    u8 pad80[0x81 - 0x80];
    u8 unk81;
    u8 pad82[0x83 - 0x82];
    u8 unk83;
    u8 unk84;
    u8 unk85;
    u8 unk86;
    u8 unk87;
    u8 pad88[0x8B - 0x88];
    u8 unk8B;
    u8 unk8C;
    u8 unk8D;
    u8 pad8E[0x90 - 0x8E];
    u8 unk90;
    u8 unk91;
    u8 pad92[0x95 - 0x92];
    u8 unk95;
    u8 pad96[0x97 - 0x96];
    u8 unk97;
    u8 unk98;
    u8 unk99;
    u8 pad9A[0xA1 - 0x9A];
    u8 unkA1;
    u8 padA2[0xA5 - 0xA2];
    u8 unkA5;
    u8 padA6[0xA9 - 0xA6];
    u8 unkA9;
    u8 unkAA;
    u8 unkAB;
    u8 unkAC;
    u8 unkAD;
    u8 unkAE;
    u8 unkAF;
    u8 padB0[0xB2 - 0xB0];
    s8 unkB2;
    s8 unkB3;
    u8 padB4[0xB8 - 0xB4];
    u8 unkB8;
    u8 padB9[0xBA - 0xB9];
    u8 unkBA;
    u8 padBB[0xC8 - 0xBB];
    s32 unkC8;
    s32 unkCC;
    s32 unkD0;
    u8 padD4[0xE0 - 0xD4];
    s32 unkE0;
    s32 unkE4;
    u8 padE8[0xEC - 0xE8];
    s32 unkEC;
    u8 padF0[0xF4 - 0xF0];
    s32 unkF4;
    u8 padF8[0x10C - 0xF8];
    s32 unk10C;
    s32 unk110;
    u8 pad114[0x15C - 0x114];
    s16 unk15C;
    s16 unk15E;
    s16 unk160;
    u8 pad162[0x16C - 0x162];
    s16 unk16C;
    u8 pad16E[0x17A - 0x16E];
    s16 unk17A;
    u16 unk17C;
    u8 pad17E[0x188 - 0x17E];
    u16 unk188;
    u8 pad18A[0x19E - 0x18A];
    u8 unk19E;
    u8 pad19F[0x1A2 - 0x19F];
    u8 unk1A2;
    u8 pad1A3[0x1A4 - 0x1A3];
    MATRIX unk1A4;
    u8 pad1C4[0x1E4 - 0x1C4];
    Vec3 unk1E4;
    s32 unk1F0;
    s32 unk1F4;
    s32 unk1F8;
    u8 pad1FC[0x20C - 0x1FC];
    s32 unk20C;
    u8 pad210[0x21C - 0x210];
    s32 unk21C;
    u8 pad220[0x234 - 0x220];
    s32 unk234;
    u8 pad238[0x244 - 0x238];
    s32 unk244;
    s32 unk248;
    s32 unk24C;
    u8 pad250[0x25C - 0x250];
    s32 unk25C;
    u8 pad260[0x264 - 0x260];
    Weapons weapons;
    u8 pad2C4[0x506 - 0x2C4];
    s16 unk506;
    s16 unk508;
    u8 pad50A[0x533 - 0x50A];
    s8 unk533;
    u8 pad534[0x537 - 0x534];
    u8 unk537;
    u8 unk538;
    u8 pad539[0x57A - 0x539];
    u16 unk57A;
    u8 pad57C[0x6C4 - 0x57C];
    u16 unk6C4;
    u8 pad6C6[0x72C - 0x6C6];
    Vec3 unk72C;
    Car *unk738;
    Car *unk73C;
    u8 pad740[0x750 - 0x740];
    s32 unk750;
    u8 pad754[0x75C - 0x754];
    s32 unk75C;
    s32 unk760;
    s32 unk764;
    s32 unk768;
    s32 unk76C;
    s32 unk770;
    s32 unk774;
    s32 unk778;
    s32 unk77C;
    s32 unk780;
    s32 unk784;
    s32 unk788;
    s32 unk78C;
    s32 unk790;
    s32 unk794;
    s32 unk798;
    s32 unk79C;
    s32 unk7A0;
    s32 unk7A4;
    u8 pad7A8[0x7AC - 0x7A8];
    s32 unk7AC;
    s32 unk7B0;
    u8 pad7B4[0x7B8 - 0x7B4];
    s32 unk7B8;
    u8 pad7BC[0x7C0 - 0x7BC];
    s32 unk7C0;
    s32 unk7C4;
    s32 unk7C8;
    u8 pad7CC[0x7D0 - 0x7CC];
    s32 unk7D0;
    s32 unk7D4;
    u8 pad7D8[0x7DC - 0x7D8];
    s32 score;
    u8 pad7E0[0x808 - 0x7E0];
    s32 unk808;
    u8 pad80C[0x81C - 0x80C];
    s16 unk81C;
    u8 pad81E[0x820 - 0x81E];
    u8 unk820;
    u8 unk821;
    u8 unk822;
    u8 unk823;
    u8 unk824[5];
    u8 unk829;
    u8 unk82A;
    u8 unk82B;
    u8 unk82C;
    u8 unk82D;
    u8 pad82E[0x830 - 0x82E];
    s16 unk830;
    s16 unk832;
    u16 unk834;
    u8 pad836[0x844 - 0x836];
    Vec3 unk844;
    Player *unk850;
    Player *unk854;
    s32 unk858;
    s32 unk85C;
    s32 unk860;
    u8 pad864[0x868 - 0x864];
    s32 unk868;
    s32 unk86C;
    s32 unk870;
    s32 unk874;
    s32 unk878;
    s32 unk87C;
    s32 unk880;
    s32 unk884;
    s32 unk888;
    s32 unk88C;
    u8 pad890[0x894 - 0x890];
    s32 unk894;
    u8 pad898[0x89C - 0x898];
    s32 unk89C;
    u8 pad8A0[0x8A8 - 0x8A0];
    s32 unk8A8;
    s32 unk8AC;
    s32 unk8B0;
    s32 unk8B4;
    s32 unk8B8;
    s32 unk8BC;
    s32 unk8C0;
    s32 unk8C4;
    s32 unk8C8;
    s32 unk8CC;
    s32 unk8D0;
    u8 pad8D4[0x8D8 - 0x8D4];
    s32 unk8D8;
    s32 unk8DC;
    s32 unk8E0;
    s32 unk8E4;
    s32 unk8E8;
    s32 unk8EC;
    s32 unk8F0;
    s32 unk8F4;
    s32 unk8F8;
    s32 unk8FC;
    s32 unk900;
    s32 unk904;
    s32 unk908;
    s32 unk90C;
    s32 unk910;
    s32 unk914;
    s32 unk918;
    s32 unk91C;
    s32 unk920;
    s32 unk924;
    s32 unk928;
    s32 unk92C;
    u8 unk930;
    u8 unk931;
    u8 unk932;
    u8 unk933;
    u8 unk934;
    u8 pad935[0x936 - 0x935];
    u8 unk936;
    u8 unk937;
    u8 unk938;
    u8 unk939;
    u8 unk93A;
    s8 unk93B;
    u8 unk93C;
    u8 pad93D[0x93F - 0x93D];
    u8 unk93F;
    u8 unk940;
    u8 unk941;
    u8 unk942;
    u8 unk943;
    u8 unk944;
    u8 unk945;
    u8 unk946;
    u8 unk947;
    u8 unk948;
    u8 unk949;
    u8 unk94A;
    u8 unk94B;
    u8 unk94C;
    u8 unk94D;
    u8 unk94E;
    u8 unk94F;
    u8 unk950;
    u8 unk951;
    u8 unk952;
    u8 unk953;
    u8 unk954;
    u8 unk955;
    u8 unk956;
    u8 pad957[0xDEC - 0x957];
    s32 unkDEC;
} UDEC;

typedef struct U47C {
    Rec18 unk0[24];
    Rec8 unk240[24];
    VagAtr vag;           /* 0x300 */
    ProgAtr prog;         /* 0x320 */
    u8 pad330[0x370 - 0x330];
    s32 unk370[24];
    s32 unk3D0;
    s32 unk3D4;
    s32 unk3D8;
    s32 unk3DC[40];
    s32 unk47C;
} U47C;

typedef struct U17DC {
    u8 pad0[0x10];
    FocusTarget slots[40]; /* what was fired or dropped */
    u8 pad1050[0x1064 - 0x1050];
    Car *unk1064;
    u8 pad1068[0x106C - 0x1068];
    Player *unk106C;
    s32 unk1070;
    u8 pad1074[0x1098 - 0x1074];
    s16 unk1098;
    s16 unk109A;
    u8 pad109C[0x10AA - 0x109C];
    s16 unk10AA;
    u8 pad10AC[0x10B8 - 0x10AC];
    Rec12 unk10B8[40];
    Rec12 unk1298[40];
    struct {
        u8 unk0;
        u8 pad1;
        s16 unk2;
        Vec3 pos;
    } unk1478[30];
    s32 unk1658[16][2];
    s32 unk16D8[24];
    s32 unk1738;
    Car *unk173C;
    s32 unk1740;
    s32 unk1744;
    u8 pad1748[0x174C - 0x1748];
    s32 unk174C;
    s32 unk1750;
    s32 unk1754;
    s32 unk1758;
    s32 unk175C;
    u8 unk1760;
    s32 unk1764;
    Car *unk1768;
    u8 unk176C;
    Rec12 unk1770[2];
    Vec3 unk1788[2];
    Car *unk17A0[2];
    s32 unk17A8[2];
    s8 unk17B0[2];
    s8 unk17B2[2];
    u8 unk17B4[2];
    u8 unk17B6[2];
    Car *unk17B8[2];
    Player *unk17C0[2];
    s32 unk17C8[2];
    u8 unk17D0[2];
    u8 unk17D2[2];
    u8 unk17D4[2];
    u8 unk17D6[2];
    u8 unk17D8[2];
    s8 unk17DA[2];
    u8 unk17DC[2];
    u8 pad17DE[2];
    Car *unk17E0[2];
    Car *unk17E8[2];
    s16 unk17F0[2];
    u8 unk17F4[2];
    u8 unk17F6[2];
    u8 unk17F8[2];
    u8 unk17FA[2];
    u8 unk17FC[2];
    u8 pad17FE[0x1800 - 0x17FE];
    Vec3 unk1800[2];
    Car *unk1818[2];
    Car *unk1820[3][2];
    Car *unk1838[2];
    s16 unk1840[2];
    s16 unk1844[3][2];
    u8 unk1850[2];
    u8 pad1852[0x1854 - 0x1852];
    Car *unk1854[2];
    s32 unk185C[2];
    s32 unk1864[2];
    s16 unk186C[2];
    u8 unk1870[2];
    u8 unk1872[2];
    SVECTOR unk1874[2];
    Car *unk1884[2];
    s32 unk188C[2];
    s32 unk1894[2];
    s16 unk189C[2];
    u8 unk18A0[2];
    u8 pad18A2[0x18A4 - 0x18A2];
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

/* a shape still to be tested against a point */
typedef struct HdpEntry {
    void *hit;
    Vec3 pos;
    u16 unk10 : 4;
    u16 type : 12;
    u8 unk12;
    u8 pad13;
    s32 shift;
} HdpEntry;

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

typedef struct AnimClip {
    u8 frames;
    u8 length; /* in quarter frames */
    u8 pad2[2];
    MATRIX m[1]; /* one for each part of each frame */
} AnimClip;
typedef struct U1C {
    u8 pad0[8];
    s32 unk8;
    s32 unkC;
    u8 parts;     /* 0x10 */
    u8 pad11;
    u8 clip;      /* 0x12 the one playing, 0xFF for none */
    u8 count;     /* 0x13 */
    s32 unk14;
    union {
        s32 unk18[1];  /* offsets until the file is loaded */
        AnimClip *clips[1];
    };
} U1C;

typedef struct U14B {
    u8 unk0; /* it hit something */
    u8 unk1;
    u16 unk2; /* model id of what it hit */
    s32 unk4;
    Vec3 normal; /* 0x08 */
    s32 unk14;
    u8 pad18[0x20 - 0x18];
} U14B;

typedef struct PathDir {
    u8 pad0[0x10];
    s32 dist;
    u8 pad14[4];
    s16 yaw;
    s16 pitch;
} PathDir;

/* the step to a point: what func_801250FC gives */
typedef struct PathTurn {
    s32 dist;
    s32 unk4;
    s16 yaw;
    s16 pitch;
} PathTurn;

typedef struct Rec4B {
    s16 unk0;
    u8 unk2;
    u8 pad3;
} Rec4B;

/* something that follows a path */
typedef struct UDEC2 {
    s32 unk0;
    s32 unk4;
    PathStep step;  /* 0x08 */
    u8 pad20[0x24 - 0x20];
    Vec3 ofs;       /* 0x24 */
    s32 unk30;
    GamePathPt *unk34;
    Car *car;       /* 0x38 */
    s32 unk3C;
    GamePath *path; /* 0x40 */
    s32 unk44;
    s32 unk48;
    s32 unk4C;
    s32 unk50;
    s32 unk54;
    s16 unk58;
    s16 unk5A;
    s16 unk5C;
    u16 unk5E;
    s16 unk60;
    u16 unk62;
    u8 unk64;
    u8 unk65;
    u8 unk66;
    u8 unk67;
    u8 pad68[0x69 - 0x68];
    u8 unk69;
    u8 pad6A[0x6B - 0x6A];
    u8 unk6B;
    u8 unk6C;
    u8 unk6D;
    u8 unk6E;
    u8 unk6F;
    u8 unk70;
    u8 unk71;
} UDEC2;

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
    u8 pad0[0x78];
    u8 unk78;
    u8 unk79;
    u8 pad7A[0x88 - 0x7A];
    u8 unk88;
    u8 pad89[0xB0 - 0x89];
    s16 unkB0;
    u8 padB2[0x13C - 0xB2];
    Car *cs;
    u8 pad140[0x158 - 0x140];
    Particle *unk158;
    Player *unk15C;
} U15C;

typedef union Rec4C {
    u8 unk0;
    s32 word;
} Rec4C;

typedef struct ObjGroup { u8 pad0[0x18]; Obj *child[1]; } ObjGroup;

typedef struct Tex8 {
    u8 u, v;
    u16 tpage, clut;
    u8 half, shift;
} Tex8;

typedef struct TwoCars {
    struct SpriteObj *cs[2];
    u8 unk8, unk9, unkA, unkB;
} TwoCars;

typedef struct Pair32 {
    TwoCars c[2];
    s32 unk18;
    u16 unk1C, unk1E;
} Pair32;

typedef struct SfxDef {
    s32 unk0;
    s16 unk4;
    s16 unk6;
    s32 unk8;
    s32 unkC;
    s32 unk10;
} SfxDef;

typedef struct Cycle {
    s32 cur;
    s32 max;
} Cycle;

typedef struct U298 {
    s32 bank[0x99];
    s32 unk264;
    u8 pad268[0x298 - 0x268];
    Cycle unk298;
} U298;

typedef struct ObjPos {
    AnimHdr hdr;
    Vec3 pos;
} ObjPos;

typedef struct U320 {
    u8 pad0[0x30];
    Vec3 *unk30;
    u8 pad34[0x3C - 0x34];
    Car *unk3C;
    u8 pad40[0x74 - 0x40];
    s32 unk74[(0x320 - 0x74) / 4];
    Car *unk320;
} U320;

typedef struct SioRegs {
    u8 pad0[0xA];
    s16 unkA;
} SioRegs;

typedef struct InterpVal {
    u8 pad0[0x14];
    s32 unk14;
    s32 unk18;
} InterpVal;

typedef struct Interp {
    u8 pad0[2];
    u8 active;
    u8 pad3;
    InterpVal v;
} Interp;

typedef struct InterpState {
    InterpVal *p;
    s32 unk4;
    s32 unk8;
    s32 unkC;
    s32 unk10;
    s16 unk14;
    s16 pad16;
    s32 unk18;
} InterpState;

typedef struct Spray {
    s32 unk0;
    s32 unk4;
    s32 unk8;
    s32 unkC;
    SVECTOR unk10[2];
    SVECTOR unk20[2];
    SVECTOR unk30;
    SVECTOR unk38;
} Spray;

typedef struct U25A {
    Vec3 *unk0;
    s32 unk4;
    MATRIX *unk8;
    Spray unkC[9];
    s16 unk24C[3];
    u8 pad252[2];
    s32 unk254;
    u16 unk258;
    s16 unk25A;
    s16 unk25C;
    s8 unk25E;
    s8 unk25F;
    s8 unk260;
    s8 unk261;
    s8 unk262;
    u8 unk263;
    s8 unk264;
    u8 unk265;
    u8 unk266;
    u8 unk267;  /* sprite id */
    u8 unk268;
    u8 unk269;
    u8 unk26A;
    u8 unk26B;  /* kind */
} U25A;

/* a step count of a trail's ring, brought back into it */
#define TRAIL_WRAP(p, d) ((d) < 0 ? (s16)((d) + ((p)->unk268 + 1)) : (d))
#define TRAIL_SPRITE(out, p, dist) { \
    s32 n = (p)->unk261; \
    s32 id = (p)->unk267; \
    s8 a = (p)->unk25E; \
    s8 b = (p)->unk260; \
    s16 d = dist; \
    Rec12 *r = d < 0 ? &((Rec12 *)D_801834D8)[id + ((s16)(d + (((p)->unk268 + 1) << (p)->unk261)) >> n)] \
        : &((Rec12 *)D_801834D8)[id + (d >> n)]; \
    out = r; \
}
#define TRAIL_DRAG(p, v) \
    (v)->vx -= (v)->vx >> (p)->unk269; \
    (v)->vy -= (v)->vy >> (p)->unk269; \
    (v)->vz -= (v)->vz >> (p)->unk269


typedef struct Rec4H {
    u16 unk0;
    u16 unk2;
} Rec4H;

typedef struct U214 {
    u8 pad0[0x1D0];
    Cycle unk1D0[8];
    u8 pad210[4];
    s32 unk214;
} U214;

typedef struct SfxDue {
    s32 id;
    Vec3 pos;
    s32 unk10;
    s32 unk14;
    u16 flags;
} SfxDue;

typedef struct U484 {
    u8 pad0[0x3D4 - 0x0];
    s32 unk3D4;
    s32 unk3D8;
    u8 pad3DC[0x480 - 0x3DC];
    s32 unk480;
    s32 unk484;
    s32 unk488;
} U484;

typedef struct PlaneTri {
    MATRIX mat;
} PlaneTri;

typedef struct PlaneSet {
    u8 count;
    u8 unk1;
    u16 size;
    PlaneTri tri[1];
} PlaneSet;

typedef struct HdpSplit {
    u8 pad0[3];
    u8 count;
    void *unk4;
    void *unk8;
    PlaneSet sets[1];
} HdpSplit;

typedef struct HdpWork {
    HdpSplit *node;
    Vec3 pos;
    s32 unk10;
    s32 shift;
} HdpWork;

typedef struct PlaneBox {
    s32 unk0;
    u8 count;
    u8 pad5[0x6 - 0x5];
    u8 unk6;
    u8 pad7[0x8 - 0x7];
    void *unk8;
    s32 unkC;
    MATRIX mat[2];
} PlaneBox;

typedef struct U210 {
    u8 pad0[0x210];
    s32 unk210;
    u8 pad214[0x7C4 - 0x214];
    s32 unk7C4;
    u8 pad7C8[0x820 - 0x7C8];
    u8 unk820;
} U210;

typedef struct ClutSrc {
    struct { u32 kind : 4; u32 type : 12; u32 unk2 : 8; u32 unk3 : 8; } hdr;
    s32 unk4;
    s32 unk8;
    POLY_FT3 *prim;
} ClutSrc;

typedef struct Trail {
    u8 pad0[0xC];
    struct { Vec3 pos; u8 padC[0x34]; } rec[9];
    u8 pad24C[0x254 - 0x24C];
    s32 unk254;
    u8 pad258[0x25E - 0x258];
    s8 unk25E;
    s8 unk25F;
    u8 pad260;
    u8 unk261;
    u8 pad262[0x268 - 0x262];
    u8 unk268;
} Trail;

typedef struct Spark {
    Vec3 pos;
    u8 padC[0x18 - 0xC];
    s32 size;
    u8 pad1C[4];
    s16 unk20;
    u8 pad22[2];
    u16 unk24;
    u8 pad26[2];
    s16 unk28;
    u8 pad2A[6];
    s32 floor;
    u8 pad34[0x46 - 0x34];
    u8 unk46;
    u8 unk47;
    u8 pad48[7];
    u8 unk4F;
    u8 pad50[4];
    u8 unk54;
} Spark;

typedef struct U2A8 {
    u8 pad0[0x2A8];
    Cycle unk2A8;
} U2A8;

typedef struct CdTrack {
    s32 unk0;
    s32 track;
} CdTrack;

typedef struct Icon {
    SPRT sprt[2][2];
    DR_MODE mode[2][2];
} Icon;

typedef struct U4E {
    Vec3 unk0;
    Vec3 unkC;
    u8 pad18[0x4E - 0x18];
    u8 unk4E;
    u8 unk4F;
} U4E;

#define MIN(a, b) ((a) < (b) ? (a) : (b))
#define MAX(a, b) ((a) > (b) ? (a) : (b))

#ifdef __cplusplus
/* one of the few classes with virtual functions: the pointer to them comes after its two words */
typedef struct Manager {
    s32 unk0;
    s32 unk4;

    virtual void off();
    virtual void play(s32 track);
    virtual void stop(s32 how);
    virtual void resume(s32 how);
} Manager;
extern Manager *D_801C34F8;
#endif

typedef struct Heli {
    u8 pad0[0x78];
    u8 unk78;
    u8 pad79[0x15C - 0x79];
    Player *unk15C;
} Heli;

typedef struct HitOut {
    s8 unk0;
    s8 kind;
    s16 id;
    s32 depth;
} HitOut;

typedef struct TexStrip {
    u8 pad0[3];
    u8 unk3;
    u8 unk4;
} TexStrip;

typedef struct ObjRef {
    u8 pad0[0x10];
    ObjNode *unk10;
    ObjHead *unk14;
} ObjRef;

typedef struct Scroll {
    RECT rc;
    s32 speed;
    s16 unkC;
    s16 unkE;
} Scroll;

typedef struct UVoice {
    u8 pad0[0x304];
    u8 unk304;
    u8 unk305;
    u8 unk306;
    u8 unk307;
    u8 pad308[0x330 - 0x308];
    SpuVoiceAttr attr;
} UVoice;

/* the strips of a kind of car, for each of the two players */
typedef struct StripSet {
    TexStrip *strips[4][2];
} StripSet;

/* a primitive as the model files have it: how long it is comes first */
typedef struct ModelPrim { u32 unk0 : 12; u32 len : 4; u32 unk2 : 16; } ModelPrim;

/* what the hit tests share in the scratchpad */
typedef struct HdpSpad {
    s32 unk0;
    s32 unk4;
    HitOut *hit;
    u8 padC[0x10 - 0xC];
    union {
        s32 word;
        s16 half[2];
    } unk10;
    s32 unk14;
    void *unk18;
    View *view;
    Car *unk20;
    u8 pad24[0x44 - 0x24];
    s32 unk44;
    Vec3 pos;
    u8 pad54[0x3B4 - 0x54];
    Vec3 unk3B4;
    s32 unk3C0;
    u8 pad3C4[0x3C7 - 0x3C4];
    u8 unk3C7;
    u32 mode;
} HdpSpad;
/* what the polygon drawing keeps in the scratchpad */
typedef struct DrawSpad {
    u8 pad0[0x60];
    DR_MODE plain; /* the frame's own texture window */
    DR_MODE unk6C;
} DrawSpad;
#define DRAW_SPAD ((DrawSpad *)0x1F800000)
#define HDP_SPAD ((HdpSpad *)0x1F800000)

#define FROM_BCD(b) (((b) & 15) + ((b) >> 4) * 10)
#define TO_BCD(n) (((n) / 10 << 4) | ((n) % 10))

/* how far a point is in front of a plane (its normal in 4.12, its distance in pad) */
#define PLANE_DIST(p, v) ((((p).vx * (v)->vx + (p).vy * (v)->vy + (p).vz * (v)->vz) >> 12) + (p).pad)

typedef struct Flyer {
    u8 pad0[0x14];
    s32 unk14;
    s32 unk18;
    s16 unk1C;
    s16 unk1E;
    s16 unk20;
    u8 pad22[0x30 - 0x22];
    s32 unk30;
    u8 pad34[4];
    Car *car;
    u8 pad3C[4];
    GamePath *path;
    u8 pad44[0x5E - 0x44];
    s16 unk5E;
    u8 pad60[0x67 - 0x60];
    u8 unk67;
    u8 pad68[0x78 - 0x68];
    MATRIX unk78;
    MATRIX unk98;
    u8 padB8[0x23C - 0xB8];
    Vec3 unk23C;
    VECTOR unk248;
    u8 pad258[0x260 - 0x258];
    SVECTOR unk260;
    u8 pad268[0x274 - 0x268];
    s32 unk274;
    s32 unk278;
    s32 unk27C;
    s32 unk280;
    s32 unk284;
    s32 unk288;
    u8 pad28C[0x294 - 0x28C];
    s32 unk294;
    s32 unk298;
    s32 unk29C;
    s32 unk2A0;
    u8 pad2A4[0x2BC - 0x2A4];
    s32 unk2BC;
    s32 unk2C0;
    s32 unk2C4;
    u8 pad2C8[0x2D4 - 0x2C8];
    s32 unk2D4;
    s32 unk2D8;
    s32 unk2DC;
    u8 pad2E0[0x2EE - 0x2E0];
    s16 unk2EE;
    s16 unk2F0;
    s16 unk2F2;
    s16 unk2F4;
    s16 unk2F6;
    s16 unk2F8;
    u8 pad2FA[2];
    s16 unk2FC;
    u8 pad2FE[2];
    u8 unk300;
    u8 unk301;
    u8 unk302;
    u8 unk303;
    u8 unk304;
    u8 unk305;
    u8 unk306;
    u8 unk307;
    u8 pad308[0x309 - 0x308];
    u8 unk309;
    u8 pad30A[0x310 - 0x30A];
    u8 unk310;
    u8 pad311[0x312 - 0x311];
    u8 unk312;
    u8 pad313[0x315 - 0x313];
    u8 unk315;
    u8 pad316[0x320 - 0x316];
} Flyer;


typedef struct SpriteObj {
    u16 unk0;
    u8 unk2;
    u8 unk3;
    SVECTOR *verts;
    s32 unk8;
    u8 *prims;
    u8 pad10[2];
    u8 count;
} SpriteObj;

typedef struct SpinUv {
    s16 dx, dy, dz;
    u8 pad6[2];
    s16 unk8;
    u8 padA[2];
    SVECTOR *unkC;
    SVECTOR *unk10;
    s32 *unk14;
    s16 unk18;
    u8 pad1A[2];
    s32 unk1C;
    u8 unk20;
    u8 pad21[3];
} SpinUv;

typedef struct SoundBank {
    s32 unk0;
    s32 unk4;
    s32 unk8[31];
    s32 unk84;
    s32 unk88;
    U18 unk8C[14];
    s32 unk214;
    Cycle unk218[3];
    s32 unk230[3];
    Cycle unk23C[3];
    s32 unk254;
    s32 unk258;
    s32 unk25C;
    s32 unk260;
    s32 unk264;
    s32 unk268[2];
    s32 unk270[2];
    s32 unk278[2];
    s32 unk280[2];
    Cycle unk288[5];
    s32 unk2B0[3];
} SoundBank;

typedef struct LightRec {
    s32 unk0;
    u16 len;
    u8 unk6;
    u8 unk7;
    Vec3 unk8;
} LightRec;

typedef struct LightList {
    s32 unk0;
    s32 count;
    u8 pad8[0xD8 - 8];
    struct { s32 unk0; Vec3 dir; s32 unk10; } ent[16];
} LightList;

typedef struct Zap {
    s32 unk0;
    Vec3 pos;
    u8 pad10[6];
    s16 unk16;
    Player *unk18;
} Zap;

/* a light value: edited as a word, handed on as a halfword */
typedef union LightVal {
    s32 word;
    s16 half;
} LightVal;

typedef struct LightCfg {
    LightVal back[3];
    LightVal dir[3][3];
    LightVal color[3][3];
} LightCfg;

typedef struct LightFile {
    LightCfg a;
    s32 bg[3];
    Vec3 pos;
    Vec3 rot;
    u8 pad78[0x178 - 0x78];
    LightCfg b;
    Vec3 pos2;
    Vec3 rot2;
    LightCfg c;
} LightFile;

typedef struct Decoy {
    u8 pad0[0x88];
    u8 unk88;
    u8 pad89[0xB0 - 0x89];
    s16 unkB0;
    u8 padB2[0x158 - 0xB2];
    Particle *unk158;
} Decoy;

typedef struct HdpHits {
    s32 unk0;
    HdpPoint pts[12];
} HdpHits;

typedef struct WeaponStat {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    s16 unk6;
    u8 unk8;
} WeaponStat;


typedef struct TexModel {
    u8 unk0;
    u8 pad1[0x3 - 0x1];
    u8 unk3;
    s32 unk4;
    s32 unk8;
    u8 *prims;
    u8 pad10[2];
    u8 count;
} TexModel;

typedef struct TexPage {
    u8 u1, v1;
    u16 page : 5;
    u16 rest : 11;
} TexPage;

typedef struct TexWin {
    u32 mask : 10;
    u32 x : 5;
    u32 y : 5;
    u32 code : 12;
} TexWin;

typedef struct ObjShape {
    u8 kind;
    u8 pad1[15];
    s32 size10;
    u8 pad14[12];
    s32 size20;
} ObjShape;

typedef struct Codes {
    s32 code0;
    s32 code1;
    s32 code2;
    s32 code3;
    u8 pad10[59];
    u8 tutorial;
} Codes;

typedef struct Slot {
    u8 pad[22];
    s16 unk16;
    s8 *unk18;
} Slot;

/* the head-up display of both views, at Game +0x6220. Primitives are doubled: [view][buffer] */
/* one axis of two pushes put together: opposite ones cancel, else the longer wins */
#define JOIN_PUSH(to, with) { \
    if ((to) * (with) < 0) { \
        (to) = ((to) + (with)) >> 1; \
    } else if ((to) < 0) { \
        if ((with) < (to)) { \
            (to) = (with); \
        } \
    } else if ((to) < (with)) { \
        (to) = (with); \
    } \
}

typedef struct Hud {
    s32 mode[2];
    struct {
        s32 unk0;             /* from here on an HdpPoints */
        HdpPoint pts[12];
        u8 pad184[0x190 - 0x184];
        s32 unk190;
        u8 unk194;
    } unk8[2];
    Vec3 unk338[2];
    Vec3 unk350[2];
    Vec3 unk368[2];
    SVECTOR unk380[2];
    Car *unk390[2];
    Car *unk398[2];
    Player *players[2];     /* 0x3A0 */
    s32 unk3A8;
    s32 unk3AC[2];
    s32 unk3B4[2];
    s32 unk3BC[2];
    s32 unk3C4[2];
    s32 unk3CC;
    s32 unk3D0[2];
    s32 unk3D8[2];
    s32 unk3E0[2];
    s16 unk3E8[2];
    u8 unk3EC[2];
    u8 unk3EE[2];
    u8 unk3F0[2];
    u8 unk3F2[2];
    u8 unk3F4[2];
    s16 buf;                /* 0x3F6 the buffer being drawn */
    POLY_F4 frame[2][2];
    TILE unk458[48][2][2];
    LINE_F2 cross[2][2][2]; /* 0x1058 */
    Icon unk10D8[7];
    s32 unk1458;
    s32 unk145C;
    u8 unk1460[2];
    u8 pad1462[0x1464 - 0x1462];
    Icon unk1464;
    POLY_F4 bar[16][2][2]; /* the target's health */
    Player *unk1AE4;
    SPRT unk1AE8[12][2];
    DR_MODE unk1CC8[12][2];
    u8 barOn[2];
    s8 barTime[2];
    u8 pad1DEC[0x1DEC - 0x1DEC];
    Icon unk1DEC[4];
    DR_MODE unk1FEC[2][2][2];
    Icon unk204C[2];
    SPRT unk214C[20][2][2]; /* weapon icons */
    DR_MODE unk278C[20][2][2];
    Icon unk2B4C;
    SPRT unk2BCC[20][2][2]; /* the same, larger */
    DR_MODE unk320C[20][2][2];
    SPRT unk35CC[9][2][2][2]; /* ammunition: two digits each */
    DR_MODE unk3B6C[9][2][2];
    SpriteRect unk3D1C[10];
    SPRT unk3D94[9][2][2][2];
    DR_MODE unk4334[9][2][2];
    SpriteRect unk44E4[10];
    POLY_F4 health[16][2][2]; /* 0x455C */
    POLY_F4 turbo[2][2];
    SPRT unk4BBC[2][2][2];
    DR_MODE unk4C5C[2][2];
    POLY_F4 unk4C8C[2][2];
    Icon unk4CEC;           /* the cursor */
    u8 blink[2];            /* 0x4D6C */
    s8 blinkCount[2];
    u8 healthBlink[2];
    s8 healthBlinkCount[2];
    SPRT unk4D74[10][2][2];
    DR_MODE unk5094[10][2][2];
    Icon unk5274[2];
    Icon unk5374;
    Icon unk53F4;
    POLY_F4 divider[2][2];  /* 0x5474 */
    POLY_F3 arrow[2][2];
} Hud;

typedef struct GameSub {
    u8 pad[316];
    s32 unk13C;
} GameSub;

typedef struct Bank {
    u8 pad[632];
    s32 busy[4];
} Bank;

typedef struct Quad {
    s32 v[4];
} Quad;

typedef struct VEntry {
    u16 delta;
    s16 pad;
    void (*fn)(void *, s32);
} VEntry;

/* what the options and cheats screens set */
typedef struct CarOptions {
    u8 unk0;
    u8 music; /* volumes */
    u8 sfx;
    u8 lock;
    u8 unk4[4];
    u8 pad[2]; /* controller layout of each player */
    u8 unkA[2];
    u8 unlocked[5];
} CarOptions;

typedef struct MenuList {
    s32 v[4];
} MenuList;

typedef struct CarModels {
    s32 v[17];
} CarModels;

typedef struct Node {
    u16 type;
    u8 unk2;
    u8 count;
    u8 car;
    u8 pad5[7];
    struct Node *kids[3];
    struct Node *parts[3];
} Node;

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
struct PrimCtx;
struct WorldPrim;
struct ModelRec;
struct RenderFrame;
void func_800EFA28(struct PrimCtx *ctx, struct WorldPrim *prim);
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
extern Car *D_801CC590[18][2];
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
extern DRAWENV D_801B2E3C[];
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
void func_8014EAA8(U17DC *u, FocusTarget *t);
void func_8017DB4C(void);
s32 func_8016BDA8(s32 i);
/* what a match keeps between levels: D_801B3960 */
typedef struct MatchState {
    u8 lives[4];
    u8 level;
    u8 unk5;
    u8 unk6;           /* players */
    u8 linked;         /* 0 no link cable, 1 master, 2 slave */
    u8 unk8;
    u8 unk9;
    u8 unkA;
    u8 unkB;
    u8 unkC;
    u8 unkD;
    u8 unkE;
    s8 unkF;
    u8 unk10[4];
    u8 pad14[8];
    struct { u16 unk0, unk2, unk4, unk6; } vs[4];
    u8 unk3C[3];
    u8 unk3F;          /* the locked cars */
    u8 unk40[8];
    u8 unk48[4];
} MatchState;
extern MatchState D_801B3960;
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
s32 func_8013B690(void);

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
s16 func_80171500(Rec18 *p, SoundReq req, s16 pri);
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
s32 func_8016FDC4(Vec3 *a, Vec3 *b);
s32 func_8016FEA4(Vec3 *a, Vec3 *b);
void func_801718EC(U47C *p, s16 i);
void func_8017240C(void);
void func_80177D5C(s32 list, s32 a, s32 *b);
extern s32 D_801BC170[];
extern FontState D_801BC180[];
extern u8 D_801BC204[];
extern u8 D_801C38B4[4];
extern s32 D_801F3298[];
extern u8 D_801F3338[2][0xF0];
extern void (*D_801EC9CC)(void);
extern s32 (*D_801EC9E4)(U46 *p);
extern u32 D_801BC2B8[];
extern MATRIX D_801BF968[];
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
void func_8016679C(void *ot, void *spad);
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
s32 func_80167620(s32 font, s32 x, s32 y, char *text, TextPrims *t);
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
s16 timerGetFrameTicks(void);
extern ClutDef D_801ECA18[15];
ClutAnim *clutAnimFreeSlot(void);
void gpuStoreImageLine(void *p, s32 x, s32 y, s32 w);
s32 fontStringWidth(s32 font, char *text);
s32 fontPrint(s32 font, char *text);
s32 func_80167698(s32 font, char *text, TextPrims *t);
extern DebrisChunk D_801F2360[8];
void csSetDrawEnable(Car *cs, s32 on);
/* a polygon of a model: 4 bytes, the numbers of its corners, then texture and colours */
typedef struct ModelPoly {
    u32 kind : 4;   /* 0 triangle, 3 quad, 5 and 7 sprites */
    u32 stride : 2; /* words per corner of the primitive */
    u32 unk0_6 : 2;
    u32 words : 4;  /* length of the primitive */
    u32 len : 4;    /* length of this record in words */
    u32 shade : 2;  /* 0 one colour, 1 one normal, 2 a colour per corner, 3 a normal per corner */
    u32 unk2_2 : 10;
    u32 piece : 3;
    u32 unk3_7 : 1;
    u16 idx[4];
    s32 data[1];    /* 0x0C */
} ModelPoly;
#define POLY_FLAGS(r) (*(u32 *)(r))
#define POLY_QUAD 1
#define POLY_TEXTURED 0x40
#define POLY_WINDOW 0x80 /* set the texture window around it */
#define POLY_COLORS 0x40000 /* a colour per corner */
#define LARGER(a, b) ((a) < (b) ? (b) : (a))
#define PIECE_CORNER(v, n)                        \
    (v).vx = verts[(n)].vx + x;                   \
    (v).vy = verts[(n)].vy + y;                   \
    (v).vz = verts[(n)].vz + z
void func_80165438(RenderFrame *f, Slot218 *s, s32 b);
extern Cs D_801ECD60[128];
void csReset(Car *cs);
extern char D_800F5370[];
extern Anim *D_801F35B8[100];
extern s32 D_801F3208[4][9];
extern u8 *D_801F2E40[4];
extern HdpKindFn D_801F3188[16];
extern GsIMAGE D_801CC6F0;
extern FontSprite D_801BC188[];
void func_8016F088(s32 i);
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
extern View D_801F5090[];
extern ViewEnv *D_801C3900[2];
extern s32 D_801C30D4[3];
extern char D_800F5438[];
void viewLoadMode(s32 mode);
void viewCreate(ViewEnv *env, s32 mode, s32 i);

/* ---- cd_audio.c ---- */
extern s32 D_801C36A4;
extern s32 D_801C36B4;
extern s32 D_801C36C0;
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
s32 func_8011BC6C(Vec3 *pos, Vec3 *vel, u16 size, s32 kind, s32 e, s32 f);
void func_80164F34(Obj *o, Vec3 *pos, SVECTOR *rot, s32 a, s32 b);
void func_8013CAE0(SoundBank *b, s32 id, Vec3 *pos);
void func_8011D5A0(Vec3 *pos, Vec3 *vel, s32 spread, s32 up, s32 size, s32 rnd, s32 kind, s32 other, s32 odds, s32 n);
void func_800FF4C8(GamePath *path, s32 i, Vec3 *out, s32 v);
void func_800FECB4(GamePath *path, Vec3 *pos, s32 i, PathStep *out);
void func_80144FF8(UDEC *p, s32 v);
s32 func_80147B88(UDEC *p);
s32 func_80100C5C(Rec20 *p);
s32 func_80100C88(SVECTOR *p);
void func_800FF004(U78 *p);
s16 func_800FF040(GamePath *path, s16 a, s16 b);
void func_801011E4(Hud *h, s32 i, s32 mode, Car *obj);
void func_8013FD30(Player *p, s32 a, s32 b, s32 c);
s32 func_801003CC(UDEC2 *p, Vec3 *pos, s32 b, s32 c);
void func_8011A308(Rec32 *r, Obj *o, void *b);
void func_8012BFD0(Weapons *w);
void func_8012BCB0(Weapons *w, s8 n);
void func_8012B084(Weapons *w, s32 i);
void func_8012B094(Weapons *w, s32 v);
void func_801446AC(Player *p, s32 v);
void func_80112368(Player *p);
s32 func_80153E34(U17DC *p, Player *pl, Car *on, s32 v);
u8 func_8016B6DC(s32 button, s32 v);
s32 func_8012DB48(s32 v);
void func_8012DA78(s32 i);
extern s32 D_801C3304;
Focus *func_80124CBC(Game *g);
u8 func_8012EAEC(UCar8 *p);
void func_8011B994(Particle *p);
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
extern u8 D_8018456C[][18];
void func_801339B8(s32 a, Obj *o, s32 c);
void func_801072E0(Hud *h, s32 view);
void func_801057B8(Hud *h, s32 view);
void func_80103CE4(Hud *h, s32 view);
s32 func_80133040(void);
void func_80125518(SVECTOR *v, s16 x, s16 y, s16 z);
void func_8011A430(Rec32 *r, Obj *o, Vec3 *pos, s16 c, u16 d, s32 e);
void func_8016B574(Rec12 *p, s32 i, s32 *head);
void func_8016B504(Rec12 *p, s32 i, s32 *head);
void func_8012EEA0(Player *p);
void func_80121E70(Game *g, Player *p, s32 mode);
s32 func_800FF2B0(GamePath *path, Vec3 *pos, s32 i);
void func_8014936C(Player *p);
void func_80140BBC(Camera *cam, GamePath *path);
void func_8012BD20(Weapons *w, s32 i, s32 n);
u32 func_80178A70(void);
extern Rec110 D_801C7030[5];
extern IdPair D_801833E0[];
extern SpriteRect D_801834D8[];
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
s32 func_800FED80(GamePath *p, s32 random);
void func_800F7E84(UDEC *p);
void func_800FF868(UDEC *p);
void func_801122D0(U1122D0 *p);
void func_801143B0(void);
void func_8011A1D4(void);
void func_8011B918(u8 v, s32 i);
void func_8011FE2C(Game *game);
void func_801251C0(void *a, void *b);
void func_8012538C(void *a, void *b);
void func_8012A120(s32 **tab, s32 i, s32 *p, s32 v);
void func_80125420(VECTOR *out, void *a);
void func_80125214(VECTOR *in, void *out);
void func_80125130(VECTOR *in, VECTOR *out);
void func_801253F4(void *b, VECTOR *in);
extern Unk3798 *D_801C3798[2];
void func_800F7EA8(UDEC *p);
void func_8011ADE4(void);
s32 func_80100CBC(UDEC *p);

/* ---- engine_sfx.c ---- */
void func_8017DDC8(void);
void func_8017DD9C(s32 i);
void func_8017DE94(s32 unused);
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
void func_801799C0(AnimPlayer *a, s32 n);
void func_80179BC0(AnimPlayer *a, s32);
void func_80179904(AnimPlayer *a);

/* ---- movie.c ---- */

void movieStrKickCd(CdlLOC *loc);
extern char D_800F3830[];
s32 func_80166D2C(void *buf, char *name);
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
extern struct CarOptions D_801B399C;
extern u_long *D_801B3A14[12];
void func_801670B4(s32 font);
void func_80178AB0(void);
extern s32 D_801C3908[2];
extern s32 D_801B38E4[4], D_801B393C[4], D_801B38F4[18];
extern char D_800F3D30[], D_800F3D40[];
void func_8012D130(void);
void func_8013B5A4(s32 v);
void func_8013B478(s32 a, s32 y);
s32 func_801F725C(void *settings, Game *g, s32 v); /* in the loaded overlay */
void func_801369BC(u32 buf, char *name);
void func_80167104(s32 font);
void func_80124B80(Game *g, s32 event);
extern char D_801CC6B0[], D_801CC6D0[], D_801C3484[], D_801C348C[], D_801C3494[], D_801C3498[];
void func_8013BDCC(s32 *bank, s32 vary, s32 c);
extern s32 D_801C3848[2];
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
/* a one word message of the link menus */
typedef union LinkMsg {
    struct { u32 sum : 8; u32 op : 8; u32 arg : 8; u32 arg2 : 8; } m;
    struct { u32 sum : 8; u32 op : 8; u32 port : 8; u32 idx : 4; u32 val : 4; } map;
    u8 b[4];
} LinkMsg;
typedef struct LinkPacket { union { s32 word; struct { u32 unk0 : 8; u32 player : 2; u32 weapon : 4; u32 armed : 1; u32 active : 1; u32 flag16 : 1; u32 flag17 : 1; u32 flag18 : 1; u32 flag19 : 1; u32 unk20 : 2; u32 eventB : 1; u32 eventA : 1; u32 arg : 8; } f; } hdr; s32 pads[2]; Vec3 pos; s16 rz; s16 rx; s16 ry; s16 health; } LinkPacket;
extern LinkPacket D_8018459C[];
s32 func_8012D1AC(void *buf, s32 len);

/* ---- engine_interp.c ---- */
s32 func_80176CBC(s32 a, s32 b, s32 t);
s32 func_80176CF0(s32 v, s32 from, s32 to, s32 speed);

/* ---- other ---- */

extern u_long StCdIntrFlag; /* libcd */

/* ---- engine_b.c ---- */
s32 hdpIsPtInSphere(s32 *p, s32 r, s32 *c);
void hdpPush(void *hit, Vec3 *pos, u32 type, s32 unk2, s32 shift);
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
s16 func_800F6E14(UDEC *a, s32 i, Vec3 *pos);
void func_8017D4E8(void *unused);
void func_80124FC8(Vec3 *a, Vec3 *b, Vec3 *out);
s32 func_800FF380(GamePath *path, Vec3 *pos, s32 node);
extern u32 D_801C3F08[][2];
extern s32 D_801807B8[];
extern s32 D_80180800[];
extern s32 D_80180848[];
extern s32 D_80180890[];
extern s32 D_801808D8[];
extern s32 D_80180920[];
s32 func_80123A68(Game *g, Player *p, Vec3 *pos, SVECTOR *rot, s32 *range, s32 *dist);
void func_800F6D3C(UDEC *a, s32 i);
void func_800F7EE0(UDEC *a);
void func_800F810C(UDEC *a);
void func_800F86A0(UDEC *a);
void func_800F8774(UDEC *a);
void func_800F8858(UDEC *a);
s32 func_800FC7C8(UDEC *a);
void func_800FDCE0(Obj *o);
s32 func_800FE76C(UDEC *a);
void func_80100EF0(s32 a0, s32 i, s32 a, s32 b, s32 c);
void func_80102E88(Hud *v, s32 i, Vec3 *pos, u8 on);
void func_80103528(Hud *v, s32 i, s32 up);
void func_80108A94(s32 a0, s32 n, FontSprite *f);
Player *func_8010B4EC(Hud *v, s32 i);
void func_8010FCFC(UDEC *a, Vec3 *v);
s32 func_80120170(Game *g, s32 i);
void func_80121938(Game *g);
void func_801234AC(Game *g, s32 a, s32 b);
U25A *func_801129F4(Vec3 *pos, MATRIX *mat, s32 c, s32 kind);
extern Tex8 D_8018403C[];
extern Pair32 D_8018444C[];
u8 func_80149D84(U17DC *u, s32 kind, Player *p, Vec3 *pos, s32 target, s32 alt);
void func_801FA318(void *p);
void func_800F82AC(UDEC *a);
void func_800FE36C(UDEC *a, s32 on);
void func_8010F6C0(Player *a, s32 i, Player *b);
U25A *func_80112DE0(Vec3 *pos, MATRIX *mat, s32 c, Vec3 *v, s32 e, s32 f, s32 g, s32 h, s32 i);
void func_80123058(Game *g, s32 i, s32 who);
void func_80123568(Game *g);
s32 func_80123694(Game *g, s32 id);
void func_80123878(Game *g);
void func_80124CF4(Vec3 *out, Vec3 *in, s32 dx, s32 dy, s32 dz);
void func_80125CD8(Game *g);
void func_80127148(s32 i, SpriteSource *src);
void func_80127284(s32 a, s32 id, s32 v);
void func_8012AF9C(Weapons *w, s32 i, s16 n);
void func_8012C1BC(Weapons *w);
void func_8012C55C(Weapons *w);
extern char D_801C3308[];
extern s8 D_801CB9E0[];
extern s8 D_801CBA30[];
void func_8012EEE8(Player *p, u8 a, u8 b, s32 t);
s32 func_80144EE8(Player *p, s32 a, s32 b, s32 max);
extern s32 D_801B38B4[];
extern u32 D_800F4580;
extern SfxDef D_801B3A94[];
extern s32 D_801E4438[][4][2];
extern Obj *D_801E41F8[][4][2];
void func_80164FEC(Car *cs, SVECTOR *rot, s32 a, s32 b);
extern char D_801C349C[], D_801C34CC[], D_801C34D4[], D_801C34DC[], D_801C34E0[];
s32 func_8012CF84(void);
s32 func_8012D058(void);
void func_8012E3AC(void);
void func_8012E484(Obj *o, Vec3 *pos);
void func_80130984(Player *p, s32 *t);
void func_80130B54(Player *p);
void func_80133808(s32 v);
void func_8013CDD4(U298 *p, Vec3 *pos);
void func_8013EF98(s32 a, Obj *o, s32 b);
void func_80147934(Player *p);
void func_80147D10(Player *p);
void func_801547DC(void *unused, Player *p);
u8 func_8016BE78(s16 axis, s16 p);
void func_8017D5BC(void);
void func_8017D6E4(void);
void func_80118484(Camera *c);
void func_8016C150(PadRec *a, PadRec *b);
void func_80162000(void);
extern s32 D_801BC104, D_801BC108, D_801BC118;
extern SioRegs *D_801BC2A8;
s32 func_80162974(u8 *p);
void func_8016C86C(u8 *p);
void func_8016CAD0(u8 *p, s32 v);
void func_8016EC58(s32 env, s32 l, s32 az, s32 el, s16 r, s16 g, s16 b);
void func_8016F490(s32 unused);
extern InterpState D_801F4D08[];
extern MATRIX D_801C2E14, D_801F5100;
void func_80140AE0(U320 *p, Obj *o);
void func_801425C8(Camera *c);
void func_80150710(U17DC *g, Player *p, s32 i);
s32 func_8016C308(s32 v);
s32 func_8016C3E0(U46 *p);
void func_80170388(U47C *p);
void func_80171580(U47C *p, SoundReq req);
s32 func_80170704(U47C *p, SoundReq req);
void func_80176DD8(s32 v, Interp *p);
void func_8017A470(void);
s32 func_8017CC78(CdPlayer *p, s32 v);

s32 func_8013B1FC(s32 frame, u32 end, s32 c);

static inline GamePathPt *pathPt(s32 i, GamePath *path) { return &path->pts[i]; }
static inline UDEC2 *UdecFollower(UDEC *a) { return a != 0 ? (UDEC2 *)&a->unk4 : 0; }

static inline s32 cycleNext(Cycle *c) {
    c->cur++;
    if (c->cur > c->max) {
        c->cur = 1;
    }
    return c->cur;
}

static inline AiPlayer *GameAi(Game *g, s32 i) { return &g->ais[i]; }
static inline Player *GamePlayer(Game *g, s32 i) { return g->players + i; }

static inline void copyVec3(Vec3 *to, Vec3 *from) {
    to->vx = from->vx;
    to->vy = from->vy;
    to->vz = from->vz;
}

/* the next sound */
static inline void soundSetId(s32 id) { D_801C31CC.id = id; }
/* the next sound comes from pos */
static inline void soundSetPos(Vec3 *pos) {
    D_801C3100.vx = pos->vx;
    D_801C3100.vy = pos->vy;
    D_801C3100.vz = pos->vz;
    D_801C31CC.pos = &D_801C3100;
}
s32 func_801258F4(s32 kind);
void func_801241AC(Vec3 *from, s32 speed, Car *cs, Vec3 *out);
void func_800FCA44(UDEC *a);
s32 func_800FB0A0(UDEC *a);
s32 func_800FB234(UDEC *a);
s32 func_80100228(UDEC2 *p, Vec3 *pos, s32 i, s32 c);
void func_8014B7D8(void *a, s32 b, s32 *range);
s32 func_80123E88(Game *g, Vec3 *pos, SVECTOR *rot, s32 *range, s32 dist);
s32 func_800FD498(UDEC *a);
void func_800F8ABC(UDEC *a);
s32 func_800FAE38(Player *p, s32 b, s32 *yaw, s32 *pitch, s32 kind);
u8 func_800FAF70(UDEC *a);
void func_800FD138(UDEC *a);
void func_800FE250(Player *p, s32 on);
s32 func_800FF710(GamePath *path, Vec3 *pos, s32 i, s32 angle);
void func_800FF8B8(UDEC2 *p, s16 i);
void func_801029F4(Hud *v, s32 i);
void func_801032C8(Hud *v, s32 i);
void func_8010F5B8(Player *p, s32 i, s32 v);
void func_8010FDC4(Player *p, VECTOR *v, s32 speed);
void func_80112484(U25A *p, Vec3 *out);
void func_8011FF4C(Game *g, s32 i);
void func_80120064(Game *g, s32 i, u32 bits);
void func_801214D8(Game *g, s32 i);
s32 func_80122F24(Game *g, Vec3 *pos, s32 range, s32 *dist);
void func_8012376C(Game *g, Car *cs, u8 v);
s32 func_80123940(Game *g, Player *p, s32 b, Vec3 *pos, SVECTOR *rot);
Player *func_80124584(Game *g, s32 id, s32 v);
s32 func_80125990(Game *g, Player *p);
Vec3 *func_801297D4(Game *g, Vec3 *pos, s32 unused, s32 *which);
void func_8012B878(Weapons *w);
extern Rec4H D_8018404C[256];
extern u8 D_801C3354[6];
void func_80131518(Obj *o, s32 delta);
void func_801643F8(Obj *o, s32 a, void (*fn)(...));
void func_801143B8(s32 kind, Obj *rec, s32 unused, s32 arg);
void func_8013BED8(s32 bank, s32 a);
extern char D_800F3BC8[];
extern char D_800F3BE0[];
s32 func_8013B28C(char *name, u32 end, s32 hires, s32 (*func)(s32, u32, s32));
extern POLY_F4 D_801CC800;
extern char D_800F3FFC[];
void func_800FF9C8(UDEC2 *p);
void func_800FFB58(UDEC2 *p, s32 a);
extern char D_800F5074[];
s32 func_8016BF3C(s32 i);
void func_80171058(U47C *p, SoundReq req);
void func_80109544(Hud *p, SpriteSource *src);
void func_8011B7D4(Vec3 *pos, s32 size, s32 kind);
void func_8012700C(void);
s32 func_8012D290(u8 *buf, s32 len);
void func_8012EFE4(Player *p);
void func_80130A58(Player *p);
void func_801313FC(s32 *f, s32 b);
s32 func_8013689C(void);
void func_8013A898(s32 x, s32 y, s32 w, s32 h);
void func_8013C9C0(U298 *p, s32 id, Vec3 *pos, s32 vol);
void func_8013CF68(SfxDue *s);
void func_80147A6C(UDEC *a, s32 dist);
void func_8015100C(U17DC *p, Car *cs, s32 i);
void func_8015367C(U17DC *p, Vec3 *pos);
void func_80153CA0(U17DC *p, s32 i);
void func_8015454C(U17DC *p);
void func_80163A60(ClutSrc *d, u32 rate);
void func_8016BB9C(void);
s32 func_8016FC78(Vec3 *in, Vec3 *out, s32 len);
s32 func_8017046C(U484 *p, s32 i, Vec3 *pos);
void func_8016B1F0(s32 *p);
s32 func_801786C8(PlaneSet *s, Vec3 *pos);
/* hits found by the walker, and the nodes it goes through */
typedef struct HitList {
    s32 count;
    struct {
        s16 type;
        s16 unk2;
        s32 unk4;
    } hits[1];
} HitList;
typedef struct HdpSphere {
    AnimHdr hdr;
    Vec3 pos;
    s32 r;
    s32 unk14;
    void *hit[1];
} HdpSphere;
typedef struct HdpMove {
    AnimHdr hdr;
    Vec3 pos;
    void *hit[1];
} HdpMove;
typedef struct HdpTurn {
    AnimHdr hdr;
    MATRIX mat;
    void *hit[1];
} HdpTurn;
typedef struct HdpSteps {
    AnimHdr hdr;
    u8 at;
    u8 pad5[3];
    s32 unk8;
    void *hit[1];
} HdpSteps;
typedef struct HdpFrames {
    AnimHdr hdr;
    s32 unk4[2];
    u8 at;
    u8 padD[0xF];
    s32 unk1C;
    void *hit[1];
} HdpFrames;
typedef struct HdpScale {
    AnimHdr hdr;
    s32 shift;
    void *hit[1];
} HdpScale;

void func_801785C4(HdpWork *w, u32 type, s32 b);
s32 func_801784A8(PlaneBox *b, Vec3 *pos);
void func_800F6010(UDEC *a);
void func_800F6340(UDEC *a);
void func_800F840C(UDEC *a);
void func_80100630(UDEC2 *p);
void func_800FD29C(UDEC *a);
s32 func_8012E544(Vec3 *pos, Vec3 *out, s32 far, s32 small);
void func_80103608(Hud *v);
void func_800F5E1C(UDEC *a, Car *cs);
void func_80108D60(Hud *p, s32 a, Vec3 *pos, s32 i, s32 e);
void func_8012C290(Weapons *w);
extern char D_800F3D08[];
extern char D_800F3D1C[];
void func_8013AFF8(void);
extern s32 D_801B394C[];
void func_801481F0(UDEC *p, VECTOR *out, u8 which);
extern CdlLOC D_801F5120[];
void func_8017D090(CdlLOC *l, CdlLOC *n);
void func_80109AEC(Hud *p, SpriteSource *src);
void func_8010AED0(Hud *p, SpriteSource *src);
void func_8010B1CC(Hud *p, SpriteSource *src);
void func_8010A704(Hud *p, SpriteSource *src);
s32 func_8010F3CC(Player *p, s32 *want, s32 *cur);
void func_800F5EBC(UDEC *a);
s32 func_800F7F9C(UDEC *a);
void func_800F893C(UDEC *a);
void func_80100FBC(Hud *v);
void func_801033D8(Hud *t, s32 i);
s32 func_80112ECC(Trail *t, s32 back, Vec3 *out);
s32 func_8011BB04(Spark *s, s32 a);
void func_8012224C(Game *g);
void func_8012277C(Game *g, Player *p);
s32 func_8012430C(s32 unused, Player *a, Player *b, s32 speed);
void func_8012552C(Vec3 *in, Vec3 *out, s32 i);
void func_801260E4(Game *g);
void func_8012A3F0(Weapons *w, Player *p);
s32 func_80138DB8(void);
s32 func_80139DB8(s32 frames, char *s, s32 x, s32 y, s32 *blink);
void func_8014245C(Camera *c);
s32 func_80142754(Camera *c);
void func_80146E4C(Player *p);
void func_80150E98(U17DC *u, s32 i);
void func_80153B20(U17DC *p, Vec3 *pos, SVECTOR *rot, s32 i);
s32 func_8016B374(s32 x, s32 y, s32 z);
void func_80170598(U484 *p, SoundReq req);
s32 func_8017CAA4(CdTrack *t, s32 n, s32 from, s32 len);
void func_8010938C(Hud *const p, SpriteSource *src);
void func_80109680(Hud *const p, SpriteSource *src);
void func_80109C40(Hud *const p, SpriteSource *src);
void func_80109F94(Hud *p, SpriteSource *src);
void func_8010A208(Hud *p, SpriteSource *src);
void func_8010A3B0(Hud *const p, SpriteSource *src);
void func_8010A558(Hud *p, SpriteSource *src);
void func_8010B048(Hud *p, SpriteSource *src);
void func_8010A888(Hud *const p, SpriteSource *src);
void func_8010AA84(Hud *p, SpriteSource *src);
void func_8010ACF8(Hud *const p, SpriteSource *src);
void func_8010B344(Hud *p, SpriteSource *src);
s32 func_800FAD9C(UDEC *a);
extern char D_801806C8[][20];
s32 func_8010ED2C(Player *a, Player *b);
void func_8012A154(s32 a, Vec3 *v, s32 c, s32 d, s32 e, s32 f);
extern Particle D_801CA910[];
Particle *func_8011D40C(void *at, s32 life, s32 moves, s32 kind);
void func_8012EB68(Player *p, Car *cs, s32 who, s32 kind, GamePath *path, s32 e);
void func_80121A00(Game *g);
void func_80121C44(Game *g);
void func_801223FC(Game *g);
Player *func_8012468C(Game *g, Vec3 *pos, Car *cs);
extern char D_800F3C78[];
extern s32 D_801C36D8;
extern s32 D_801C36DC;
extern SndVolume D_801C36FC;
extern s32 D_801C36CC;
void func_80167844(void *buf, char *name);
extern char D_800F3D80[];
extern char D_800F3D90[];
extern char D_800F3DB0[];
s32 func_801F56DC(s32 i);
extern Vec3 D_801DFF60[][4];
extern s16 D_801E3930[];
extern u8 D_801E3EB0[];
void func_8015B7B4(SPRT *p, s32 tge);
void func_800FC8A4(UDEC *a);
void func_80100A28(void);
void func_8010EB6C(Player *p);
void func_8011D704(Vec3 *pos);
void func_80121008(Game *game, s32 player, s32 model, s32 view, s32 a4);
void func_801217A0(Game *g);
void func_8012208C(Game *g, Player *p, s32 *first, s32 *second);
s32 func_8012C3BC(Weapons *w, s32 n);
void func_80136CFC(void);
void func_801395EC(void);
void func_8013DBB4(Player *p, U4E *at, s32 i);
void func_80147784(Player *p);
void func_80149BA4(U17DC *u);
void func_80168840(Car *car, s32 *pos, HdpPoints *hp);
s32 func_8016B9B8(s32 button, s16 pad);
void func_801F54C8(void *p);
void func_80170C50(UVoice *v, SoundReq req, s16 voice);
extern Scroll D_801F3988[];
extern StripSet D_801C39A8[];
void func_800F56B0(UDEC *a, Car *car, s32 id, s32 kind, void *path, s32 n);
void func_80142918(UDEC *a);
void func_800F587C(UDEC *a);
void func_800FE080(Player *p);
void func_80108B84(Hud *p, u_long *ot, s32 i, s32 buf, s32 y);
void func_8010D5FC(Player *p);
void func_8010DBC4(Player *p, Vec3 *push);
void func_8010F828(Player *p, Vec3 *v, Vec3 *w);
void func_80144BC8(Player *p, s32 a, s32 b);
void func_8011AC14(ObjRef *a, Vec3 *pos);
void func_8014645C(Player *p);
void func_8014945C(Player *p);
void func_8014E81C(void *p, FocusTarget *t, VECTOR *v, Player *o);
void func_801298E0(Game *g, Player *p, s32 i);
void func_801701E4(s16 frames);
s32 func_8016A3C4(ObjRef *a, s32 shift, s32 id, s32 kind);
s32 func_80169F08(void *a, Vec3 *v, s32 shift, SVECTOR *p, SVECTOR *q);
s32 func_80124DAC(s16 x, s16 y);
extern char D_800F3DC4[];
extern char D_800F3DD0[];
extern DISPENV D_801CC7D0[2];
extern DRAWENV D_801CC710[2];
void func_8010D7D0(Player *p);
void func_8010D9B0(Player *p);
void func_80117F80(Flyer *f);
void func_801187A0(Flyer *f);
void func_80118980(Flyer *f);
void func_80118D04(Flyer *f);
void func_80119F04(void *unused, Obj *o, s32 kind, void *arg);
void func_801F54A4(Obj *o, s32 kind);
void func_801F5E34(Obj *o, s32 kind);
void func_801F7B98(Obj *o, s32 kind);
void func_801F7F84(Obj *o, s32 kind);
void func_801F75EC(Obj *o, s32 kind);
void func_801F5EE4(Obj *o, s32 kind);
void func_801F82A4(Obj *o);
void func_801F64AC(Obj *o, s32 kind);
void func_801F5468(Obj *o, s32 kind);
void func_801F5470(Obj *o, s32 kind);
void func_801397B0(void);
void func_8013ED18(void);
void func_8012D80C(void);
void func_8012E7D4(void);
void func_8012F0EC(UDEC *p, s32 node);
void func_8012FF6C(Player *p);
s32 func_801302A4(Player *p);
void func_80142AF8(Player *p);
void func_8010B7C8(Player *p);
extern u32 D_801C2DEC;
extern SpinUv D_801CAE10[];
extern u8 D_801F2E78[];
extern u8 D_801F3148[];
extern u8 D_801F30D8[];
extern u8 D_801F31C8[];
extern s32 D_801C3D98[][2];
extern s32 D_801C3E28[][2];
extern s16 D_801C3EB8[][2];
extern Vec3 D_801E4720;
extern SVECTOR D_801C3860;
void func_801125C4(U25A *p, Spray *out, s16 i);
void func_801127C0(U25A *p, Spray *out);
void func_801683EC(Car *cs, HdpPoints *hp, s32 a, s32 b, s32 c);
void func_80169BB8(Car *cs, HdpPoints *hp, s32 a, s32 b, s32 c);
Player *func_80124820(Game *g, Vec3 *pos, SVECTOR *rot, Player *skip, s32 range);
void func_80122C74(Game *g);
void func_80179064(s32 i);
void func_80151944(U17DC *u, Car *cs, s32 a, s32 i);
void func_8013B928(SoundBank *b);
void func_80179D08(void *unused, MATRIX *out, MATRIX *a, MATRIX *b, u32 t);
u8 func_800FB590(UDEC *a);
u8 func_80117578(Flyer *p);
u8 func_80117AEC(Camera *c);
void func_801181F0(Flyer *f);
void func_80118F78(Camera *c);
void func_80119BF4(Camera *c);
static inline s32 carsOut(U17DC *u) { return u->unk1754; };
void func_800FDE00(Player *p);
void func_801256B0(HdpPoints *hp, s32 i, SVECTOR *out, Vec3 *n, VECTOR *v, s32 pct);
void func_8011B57C(s32 kind, SpriteObj *m);
void func_8014996C(U17DC *u);
void func_80178910(void);
void func_801667BC(s32 i);
void func_8011425C(s32 a, s32 b);
void func_80166234(LightRec *r, s32 n, MATRIX *m);
void func_8016A274(s32 a, s32 b, s32 *pos, s32 range, U14B *out);
void func_8016AE78(s32 a, s32 b, s32 *pos);
void func_800FD594(void);
void func_8013EEFC(void);
void func_80127DC4(s32 kind, s32 a, SpriteObj *m);
void func_801274CC(SpriteObj *m, MATRIX *mat);
void func_80119A4C(Camera *c);
void func_80127344(void);
void func_8015464C(s32 a, Vec3 *pos);
u8 func_8014A344(U17DC *u, s32 kind, Vec3 *pos, SVECTOR *rot, Car *on, s32 id, s32 who, s32 alt);
void func_800F96EC(UDEC *a);
extern LightFile D_801CBD90;
void func_80106E38(Hud *p, u_long *ot, s32 i, s32 buf, s32 y);
void func_80129E1C(Zap *z, s32 b, void *ot);
void func_800F0318(void *spad, s32 b);
void func_800F012C(void *spad, s32 color);
void func_800F0154(void *spad, s32 i, Vec3 *pos);
void func_800F013C(void *spad, s32 v);
void func_800F0144(void *spad, s32 v);
void func_800F014C(void *spad, s32 v);
void func_800F0180(void *spad, s32 a, s32 b, s32 c);
void func_800F0190(void *spad, s32 a, s32 b, s32 c);
void func_800F01A0(void *spad, s32 a, s32 b, s32 c);
void func_800F01B0(void *spad, s32 a, s32 b, s32 c);
void func_800F01C0(void *spad, u16 a, u16 b);
void func_800F01E8(void *spad, s32 unused, s32 v);
void func_800F023C(void *spad, u8 a, u8 b);
void func_800F0248(void *spad, u8 a, u8 b);
void func_800F0254(void *spad, u8 a, u8 b);
void func_800F0260(void *spad, u8 a, u8 b);
void func_8012313C(Game *g);
void func_8013BB4C(SoundBank *b);
void func_801490D4(Player *p);
void func_8013D134(Player *p);
void func_801333BC(char *name);
void func_800FE4CC(UDEC *a);
void func_8013C824(s32 *bank, s32 id, Vec3 *pos, s32 d);
extern SVECTOR D_801C35F0[]; /* the initial value of a local */
void func_800F9178(UDEC *a, s32 v);
void func_800F8BF4(UDEC *a);
void func_8011AE24(void);
void func_8013CEBC(SfxDue *s, Vec3 *pos, s32 v);
void func_8014C57C(U17DC *u, FocusTarget *t, Vec3 *d);
void func_80152434(U17DC *u, Car *cs, Obj **o, s32 side);
s32 func_8014A5F8(U17DC *u, FocusTarget *t);
void func_8014D260(void *unused, U5E *p);
void func_8014C2C4(U17DC *u, FocusTarget *t);
void func_800F7A58(UDEC *a);
void func_800F65F4(UDEC *a);
void func_800F6974(UDEC *a);
void func_80152BE4(U17DC *w, Player *car, Car *obj, SVECTOR *a3, s32 idx);
void func_8016CD60(Car *cs);
extern u_long D_801C32B0;
extern u_long D_801C32B4;
extern Car *D_801C3738[2];
extern Car *D_801C3730[2];
extern s32 D_801C3750[2];
extern s32 D_801C3740[2];
extern s32 D_801C3748[2];
void func_800FE8EC(Player *p);
void func_80148420(Player *p, s32 v);
void func_80133B08(Player *p);
void func_8013E77C(Vec3 *pos, MATRIX *m, s32 z, s32 row);
void func_80148704(Player *p);
void func_8014C81C(U17DC *u, FocusTarget *t);
void func_801330E4(void);
u8 func_8012B9AC(Weapons *w);
extern SVECTOR D_801C35DC;
extern SVECTOR D_801C35E4[]; /* the initial value of a local */
extern u8 D_801E3DE0[];
extern s16 D_801E3C50[];
extern s16 D_801E3AC0[];
void func_801537C0(U17DC *u);
void func_801520B4(U17DC *u, s32 kind, s32 side, MATRIX *m, Vec3 *old);
void func_801F71E8(void *a, Player *p);
void func_801F80A8(Camera *c);
void func_80147348(Player *p);
void func_80125DA4(Game *g);
s32 func_800FAA90(UDEC *a);
void func_80149628(Player *p);
void func_801196F8(Camera *c);
void func_8013D7BC(Player *p, s32 i);
s32 func_8013DD50(Player *p, Wheel *w);
void func_8013F4DC(Player *p);
extern SVECTOR D_801C3240[]; /* the initial value of a local */
void func_801F5450(void);
void func_801F7B44(void);
void func_801F7F28(void);
void func_801F7538(void);
void func_801F5440(void);
void func_801F5E8C(void);
void func_801F8258(void);
void func_801F6420(void);
void func_801F5414(void);
void func_801F5DE0(void);
void func_801F550C(void);
void func_801F550C_g(void); /* the same address in another overlay */
void func_801F7BF8(void);
void func_801F7FD4(void);
void func_801F763C(void);
void func_801F5F14(void);
void func_801F82E4(void);
void func_801F6514(void);
void func_801F54A8(void);
void func_801F5E94(void);
void func_80116204(Camera *cam, Car *cs, GamePath *path, s32 d, s32 id, s32 node);
s32 func_8013C918(void *b, s32 kind);
void func_80119E24(void *p);
void func_8011A0F4(void);
s32 func_8012CD0C(Weapons *w);
void func_80125B64(Game *g);
void func_8011D8AC(Vec3 *pos, MATRIX *m);
void func_80140564(void);
void func_8012BD80(Weapons *w, s32 kind, WeaponStat *o);
void func_80176E9C(s32 n);
void func_8013E2D0(void *ot);
extern u_long *D_801B39B0[];
extern char D_800F3C94[];
void func_80130CCC(TexModel *m);
void func_80138494(RenderFrame *base, RenderFrame **cur, s32 *l, s32 *r, s32 n, s32 *state);
void func_8016DA7C(RenderFrame *f, s32 v);
void func_80150BB8(U17DC *u, s32 side, s32 b, s32 c);
void func_80148DB0(Player *p);
void func_80148A00(Player *p, s32 v);
void func_80120B68(Game *g);
void func_8014662C(Player *p, Vec3 *src, s32 dmg, s32 type);
void func_800FCC68(UDEC *p, Vec3 *a1, s32 damage, s32 cause);
void func_80140D70(Camera *cam, Vec3 *v, s32 c, s32 d);
void func_801168B4(Camera *cam, Vec3 *v, s32 c, s32 d);
void func_801F8D40(Camera *cam, Vec3 *v, s32 c, s32 d);
void func_8011A4AC(Rec32 *obj, Vec3 *a1, s32 damage, s32 cause);
void func_801F585C(Lane *l, s16 i);
void func_801F5420(void *l, s16 i);
void func_801F8C38(void *p, Vec3 *v, s32 c, s32 d);
void func_801F76B8(void *p, Vec3 *v, s32 c, s32 d);
void func_801F8784(void *p, Vec3 *v, s32 c, s32 d);
void func_801F59A8(void *p, Vec3 *v, s32 c, s32 d);
void func_801F67BC(void *p, Vec3 *v, s32 c, s32 d);
void func_801F5DA0(void *p, Vec3 *v, s32 c, s32 d);
void func_801F7254(void *p, Vec3 *v, s32 c, s32 d);
void func_801F6B88(void *p, Vec3 *v, s32 c, s32 d);
void func_801F65C0(void *p, Vec3 *v, s32 c, s32 d);
void func_801F55B8(void *p, Vec3 *v, s32 c, s32 d);
void func_801F9D9C(void *p, Vec3 *v, s32 c, s32 d);
void func_801F55C8(void *p, Vec3 *v, s32 c, s32 d);
void func_801F7A54(void *p, Vec3 *v, s32 c, s32 d);
void func_801F6F34(void *p, Vec3 *v, s32 c, s32 d);
void func_801F67D4(void *p, Vec3 *v, s32 c, s32 d);
void func_801F556C(void *p, Vec3 *v, s32 c, s32 d);
void func_801F58D0(void *p, Vec3 *v, s32 c, s32 d);
void func_801F5DE8(void *p, Vec3 *v, s32 c, s32 d);
void func_801F5A58(void *p, Vec3 *v, s32 c, s32 d);
void func_801F5550(void *p, Vec3 *v, s32 c, s32 d);
void func_801FB668(void *p, Vec3 *v, s32 c, s32 d);
void func_801FAC24(void *p, Vec3 *v, s32 c, s32 d);
void func_801F5478(void *p);
void func_801F7578(void *p);
void func_801F5CF0(void *p);
void func_801F66CC(void *p);
void func_801F5D68(void *p);
void func_801F5458(void *p);
void func_801F592C(void *p);
void func_801F5438(void *p);
s32 func_80102710(Hud *v, s32 i, s32 kind, HdpPoint *h);
s32 func_800FF828(GamePath *path, Vec3 *pos);
s32 func_8012BD30(Weapons *w);
void func_801793E4(s32 v);
void func_80179454(Car *cs, s32 v);
void func_800FDDC8(U2 *p);
void func_8011A1F8(Obj *o, void *b);
void func_8011B4F0(s32 i, SpriteSource *source);
void func_8011B8DC(Unk3798 *p);
void func_801215DC(Game *g, Car *cs, s32 b, s32 id);
void func_80125AC4(Game *g, Car *cs);
void func_80125AE4(Game *g, s32 v);
void func_80129780(Marker *m, Vec3 *pos);
void func_801787CC(s32 v);
s32 func_8013B69C(void);
void func_8013E598(Obj *o);
void func_80149D40(U17DC *p, s32 i, s32 v, s32 j);
void func_80150FE0(U17DC *p, Car *cs, s32 i);
void func_801544D8(U17DC *p, Car *cs);
void func_8012DC04(s32 v);
void func_8016D6BC(AnimSteps *s, u32 n);
void func_80132CF4(s32 value, s32 time);
void func_80178CB8(void);
void func_80179778(void);
void func_800FEC08(U74 *p, s32 a, s32 b);
void func_80101144(Hud *p, s32 v);
void func_801123F8(void);
void func_8011FECC(Game *g, s32 i);
void func_80120A00(Game *g);
void func_80120A48(Game *g);
void func_80120AD8(Game *g);
void func_80129740(Marker *m);
void func_8012A088(U7D0 *p);
void func_8013304C(s32 v);
void func_80133098(void);
void func_80133974(void);
void func_8013D090(void);
void func_8013E560(void);
void func_8013FF74(void);
void func_80140A84(Camera *p);
void func_801428A8(U428E4 *p);
void func_8016CDEC(void);
void func_8016CE68(s32 v);
void func_8016428C(void);
void func_8016F018(s32 env, s16 a, s16 b, s16 c);
void func_8016FF7C(void);
void func_80176DCC(void);
void func_80124C4C(Game *g, Vec3 *v, Vec3 *out);
void func_8012DBF8(s32 v);
void func_80130C14(Player *p);
void func_8010B62C(void *unused, s32 id, s32 level);
void func_8011FE34(Game *g, s32 i, s32 on);
s32 func_801793F8(s32 i);
void func_80179414(s32 v, s32 i);
s32 func_80133AE0(s32 port, s32 i);
void func_801476C0(Player *p);
void func_80147778(Player *p);
void func_80149444(Player *p, s32 v);
void func_801544FC(U17DC *p, Vec3 *pos, s32 v);
s32 func_80178A2C(void);
void func_8013978C(s32 i, s32 v);
void func_80125464(SVECTOR *dst, SVECTOR *src);
void func_8012A5F0(Weapons *a);
void func_800FD6E0(s32 a, Obj *b, s32 c);
void func_801F54B4(void *a);
void func_801F56F8(void *a, s32 b);
void func_8016FF8C(void *model, u16 fixed);
void func_801F7144(void *a, void *b);
void func_801F71B0(void *a, void *b);
void func_801F6B3C(void *a, void *b);
void func_801F6548(void *a, void *b);
void func_801F64F0(void *a, void *b);
void func_801F6530(void *a, void *b);
void func_801F5490(void *a, void *b);
void func_801F54DC(void *a, void *b);
void func_801F54D0(void *a, void *b);
void func_801F5F9C(void *a, void *b);
void func_801F5F18(void *a, void *b);
void func_801F5FC0(void *a, void *b);
void func_801F5FD8(void *a, void *b);
void func_801F5FF0(void *a, void *b);
void func_801F5ECC(void *a, void *b);
void func_801F5578(void *a, void *b);
void func_801F8610(void *a, void *b);
void func_801F86C4(void *a, void *b);
void func_801F8778(void *a, void *b);
void func_801F9AA0(void *a, void *b);
void func_801F9B10(void *a, void *b);
void func_801F9B90(void *a, void *b);
void func_801F9C0C(void *a, void *b);
void func_801F9C7C(void *a, void *b);
void func_801F9CD8(void *a, void *b);
void func_801F9D34(void *a, void *b);
void func_801F5500(void *a, void *b);
void func_801F76A0(void *a, void *b);
void func_801F6DC4(void *a, void *b);
void func_801F6E04(void *a, void *b);
void func_801F6E10(void *a, void *b);
void func_801F5E5C(void *a, void *b);
void func_801F5EC4(void *a, void *b);
void func_801F5ED0(void *a, void *b);
void func_801F5EF8(void *a, void *b);
void func_801F5F20(void *a, void *b);
void func_801F6804(void *a, void *b, s32 c);
void func_801F6818(void *a, void *b);
void func_801F6824(void *a, void *b);
void func_801F6848(void *a, void *b);
void func_801F5C78(void *a, void *b);
void func_801F54B8(void *a, void *b);
void func_801F54C4(void *a, void *b);
void func_801F76D8(void *a, void *b);
void func_801F76F0(void *a, void *b);
void func_801F771C(void *a, void *b);
void func_801F557C(void *a, void *b);
void func_801F5D9C(void *a, void *b);
void func_801F5DDC(void *a, void *b);
void func_801F59C8(void *a, void *b);
void func_801F5A34(void *a, void *b);
void func_801F54C0(void *a, void *b);
void func_801F552C(void *a, void *b);
void func_801FB510(void *a, void *b);
void func_801FB550(void *a, void *b);
void func_801FB598(void *a, void *b);
void func_801FB5E0(void *a, void *b);
void func_801FB628(void *a, void *b);
void func_801FAB5C(void *a, void *b);
void func_801FAB68(void *a, void *b);
void func_801F58A8(void *a, void *b);
void func_801F599C(void *a, void *b);
void func_801F8138(void *a, s32 b);
void func_801F8234(void *a);
void func_80126250(Game *game);
void *memset(void *a, s32 b, s32 c);
void func_801F5840(void *a, s16 b);
void func_801F85EC(void *a);
void func_801F5CD0(void *a);
void func_801F6D58(void *a);
void func_801F7568(void *a);
void func_801F9A20(void *a);
void func_801F5460(void *a);
void func_801F542C(void *a);
void func_801F769C(void *a);
void func_801F5C30(void *a);
void func_801F66AC(void *a);
void func_801F544C(void *a);
void func_801F5D5C(void *a);
void func_801F6B20(void *a);
void func_801F7080(void *a, s32 b);
void func_801F80B0(void);
void func_801F5D1C(void *a, s32 b);
void func_801F648C(void *a);
void func_801F5918(void *a);
void func_801F5424(void *a);
void func_801FB448(void *a, s32 b);
void func_801FA9E8(void *a, s32 b);
void func_801F54A0(void *a);
void func_8011B0B0(void);
void func_801110B0(U1122D0 *a);
void func_80111528(U1122D0 *a);
void func_80111AC4(U1122D0 *a);
void func_80111EC4(U1122D0 *a);
extern Vec3 D_800F4308;
void func_8012F320(Player *c);
/* let the speed run down by step, and stop at 0 */
#define COAST(p, step)                                   \
    if ((p)->unk208.vy != 0) {                           \
        if ((p)->unk208.vy > 0) {                        \
            (p)->unk208.vy -= (step);                    \
            if ((p)->unk208.vy < 0) {                    \
                (p)->unk208.vy = 0;                      \
            }                                            \
        } else {                                         \
            (p)->unk208.vy += (step);                    \
            if ((p)->unk208.vy > 0) {                    \
                (p)->unk208.vy = 0;                      \
            }                                            \
        }                                                \
    }

/* a control is 0 off, 1 or -1 for a button, or how far a stick is pushed (to 127) */
#define BY_STICK(v, stick)                               \
    if ((u8)((stick) + 1) > 2) {                         \
        (v) = (s8)(stick) * (v) / 127;                   \
    }
void func_801451E0(Player *a);
void func_80146040(Player *a);
void func_8011FA30(Game *game);
void func_80120288(Game *game);
void func_801211B4(Game *game, s32 car, s32 model);
void func_801268A0(Game *game, s32 mode);
void func_80130430(Player *c);
void func_801446DC(Player *p);
void func_8016BCB4(s32 w, s32 player);
void func_8016BCEC(s32 w, s32 player);
void func_8010B684(Hud *h);
RenderFrame *func_80132F10(void);
RenderFrame *func_80132F28(void);
void func_80167154(s32 font);
s32 func_801675F4(s32 font, s32 x, s32 y, char *text, TextPrims *t);
u8 func_8013A9F0(s32 i);
void func_80124F78(SVECTOR *a, Vec3 *b, Vec3 *out);
s32 func_801004E4(UDEC2 *p);
void func_801035E4(Hud *p, s32 i);
void func_8010B71C(Player *p);
s32 func_8016BDC0(s32 i);
void func_8012DAC4(s32 id, s32 on);
void func_8012EB08(s32 i);
extern char *D_8018098C[];
extern char D_801C328C[];
extern char D_801C3290[];
extern char D_801C3298[];
void func_80108650(Hud *h, u_long *ot, s32 view, s32 buf, TextPrims *t, s32 y);
void func_80167F30(s32 n, SPRT *first, SpriteRect *font, u_long *ot);
void func_80107094(Hud *h, u_long *ot, s32 buf, s32 view, s32 y);
extern char D_801C32A0[], D_801C3380[];
extern LinkPacket D_801845DC[];
s32 func_8012D45C(void);

/* texts of game_mode, game_main and screen */
extern char D_800F3888[]; /* "Reset in %ld second(s)" */
extern char D_800F3980[]; /* "\\\\MOVIES\\GTLOGO.STR;1" */
extern char D_800F3998[]; /* "\\\\MOVIES\\STLOGO.STR;1" */
extern char D_800F39B0[]; /* "\\\\MOVIES\\OPENMOV.STR;1" */
extern char D_800F39C8[]; /* "SHELL\\MAIN.TMS" */
extern char D_800F39D8[]; /* "SHELL\\LITS.TMS" */
extern char D_800F39E8[]; /* "SHELL\\CARS.TMS" */
extern char D_800F3A18[]; /* "LINK CABLE NOT CONNECTED" */
extern char D_800F3A34[]; /* "WAITING FOR LINK CONNECTION" */
extern char D_800F3A50[]; /* "SHELL\\MP.TMS" */
extern char D_800F3A60[]; /* "WAITING FOR OTHER PS SELECTIONS" */
extern char D_800F3A80[]; /* "OTHER PS HAS ABORTED, EXITING" */
extern char D_800F3AA0[]; /* "PLAYERS: %d" */
extern char D_800F3AAC[]; /* "LEVEL #: %d" */
extern char D_800F3AB8[]; /* "PLAYER %d" */
extern char D_800F3AC4[]; /* "BAD PACKET OPCODE FROM MASTER %d \n" */
extern char D_800F3AE8[]; /* "OTHER PS TERMINATED LINK, EXITING" */
extern char D_800F3B0C[]; /* "BAD PACKET OPCODE FROM SLAVE %d \n" */
extern char D_800F3B3C[]; /* "SHELL\\LVLTR.TMS" */
extern char D_800F3B4C[]; /* "SHELL\\LVLTR1.TMS" */
extern char D_800F3BA4[]; /* "SHELL\\CARS.DMD" */
extern char D_800F3BB4[]; /* "SHELL\\CARSEL.TMS" */
extern char D_800F3C88[]; /* "TOURIST%d" */
extern char D_800F3CAC[]; /* "DEMO COMPLETE" */
extern char D_800F3CBC[]; /* "LINK CONNECTION LOST" */
extern char D_800F3CD4[]; /* "GAME OVER" */
extern char D_800F3CE0[]; /* "WINS %d   LOSSES %d" */
extern char D_800F3CF4[]; /* "WINS %d  LOSSES %d" */
extern char D_800F3D50[]; /* "EXTRA LIFE AWARDED" */
extern char D_800F3D64[]; /* "$30000 DEDUCTED" */
extern char D_800F3D74[]; /* "EXTRA LIFE" */
extern char D_800F3DF0[]; /* "LEVEL COMPLETE" */
extern char D_800F3E00[]; /* "TIME: %ld HOUR%c %ld MINUTE%c %ld SECOND%c" */
extern char D_800F3E2C[]; /* "TIME: %ld MINUTE%c %ld SECOND%c" */
extern char D_800F3E4C[]; /* "TIME: %ld SECOND%c" */
extern char D_800F3E60[]; /* "HIT RATIO: %ld%%" */
extern char D_800F3E74[]; /* "DAMAGE PER HIT: %ld" */
extern char D_800F3E88[]; /* "%d OUT OF %d PHOTOS TAKEN" */
extern char D_800F3EBC[]; /* "OTHER PS PAUSE" */
extern char D_800F3ECC[]; /* "CONTROLLER %d REMOVED" */
extern char D_800F3EE4[]; /* "PLAYER %d PAUSE" */
extern char D_800F3EF4[]; /* "HIT X TO SELECT" */
extern char D_800F3F04[]; /* "QUIT GAME?" */
extern char D_800F3F10[]; /* " CONGRATULATIONS" */
extern char D_800F3F24[]; /* "PLAY AGAIN?" */
extern char D_800F3F30[]; /* "50 POINTS DEDUCTED" */
extern char D_800F3F44[]; /* "TO CONTINUE" */
extern char D_800F3F50[]; /* "SCORE:%ld" */
extern char D_800F3FA0[]; /* "\\\\MOVIES\\BOSSEND.STR;1" */
extern char D_800F3FB8[]; /* "\\\\MOVIES\\END%d.STR;1" */
extern char D_800F3FD0[]; /* "SHELL\\CR\\CREND1.TIM" */
extern char D_800F3FE4[]; /* "SHELL\\CR\\CREND%d.TIM" */

extern s32 D_801C32F8, D_801C32EC;
void func_80120F68(Game *g);
void func_80132EA4(s32 v);
void func_8010B5BC(Hud *p, s32 b);
void func_8012D3D0(void);
void func_80178A80(u32 v);
void func_8016D098(void);
void func_80163B54(void);
s32 func_80132C78(s32 a, s32 b);
s32 func_80132EC8(void);
void func_8012DB5C(void);
s32 func_8016C10C(s32 i);
u8 func_8013B594(void);
void func_8012DB84(void);
s32 func_8012DB94(void);
void func_8012DBA0(void);
s32 func_8012DBB0(void);
void func_8012DBBC(void);
void func_8017DE0C(void);
void func_8016BB58(void);
s32 func_8016BE60(s32 i);
void func_8013AF7C(s32 a, s32 loud);
void func_801796BC(s32 i, s32 *x, s32 *y, s32 *w, s32 *h);
void func_8016C070(s32 v, s32 i);
s32 *func_8016C088(s32 i);
s32 func_8016C0F0(s32 i);
void func_80139F20(char *text, s32 x, s32 y, s32 *tick);
void func_801351F4(u8 c);
void func_8013BEA8(s32 unused);
void func_8016CE78(s32 v);
void func_8013AF34(s32 id);
void func_8016F564(void);
void func_801382EC(s32 i);
void func_80125AF8(Game *g);
void func_80126FA4(Game *g);
void func_80138788(s32 frames, char *text);
void func_80139D54(void);
void func_801161F8(s32 v);
s32 func_80126E2C(Game *g, s32 kind);
void func_8012D7B8(s32 a, s32 b, s32 c, s32 d);
void func_80131AC4(void);
void func_80131B34(void);
void func_8016BD94(s32 i, u8 v);
extern char D_801CBD78[];
typedef struct AirportEngine { /* AIRPORT's: the plane's engine */
    u8 pad0[0x10];
    s32 unk10;
    s32 unk14;
    s16 unk18;
} AirportEngine;
extern AirportEngine D_801F901C;
void func_8011EE48(Game *g);
void func_8013ACCC(void);
void func_8013AA08(s32 view, RenderFrame *db);
void func_8011DDD0(s32 a);
void func_8011305C(void);
typedef struct ObjInfo {
    s32 hdr;
    Vec3 pos;
    u32 unk10; /* radius */
    s32 unk14;
} ObjInfo;
void func_801277B4(void);
void func_801F8374(s32 a);
void func_80127F18(s32 a);
void func_8011E990(void *a);
void func_80140720(void *a);
void func_80113D0C(void *a);
s32 func_8013A07C(s32 player, s32 allowed);
s32 func_8013C98C(s32 a, s32 b);
extern s32 D_801C32FC;
extern char *D_801B389C[];
s32 func_8013A440(s32 a, s32 b);
extern s32 D_801DFF40[];
extern s32 D_801DFF50[];
extern char D_801C34C4[];
void func_8013841C(u32 *buf, char *name, u_long **out);
extern char D_801B399F[];
extern s32 D_801C3470;
extern MenuList D_800F39F8;
extern MenuList D_800F3A08;
extern char D_801B378C[];
s32 func_801F8420(s32 a, void *b, void *c, void *d);
extern CarModels D_800F3B60;
extern char *D_801B37D0[];
extern s32 D_801B3A50[];
void func_8013C120(SoundBank *b, s32 i, char *name);
s32 func_80135260(void);
u32 func_801F7D80(s32 a);
extern char D_801C34AC[];
void func_80138F8C(void);
s32 func_8013A654(s32 a, s32 b);
extern char *D_801B3828[];
extern s32 D_801B386C[];
extern char D_801C34A4[];
void func_80126E7C(Game *g);
s32 func_80132090(void);
void func_801327B8(s32 *result, s32 *start);
s32 func_80134DF4(s32 a0);
s32 func_80136718(s32 player, s32 car);
s32 func_801347A0(s32 *mode, s32 a1);
s32 func_80135A84(s32 a0);
s32 func_801345EC(s32 a0);
s32 func_801387F0(s32 ev);
void func_80136EA4(void);
extern Game D_801CC820;
extern U47C D_801DFAB0;
extern Vec3 D_801CB950;
extern Vec3 D_801DFF78[4];
extern Vec3 D_801E4710;
extern char *D_801B3818[];
extern char *D_801B38A8[];
extern char D_800F5124;
extern char D_800F5158;
extern char D_801C3480[];
extern char D_801C34B0[];
extern char D_801C34BC[];
extern char D_801C358C[];
extern char D_801C35A4[];
extern s16 D_801C3822;
extern s16 D_801C3824;
extern s16 D_801C3826;
extern s32 D_12208;
typedef struct ThreeWords {
    s32 v[3];
} ThreeWords;
extern ThreeWords D_800F3B30; /* where the pointer goes for each answer */
extern s32 D_800F3F5C;
extern s32 D_800F43E0;
extern s32 D_800F43EC;
extern s32 D_800F43F8;
extern s32 D_800F5104;
extern u8 D_801823B0[];
extern s32 D_80183408;
extern s32 D_801834E0;
extern s32 D_801834EC;
extern s16 D_80184018[];
/* how each piece of a wreck starts out */
typedef struct DebrisDef {
    SVECTOR pos;
    s8 color[3];
    u8 weight;
    u8 spin;
    u8 padD;
} DebrisDef;
extern DebrisDef D_801B439C[];
extern s32 D_801B447C;
extern s32 D_801C0C28[];
extern s32 D_801C31D4;
extern char D_801C3478[];
extern s32 D_801C3504;
extern char D_801C3594[];
extern char D_801C359C[];
extern char D_801C35A8[];
extern char D_801C35B0[];
extern char D_801C35B8[];
extern s16 D_801C35EC[2]; /* the last car hit by each trap */
extern s32 D_801C35F8[2];



extern s32 D_801C360C[2];
extern s32 D_801C3728;
extern U25A D_801C3FC0[];
extern s32 D_801CBDE4;
extern s32 D_801DF010;
extern s32 D_801DF7F0;
extern s16 D_801E4678[][2];
extern s16 D_801E46C8[][2];
/* the three nearest things that get a shadow */
typedef struct Near {
    s16 dist;
    u8 i;
    u8 v;
} Near;
extern Near D_80184590[3];
extern u16 D_801C38E6;
extern u16 D_801C38E8;
extern u16 D_801C38EA;
extern u32 *D_801B39B4;
/* the scratchpad while the node tree is drawn */
typedef struct RenderSpad {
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
    /* 0x6C */ union {
        DR_TPAGE litMode;
        Car *car[2];        /* [1]: the car being drawn, until the mode takes its place */
    };
    /* 0x74 */ u8 pad74[0x88 - 0x74];
    /* 0x88 */ s32 unk88;
    /* 0x8C */ u8 pad8C[0xA4 - 0x8C];
    /* 0xA4 */ DR_TPAGE glowMode;
} RenderSpad;
extern LightRec D_801BD3E8[240]; /* triangles with a light of their own */
extern LightRec D_801BE6A8[240]; /* glowing triangles */
extern s32 D_801C1EE8[];
extern s32 D_801F3518[];
extern LightRec D_801F3568[];
extern u8 D_801C32D0;
s32 __main(void);
s32 func_800F992C(UDEC *arg0, s32 *arg1);
/* one of the two cars of a crash: what goes in and how it comes out */
typedef struct Crasher {
    Vec3 rot;
    Vec3 push;       /* 0x0C */
    Vec3 *unk18;
    Vec3 *unk1C;
    Car *car;        /* 0x20 */
    Car *last;       /* 0x24 the car it crashed with before */
    s32 unk28;
    s32 mass;        /* 0x2C */
    s32 pushed;      /* 0x30 */
    s32 speed;       /* 0x34 */
    s32 turn;        /* 0x38 */
    s32 unk3C;
    s32 unk40;
    s32 unk44;
    u8 spun;         /* 0x48 */
    u8 unk49;
    u8 unk4A;
} Crasher;
/* a speed for the time the last frame took */
#define PER_TICK(n) ((s16)timerGetFrameTicks() * (n) / 1000 << 6)
s32 func_8010FF5C(Crasher *a, Crasher *b);
s32 func_80124AF8(void *a, s32 b);
/* the way a car points, in rot; the other way round while it is upside down */
#define AIM_ROT(w, rot) { \
    if ((w)->owner->unkBA != 0) { \
        (rot).vx = -(w)->owner->unk738->rot.vx; \
        (rot).vy = (w)->owner->unk738->rot.vy; \
        (rot).vz = (w)->owner->unk738->rot.vz + 2048; \
    } else { \
        func_80125464(&(rot), &(w)->owner->unk738->rot); \
    } \
}
u8 func_8012B180(Weapons *w);
s32 func_801352C4(s32 a, s32 b, s32 c, s32 d);
s32 func_801355CC(void);
u8 func_8013B584(void);
s32 func_8013C958(s32 a, s32 b);
s32 func_80159C9C(s32 a, s32 *b, u32 c, s32 d);
s32 func_8016DC60(void);
s32 func_8016DE54(void);
s32 func_80179F50(AnimPlayer *a);
s32 func_801F54FC(void *a);
s32 func_801F5864(void *a, void *b, s32 c);
s32 func_801F5A0C(s32 a, s32 b);
s32 func_801F7F00(void *a);
s32 func_801F82C0(s32 *a, void *b, s32 c);
s32 func_801F8658(s32 *a, void *b, s32 c);
s32 func_801F8A78(void *a);
s32 func_801F8F70(s32 a, s32 b, s32 c);
s32 func_801FA4EC(void *a);
s32 renderNearPolys(void *a, u32 *b, s32 c);
s32 strcpy(void *a, void *b);
s32 func_800FFF7C(UDEC2 *p, Vec3 *out, s32 want);
s16 func_8012C64C(Weapons *w, s8 slot);
/* the ground and the things that belong to it */
#define IS_GROUND(id) ((id) == 1 || (id) == 1100 || (id) == 1130 || ((id) >= 500 && (id) <= 828))
u8 func_8014D388(U17DC *u, FocusTarget *t);
void func_800F0220(void *a, s32 b);
void func_800F029C(void *a, u8 b, u8 c, u8 d, s32 e, s32 f);
void func_800F03B8(struct RenderFrame *f, struct ModelRec *rec, s32 num, MATRIX *mats, MATRIX *lights);
void func_800F1684(struct RenderFrame *f, struct ModelRec *rec, s32 num, MATRIX *mats, MATRIX *lights);
void func_80102B34(Hud *h, s32 i, Vec3 *to);
void func_80102F48(Hud *h, s32 i);
void func_8010C098(Player *a);
void func_80110FC8(HdpPoints *a, HdpPoints *b, s32 na, s32 nb, s32 ida, s32 idb);
/* a point of a ribbon trail: where it is, and its two edges */
typedef struct TrailSeg {
    Vec3 pos;
    s32 unkC;
    SVECTOR unk10;
    SVECTOR unk18;
} TrailSeg;
void func_8011397C(void *a, s32 *b, s32 c);
void func_8011DA64(void);
void func_80122904(Game *arg0, Player *arg1);
void func_80126F0C(Game *g);
void func_80127FD0(Player *arg0);
void func_80128B24(Player *arg0);
void func_80128EF0(Player *arg0);
void func_80139994(void);
void func_8013C61C(s32 *arg0, s32 arg1, Vec3 *arg2, s32 arg3);
void func_8013F050(Player *arg0);
void func_8013F810(Player *arg0);
void func_80147DD0(UDEC *p);
void func_8014CB30(U17DC *arg0, FocusTarget *arg1);
void func_8014E9F4(U17DC *arg0, s32 arg1);
void func_8014F2CC(U17DC *p, s32 i);
void func_8014F35C(U17DC *u, s32 side);
extern Vec3 D_801B493C;
void func_801507E0(U17DC *arg0, s32 arg1);
void func_8015112C(U17DC *u, s32 side);
void func_80151B60(U17DC *arg0, s32 arg1);
void func_801526E4(U17DC *arg0, s32 arg1);
void func_80152EB0(U17DC *u, s32 side);
void func_801532DC(U17DC *t, s32 i);
void func_80153F38(U17DC *arg0);
void func_8016D9A0(s32 a);
void func_8016EB48(void *a, s32 b, s32 c, s32 d);

void func_80121664(Game *g, s32 n, u8 v);
void func_8010BCB0(Player *p);
#ifdef __cplusplus
}
#endif

#endif /* MAIN_H */
