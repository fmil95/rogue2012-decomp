#ifndef GREEK_H
#define GREEK_H

#include "game.h"

/* GREEK.BIN: types, prototypes and external globals */

#ifdef __cplusplus
extern "C" {
#endif

typedef struct PathNode {
    u8 pad0[0x8];
    s32 unk8;
    u8 padC[0x20 - 0xC];
} PathNode;

typedef struct Path {
    PathNode *nodes;
} Path;

/* the part of a driven object at its start (path following state) */
struct Driver {
    u8 pad0[0x1C];
    s16 unk1C;
    u8 pad1E[0x38 - 0x1E];
    Car *unk38;
    u8 pad3C[0x40 - 0x3C];
    Path *path;
    u8 pad44[0x58 - 0x44];
    s16 node;
    u8 pad5A[0x66 - 0x5A];
    u8 unk66;
    u8 unk67;
    u8 pad68[0x74 - 0x68];
};

/* second base at 0x74: converting a Statue * to Listener * is null-checked */
struct Statue : Driver, Listener {
    MATRIX mat;
    u8 pad98[0xB8 - 0x98];
    u8 unkB8[4];
    s32 unkBC;
    u8 padC0[0x260 - 0xC0];
    SVECTOR rot;
    u8 pad268[0x274 - 0x268];
    s32 unk274;
    s32 unk278;
    s32 pad27C;
    s32 unk280;
    u8 pad284[0x294 - 0x284];
    s32 unk294;
    s32 unk298;
    s32 pad29C;
    s32 unk2A0;
    u8 pad2A4[0x2AC - 0x2A4];
    s32 unk2AC;
    s32 pad2B0;
    s32 unk2B4;
    s32 unk2B8;
    u8 pad2BC[0x2C4 - 0x2BC];
    s32 unk2C4;
    u8 pad2C8[0x2E0 - 0x2C8];
    s16 unk2E0;
    u8 pad2E2[0x2EA - 0x2E2];
    s16 unk2EA;
    u8 pad2EC[0x2FE - 0x2EC];
    u16 unk2FE;
    u8 unk300;
    u8 pad301[0x318 - 0x301];
    Car *car;
    s32 pad31C;
    Obj *unk320;
    Obj *unk324;
    s32 unk328;
    s32 unk32C;
    s32 unk330;
    s32 unk334;
    s32 idx;
    s32 pad33C;
    s32 timer;
    s32 unk344;
    s32 unk348;
    u8 active;
    u8 pad34D[3];
};

void func_80100630(Statue *);
void func_8010FCF0(Player *, s32);
Car *func_80114368(Obj *);
void func_80116204(Statue *, Car *, void *, s32, s32, s32);
void func_801174C8(Statue *, s32);
void func_801181F0(Statue *);
s32 func_8012A0B8(s32, s32, Listener *, Vec3 *);
Player *func_801244FC(Game *, s32);
s32 func_80124A94(Game *, s32, s32 *);
void func_80125464(SVECTOR *, SVECTOR *);
void func_80125490(MATRIX *, MATRIX *);
void func_80125518(SVECTOR *, s32, s32, s32);
void func_8013CEA0(Sfx *, s32);
void func_8013CEBC(Sfx *, Vec3 *, s32);
void func_8013CF68(Sfx *);
void func_8015A05C(SVECTOR *, MATRIX *); /* RotMatrixYXZ */
void func_8016408C(s32 *);
void func_801683EC(Car *, void *, s32, MATRIX *, Vec3 *);
s32 func_80176C1C(s32, s32, s32);
s32 func_80176CBC(s32, s32, s32);
s16 func_80178A1C(void);

void func_801F551C(Statue *st, s32 idx);
void func_801F553C(Statue *st, Obj *obj, s32 type);
void func_801F565C(Statue *st);
void func_801F5E38(Statue *st);

#ifdef __cplusplus
}
#endif

#endif /* GREEK_H */
