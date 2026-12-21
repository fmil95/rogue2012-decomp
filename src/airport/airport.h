#ifndef AIRPORT_H
#define AIRPORT_H

#include "game.h"

/* AIRPORT.BIN: types, prototypes and external globals */

#ifdef __cplusplus
extern "C" {
#endif

/* path-following state at the start of a driven object */
struct Driver {
    u8 pad0[0x38];
    Car *car;
    u8 pad3C[0x74 - 0x3C];
};

/* racer driving the airport circuit */
struct Racer : Driver, Listener {
    u8 pad78[0x268 - 0x78];
    s32 unk268;
    u8 pad26C[0x278 - 0x26C];
    s32 unk278;
    s32 pad27C;
    s32 unk280;
    u8 pad284[0x2C0 - 0x284];
    s32 unk2C0;
    u8 pad2C4[0x2E0 - 0x2C4];
    s16 unk2E0;
    u8 pad2E2[0x318 - 0x2E2];
    s32 idx;
    s32 unk31C;
    s32 timer;
};

/* the plane that taxis a loop of twelve waypoints */
struct Plane : Listener {
    s8 route;
    s8 hp;
    s8 state;
    s8 unk7;
    u8 shot[2]; /* doors shot off */
    s8 unkA;
    s8 unkB;
    s8 wp;   /* waypoint being driven to */
    s8 next; /* route to take next */
    s16 unkE;
    s16 unk10;
    Vec3 wps[12];
    Vec3 vel;
    SVECTOR spin;
    SVECTOR rot;
    MATRIX mat;
    Car *car;
    Car *unkE4;
    Car *door[2];
    Vec3 doorVel[2];
    SVECTOR doorRot[2];
    Obj *unk118;
};

/* the tower that topples when shot */
struct Tower : Listener {
    s8 hp;
    s8 state;
    s16 timer;
    Vec3 vel;
    SVECTOR spin;
    MATRIX unk1C;
    Vec3 vel2;
    MATRIX mat2;
    u8 pad68[0x88 - 0x68];
    Car *car;
    Car *car2;
    Obj *obj;
};

/* engine sound shared by the planes: the nearest one wins */
typedef struct Engine {
    s32 unk0;
    Vec3 pos;
    s32 dist;
    s32 on;
    s16 unk18;
    s32 vol;
    s32 pitch;
    s32 horn;
} Engine;

/* particle returned by func_8011D40C */
typedef struct Particle {
    u8 pad0[0xC];
    Vec3 vel;
    u8 pad18[0x20 - 0x18];
    SVECTOR rot;
    u8 pad28[0x2C - 0x28];
    s8 unk2C;
    s8 unk2D;
    s8 unk2E;
    u8 pad2F[0x32 - 0x2F];
    u8 unk32;
    u8 unk33;
    u8 unk34;
    u8 unk35;
    s8 unk36;
    u8 unk37;
    u8 unk38;
    u8 pad39[0x3B - 0x39];
    u8 unk3B;
    u8 unk3C;
    u8 pad3D;
    u8 unk3E;
} Particle;

Car *func_80114368(Obj *);
void func_80116204(Racer *, Car *, void *, s32, s32, s32);
void func_80119BF4(Racer *);
void func_8011BC6C(Vec3 *, Vec3 *, s32, s32, s32, s32);
Particle *func_8011D40C(Vec3 *, s32, Car *, s32);
void func_8011D5A0(Vec3 *, s32, s32, s32, s32, s32, s32, s32, s32, s32);
void func_8012376C(Game *, Car *, s32);
Player *func_801244FC(Game *, s32);
s32 func_80124A94(Game *, s32, s32 *);
void func_80124CF4(Vec3 *, Vec3 *, s32, s32, s32);
s32 func_801250C8(Vec3 *, Vec3 *);
void func_80125130(Vec3 *, Vec3 *);
void func_801251C0(Vec3 *, SVECTOR *);
void func_801253C8(Vec3 *, Vec3 *);
void func_801254DC(Vec3 *, s32, s32, s32);
void func_80125518(SVECTOR *, s32, s32, s32);
s32 func_8012A0B8(s32, s32, Listener *, Vec3 *);
s32 func_80133040(void);
void func_8013BDCC(s32, s32, s32);
void func_8013BEA8(s32);
s32 func_8013C568(s32, Vec3 *);
void func_8013C9C0(s32, s32, Vec3 *, s32);
void func_8013CAE0(s32, s32, Vec3 *);
void func_801544FC(void *, Vec3 *, void *);
void func_8015367C(void *, Vec3 *);
void func_8015A05C(SVECTOR *, MATRIX *); /* RotMatrixYXZ */
void func_80159CCC(MATRIX *, MATRIX *);
void func_80164F34(Obj *, Vec3 *, SVECTOR *, s32, s32);
void func_8016D6BC(Obj *, s32);
void func_8016F740(MATRIX *, Vec3 *, Vec3 *);
s16 func_80176C1C(s16, s32, s32);
s32 func_80176CBC(s32, s32, s32);
s16 func_80178A1C(void);
u32 func_80178A70(void);
void func_8016408C(s32 *);

void func_801F5570(Racer *rc, s32 idx);
void func_801F5580(Racer *rc, Obj *obj, s32 arg2);
void func_801F56A0(Racer *rc);
void func_801F75B8(Plane *p);
Vec3 *func_801F7630(Plane *p, s8 i);
void func_801F7858(Plane *p, s16 side);
void func_801F7984(Plane *p);
void func_801F7FF0(Plane *p);
void func_801F82CC(Engine *e, Vec3 *pos, s32 speed, s32 horn);
void func_801F88C4(Tower *t);

#ifdef __cplusplus
}
#endif

#endif /* AIRPORT_H */
