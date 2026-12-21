#ifndef A51_H
#define A51_H

#include "game.h"

/* A51.BIN: types, prototypes and external globals */

#ifdef __cplusplus
extern "C" {
#endif

/* the saucer */
struct Saucer : Listener {
    s8 hp;
    s8 state;
    s8 unk6;
    u8 pad7;
    s16 timer;
    u8 padA[2];
    Vec3 vel;
    Vec3 pos;
    Vec3 jet[2];
    Obj *obj;
    Car *car;
};

/* what the beam rides on */
typedef struct Lift {
    u8 pad0[4];
    Vec3 pos;
} Lift;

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
    u8 pad8[0x188 - 0x8];
} Contact;

struct Racer : Driver, Listener {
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
    u8 pad2E2[0x2EA - 0x2E2];
    s16 unk2EA;
    u8 pad2EC[0x2FE - 0x2EC];
    s16 unk2FE;
    u8 unk300;
    u8 pad301[0x328 - 0x301];
    Car *car2;
    s32 unk32C;
    s32 unk330;
    s32 unk334;
    s32 mode;
    u8 pad33C[0x340 - 0x33C];
    s32 unk340;
    s32 unk344;
    s32 timer;
    s32 idx;
    s32 unk350;
    s32 unk354;
    s16 unk358;
    s16 unk35A;
    s16 unk35C;
    s16 unk35E;
    u8 unk360;
    u8 pad361;
    u8 unk362;
    u8 unk363;
    u8 unk364;
    u8 unk365;
    u8 pad366[0x368 - 0x366];
};

/* the abduction beam */
struct Beam : Listener {
    s8 state;
    u8 pad5;
    s16 timer;
    Obj *model;
    Obj *unkC;
    Obj *unk10;
    Lift *lift;
    Obj *obj;
    Vec3 pos;
};

struct Guard : Driver, Listener {
    Player *pl;
    Player *hit;
    u8 pad80[0x84 - 0x80];
    s32 hp;
    u8 pad88[0x8C - 0x88];
    s32 idx;
    s32 unk90;
    s32 unk94;
    s32 unk98;
    s32 unk9C;
    s32 unkA0;
    s32 anim;
    s32 unkA8;
    s32 unkAC;
    u8 padB0[0xB4 - 0xB0];
    s32 unkB4;
    s32 unkB8;
    s32 unkBC;
};

void func_800FECB4(Path *, Vec3 *, s16, void *);
void func_800FF890(Driver *, Car *, void *);
void func_800FF8B8(Driver *, s16);
void func_800FF9C8(Driver *);
void func_800FFB58(Driver *, s32);
void func_80100630(Racer *);
void func_8010FCF0(Player *, s32);
void func_80116204(Racer *, Car *, void *, s32, s32, s32);
void func_801174C8(Racer *, SVECTOR *);
void func_80117F80(Racer *);
void func_801181F0(Racer *);
s32 func_80122F24(Game *, Vec3 *, s32, s32 *);
s32 func_80123694(Game *, Car *);
void func_801241AC(Vec3 *, s32, Car *, Vec3 *);
Driver *func_8012468C(Game *, Vec3 *, Car *);
void func_80125464(SVECTOR *, SVECTOR *);
void func_80125490(MATRIX *, MATRIX *);
void func_8013CEBC(void *, Vec3 *, s32);
s32 func_8015A62C(s32, s32); /* ratan2 */
void func_8011BC6C(Vec3 *, Vec3 *, s32, s32, s32, s32);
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
void func_8012A154(s32, s32, s32, s32, s32, s32);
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

void func_801F5F64(Racer *rc, s32 idx);
void func_801F5F78(Racer *rc, Obj *obj, s32 kind);
void func_801F6030(Racer *rc);
void func_801F75A0(Racer *rc, s32 mode);
void func_801F83F4(Guard *gd, s32 idx);
void func_801F8428(Guard *gd, Obj *obj);
void func_801F8558(Guard *gd);
void func_801F8C98(Guard *gd);
void func_801F8F04(Guard *gd);

#ifdef __cplusplus
}
#endif

#endif /* A51_H */
