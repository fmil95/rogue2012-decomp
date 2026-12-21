#ifndef SANFRAN_H
#define SANFRAN_H

#include "game.h"

/* SANFRAN.BIN: types, prototypes and external globals */

#ifdef __cplusplus
extern "C" {
#endif

/* lifts a car into the air, swings it and drops it once it is shot down */
struct Hoist : Listener {
    s8 hp;
    u8 active;
    u8 dir; /* swing direction */
    u8 pad7[0xC - 0x7];
    s16 timer;
    u8 padE[0x10 - 0xE];
    Vec3 vel;
    Vec3 pos;
    u8 pad28[0x34 - 0x28];
    SVECTOR rot;
    MATRIX mat;
    Obj *obj;
    Obj *obj2;
    Car *car;
};

/* blast set piece, set off by shooting it */
struct Blast : Listener {
    s8 hp;
    u8 active;
    s16 timer;
    Vec3 vel;
    Vec3 pos;
    Obj *obj;
    Obj *obj2;
    Obj *debris;
    Car *car;
};

/* path-following state at the start of a driven object */
struct Driver {
    u8 pad0[0x38];
    Car *car;
    Car *target;
    void *path;
    u8 pad44[0x66 - 0x44];
    u8 unk66;
    u8 pad67[0x74 - 0x67];
};

/* racer driving the city circuit */
struct Racer : Driver, Listener {
    u8 pad78[0x278 - 0x78];
    s32 unk278;
    s32 pad27C;
    s32 unk280;
    u8 pad284[0x2C0 - 0x284];
    s32 kind;
    s32 unk2C4;
    u8 pad2C8[0x2D8 - 0x2C8];
    s32 unk2D8;
    u8 pad2DC[0x2E0 - 0x2DC];
    s16 unk2E0;
    u8 pad2E2[0x306 - 0x2E2];
    u8 unk306;
    u8 pad307[0x312 - 0x307];
    u8 unk312;
    u8 pad313[0x318 - 0x313];
    s32 idx;
    s32 unk31C;
    s32 timer;
    s32 unk324;
    s32 unk328;
    s32 unk32C;
};

/* particle returned by func_8011D40C */
typedef struct Particle {
    u8 pad0[0xC];
    Vec3 vel;
    u8 pad18[0x20 - 0x18];
    SVECTOR rot;
    u8 pad28[0x33 - 0x28];
    u8 unk33;
    u8 unk34;
    u8 unk35;
    u8 unk36;
    u8 unk37;
    u8 unk38;
    u8 pad39[0x3B - 0x39];
    u8 unk3B;
    u8 unk3C;
    u8 pad3D;
    u8 unk3E;
} Particle;

s32 func_800FF594(void *, Vec3 *);
Car *func_80114368(Obj *);
void func_80116204(Racer *, Car *, void *, s32, s32, s32);
void func_80119BBC(Racer *);
void func_80119BF4(Racer *);
void func_8011BC6C(Vec3 *, Vec3 *, s32, s32, s32, s32);
Particle *func_8011D40C(Vec3 *, s32, s32, s32);
s32 func_80122F24(Game *, Vec3 *, s32, s32 *);
Player *func_801244FC(Game *, s32);
s32 func_80124A94(Game *, s32, s32 *);
void func_80124CF4(Vec3 *, Vec3 *, s32, s32, s32);
void func_80124FC8(Vec3 *, Vec3 *, Vec3 *);
void func_80125050(Vec3 *, Vec3 *, Vec3 *);
s32 func_801250C8(Vec3 *, Vec3 *);
void func_80125130(Vec3 *, Vec3 *);
void func_801253C8(Vec3 *, Vec3 *);
void func_801254DC(Vec3 *, s32, s32, s32);
void func_80125518(SVECTOR *, s32, s32, s32);
s32 func_8012A0B8(s32, s32, Listener *, Vec3 *);
void func_8013BDCC(s32, s32, s32);
void func_8013BEA8(s32);
void func_8013CAE0(s32, s32, Vec3 *);
void func_8014A344(void *, s32, Vec3 *, SVECTOR *, s32, s32, s32, s32);
void func_801544FC(void *, Vec3 *, void *);
void func_8015A05C(SVECTOR *, MATRIX *); /* RotMatrixYXZ */
void func_801640EC(s16 *);
void func_80164F34(Obj *, Vec3 *, void *, s32, s32);
void func_8016D6BC(Obj *, s32);
void func_8016F740(MATRIX *, Vec3 *, Vec3 *);
s32 func_80176C1C(s32, s32, s32);
s32 func_80176CBC(s32, s32, s32);
s16 func_80178A1C(void);

void func_801F5EF8(Racer *rc, s32 idx);
void func_801F5F08(Racer *rc, Obj *obj, s32 kind);
void func_801F5FE8(Racer *rc);

#ifdef __cplusplus
}
#endif

#endif /* SANFRAN_H */
