#ifndef SOCAL_H
#define SOCAL_H

#include "game.h"

/* SOCAL.BIN: types, prototypes and external globals */

#ifdef __cplusplus
extern "C" {
#endif

/* path-following state at the start of a driven object */
struct Driver {
    u8 pad0[0x38];
    Car *car;
    u8 pad3C[0x74 - 0x3C];
};

/* racer driving the beach circuit */
struct Racer : Driver, Listener {
    u8 pad78[0x2C0 - 0x78];
    s32 unk2C0;
    u8 pad2C4[0x318 - 0x2C4];
    s32 idx;
    s32 unk31C;
    s32 timer;
};

/* the blimp, flying between two waypoints */
struct Blimp : Listener {
    s8 state; /* shot down, falling */
    s8 hits;
    s8 wp;
    u8 pad7;
    Vec3 wps[2];
    Vec3 vel;
    SVECTOR spin;
    Car *car;
};

/* the speedboat, circling four waypoints and leaping at players */
struct Boat : Listener {
    s8 active;
    s8 state; /* blown up, sinking */
    s8 jump;
    u8 chase;
    u8 splash;
    u8 target; /* player being chased */
    s8 wp;
    u8 padB;
    Vec3 wps[4];
    Vec3 vel;
    SVECTOR rot;
    MATRIX mat;
    Car *car;
};

/* the pier building */
struct Pier : Listener {
    s8 hp;
    s8 state;
    s16 timer;
    Obj *obj;
};

/* a sign that falls off its pole when shot */
struct Sign : Listener {
    s8 hp;
    s8 state;
    s8 swing;
    u8 pad7;
    s16 type;
    s16 unkA;
    s16 timer;
    s16 yaw;
    Vec3 vel;
    Vec3 pos;
    Vec3 tip;
    SVECTOR rot;
    MATRIX mat;
    Obj *obj;
    Car *car;
};

/* a vertex colour, copied as a word */
typedef union Color {
    u32 word;
    CVECTOR c;
} Color;

/* the water mesh: its vertex colours mark which tide band they belong to */
struct Mesh {
    u8 pad0[2];
    u8 dirty;
    u8 pad3[0xC - 0x3];
    u8 *prims;
    u8 pad10[0x12 - 0x10];
    u8 count;
};

/* a map object the tide moves: its position follows the header */
typedef struct Prop {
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
    Vec3 pos;
} Prop;

void func_8010FDC4(Player *, Vec3 *, s32);
Car *func_80114368(Obj *);
void func_80116204(Racer *, Car *, void *, s32, s32, s32);
void func_80119BF4(Racer *);
void func_8011B7D4(Vec3 *, s32, s32);
void func_8011BC6C(Vec3 *, Vec3 *, s32, s32, s32, s32);
void func_8012376C(Game *, Car *, s32);
Player *func_801244FC(Game *, s32);
s32 func_80124A94(Game *, s32, s32 *);
void func_80124CF4(Vec3 *, Vec3 *, s32, s32, s32);
void func_80124FC8(Vec3 *, Vec3 *, Vec3 *);
s32 func_80125094(Vec3 *, Vec3 *);
s32 func_801250C8(Vec3 *, Vec3 *);
void func_801250FC(Vec3 *, Vec3 *, Vec3 *);
void func_80125130(Vec3 *, Vec3 *);
void func_801253C8(Vec3 *, Vec3 *);
void func_80125420(Vec3 *, SVECTOR *);
void func_801254DC(Vec3 *, s32, s32, s32);
void func_80125504(SVECTOR *);
void func_80125518(SVECTOR *, s32, s32, s32);
s32 func_8012A0B8(s32, s32, Listener *, Vec3 *);
void func_8013BDCC(s32, s32, s32);
void func_8013CAE0(s32, s32, Vec3 *);
void func_8013CD5C(s32, s32, Vec3 *, s32);
void func_80148A00(Player *, s32);
void func_801544FC(void *, Vec3 *, void *);
void func_80159C1C(CVECTOR *, CVECTOR *, s32, s32, CVECTOR *);
void func_8015A05C(SVECTOR *, MATRIX *); /* RotMatrixYXZ */
void func_8016408C(s32 *);
void func_80164F34(Obj *, Vec3 *, SVECTOR *, s32, s32);
void func_8016D6BC(Obj *, s32);
void func_8016F740(MATRIX *, Vec3 *, Vec3 *);
s32 func_80176C1C(s32, s32, s32);
s32 func_80176CBC(s32, s32, s32);
s16 func_80178A1C(void);

void func_801F581C(Blimp *b);
Vec3 *func_801F5918(Blimp *b, s8 i);
void func_801F5AF8(Blimp *b);
void func_801F6630(Boat *bt);
Vec3 *func_801F6734(Boat *bt, s8 i);
void func_801F68C8(Boat *bt);
void func_801F69B4(Boat *bt);
void func_801F7C5C(Racer *rc, s32 idx);
void func_801F7C6C(Racer *rc, Obj *obj, s32 arg2);
void func_801F7D30(Racer *rc);

#ifdef __cplusplus
}
#endif

#endif /* SOCAL_H */
