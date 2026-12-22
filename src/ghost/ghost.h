#ifndef GHOST_H
#define GHOST_H

#include "game.h"

/* GHOST.BIN: types, prototypes and external globals */

#ifdef __cplusplus
extern "C"
{
#endif

typedef struct Ghost
{
    u8 pad0[4];
    u8 unk4;
    u8 unk5;
    s16 unk6;
    Obj *obj;
    Obj *unkC;
    Car *car;
} Ghost;

void func_8011BC6C(Vec3 *, Vec3 *, s32, s32, s32, s32);
s32 func_8012A0B8(s32, s32, void *, Vec3 *);
void func_8012376C(Game *, Car *, s32);
Player *func_801244FC(Game *, s32);
s32 func_80124A94(Game *, s32, s32 *);
void func_80124CF4(Vec3 *, Vec3 *, s32, s32, s32);
void func_801254DC(Vec3 *, s32, s32, s32);
void func_80125518(SVECTOR *, s32, s32, s32);
void func_8013C9C0(s32, s32, Vec3 *, s32);
void func_8013CAE0(s32, s32, Vec3 *);
void func_8013CEA0(Sfx *, s32);
void func_8013CEBC(Sfx *, Vec3 *, s32);
void func_8013CF68(Sfx *);
void func_801544FC(void *, Vec3 *, void *);
void func_8015A05C(SVECTOR *, MATRIX *); /* RotMatrixYXZ */
void func_80164F34(Obj *, Vec3 *, void *, s32, s32);
void func_8016D6BC(Obj *, s32);
s16 func_80176CBC(s16, s32, s32);

#ifdef __cplusplus
}
#endif

#endif /* GHOST_H */
