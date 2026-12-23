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
#include <libpad.h>
#include <libcomb.h>

/* SLUS_006.43: what several files share: types, macros and small inlines. What a
 * file defines is declared in the header of its name.
 * Engine code shared with Twisted Metal 2 takes its names and field meanings from TM2-Decomp
 * (docs/TM2_CARRYOVER.md); layouts are Rogue Trip's own, read from its code. */

/* ---- hit detection ---- */

/* an object's hit points, after one leading word */
typedef struct HdpPoints
{
    s32 unk0;
    HdpPoint pts[1];
} HdpPoints;

/* ---- texture animation (layout as TM2's; the fields used so far are checked) ---- */

typedef union AnimHdr
{
    u32 word;
    struct
    {
#ifdef PLATFORM_PC
        /* MSVC would start a word at each change of type */
        u16 kind : 4;
        u16 type : 12;
        u8 unk2;
        u8 count : 7;
        u8 unk3_7 : 1;
#else
        u32 kind : 4; /* 3 timed frames, 9 step list */
        u32 type : 12;
        u8 unk2;
        u32 count : 7; /* frames */
        u32 unk3_7 : 1;
#endif
    } f;
} AnimHdr;

typedef struct Anim
{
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
typedef struct AnimSteps
{
    AnimHdr hdr;
    u8 cur;             /* 0x04 */
    u8 child_frame;     /* 0x05 */
    u8 trigger;         /* 0x06 */
    u8 pad7;
    struct Anim *child; /* 0x08 */
} AnimSteps;

/* ---- CD player ---- */

typedef struct CdPlayer
{
    s32 unk0;
    s32 track;    /* 0x04 */
    void **vtbl;  /* 0x08 */
} CdPlayer;

/* ---- game settings ---- */

typedef struct U1122D0
{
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
typedef struct RenderFrame
{
    void *ot;     /* 0x00 ordering table */
    void *prims;  /* 0x04 primitive buffer and its end */
    s32 unk8;
    void *end;
    DRAWENV draw; /* 0x10 */
    DISPENV disp; /* 0x6C */
} RenderFrame;

typedef struct UnkB4
{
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

typedef struct View
{
    s32 unk0;
    Car *unk4;
    Vec3 unk8;
    Vec3 unk14;
    u8 pad20[0x34 - 0x20];
} View;

typedef struct ViewEnv
{
    RenderFrame b[2];
} ViewEnv;

typedef struct Unk5C
{
    u8 pad0[0x5C];
} Unk5C;

typedef struct Unk3798
{
    u8 pad0[2];
    u8 unk2;
    u8 pad3;
    u8 unk4;
} Unk3798;

typedef struct U428E4
{
    s32 unk0;
    u8 unk4;
    Vec3 pos;
    s32 unk14;
} U428E4;

typedef struct HdpBand
{
    u32 max, min;
    void *hit;
} HdpBand;

/* objects by distance (levels of detail) */
typedef struct HdpBands
{
    AnimHdr hdr;
    Vec3 pos;      /* 0x04 */
    HdpBand band[1]; /* 0x10 */
} HdpBands;

/* one of the 5 light environments */
typedef struct LightEnv
{
    s32 unk0[3];
    MATRIX color;      /* 0x0C a light per column */
    MATRIX light;      /* 0x2C a direction per row */
    s32 angles[3][3];  /* 0x4C elevation, 0, azimuth */
} LightEnv;

/* a primitive: its packet follows a 12-byte head, whose second byte holds the length in words */
typedef struct SpriteSource
{
    u32 kind;
    s32 unk4;
    s32 unk8;
    u8 *prims;    /* 0x0C */
    u16 depth;    /* 0x10 fixed place in the ordering table, or 0 */
    u8 count;     /* 0x12 */
} SpriteSource;

typedef struct SpriteRect
{
    u8 u, v, w, h;
    u16 tpage, clut;
    u8 r, g, b, pad;
} SpriteRect;

typedef void (*HdpKindFn)(void);

typedef struct U74
{
    s32 unk0;
    s32 unk4;
    u8 pad8[0x74 - 0x8];
    s32 unk74;
    s32 unk78;
    s32 unk7C;
} U74;

typedef struct U6C
{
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

typedef struct U33
{
    u8 pad0[4];
    s32 unk4;
    u8 pad8[0x33 - 0x8];
    u8 unk33;
} U33;

typedef struct Rec14
{
    s32 unk0[5];
} Rec14;

typedef struct U18
{
    s32 unk0;
    u8 pad4[0x10 - 0x4];
    s32 unk10;
    s32 unk14;
    s16 unk18;
} U18;

/* where func_80167698 adds a string: the ordering table entry and the next free primitive */
typedef struct TextPrims
{
    u_long *ot;
    s32 unk4;
    u8 *prim;
} TextPrims;

/* Places on a screen that can be wider than the PS1's 320 pixels: in a level, a port can show more at the
 * sides (PLATFORM_PC: view.cpp). What is written for 320 keeps its distance to the middle or to the right
 * side. HUD_SIDE (with no ; after it) moves what the display draws from there on, up to the next one. */
#ifdef PLATFORM_PC
typedef enum HudSide
{
    HUD_LEFT, /* and what follows something in the world */
    HUD_TOP,  /* the messages between the map and the right side */
    HUD_RIGHT,
    HUD_SIDES
} HudSide;
extern s32 rt_wide_extra;  /* how much wider than 320 a level is */
extern s32 rt_wide_frozen; /* a menu over the last frame of a level: its (0, 0) is where 320 pixels in the middle start */
#define SCREEN_W          (320 + rt_wide_extra)
#define AT_MIDDLE(x)      ((x) + rt_wide_extra / 2)
#define WIDER(x)          ((x) * SCREEN_W / 320)
#define FROZEN_LEFT(x)    ((x) - rt_wide_frozen / 2)
#define FROZEN_RIGHT(x)   ((x) + rt_wide_frozen / 2)
/* a title that is right of the middle only to stay clear of the map: in the middle when there is room */
#define FROZEN_TITLE(x)   ((x) - (rt_wide_frozen / 2 < (x) - 160 ? rt_wide_frozen / 2 : (x) - 160))
#define HUD_BEGIN(f, i)   rtHudBegin((RenderFrame *)(f), i);
#define HUD_SIDE(f, side) ot = ((TextPrims *)(f))->ot = rtHudSide(side);
#ifdef __cplusplus
extern "C"
{
#endif
void viewWide(s32 on);
void rtHudBegin(RenderFrame *f, s32 view);
u_long *rtHudSide(HudSide side);
#ifdef __cplusplus
}
#endif
#else
#define SCREEN_W          320
#define AT_MIDDLE(x)      x
#define WIDER(x)          x
#define FROZEN_LEFT(x)    x
#define FROZEN_RIGHT(x)   x
#define FROZEN_TITLE(x)   x
#define HUD_BEGIN(f, i)
#define HUD_SIDE(f, side)
#endif

/* an animation being played */
typedef struct AnimPlayer
{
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

typedef struct U20
{
    u8 pad0[0x20];
    s32 unk20;
} U20;

typedef struct U2
{
    u8 pad0[2];
    u8 unk2;
    u8 pad3;
    u8 unk4;
} U2;

/* a stretch of a path: position and size */
typedef struct PathNode
{
    s32 x, y, z;
    s32 w, h;
    s16 exits[28];  /* 0x14 the point of this node that leads to node i */
    s16 unk4C;
    s8 via[28];     /* 0x4E the node it goes through, or -1 */
} PathNode;

typedef struct Rec20
{
    u8 pad0[0x1C];
    u8 unk1C;
    u8 pad1D[3];
} Rec20;

typedef struct Rec84
{
    u8 pad0[0x14];
    s16 unk14[27];
    s16 unk4A;
    s16 unk4C;
    s8 unk4E[27];
    u8 pad69[0x84 - 0x69];
} Rec84;

typedef struct U24
{
    u8 pad0[0x24];
    s32 unk24;
} U24;

typedef struct U309
{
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

typedef struct ObjHead
{
    u8 pad0[2];
    u8 unk2;
    u8 pad3[0xC - 3];
    s32 *prims;
    u8 pad10[2];
    u8 unk12;
    u8 pad13[0x24 - 0x13];
} ObjHead;

typedef struct ObjNode
{
    u8 pad0[3];
    u8 unk3;
    u8 unk4;
    u8 pad5[0x18 - 5];
    s32 *unk18;
} ObjNode;

typedef struct Rec12
{
    s32 unk0;
    s32 unk4;
    s32 unk8;
} Rec12;

typedef struct Marker
{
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

typedef struct U7D0
{
    s32 *unk0[250];
    s32 unk3E8[250];
    s32 unk7D0;
} U7D0;

/* raw data of a controller port */
typedef union PadRec
{
    s32 w[9];
    u8 b[36];
} PadRec;

typedef struct Rec18
{
    s32 unk0;
    s32 unk4;
    s32 unk8;
    s32 unkC;
    s16 unk10;
    s16 unk12;
    s32 unk14;
} Rec18;

typedef struct Rec8
{
    s16 unk0, unk2, unk4, unk6;
} Rec8;

/* the way to a point of a path */
typedef struct PathStep
{
    Vec3 ofs;
    s32 dist; /* 0x0C */
    s32 unk10;
    s16 yaw, pitch; /* 0x14 */
} PathStep;

typedef struct UDEC
{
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

typedef struct U47C
{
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

typedef struct U17DC
{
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
    struct
    {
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

typedef struct U4C
{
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

typedef struct U25C
{
    u8 pad0[0x254];
    s32 unk254;
    s32 unk258;
    s32 unk25C;
    s32 unk260;
} U25C;

typedef struct AnimClip
{
    u8 frames;
    u8 length; /* in quarter frames */
    u8 pad2[2];
    MATRIX m[1]; /* one for each part of each frame */
} AnimClip;

typedef struct U1C
{
    u8 pad0[8];
    s32 unk8;
    s32 unkC;
    u8 parts;     /* 0x10 */
    u8 pad11;
    u8 clip;      /* 0x12 the one playing, 0xFF for none */
    u8 count;     /* 0x13 */
    s32 unk14;
    union
    {
        s32 unk18[1];  /* offsets until the file is loaded */
        AnimClip *clips[1];
    };
} U1C;

typedef struct U14B
{
    u8 unk0; /* it hit something */
    u8 unk1;
    u16 unk2; /* model id of what it hit */
    s32 unk4;
    Vec3 normal; /* 0x08 */
    s32 unk14;
    u8 pad18[0x20 - 0x18];
} U14B;

typedef struct PathDir
{
    u8 pad0[0x10];
    s32 dist;
    u8 pad14[4];
    s16 yaw;
    s16 pitch;
} PathDir;

typedef struct Rec4B
{
    s16 unk0;
    u8 unk2;
    u8 pad3;
} Rec4B;

/* something that follows a path */
typedef struct UDEC2
{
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

typedef struct UNear
{
    s32 unk0;
    Vec3 pos;
    s32 dist;  /* 0x10 */
    s32 unk14;
    s16 id;    /* 0x18 */
} UNear;

typedef struct U5C
{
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

typedef struct U15C
{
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

typedef struct Cycle
{
    s32 cur;
    s32 max;
} Cycle;

typedef struct U298
{
    s32 bank[0x99];
    s32 unk264;
    u8 pad268[0x298 - 0x268];
    Cycle unk298;
} U298;

typedef struct U320
{
    u8 pad0[0x30];
    Vec3 *unk30;
    u8 pad34[0x3C - 0x34];
    Car *unk3C;
    u8 pad40[0x74 - 0x40];
    s32 unk74[(0x320 - 0x74) / 4];
    Car *unk320;
} U320;

typedef struct InterpVal
{
    u8 pad0[0x14];
    s32 unk14;
    s32 unk18;
} InterpVal;

typedef struct Interp
{
    u8 pad0[2];
    u8 active;
    u8 pad3;
    InterpVal v;
} Interp;

typedef struct Spray
{
    s32 unk0;
    s32 unk4;
    s32 unk8;
    s32 unkC;
    SVECTOR unk10[2];
    SVECTOR unk20[2];
    SVECTOR unk30;
    SVECTOR unk38;
} Spray;

typedef struct U25A
{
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

typedef struct SfxDue
{
    s32 id;
    Vec3 pos;
    s32 unk10;
    s32 unk14;
    u16 flags;
} SfxDue;

typedef struct PlaneTri
{
    MATRIX mat;
} PlaneTri;

typedef struct PlaneSet
{
    u8 count;
    u8 unk1;
    u16 size;
    PlaneTri tri[1];
} PlaneSet;

typedef struct HdpSplit
{
    u8 pad0[3];
    u8 count;
    void *unk4;
    void *unk8;
    PlaneSet sets[1];
} HdpSplit;

typedef struct U210
{
    u8 pad0[0x210];
    s32 unk210;
    u8 pad214[0x7C4 - 0x214];
    s32 unk7C4;
    u8 pad7C8[0x820 - 0x7C8];
    u8 unk820;
} U210;

typedef struct ClutSrc
{
    struct
    {
        u32 kind : 4;
        u32 type : 12;
        u32 unk2 : 8;
        u32 unk3 : 8;
    } hdr;
    s32 unk4;
    s32 unk8;
    POLY_FT3 *prim;
} ClutSrc;

typedef struct Trail
{
    u8 pad0[0xC];
    struct
    {
        Vec3 pos;
        u8 padC[0x34];
    } rec[9];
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

typedef struct Icon
{
    SPRT sprt[2][2];
    DR_MODE mode[2][2];
} Icon;

#define MIN(a, b) ((a) < (b) ? (a) : (b))

typedef struct HitOut
{
    s8 unk0;
    s8 kind;
    s16 id;
    s32 depth;
} HitOut;

typedef struct ObjRef
{
    u8 pad0[0x10];
    ObjNode *unk10;
    ObjHead *unk14;
} ObjRef;

/* what the hit tests share in the scratchpad */
typedef struct HdpSpad
{
    s32 unk0;
    s32 unk4;
    HitOut *hit;
    u8 padC[0x10 - 0xC];
    union
    {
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
typedef struct DrawSpad
{
    u8 pad0[0x60];
    DR_MODE plain; /* the frame's own texture window */
    DR_MODE unk6C;
} DrawSpad;

#define DRAW_SPAD ((DrawSpad *)PSX_SPAD(0x1F800000))
#define HDP_SPAD  ((HdpSpad *)PSX_SPAD(0x1F800000))

typedef struct Flyer
{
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

typedef struct SpriteObj
{
    u16 unk0;
    u8 unk2;
    u8 unk3;
    SVECTOR *verts;
    s32 unk8;
    u8 *prims;
    u8 pad10[2];
    u8 count;
} SpriteObj;

typedef struct SoundBank
{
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

typedef struct LightRec
{
    s32 unk0;
    u16 len;
#ifdef PLATFORM_PC
    u16 unk6 : 4, unk7 : 12; /* a matrix (ModelRec) */
#else
    u8 unk6;
    u8 unk7;
#endif
    Vec3 unk8;
} LightRec;
#ifdef PLATFORM_PC
#define RENDER_MATRICES 1024
#endif

typedef struct Zap
{
    s32 unk0;
    Vec3 pos;
    u8 pad10[6];
    s16 unk16;
    Player *unk18;
} Zap;

typedef struct WeaponStat
{
    s16 unk0;
    s16 unk2;
    s16 unk4;
    s16 unk6;
    u8 unk8;
} WeaponStat;

typedef struct Hud
{
    s32 mode[2];
    struct
    {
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
#ifndef PLATFORM_PC /* no size */
    u8 pad1DEC[0x1DEC - 0x1DEC];
#endif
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

typedef struct Quad
{
    s32 v[4];
} Quad;

typedef struct VEntry
{
    u16 delta;
    s16 pad;
    void (*fn)(void *, s32);
} VEntry;

typedef struct Node
{
    u16 type;
    u8 unk2;
    u8 count;
    u8 car;
    u8 pad5[7];
    struct Node *kids[3];
    struct Node *parts[3];
} Node;

struct PrimCtx;

struct WorldPrim;

struct ModelRec;

struct RenderFrame;

/* an entry of a C++ virtual function table, as the compiler lays it out */
typedef void (*CdFn)(void *p, s32 a, s32 b, s32 c);

typedef struct CdVEntry
{
    s16 delta;
    s16 index;
    CdFn fn;
} CdVEntry;

/* a one word message of the link menus */
typedef union LinkMsg
{
    struct
    {
        u32 sum : 8;
        u32 op : 8;
        u32 arg : 8;
        u32 arg2 : 8;
    } m;
    struct
    {
        u32 sum : 8;
        u32 op : 8;
        u32 port : 8;
        u32 idx : 4;
        u32 val : 4;
    } map;
    u8 b[4];
} LinkMsg;

typedef struct HdpSphere
{
    AnimHdr hdr;
    Vec3 pos;
    s32 r;
    s32 unk14;
    void *hit[1];
} HdpSphere;

typedef struct HdpMove
{
    AnimHdr hdr;
    Vec3 pos;
    void *hit[1];
} HdpMove;

typedef struct HdpTurn
{
    AnimHdr hdr;
    MATRIX mat;
    void *hit[1];
} HdpTurn;

typedef struct HdpSteps
{
    AnimHdr hdr;
    u8 at;
    u8 pad5[3];
    s32 unk8;
    void *hit[1];
} HdpSteps;

typedef struct HdpFrames
{
    AnimHdr hdr;
    s32 unk4[2];
    u8 at;
    u8 padD[0xF];
    s32 unk1C;
    void *hit[1];
} HdpFrames;

typedef struct HdpScale
{
    AnimHdr hdr;
    s32 shift;
    void *hit[1];
} HdpScale;

/* one of the two cars of a crash: what goes in and how it comes out */
typedef struct Crasher
{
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

#ifdef __cplusplus
extern "C"
{
#endif

static inline s32 animStepsAtTrigger(AnimSteps *s);

static inline GamePathPt *pathPt(s32 i, GamePath *path) { return &path->pts[i]; }

static inline UDEC2 *UdecFollower(UDEC *a) { return a != 0 ? (UDEC2 *)&a->unk4 : 0; }

static inline s32 cycleNext(Cycle *c)
{
    c->cur++;
    if (c->cur > c->max)
    {
        c->cur = 1;
    }
    return c->cur;
}

static inline AiPlayer *GameAi(Game *g, s32 i) { return &g->ais[i]; }

static inline Player *GamePlayer(Game *g, s32 i) { return g->players + i; }

static inline void copyVec3(Vec3 *to, Vec3 *from)
{
    to->vx = from->vx;
    to->vy = from->vy;
    to->vz = from->vz;
}

/* the next sound */
static inline void soundSetId(s32 id) { D_801C31CC.id = id; }

/* the next sound comes from pos */
static inline void soundSetPos(Vec3 *pos)
{
    D_801C3100.vx = pos->vx;
    D_801C3100.vy = pos->vy;
    D_801C3100.vz = pos->vz;
    D_801C31CC.pos = &D_801C3100;
}

#ifdef __cplusplus
}
#endif

#endif /* MAIN_H */
