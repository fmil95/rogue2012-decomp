#ifndef GAME_H
#define GAME_H

#include "common.h"

/* Types shared by the level overlays (FUN, GREEK, GHOST, ...).
 * The overlays were compiled as C++ (PsyQ 4.4 cc1plpsx, -O2 -fvolatile): the
 * sources are plain C-style code, wrapped in extern "C" so symbols keep their names. */

/* 12-byte vector: unlike PsyQ's VECTOR, it has no pad word */
typedef struct Vec3 {
    s32 vx, vy, vz;
} Vec3;

typedef struct SVECTOR {
    s16 vx, vy, vz, pad;
} SVECTOR;

typedef struct MATRIX {
    s16 m[3][3];
    s32 t[3];
} MATRIX;

/* level object: kind and type packed in the first halfword */
typedef struct Obj {
    union {
        u32 word;
        struct {
            u16 kind : 4;
            u16 type : 12;
            u8 unk2;
            u8 level : 7;
            u8 unk3_7 : 1;
        } f;
    } hdr;
    u8 state;
    u8 pad5[0x10 - 0x5];
    struct Obj *unk10;
    struct Obj *unk14;
} Obj;

#define OBJ_KIND(o) ((o)->hdr.word & 0xF)
#define OBJ_TYPE(o) ((o)->hdr.f.type)
#define OBJ_LEVEL(o) ((o)->hdr.f.level)

typedef struct Car {
    Obj *obj;
    u8 pad4[0x8 - 0x4];
    u8 unk8;
    u8 unk9;
    u8 padA[0xC - 0xA];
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

typedef struct Player {
    u8 pad0[0x8C];
    u8 unk8C;
    u8 pad8D[0xE0 - 0x8D];
    s32 unkE0;
    u8 padE4[0xF4 - 0xE4];
    s32 unkF4;
    u8 padF8[0x1E4 - 0xF8];
    Vec3 unk1E4; /* position */
    u8 pad1F0[0x1F8 - 0x1F0];
    s32 unk1F8;
    u8 pad1FC[0x208 - 0x1FC];
    Vec3 unk208;
    Vec3 unk214;
    Vec3 unk220;
    u8 pad22C[0x738 - 0x22C];
    Car *unk738;
    u8 pad73C[0x7B8 - 0x73C];
    s32 unk7B8;
    u8 pad7BC[0x7C4 - 0x7BC];
    s32 unk7C4;
    u8 pad7C8[0x7D0 - 0x7C8];
    s32 unk7D0;
    u8 pad7D4[0x7DC - 0x7D4];
    s32 score;
    u8 pad7E0[0x82A - 0x7E0];
    u8 unk82A;
    u8 pad82B[0x8B8 - 0x82B];
} Player;

typedef struct FocusTarget {
    u8 pad0[0x20];
    s32 unk20;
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
    u8 pad1C[0x22 - 0x1C];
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

typedef struct Game {
    u8 pad0[0x7D8];
    s32 unk7D8; /* game type */
    u8 pad7DC[0x164C - 0x7DC];
    Light lights[0x12F];
    u8 pad3C2C[0x3C44 - 0x3C2C];
    u8 unk3C44[0x496C - 0x3C44];
    u8 unk496C[0x6220 - 0x496C];
    u8 unk6220[0xB744 - 0x6220];
    Focus focus;
    Player players[10];
    u8 pad10EB8[0x1136C - 0x10EB8];
    Lane lanes[4]; /* AIRPORT: plane lanes (unkA, unkB busy; unk6 open) */
    u8 pad117DC[0x11D24 - 0x117DC];
    Car *unk11D24;
    u8 pad11D28[0x1240C - 0x11D28];
    Car *unk1240C[12];
    u8 pad1243C[0x12688 - 0x1243C];
    s32 unk12688;
    u8 pad1268C[0x1270C - 0x1268C];
    s32 unk1270C;
    u8 pad12710[0x12728 - 0x12710];
    s32 unk12728; /* cars in unk1240C */
    u8 pad1272C[0x12754 - 0x1272C];
    s32 unk12754;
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

#ifdef __cplusplus
}
#endif

#endif
