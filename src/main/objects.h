#ifndef OBJECTS_H
#define OBJECTS_H

/* objects.cpp: objects of the level: loading, cameras, damage */
#include "main.h"

typedef struct Rec32
{
    s32 unk0;
    Vec3 pos;
    Obj *obj;   /* 0x10 */
    Obj *unk14;
    s32 unk18;
    s16 unk1C;
    s16 unk1E;
} Rec32;

typedef struct ObjShape
{
    u8 kind;
    u8 pad1[15];
    s32 size10;
    u8 pad14[12];
    s32 size20;
} ObjShape;

#ifdef __cplusplus
extern "C"
{
#endif

/* in this order, by address: the file lays its variables out in the order of their first declaration */
extern u_long D_801C32B0;
extern u_long D_801C32B4;

void func_8011425C(s32 a, s32 b);
void func_801143B0(void);
void func_801143B8(s32 kind, Obj *rec, s32 unused, s32 arg);
void func_801161F8(s32 v);
void func_80116204(Camera *cam, Car *cs, GamePath *path, s32 d, s32 id, s32 node);
void func_801168B4(Camera *cam, Vec3 *v, s32 c, s32 d);
void func_801174C8(UDEC2 *p, SVECTOR *rot);
u8 func_80117578(Flyer *p);
u8 func_80117AEC(Camera *c);
void func_80117F80(Flyer *f);
s32 func_80118174(UDEC2 *p, s32 at);
void func_801181F0(Flyer *f);
void func_80118484(Camera *c);
void func_801187A0(Flyer *f);
void func_80118980(Flyer *f);
void func_80118D04(Flyer *f);
void func_80118F78(Camera *c);
void func_801196F8(Camera *c);
void func_80119A4C(Camera *c);
void func_80119BBC(U309 *p);
void func_80119BF4(Camera *c);
void func_80119E24(void *p);
void func_80119F04(void *unused, Obj *o, s32 kind, void *arg);
void func_8011A0F4(void);
void func_8011A1D4(void);
void func_8011A1F8(Obj *o, void *b);
void func_8011A2A8(Obj *a, Vec3 *b, s16 c, u16 d, s32 e);
void func_8011A308(Rec32 *r, Obj *o, void *b);
void func_8011A430(Rec32 *r, Obj *o, Vec3 *pos, s16 c, u16 d, s32 e);
void func_8011A4AC(Rec32 *obj, Vec3 *a1, s32 damage, s32 cause);
void *func_8011ABF8(u8 *p);
u8 func_8011AC00(Obj *o);

#ifdef __cplusplus
}
#endif

#endif /* OBJECTS_H */
