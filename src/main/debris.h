#ifndef DEBRIS_H
#define DEBRIS_H

/* debris.cpp: skid marks, the pieces that fly off */
#include "main.h"

typedef struct Rec28
{
    Car *cs;
    Obj *obj;
    struct Particle *unk8;
    Vec3 vel;
    SVECTOR rot;
    s16 unk20;
    u8 unk22;
    u8 unk23;
    s32 unk24;
} Rec28;

typedef struct U4E
{
    Vec3 unk0;
    Vec3 unkC;
    u8 pad18[0x4E - 0x18];
    u8 unk4E;
    u8 unk4F;
} U4E;

/* how each piece of a wreck starts out */
typedef struct DebrisDef
{
    SVECTOR pos;
    s8 color[3];
    u8 weight;
    u8 spin;
    u8 padD;
} DebrisDef;

#ifdef __cplusplus
extern "C"
{
#endif

extern DebrisDef D_801B439C[];

void func_8013D090(void);
void func_8013D134(Player *p);
void func_8013D7BC(Player *p, s32 i);
s32 func_8013DB18(Player *p, U4C *q);
void func_8013DBB4(Player *p, U4E *at, s32 i);
s32 func_8013DD50(Player *p, Wheel *w);
void func_8013E2D0(void *ot);
void func_8013E560(void);
void func_8013E598(Obj *o);
void func_8013E62C(void);
void func_8013E6C8(Rec28 *r);
void func_8013E77C(Vec3 *pos, MATRIX *m, s32 z, s32 row);
void func_8013ED18(void);

#ifdef __cplusplus
}
#endif

#endif /* DEBRIS_H */
