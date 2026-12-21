#ifndef DC_H
#define DC_H

#include "game.h"

/* DC.BIN: types, prototypes and external globals */

#ifdef __cplusplus
extern "C" {
#endif

/* path-following state at the start of a driven object */
struct PathPt {
    Vec3 pos;
    u8 padC[0x20 - 0xC];
};

struct Path {
    PathPt *pts;
};

struct Driver {
    s32 active;
    s32 unk4;
    u8 unk8[8];
    s32 unk10;
    s32 unk14;
    u8 pad18[0x1C - 0x18];
    s16 unk1C;
    s16 unk1E;
    s16 unk20;
    u8 pad22[0x30 - 0x22];
    Vec3 *dest;
    u8 pad34[0x38 - 0x34];
    Car *car;
    Car *target;
    Path *path;
    u8 pad44[0x54 - 0x44];
    s32 unk54;
    s16 unk58;
    s16 unk5A;
    u8 pad5C[0x66 - 0x5C];
    u8 unk66;
    u8 unk67;
    u8 pad68[0x74 - 0x68];
};

/* contact result of func_801683EC */
typedef struct Contact {
    s32 unk0;
    s32 hit;
    u8 pad8[0x10 - 0x8];
    s32 unk10;
    u8 pad14[0x1C - 0x14];
    s16 type;
    u8 pad1E[0x22 - 0x1E];
    s16 id;
    u8 pad24[0x188 - 0x24];
} Contact;

/* something with a matrix at 4 */
typedef struct Model {
    u8 pad0[4];
    MATRIX mat;
} Model;

/* a driven object riding a path */
struct Rider : Driver, Listener {
    MATRIX mat;
    u8 pad98[0xB8 - 0x98];
    Contact contact;
    u8 pad240[0x248 - 0x240];
    Vec3 unk248;
    u8 pad254[0x260 - 0x254];
    SVECTOR rot;
    u8 pad268[0x274 - 0x268];
    s32 unk274;
    s32 unk278;
    s32 unk27C;
    s32 unk280;
    u8 pad284[0x294 - 0x284];
    s32 unk294;
    s32 unk298;
    s32 unk29C;
    s32 unk2A0;
    u8 pad2A4[0x2AC - 0x2A4];
    s32 unk2AC;
    u8 pad2B0[0x2B4 - 0x2B0];
    s32 unk2B4;
    s32 unk2B8;
    u8 pad2BC[0x2C0 - 0x2BC];
    s32 unk2C0;
    s32 unk2C4;
    u8 pad2C8[0x2E0 - 0x2C8];
    s16 unk2E0;
    u8 pad2E2[0x2E6 - 0x2E2];
    s16 unk2E6;
    u8 pad2E8[0x2EA - 0x2E8];
    s16 unk2EA;
    s16 unk2EC;
    u8 pad2EE[0x2FE - 0x2EE];
    s16 unk2FE;
    u8 unk300;
    u8 pad301[0x318 - 0x301];
};

/* the racers */
struct Racer : Rider {
    SVECTOR unk318; /* rotors */
    SVECTOR unk320;
    Car *car2;
    Obj *unk32C;
    Model *unk330;
    Model *unk334;
    Model *unk338;
    Model *unk33C;
    s32 unk340;
    s32 unk344;
    s32 unk348;
    s32 unk34C;
    s32 unk350;
    s32 mode;
    u8 pad358[0x35C - 0x358];
    s32 unk35C;
    s32 unk360;
    s32 timer;
    s32 idx;
    s32 unk36C;
    s32 unk370;
    s16 unk374;
    s16 unk376;
    s16 unk378;
    s16 unk37A;
    u8 unk37C;
    u8 pad37D;
    u8 unk37E;
    u8 unk37F;
    u8 unk380;
    u8 unk381;
    u8 pad382[0x384 - 0x382];
};

void func_800FECB4(Path *, Vec3 *, s16, void *);
void func_800FF890(Driver *, Car *, void *);
void func_800FF8B8(Driver *, s16);
void func_800FF9C8(Driver *);
void func_800FFB58(Driver *, s32);
void func_80100630(Rider *);
void func_8010FCF0(Player *, s32);
void func_80116204(Rider *, Car *, void *, s32, s32, s32);
void func_801174C8(Rider *, SVECTOR *);
void func_80117F80(Rider *);
void func_80119BF4(Rider *);
void func_8011D704(Vec3 *);
void func_801181F0(Rider *);
s32 func_80122F24(Game *, Vec3 *, s32, s32 *);
s32 func_80123694(Game *, Car *);
void func_801241AC(Vec3 *, s32, Car *, Vec3 *);
Driver *func_8012468C(Game *, Vec3 *, Car *);
void func_80125464(SVECTOR *, SVECTOR *);
void func_80125490(MATRIX *, MATRIX *);
void func_8013CEBC(void *, Vec3 *, s32);
s32 func_8015A62C(s32, s32); /* ratan2 */
s32 func_8011BC6C(Vec3 *, Vec3 *, s32, s32, s32, s32);
void func_8011FE34(Game *, s32, s32);
Car *func_80114368(Obj *);
s32 func_8012A0B8(s32, s32, Listener *, Vec3 *);
void func_8012376C(Game *, Car *, s32);
Player *func_801244FC(Game *, s32);
s32 func_80124A94(Game *, s32, s32 *);
void func_80124CF4(Vec3 *, Vec3 *, s32, s32, s32);
void func_80124FC8(Vec3 *, Vec3 *, Vec3 *);
void func_8010B62C(void *, s32, s32);
void func_80125050(Vec3 *, Vec3 *, void *);
Focus *func_80124CBC(Game *);
void func_8012A154(s32, SVECTOR *, s32, s32, s32, s32);
void func_801253F4(SVECTOR *, Vec3 *);
void func_80144150(Player *);
void func_80148A00(Player *, s32);
void func_801640EC(s16 *);
s32 func_801250C8(Vec3 *, Vec3 *);
void func_80125130(Vec3 *, Vec3 *);
void func_801253C8(Vec3 *, Vec3 *);
void func_801254DC(Vec3 *, s32, s32, s32);
void func_80125518(SVECTOR *, s32, s32, s32);
void func_8013BDCC(s32, s32, s32);
void func_8013BEA8(s32);
s32 func_8013C568(s32, Vec3 *);
void func_8013CAE0(s32, s32, Vec3 *);
void func_8013CEA0(void *, s32);
void func_8013CF68(void *);
void func_801544FC(void *, Vec3 *, void *);
void func_8014A344(void *, s32, Vec3 *, SVECTOR *, s32, s32, s32, s32);
void func_8015A05C(SVECTOR *, MATRIX *); /* RotMatrixYXZ */
void func_8016408C(s32 *);
void func_80164F34(Obj *, Vec3 *, SVECTOR *, s32, s32);
void func_8016D6BC(Obj *, s32);
void func_8016F740(MATRIX *, Vec3 *, Vec3 *);
s16 func_80176C1C(s16, s32, s32);
s32 func_80176CBC(s32, s32, s32);
void func_801683EC(Car *, Contact *, s32, MATRIX *, Vec3 *);
s16 func_80178A1C(void);
s32 func_80178A70(void);

void func_801F8050(Racer *rc, s32 idx);
void func_801F8078(Racer *rc, Obj *obj, s32 kind);
void func_801F81E8(Racer *rc);
void func_801F9924(Racer *rc, s32 mode);

struct Drop : Listener {
    u8 unk4;
    u8 pad5[3];
    s32 vel;
    Obj *obj;
    Obj *unk10;
    Car *car;
    Player *pl;
};

typedef struct Particle {
    u8 pad0[0xC];
    s32 unkC;
    s32 unk10;
    s32 unk14;
    u8 pad18[0x33 - 0x18];
    u8 unk33;
    u8 unk34;
    u8 unk35;
    u8 unk36;
    u8 unk37;
    u8 unk38;
} Particle;

void func_8011B7D4(Vec3 *, s32, s32);
Particle *func_8011D40C(Vec3 *, s32, Car *, s32);
void func_801F55C8(Drop *d, s32 arg1, s32 arg2, s32 arg3);

struct Heli : Listener {
    u8 unk4; /* shot down */
    s8 hp;
    s8 unk6; /* times shot down */
    s8 wp;
    s16 unk8; /* landing time */
    u8 padA[2];
    Vec3 wps[4];
    Vec3 vel;
    SVECTOR unk48;
    SVECTOR rot;
    MATRIX mat;
    SVECTOR unk78; /* rotors */
    SVECTOR unk80;
    SVECTOR unk88;
    SVECTOR unk90;
    Car *car;
    Car *shadow;
    Obj *unkA0;
    Model *unkA4;
    Model *unkA8;
    Model *unkAC;
    Model *unkB0;
};

void func_80125504(SVECTOR *);
void func_801F66D8(Heli *h);
Vec3 *func_801F674C(Heli *h, s8 i);
void func_801F69D8(Heli *h);
void func_801F6CAC(Heli *h);

struct Statue : Listener {
    s8 hp;
    u8 unk5; /* smoke started */
    s8 unk6; /* destroyed */
    u8 pad7;
    s16 unk8; /* timer */
    u8 padA[2];
    s32 unkC; /* smoke emitter */
    SVECTOR rot;
    SVECTOR spin;
    SVECTOR unk20;
    Vec3 pos;
    Obj *obj;
    Model *unk38;
    Obj *unk3C;
};

void func_8011B93C(s32);
void func_8013CDD4(s32, Vec3 *);
void func_801F7088(Statue *st);

struct Boat : Listener {
    u8 unk4; /* sinking */
    u8 wp;
    u8 pad6[2];
    Vec3 wps[4];
    Vec3 vel;
    SVECTOR spin; /* vz: turn rate */
    Car *car;
    Obj *unk50;
};

Car *func_801641F8(void);
void func_80164168(Car *);
void func_80164274(Car *, Obj *);
void func_801F795C(Boat *b);
Vec3 *func_801F79CC(Boat *b, s8 i);
void func_801F7B8C(Boat *b);

struct Monument : Listener {
    s8 hp;
    s8 unk5; /* destroyed */
    u8 unk6; /* landed flags */
    u8 unk7;
    u8 unk8;
    u8 unk9;
    s16 unkA; /* timer */
    Vec3 vel0;
    SVECTOR spin0;
    Vec3 vel1;
    Vec3 vel2;
    Vec3 vel3;
    SVECTOR spin3;
    Car *unk4C;
    Car *unk50;
    Car *unk54;
    Car *unk58;
    Obj *unk5C;
    Obj *unk60;
    Obj *unk64;
    Obj *unk68;
};

void func_801254F0(Vec3 *);
void func_801F9EE0(Monument *m);

#ifdef __cplusplus
}
#endif

#endif /* DC_H */
