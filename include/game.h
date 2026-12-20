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
    u8 pad5[0x14 - 0x5];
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
} Car;

typedef struct Player {
    u8 pad0[0x1E4];
    u8 unk1E4[0x7B8 - 0x1E4];
    s32 unk7B8;
    u8 pad7BC[0x7D0 - 0x7BC];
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
    u8 pad14[0x18 - 0x14];
    s32 unk18;
    u8 pad1C[0x24 - 0x1C];
    s32 unk24[8];
} Focus;

typedef struct Game {
    u8 pad0[0x7D8];
    s32 unk7D8; /* game type */
    u8 pad7DC[0x164C - 0x7DC];
    Light lights[0x12F];
    u8 pad3C2C[0x3C44 - 0x3C2C];
    u8 unk3C44[0x496C - 0x3C44];
    u8 unk496C[0xB744 - 0x496C];
    Focus focus;
    Player players[12];
    u8 pad12028[0x1240C - 0x12028];
    Car *unk1240C[12];
    u8 pad1243C[0x12688 - 0x1243C];
    s32 unk12688;
    u8 pad1268C[0x12728 - 0x1268C];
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
