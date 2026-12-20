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
    u8 pad4[0xC - 0x4];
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

/* camera/focus state inside Game */
typedef struct Focus {
    u8 pad0[0xC];
    Vec3 *pos;
    u8 pad10[0x18 - 0x10];
    s32 unk18;
    u8 pad1C[0x24 - 0x1C];
    s32 unk24[8];
} Focus;

typedef struct Game {
    u8 pad0[0x3C44];
    u8 unk3C44[0x496C - 0x3C44];
    u8 unk496C[0xB744 - 0x496C];
    Focus focus;
    Player players[12];
    u8 pad11E68[0x12688 - 0x11E68];
    s32 unk12688;
} Game;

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

int rand(void); /* func_80154ACC */

#ifdef __cplusplus
}
#endif

#endif
