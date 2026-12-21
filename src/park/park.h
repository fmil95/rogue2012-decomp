#ifndef PARK_H
#define PARK_H

#include "game.h"

/* PARK.BIN: types, prototypes and external globals */

#ifdef __cplusplus
extern "C" {
#endif

/* car that drives a loop of four waypoints and can be knocked off */
struct Ride : Listener {
    s8 unk4;
    u8 unk5; /* knocked off, falling */
    s8 wp;   /* waypoint being driven to */
    s8 unk7; /* times knocked off */
    SVECTOR rot;
    MATRIX mat;
    Vec3 wps[4];
    Vec3 vel;
    Car *car;
};

/* what a gate rides up and down on */
typedef struct Lift {
    u8 pad0[4];
    Vec3 pos;
} Lift;

/* gate opened by driving through it */
struct Gate : Listener {
    s8 state;
    u8 pad5;
    s16 timer;
    s32 speed;
    Obj *obj;
    Lift *lift;
    Vec3 pos;
};

/* path-following state at the start of a driven object */
struct Driver {
    u8 pad0[0x38];
    Car *car;
    u8 pad3C[0x74 - 0x3C];
};

/* racer driving the park circuit */
struct Racer : Driver, Listener {
    u8 pad78[0x268 - 0x78];
    s32 unk268;
    u8 pad26C[0x278 - 0x26C];
    s32 unk278;
    s32 pad27C;
    s32 unk280;
    u8 pad284[0x2C0 - 0x284];
    s32 unk2C0;
    u8 pad2C4[0x2D4 - 0x2C4];
    s32 unk2D4;
    u8 pad2D8[0x2E0 - 0x2D8];
    s16 unk2E0;
    u8 pad2E2[0x318 - 0x2E2];
    s32 idx;
    s32 unk31C;
    s32 timer;
};

/* contact result of func_801683EC */
typedef struct Contact {
    s32 unk0;
    s32 hit;
    u8 pad8[0x188 - 0x8];
} Contact;

/* objects near a point, from func_801787D8 */
typedef struct NearList {
    s32 count;
    struct {
        s16 type;
        s16 pad;
        s32 unk4;
    } e[10];
} NearList;

void func_80116204(Racer *, Car *, void *, s32, s32, s32);
void func_801174C8(Racer *, SVECTOR *);
void func_80119BF4(Racer *);
void func_8011BC6C(Vec3 *, Vec3 *, s32, s32, s32, s32);
Car *func_80114368(Obj *);
s32 func_8012A0B8(s32, s32, Listener *, Vec3 *);
void func_8012376C(Game *, Car *, s32);
Player *func_801244FC(Game *, s32);
u8 func_80124A30(Game *, s32, s32 *);
s32 func_80124A94(Game *, s32, s32 *);
void func_80124CF4(Vec3 *, Vec3 *, s32, s32, s32);
s32 func_801250C8(Vec3 *, Vec3 *);
void func_80125130(Vec3 *, Vec3 *);
void func_801254DC(Vec3 *, s32, s32, s32);
void func_80125518(SVECTOR *, s32, s32, s32);
s32 func_80133040(void);
void func_8013BDCC(s32, s32, s32);
void func_8013BEA8(s32);
s32 func_8013C568(s32, Vec3 *);
void func_8013CAE0(s32, s32, Vec3 *);
void func_801544FC(void *, Vec3 *, void *);
void func_8015A05C(SVECTOR *, MATRIX *); /* RotMatrixYXZ */
void func_801683EC(Car *, Contact *, s32, MATRIX *, Vec3 *);
void func_8016D6BC(Obj *, s32);
void func_8016F740(MATRIX *, Vec3 *, Vec3 *);
s16 func_80176C1C(s16, s32, s32);
s32 func_80176CBC(s32, s32, s32);
void func_801787D8(Vec3 *, NearList *);
s16 func_80178A1C(void);

void func_801F57D0(Ride *r);
Vec3 *func_801F5848(Ride *r, s8 i);
void func_801F5A68(Ride *r);
void func_801F6628(Racer *rc, s32 idx);
void func_801F6638(Racer *rc, Obj *obj, s32 arg2);
void func_801F66F4(Racer *rc);

#ifdef __cplusplus
}
#endif

#endif /* PARK_H */
