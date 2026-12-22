#ifndef CAMERA_H
#define CAMERA_H

/* camera.cpp: cameras */
#include "main.h"
#include "game_c.h"
#include "particles.h"
#include "world.h"

/* the figure a camera moves comes right behind it */
#define CAMERA_ANIM(c) ((AnimPlayer *)((c) + 1))

#define CAMERA_SMOKE(kind)                              \
    func_80124CF4(&at, &c->unk320->pos, 127, 127, 127); \
    func_8013CDD4((U298 *)D_801C34F4, &at);             \
    func_8011BC6C(&at, 0, 30, (kind), 0, 0)

#ifdef __cplusplus
extern "C"
{
#endif

extern s32 D_801B447C[2][26];

void func_8013FF74(void);
UnkB4 *func_8013FFD0(void);
UnkB4 *func_80140008(s32 i);
void func_8014002C(UnkB4 *p);
void func_80140444(UnkB4 *p);
void func_80140500(UnkB4 *p);
void func_80140564(void);
void func_80140720(void *a);
void func_80140A84(Camera *p);
void func_80140AE0(U320 *p, Obj *o);
void func_80140BA4(Player *p, Obj *o);
void func_80140BBC(Camera *cam, GamePath *path);
void func_80140D70(Camera *cam, Vec3 *v, s32 c, s32 d);
void func_80141270(Camera *c);
void func_8014245C(Camera *c);
void func_801425C8(Camera *c);
s32 func_801426A0(Camera *p);
s32 func_801426D0(Camera *p);
s32 func_80142700(Camera *p);
void func_80142730(Player *p, s32 on);
s32 func_80142754(Camera *c);
void func_801428A8(U428E4 *p);
void func_801428E4(U428E4 *p, Vec3 *v);

#ifdef __cplusplus
}
#endif

#endif /* CAMERA_H */
