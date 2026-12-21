#ifndef GAME_H
#define GAME_H

#include "common.h"
#include <sys/types.h>
#include <abs.h>    /* PsyQ: ABS() */
#include <libgte.h> /* PsyQ: SVECTOR, CVECTOR, MATRIX */

/* Types shared by the level overlays (FUN, GREEK, GHOST, ...).
 * The overlays were compiled as C++ (PsyQ 4.4 cc1plpsx, -O2 -fvolatile): the
 * sources are plain C-style code, wrapped in extern "C" so symbols keep their names. */

/* 12-byte vector: unlike PsyQ's VECTOR, it has no pad word */
typedef struct Vec3 {
    s32 vx, vy, vz;
} Vec3;

/* level object: kind and type packed in the first halfword */
typedef struct Obj {
    union {
        u32 word;
        struct {
            u32 kind : 4;
            u32 type : 12;
            u32 unk2 : 8;
            u32 level : 7;
            u32 unk3_7 : 1;
        } f;
    } hdr;
    u8 state;
    u8 pad5[0xC - 0x5];
    s32 unkC;
    struct Obj *unk10;
    struct Obj *unk14;
    struct Obj *unk18;
} Obj;

#define OBJ_KIND(o) ((o)->hdr.word & 0xF)
#define OBJ_TYPE(o) ((o)->hdr.f.type)
#define OBJ_LEVEL(o) ((o)->hdr.f.level)

typedef struct Car {
    Obj *obj;
    u8 pad4[0x8 - 0x4];
    u8 unk8;
    u8 unk9;
    u8 unkA;
    u8 padB;
    u8 unkC;
    u8 unkD;
    u8 padE[0x14 - 0xE];
    SVECTOR rot;
    Vec3 pos;
    MATRIX mat;
    s32 unk48;
    SVECTOR unk4C;
    SVECTOR unk54;
    SVECTOR unk5C;
} Car;

/* a player's weapon slots */
typedef struct Weapons {
    u8 pad0[0x43];
    s8 unk43[9];
    s8 unk4C[9];
} Weapons;

typedef struct Player {
    u8 pad0[0x7D];
    u8 unk7D;
    u8 pad7E;
    u8 unk7F;
    u8 pad80[0x86 - 0x80];
    u8 unk86;
    u8 pad87;
    u8 unk88;
    u8 pad89;
    u8 unk8A; /* alive */
    u8 unk8B;
    u8 unk8C;
    u8 pad8D[0x95 - 0x8D];
    u8 unk95;
    u8 unk96;
    u8 pad97[0x98 - 0x97];
    u8 unk98;
    u8 pad99[0x9A - 0x99];
    u8 unk9A;
    u8 pad9B[0x9F - 0x9B];
    u8 unk9F;
    u8 padA0[0xBA - 0xA0];
    u8 unkBA;
    u8 padBB[0xCC - 0xBB];
    s32 unkCC;
    u8 padD0[0xE0 - 0xD0];
    s32 unkE0;
    u8 padE4[0xF4 - 0xE4];
    s32 unkF4;
    u8 padF8[0x10C - 0xF8];
    s32 unk10C;
    u8 pad110[0x182 - 0x110];
    s16 unk182;
    u8 pad184[0x19E - 0x184];
    u8 unk19E;
    u8 pad19F[0x1E4 - 0x19F];
    Vec3 unk1E4; /* position */
    u8 pad1F0[0x1F8 - 0x1F0];
    s32 unk1F8;
    Vec3 unk1FC;
    Vec3 unk208;
    Vec3 unk214;
    Vec3 unk220;
    u8 pad22C[0x244 - 0x22C];
    Vec3 unk244;
    u8 pad250[0x254 - 0x250];
    s32 unk254;
    u8 pad258[0x264 - 0x258];
    Weapons weapons;
    u8 pad2B9[0x2D0 - 0x2B9];
    s32 unk2D0;
    u8 pad2D4[0x450 - 0x2D4];
    s32 unk450;
    u8 pad454[0x4FC - 0x454];
    Car *unk4FC;
    u8 pad500[0x508 - 0x500];
    s16 unk508;
    s16 unk50A;
    s16 unk50C;
    u8 pad50E[0x537 - 0x50E];
    u8 unk537;
    u8 pad538[0x6F0 - 0x538];
    s16 unk6F0;
    u8 pad6F2[0x704 - 0x6F2];
    s16 unk704;
    u8 pad706[0x738 - 0x706];
    Car *unk738;
    u8 pad73C[0x740 - 0x73C];
    struct Particle *unk740;
    u8 pad744[0x7B8 - 0x744];
    s32 unk7B8;
    u8 pad7BC[0x7C0 - 0x7BC];
    s32 unk7C0;
    s32 unk7C4;
    u8 pad7C8[0x7CC - 0x7C8];
    s32 unk7CC;
    s32 unk7D0;
    u8 pad7D4[0x7DC - 0x7D4];
    s32 score;
    u8 pad7E0[0x818 - 0x7E0];
    s32 unk818;
    u8 pad81C[0x82A - 0x81C];
    u8 unk82A;
    u8 pad82B[0x8B8 - 0x82B];
} Player;

typedef struct FocusTarget {
    u8 pad0[0x14];
    struct Car *unk14;
    u8 pad18[0x1C - 0x18];
    struct Player *unk1C;
    s32 unk20;
    u8 pad24[0x50 - 0x24];
    s16 unk50; /* model id */
    u8 pad52[0x5C - 0x52];
    s16 unk5C; /* part id */
} FocusTarget;

/* 0x20-byte entries in Game at 0x164C */
typedef struct Light {
    u8 pad0[0xC];
    s16 unkC;
    s16 unkE;
    u8 pad10[0x18 - 0x10];
    s16 unk18;
    u8 pad1A[0x1E - 0x1A];
    u8 unk1E;
    u8 pad1F;
} Light;

/* camera/focus state inside Game */
typedef struct Focus {
    u8 pad0[0xC];
    Vec3 *pos;
    struct FocusTarget *unk10;
    s32 unk14;
    s32 unk18;
    u8 pad1C[0x20 - 0x1C];
    u8 unk20;
    u8 unk21;
    u8 unk22;
    u8 pad23;
    s32 unk24[8];
} Focus;

/* 0x11C-byte entries in Game at 0x1136C (AIRPORT plane lanes) */
typedef struct Lane {
    u8 pad0[6];
    u8 unk6;
    u8 pad7[0xA - 0x7];
    u8 unkA;
    u8 unkB;
    u8 padC[0x11C - 0xC];
} Lane;

/* per-player values (func_801011E4) and a count walked by func_80108D60 */
typedef struct Stats {
    s32 vals[0xF3];
    s32 count;
} Stats;

typedef struct Game {
    u8 pad0[0x7D8];
    s32 unk7D8; /* game type */
    u8 pad7DC[0x164C - 0x7DC];
    Light lights[0x12F];
    u8 pad3C2C[0x3C44 - 0x3C2C];
    u8 unk3C44[0x496C - 0x3C44];
    u8 unk496C[0x6220 - 0x496C];
    Stats unk6220;
    u8 pad65F0[0xB744 - 0x65F0];
    Focus focus;
    Player players[10];
    u8 pad10EB8[0x1106D - 0x10EB8];
    u8 unk1106D;
    u8 pad1106E[0x1136C - 0x1106E];
    Lane lanes[4]; /* AIRPORT: plane lanes (unkA, unkB busy; unk6 open) */
    u8 pad117DC[0x11C08 - 0x117DC];
    Car *unk11C08;
    u8 pad11C0C[0x11D24 - 0x11C0C];
    Car *unk11D24;
    u8 pad11D28[0x1240C - 0x11D28];
    Car *unk1240C[12];
    u8 pad1243C[0x12688 - 0x1243C];
    s32 unk12688;
    u8 pad1268C[0x1270C - 0x1268C];
    s32 unk1270C;
    u8 pad12710[0x12728 - 0x12710];
    s32 unk12728; /* cars in unk1240C */
    s32 unk1272C;
    u8 pad12730[0x12754 - 0x12730];
    s32 unk12754;
    u8 pad12758[0x127AE - 0x12758];
    u8 unk127AE[2];
    u8 pad127B0[0x127E5 - 0x127B0];
    u8 unk127E5;
} Game;

/* what func_8012A0B8 registers: a 4-byte base, at the start of most level objects */
struct Listener {
    u8 unk0[4];
};

/* sound request filled in before func_8013BDCC */
typedef struct SoundReq {
    Vec3 *pos;
    s32 unk4;
    s32 id;
    s32 idx;
    s32 unk10;
    s32 unk14;
    s32 unk18;
} SoundReq;

/* positional sound emitter */
typedef struct Sfx {
    u8 pad[0x1C];
} Sfx;

#ifdef __cplusplus
extern "C" {
#endif

extern Game *D_801C34EC;
extern s32 D_801C34F0;
extern s32 D_801C34F4;
extern Vec3 D_801C3100;
extern SoundReq D_801C31CC;

int rand(void); /* func_80154ACC */

/* main executable engine functions (names from TM2-Decomp, docs/TM2_CARRYOVER.md) */
Car *dbInitCsForAModel(Obj *model); /* a coordinate system for a model */
Car *csAlloc(void);
void mathBoundSVector(SVECTOR *v);  /* wrap angles into [-2048, 2048) */
void mathBoundAngle(s32 *a);
void mathBoundSAngle(s16 *a);

#ifdef __cplusplus
}
#endif

#endif
