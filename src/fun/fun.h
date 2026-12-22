#ifndef FUN_H
#define FUN_H

#include "game.h"

/* FUN.BIN: types, prototypes and external globals */

#ifdef __cplusplus
extern "C"
{
#endif

/* a moving ride: speed and the position it drives */
typedef struct Mover
{
    s32 speed;
    Vec3 *pos;
} Mover;

/* ride spawn point read from the level */
typedef struct Spawn
{
    u8 unk0[2];
    u8 slot;
    u8 unk3;
    Vec3 pos;
} Spawn;

void func_8011A2A8(Obj *, s32, s32, s32, void (*)(s32, Obj *));
void func_8011BC6C(Vec3 *, Vec3 *, s32, s32, s32, s32);
Player *func_801244FC(Game *, s32);
s32 func_80124A94(Game *, s32, s32 *);
s32 func_80126E2C(Game *, s32);
void func_8013BDCC(s32, s32, s32);
void func_8013CAE0(s32, s32, Vec3 *);
void func_801544FC(void *, Vec3 *, void *);
void func_80164F34(Obj *, Vec3 *, void *, s32, s32);
int printf(const char *, ...); /* func_80154AEC */

void func_801F57C8(s32 arg0, Obj *obj);

#ifdef __cplusplus
}
#endif

#endif /* FUN_H */
