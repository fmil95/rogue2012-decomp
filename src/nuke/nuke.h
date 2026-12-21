#ifndef NUKE_H
#define NUKE_H

#include "game.h"

/* NUKE.BIN: types, prototypes and external globals */

#ifdef __cplusplus
extern "C" {
#endif

void func_8010B62C(void *, s32, s32);
void func_8010FCF0(Player *, s32);
Car *func_80114368(Obj *);
void func_8011B7D4(Vec3 *, s32, s32);
void func_8011B93C(s32);
s32 func_8011BC6C(Vec3 *, Vec3 *, s32, s32, s32, s32);
void func_8011D704(Vec3 *);
void func_8011FE34(Game *, s32, s32);
s32 func_80122F24(Game *, Vec3 *, s32, s32 *);
s32 func_80123694(Game *, Car *);
void func_8012376C(Game *, Car *, s32);
void func_801241AC(Vec3 *, s32, Car *, Vec3 *);
Player *func_801244FC(Game *, s32);
s32 func_80124A94(Game *, s32, s32 *);
Focus *func_80124CBC(Game *);
void func_80124CF4(Vec3 *, Vec3 *, s32, s32, s32);
void func_80124FC8(Vec3 *, Vec3 *, Vec3 *);
void func_80125050(Vec3 *, Vec3 *, void *);
s32 func_801250C8(Vec3 *, Vec3 *);
void func_80125130(Vec3 *, Vec3 *);
void func_801253C8(Vec3 *, Vec3 *);
void func_801253F4(SVECTOR *, Vec3 *);
void func_80125464(SVECTOR *, SVECTOR *);
void func_80125490(MATRIX *, MATRIX *);
void func_801254DC(Vec3 *, s32, s32, s32);
void func_801254F0(Vec3 *);
void func_80125504(SVECTOR *);
void func_80125518(SVECTOR *, s32, s32, s32);
s32 func_8012A0B8(s32, s32, Listener *, Vec3 *);
void func_8012A154(s32, SVECTOR *, s32, s32, s32, s32);
void func_8013BDCC(s32, s32, s32);
void func_8013BEA8(s32);
s32 func_8013C568(s32, Vec3 *);
void func_8013CAE0(s32, s32, Vec3 *);
void func_8013CDD4(s32, Vec3 *);
void func_8013CEA0(void *, s32);
void func_8013CEBC(void *, Vec3 *, s32);
void func_8013CF68(void *);
void func_80144150(Player *);
void func_80148A00(Player *, s32);
void func_8014A344(void *, s32, Vec3 *, SVECTOR *, Car *, s32, s32, s32);
void func_801544FC(void *, Vec3 *, void *);
void func_8015A05C(SVECTOR *, MATRIX *); /* RotMatrixYXZ */
s32 func_8015A62C(s32, s32); /* ratan2 */
void func_8016408C(s32 *);
void func_801640EC(s16 *);
void func_80164168(Car *);
Car *func_801641F8(void);
void func_80164274(Car *, Obj *);
void func_80164F34(Obj *, Vec3 *, SVECTOR *, s32, s32);
void func_8016D6BC(Obj *, s32);
void func_8016F740(MATRIX *, Vec3 *, Vec3 *);
s16 func_80176C1C(s16, s32, s32);
s32 func_80176CBC(s32, s32, s32);
s16 func_80178A1C(void);
s32 func_80178A70(void);

struct PathPt {
    Vec3 pos;
    u8 padC[0x1C - 0xC];
    s8 kind;
    u8 pad1D[0x20 - 0x1D];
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
    s16 unk5C;
    u8 pad5E[0x60 - 0x5E];
    s16 unk60;
    u8 pad62[0x66 - 0x62];
    u8 unk66;
    u8 unk67;
    u8 pad68[0x71 - 0x68];
    u8 unk71;
    u8 pad72[0x74 - 0x72];
};

/* one contact of func_801683EC */
struct Hit {
    s32 hit;
    Vec3 n;
    s32 depth;
    u8 pad14[0x1C - 0x14];
    s16 unk1C;
    s16 id;
};

struct Contact {
    s32 unk0;
    Hit hits[12];
    u8 pad184[0x188 - 0x184];
};

/* an animation player (func_80179B68 / func_80179C1C / func_80179F50) */
struct AnimDef {
    u8 pad0[0x12];
    u8 id;
};

struct Anim {
    AnimDef *def;
    u8 pad4[0x1F8 - 0x4];
    s32 time; /* frame << 5 */
    u8 pad1FC[0x210 - 0x1FC];
};

/* a sine wobble: val = sin(frame << freq) >> shift */
struct Wave {
    s32 val;
    s32 shift;
    s32 freq;
};

struct Boss : Listener, Driver {
    u8 unk78;
    u8 unk79;
    u8 unk7A;
    u8 unk7B; /* stage */
    u8 unk7C;
    u8 unk7D;
    u8 unk7E;
    u8 unk7F;
    u8 unk80;
    u8 unk81;
    u8 unk82;
    u8 unk83;
    s8 unk84;
    u8 unk85;
    u8 unk86;
    u8 unk87;
    u8 unk88;
    u8 unk89;
    u8 unk8A;
    u8 unk8B; /* chased car */
    s32 unk8C;
    s32 unk90;
    s16 unk94;
    s16 unk96;
    s16 unk98;
    s16 unk9A;
    u16 unk9C;
    s16 unk9E;
    u16 unkA0;
    s16 unkA2;
    s16 unkA4;
    s16 unkA6;
    s16 unkA8;
    s16 unkAA;
    s16 unkAC;
    s16 unkAE;
    s16 unkB0;
    u8 padB2[2];
    s32 unkB4; /* hover height */
    s32 unkB8; /* hover offset */
    Wave unkBC[4];
    s32 unkEC; /* distance to the chased car */
    s32 unkF0; /* ground height */
    Vec3 vel;
    SVECTOR unk100;
    Vec3 unk108;
    SVECTOR unk114;
    MATRIX unk11C;
    Car *car;
    Obj *unk140;
    Obj *unk144;
    Obj *unk148;
    Obj *unk14C;
    Car *unk150; /* chased car */
    Player *unk154;
    u8 pad158[0x15C - 0x158];
    Player *unk15C;
    Anim anim;
    s32 unk370;
    s32 unk374;
};

void func_800FECB4(Path *, Vec3 *, s16, void *);
s16 func_800FF2B0(Path *, Vec3 *, s32);
s32 func_800FF594(Path *, Vec3 *);
s32 func_800FF828(Path *, Vec3 *);
void func_800FF890(Driver *, Car *, void *);
void func_800FF8B8(Driver *, s16);
void func_800FF9C8(Driver *);
void func_800FFB58(Driver *, s32);
void func_801215DC(Game *, Car *, s32, s32);
void func_801683EC(Car *, Contact *, s32, MATRIX *, Vec3 *);
void func_80179B68(Anim *, s32, s32, s32);
void func_80179C1C(Anim *, s32, s32, s32);
u8 func_80179F50(Anim *);
void func_801F70D4(Boss *b);
void func_801F7210(Boss *b);
void func_801F754C(Boss *b, Contact *c);
void func_801F7600(Boss *b, Vec3 *out, Contact *c, s16 i);
void func_801F7F20(Boss *b);
void func_801F82CC(Boss *b);
void func_801F877C(Boss *b);
s32 func_801594CC(s32);
s32 func_80178A70(void);

void func_801F67DC(Boss *b);
void func_801F6A00(Boss *b);
void func_801F6C0C(Boss *b);
void func_801F6F7C(Boss *b);
void func_801F7668(Boss *b);
void func_801F7C4C(Boss *b);
void func_801F7EA4(Boss *b);
void func_801F8444(Boss *b);
void func_801F86E0(Boss *b);
void func_801F8F7C(Boss *b);
void func_801F99A0(Boss *b);
void func_801FA92C(void *self, s32 id, Vec3 *pos);
void func_8013E77C(Vec3 *, MATRIX *, s32, s32);
void func_80108D60(Stats *, s32, Vec3 *, s32, s32);

void func_801FA148(Boss *b, s32 a1, s32 dmg, s32 a3);

/* camera shake request */
struct Shake {
    SVECTOR v;
    s16 unk8;
    s16 unkA;
    s16 unkC;
    u8 unkE;
    u8 unkF;
    u8 unk10;
    u8 unk11;
};

extern Shake D_80180D1C;

Player *func_801129F4(Vec3 *, MATRIX *, Vec3 *, s32);
void func_8013E77C(Vec3 *, MATRIX *, s32, s32);

struct Particle {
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
};

/* what func_8016A274 found at a point */
struct Probe {
    u8 hit;
    u8 who; /* player */
    u16 id;
    u8 pad4[0x20 - 0x4];
};

s32 func_80112ECC(Player *, s32, Vec3 *);
Particle *func_8011D40C(Vec3 *, s32, Car *, s32);
s32 func_801233B4(Game *, s32);

void func_8013C824(s32, s32, Vec3 *, s32);
void func_8016A274(s32, s32, Vec3 *, s32, Probe *);

void func_801011E4(s32 *, s32, s32, s32);
void func_8010B7C8(Player *);
void func_80142AF8(Player *);
void func_8014662C(Player *);
void func_80147764(Player *, s32);
Car *func_80123940(Game *, Player *, s32, Vec3 *, SVECTOR *);
void func_80163F4C(SVECTOR *);

void func_8013C9C0(s32, s32, Vec3 *, s32);

struct Tower : Listener {
    s8 hp;
    u8 unk5; /* falling */
    s16 unk6; /* timer */
    s16 unk8; /* fall direction */
    s16 unkA; /* fall rate */
    Vec3 vel;
    Vec3 pos;
    Obj *unk24;
    Car *car;
};

struct Door : Listener {
    u8 unk4[3]; /* opening */
    u8 unk7[3]; /* open */
    s8 sel;
    u8 padB;
    s32 speed;
    s32 dist;
    Obj *frame;
    Obj *unk18[3];
    Obj *unk24[3]; /* the moving part of each */
    Obj *unk30;
    Vec3 pos;
};

#ifdef __cplusplus
}
#endif

#endif /* NUKE_H */
