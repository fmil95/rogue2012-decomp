#ifndef GAME_H
#define GAME_H

#include "common.h"
#include <sys/types.h>
#include <abs.h>    /* PsyQ: ABS() */
#include <libgte.h> /* PsyQ: SVECTOR, CVECTOR, MATRIX */

/* Types shared by the level overlays (FUN, GREEK, GHOST, ...).
 * The overlays were compiled as C++ (PsyQ 4.4 cc1plpsx, -O2 -fvolatile): the
 * sources are plain C-style code, wrapped in extern "C" so symbols keep their names. */

/* 12-byte vector: unlike PsyQ's VECTOR, it has no pad word */
typedef struct Vec3 {
    s32 vx, vy, vz;
} Vec3;

/* level object: kind and type packed in the first halfword */
typedef struct Obj {
    union {
        u32 word;
        struct {
            u32 kind : 4;
            u32 type : 12;
            u32 unk2 : 8;
            u32 level : 7;
            u32 unk3_7 : 1;
        } f;
    } hdr;
    u8 state;
    u8 pad5[0xC - 0x5];
    s32 unkC;
    struct Obj *unk10;
    struct Obj *unk14;
    struct Obj *unk18;
    s32 unk1C;
    s32 unk20;
} Obj;

#define OBJ_KIND(o) ((o)->hdr.word & 0xF)
#define OBJ_TYPE(o) ((o)->hdr.f.type)
#define OBJ_LEVEL(o) ((o)->hdr.f.level)

typedef struct Car {
    Obj *obj;
    void *light; /* its light environment */
    u8 unk8;
    u8 unk9;
    u8 unkA;
    u8 padB;
    u8 unkC;
    u8 unkD;
    u8 padE[0x10 - 0xE];
    struct Car *next;
    SVECTOR rot;
    Vec3 pos;
    MATRIX mat;
    s32 unk48;
    SVECTOR unk4C;
    SVECTOR unk54;
    SVECTOR unk5C;
    SVECTOR unk64;
    SVECTOR unk6C;
    SVECTOR unk74;
    SVECTOR unk7C;
} Car;

/* a player's weapon slots */
typedef struct Rec1C {
    s32 unk0;
    Vec3 pos;  /* 0x04 */
    u8 unk10;
    s8 unk11;
    s8 unk12;
    s8 unk13;
    u8 pad14[0x16 - 0x14];
    s16 unk16;
    struct Player *unk18;
} Rec1C;

/* what func_8011D40C returns */
typedef struct Particle {
    Vec3 pos;
    Vec3 vel;
    s32 unk18;
    Vec3 *unk1C;
    SVECTOR rot;
    u8 pad28[0x2A - 0x28];
    s16 unk2A;
    s8 unk2C;
    s8 unk2D;
    s8 unk2E;
    u8 pad2F[0x30 - 0x2F];
    s16 life;
    u8 unk32;
    u8 unk33;
    u8 unk34;
    u8 unk35;
    s8 unk36;
    u8 unk37;
    u8 unk38;
    u8 unk39;
    u8 unk3A;
    u8 unk3B;
    u8 unk3C;
    s8 slot;
    u8 unk3E;
    s8 unk3F;
} Particle;

typedef struct ShotRec {
    s32 unk0;
    u8 pad4[0x18];
    s16 id;
    s16 kind;
} ShotRec;

/* one hit point's result (32 bytes) */
typedef struct HdpPoint {
    s32 hit;
    s32 nx, ny, nz;
    s32 depth;
    s32 unk14;
    s16 unk18, unk1A;
    s16 unk1C, unk1E;
} HdpPoint;

typedef struct Weapons {
    struct Player *owner;
    s32 unk4;
    s32 unk8;
    s32 unkC;
    s32 unk10;
    s32 unk14;
    u8 pad18[0x24 - 0x18];
    s32 unk24;
    s32 unk28;
    u8 pad2C[0x31 - 0x2C];
    u8 unk31;
    u8 unk32;
    u8 unk33;
    u8 unk34;
    u8 unk35;
    u8 unk36;
    u8 unk37;
    u8 pad38[0x39 - 0x38];
    u8 unk39;
    u8 unk3A;
    u8 pad3B[0x3C - 0x3B];
    u8 unk3C;
    u8 unk3D;
    u8 unk3E;
    u8 unk3F;
    s8 unk40;
    s8 unk41;
    u8 unk42;
    s8 unk43[9];
    s8 unk4C[9];
    s8 unk55[9];
    u8 pad5E[2];
} Weapons;

/* one of a car's wheels */
typedef struct Wheel {
    Vec3 pos;
    Vec3 unkC;
    u8 pad18[0x24 - 0x18];
    Vec3 unk24; /* on the car */
    s32 unk30;
    s16 unk34;
    s16 unk36;
    s16 unk38;
    s16 unk3A;
    s16 unk3C;
    u8 pad3E[2];
    s16 unk40;
    s16 unk42;
    s16 unk44;
    s16 unk46;
    s16 unk48;
    s16 unk4A;
    u8 unk4C;
    u8 unk4D;
    u8 unk4E;
    u8 unk4F;
    u8 unk50;
    u8 unk51;
    u8 pad52[2];
} Wheel;

typedef struct Player {
    u8 pad0[0x4 - 0x0];
    s32 unk4;
    u8 pad8[0x34 - 0x8];
    s32 unk34;
    u8 pad38[0x3C - 0x38];
    Car *unk3C;
    Car *unk40;
    struct GamePath *unk44;
    u8 pad48[0x78 - 0x48];
    s32 unk78;
    u8 pad7C[0x7D - 0x7C];
    u8 unk7D;
    u8 pad7E;
    u8 unk7F;
    u8 unk80;
    u8 unk81;
    u8 pad82[0x84 - 0x82];
    u8 unk84;
    u8 unk85;
    u8 unk86;
    u8 unk87;
    u8 unk88;
    u8 unk89;
    u8 unk8A; /* alive */
    u8 unk8B;
    u8 unk8C;
    u8 unk8D;
    u8 unk8E;
    u8 unk8F;
    u8 unk90;
    u8 unk91;
    u8 pad92[0x95 - 0x92];
    u8 unk95;
    u8 unk96;
    u8 unk97;
    u8 unk98;
    u8 unk99;
    u8 unk9A;
    u8 unk9B;
    u8 pad9C[0x9D - 0x9C];
    u8 unk9D;
    u8 pad9E[0x9F - 0x9E];
    u8 unk9F;
    u8 unkA0;
    u8 padA1[0xA3 - 0xA1];
    u8 unkA3;
    u8 unkA4;
    u8 padA5[0xA6 - 0xA5];
    u8 unkA6;
    u8 padA7[0xAA - 0xA7];
    u8 unkAA;
    u8 unkAB;
    u8 unkAC;
    u8 unkAD;
    u8 unkAE;
    u8 unkAF;
    u8 padB0[0xB8 - 0xB0];
    u8 unkB8;
    u8 unkB9;
    u8 unkBA;
    u8 padBB[0xC4 - 0xBB];
    s32 unkC4;
    s32 unkC8;
    s32 unkCC;
    s32 unkD0;
    u8 padD4[0xD8 - 0xD4];
    s32 unkD8;
    u8 padDC[0xE0 - 0xDC];
    s32 unkE0;
    s32 unkE4;
    u8 padE8[0xEC - 0xE8];
    s32 unkEC;
    s32 unkF0;
    s32 unkF4;
    u8 padF8[0x10C - 0xF8];
    s32 unk10C;
    s32 unk110;
    s32 unk114;
    s32 unk118;
    s32 unk11C;
    s32 unk120;
    s32 unk124;
    s32 unk128;
    s32 unk12C;
    s32 unk130;
    s32 unk134;
    s32 unk138;
    s32 unk13C;
    s32 unk140;
    s32 unk144;
    s32 unk148;
    s32 unk14C;
    u8 pad150[0x154 - 0x150];
    s16 unk154;
    u8 pad156[0x15C - 0x156];
    s16 unk15C;
    s16 unk15E;
    s16 unk160;
    s16 unk162;
    u8 pad164[0x166 - 0x164];
    s16 unk166;
    u8 pad168[0x16C - 0x168];
    s16 unk16C;
    u8 pad16E[0x170 - 0x16E];
    s16 unk170;
    u8 pad172[0x17E - 0x172];
    s16 unk17E;
    u8 pad180[0x182 - 0x180];
    s16 unk182;
    s16 unk184;
    s16 unk186;
    s16 unk188;
    s16 unk18A;
    s16 unk18C;
    s16 unk18E;
    s16 unk190;
    s16 unk192;
    s16 unk194;
    u8 unk196;
    u8 unk197;
    u8 unk198;
    u8 unk199;
    u8 unk19A;
    u8 pad19B[0x19C - 0x19B];
    u8 unk19C;
    u8 unk19D;
    u8 unk19E;
    u8 unk19F;
    u8 unk1A0;
    u8 unk1A1;
    u8 unk1A2;
    u8 unk1A3;
    MATRIX unk1A4;
    MATRIX unk1C4;
    Vec3 unk1E4; /* position */
    s32 unk1F0;
    s32 unk1F4;
    s32 unk1F8;
    Vec3 unk1FC;
    Vec3 unk208;
    Vec3 unk214;
    Vec3 unk220;
    Vec3 unk22C;
    u8 pad238[0x23C - 0x238];
    s32 unk23C;
    u8 pad240[0x244 - 0x240];
    Vec3 unk244;
    u8 pad250[0x254 - 0x250];
    s32 unk254;
    u8 pad258[0x25C - 0x258];
    s32 unk25C;
    s32 unk260;
    Weapons weapons;
    u8 unk2C4[4];
    HdpPoint unk2C8[3]; /* the car's, from unk2C4 on an HdpPoints */
    Obj *unk328;
    Obj *unk32C;
    u8 pad330[0x3A8 - 0x330];
    s32 unk3A8;
    u8 pad3AC[0x450 - 0x3AC];
    s32 unk450;
    Vec3 unk454;
    Vec3 unk460;
    s32 unk46C[3];
    u8 pad478[0x4FC - 0x478];
    Car *unk4FC;
    s32 unk500;
    s16 unk504;
    s16 unk506;
    s16 unk508;
    s16 unk50A;
    s16 unk50C;
    u8 pad50E[0x533 - 0x50E];
    s8 unk533;
    u8 unk534;
    u8 unk535;
    u8 unk536;
    u8 unk537;
    u8 unk538;
    u8 unk539;
    u8 unk53A;
    u8 unk53B;
    u8 unk53C;
    u8 unk53D;
    u8 unk53E;
    u8 unk53F;
    u8 unk540;
    u8 unk541;
    u8 unk542;
    u8 pad543[0x544 - 0x543];
    Wheel wheels[4]; /* 0x544 */
    u8 pad694[0x6B4 - 0x694];
    s32 unk6B4;
    s32 unk6B8;
    s32 unk6BC;
    u8 pad6C0[0x6C2 - 0x6C0];
    s16 unk6C2;
    s16 unk6C4;
    u8 pad6C6[0x6C8 - 0x6C6];
    s32 unk6C8;
    s32 unk6CC;
    s32 unk6D0;
    Vec3 unk6D4;
    s16 unk6E0;
    s16 unk6E2;
    u8 pad6E4[0x6E8 - 0x6E4];
    s16 unk6E8;
    s16 unk6EA;
    u8 pad6EC[0x6F0 - 0x6EC];
    s16 unk6F0;
    s16 unk6F2;
    u8 pad6F4[0x6F8 - 0x6F4];
    s16 unk6F8;
    s16 unk6FA;
    s16 unk6FC;
    u8 pad6FE[0x700 - 0x6FE];
    s16 unk700;
    s16 unk702;
    s16 unk704;
    s16 unk706;
    u8 pad708[0x70A - 0x708];
    s16 unk70A;
    s16 unk70C;
    s16 unk70E;
    s16 unk710;
    s16 unk712;
    Vec3 unk714;
    Vec3 unk720;
    u8 pad72C[0x738 - 0x72C];
    Car *unk738;
    s32 unk73C;
    struct Particle *unk740;
    s8 unk744[3];
    u8 pad747;
    s8 unk748[3];
    u8 pad74B;
    s32 unk74C;
    s32 unk750;
    u8 pad754[0x758 - 0x754];
    s32 unk758;
    u8 pad75C[0x768 - 0x75C];
    s32 unk768;
    s32 unk76C;
    s32 unk770;
    s32 unk774;
    s32 unk778;
    u8 pad77C[0x784 - 0x77C];
    s32 unk784;
    s32 unk788;
    s32 unk78C;
    s32 unk790;
    u8 pad794[0x7A4 - 0x794];
    s32 unk7A4;
    s32 unk7A8;
    s32 unk7AC;
    u8 pad7B0[0x7B4 - 0x7B0];
    s32 unk7B4;
    s32 unk7B8;
    u8 pad7BC[0x7C0 - 0x7BC];
    s32 unk7C0;
    s32 unk7C4;
    s32 unk7C8;
    s32 unk7CC;
    s32 unk7D0;
    s32 unk7D4;
    s32 unk7D8;
    s32 score;
    s32 unk7E0;
    s32 unk7E4;
    s32 unk7E8;
    s32 unk7EC;
    s32 unk7F0;
    s32 unk7F4;
    s32 unk7F8;
    s32 unk7FC;
    s32 unk800;
    s32 unk804;
    s32 unk808;
    s32 unk80C;
    u8 pad810[0x818 - 0x810];
    s32 unk818;
    s16 unk81C;
    u8 pad81E[0x820 - 0x81E];
    u8 unk820;
    u8 pad821[0x829 - 0x821];
    u8 unk829;
    u8 unk82A;
    u8 unk82B;
    u8 pad82C[0x82F - 0x82C];
    u8 unk82F;
    u8 pad830[0x850 - 0x830];
    struct Player *unk850;
    u8 pad854[0x870 - 0x854];
    s32 unk870;
    u8 pad874[0x87C - 0x874];
    s32 unk87C;
    s32 unk880;
    s32 unk884;
    s32 unk888;
    u8 pad88C[0x890 - 0x88C];
    s32 *unk890;
    s32 unk894;
    u8 pad898[0x8A0 - 0x898];
    s32 unk8A0;
    s32 unk8A4;
    s32 unk8A8;
    u8 unk8AC[2];
    u8 unk8AE;
    u8 unk8AF;
    u8 unk8B0;
    u8 unk8B1;
    u8 unk8B2;
    u8 unk8B3;
    u8 pad8B4[0x8B5 - 0x8B4];
    u8 unk8B5;
    u8 pad8B6[0x8B8 - 0x8B6];
} Player;

typedef struct Camera {
    u8 pad0[0x8 - 0x0];
    u8 unk8[12];
    s32 unk14;
    u8 pad18[0x38 - 0x18];
    Car *unk38;
    Car *unk3C;
    struct GamePath *unk40;
    u8 pad44[0x58 - 0x44];
    s16 unk58;
    s16 unk5A;
    s16 unk5C;
    u8 pad5E[0x66 - 0x5E];
    u8 unk66;
    u8 pad67[0x74 - 0x67];
    s32 unk74;
    u8 pad78[0xBC - 0x78];
    HdpPoint pts[8];
    u8 pad1BC[0x270 - 0x1BC];
    s32 unk270;
    s32 unk274;
    s32 unk278;
    s32 unk27C;
    s32 unk280;
    s32 unk284;
    s32 unk288;
    s32 unk28C;
    s32 unk290;
    s32 unk294;
    s32 unk298;
    s32 unk29C;
    u8 pad2A0[0x2A4 - 0x2A0];
    s32 unk2A4;
    s32 unk2A8;
    s32 unk2AC;
    u8 pad2B0[0x2B4 - 0x2B0];
    s32 unk2B4;
    s32 unk2B8;
    u8 pad2BC[0x2D0 - 0x2BC];
    s32 unk2D0;
    u8 pad2D4[0x2E6 - 0x2D4];
    s16 unk2E6;
    u8 pad2E8[0x2F2 - 0x2E8];
    s16 unk2F2;
    s16 unk2F4;
    s16 unk2F6;
    s16 unk2F8;
    u8 pad2FA[0x303 - 0x2FA];
    u8 unk303;
    u8 pad304[0x308 - 0x304];
    u8 unk308;
    u8 unk309;
    u8 pad30A[0x30F - 0x30A];
    u8 unk30F;
    u8 unk310;
    u8 unk311;
    u8 unk312;
    u8 pad313[0x314 - 0x313];
    u8 unk314;
    u8 unk315;
    u8 pad316[0x320 - 0x316];
    Car *unk320;
    s32 unk324;
    u8 pad328[0x330 - 0x328];
    Player *unk330;
    s32 unk334;
    s32 unk338;
    s32 unk33C;
    s32 unk340;
    u8 pad344[0x350 - 0x344];
    s32 unk350[4];
    s32 unk360[4];
    s32 unk370[4];
} Camera;

/* points of a path */
/* 32 bytes: a point, the ones it leads to and the stretch it is in */
typedef struct GamePathPt {
    Vec3 pos;
    s16 link[8];
    s8 unk1C;
    s8 node;
    s8 unk1E;
    s8 unk1F;
} GamePathPt;

typedef struct GamePath {
    GamePathPt *pts;
    struct Rec4B *unk4;
    struct PathNode *nodes[27];
    s32 count;     /* 0x74 points */
    s32 unk78;
    s32 nodeCount; /* 0x7C */
} GamePath;

typedef struct GameNode {
    u8 pad0[0x84];
} GameNode;

typedef struct GameNodes {
    GameNode node[27];
    s32 count;
} GameNodes;

/* a computer player */
typedef struct AiPlayer {
    Player p;
    u8 pad8B8[0x939 - 0x8B8];
    u8 unk939;
    u8 unk93A;
    u8 pad93B[0x945 - 0x93B];
    u8 unk945;
    u8 pad946[0x947 - 0x946];
    u8 unk947;
    u8 pad948[0x958 - 0x948];
} AiPlayer;

typedef struct FocusTarget {
    Vec3 unk0;
    u8 padC[0x14 - 0xC];
    struct Car *unk14;
    Car *unk18;
    struct Player *unk1C;
    s32 unk20;
    s32 unk24;
    u8 pad28[0x2C - 0x28];
    s32 unk2C;
    u8 pad30[0x32 - 0x30];
    s16 unk32;
    u8 pad34[0x38 - 0x34];
    s16 unk38;
    u8 pad3A[0x3C - 0x3A];
    s16 unk3C;
    s16 unk3E;
    u8 pad40[0x44 - 0x40];
    s16 unk44;
    s16 unk46;
    s16 unk48;
    u8 pad4A[0x4C - 0x4A];
    s16 unk4C;
    u8 pad4E[0x50 - 0x4E];
    s16 unk50; /* model id */
    s16 unk52;
    s16 unk54;
    u8 pad56[0x58 - 0x56];
    s16 unk58;
    s16 unk5A;
    s16 unk5C; /* part id */
    u8 unk5E;
    u8 unk5F;
    u8 unk60;
    u8 unk61;
    u8 pad62[0x64 - 0x62];
    u8 unk64;
} FocusTarget;

/* 0x20-byte entries in Game at 0x164C */
typedef struct Light {
    u8 pad0[0xC];
    s16 unkC;
    s16 unkE;
    u8 pad10[0x18 - 0x10];
    s16 unk18;
    u8 pad1A[0x1E - 0x1A];
    u8 unk1E;
    u8 pad1F;
} Light;

/* camera/focus state inside Game */
typedef struct Focus {
    u8 pad0[0xC];
    Vec3 *pos;
    struct FocusTarget *unk10;
    s32 unk14;
    s32 unk18;
    s32 unk1C;
    u8 unk20;
    u8 unk21;
    u8 unk22;
    u8 pad23;
    s32 unk24[8];
} Focus;

/* 0x11C-byte entries in Game at 0x1136C (AIRPORT plane lanes) */
typedef struct Lane {
    u8 pad0[6];
    u8 unk6;
    u8 pad7[0xA - 0x7];
    u8 unkA;
    u8 unkB;
    u8 padC[0x11C - 0xC];
} Lane;

/* per-player values (func_801011E4) and a count walked by func_80108D60 */
typedef struct Stats {
    s32 vals[0xF3];
    s32 count;
} Stats;

typedef struct Truck {
    u8 pad0[4];
    s8 unk4;
    u8 pad5[3];
    s16 unk8;
    s16 unkA;
    u8 padC[0x1C - 0xC];
    s32 unk1C;
    s32 unk20;
    u8 pad24[0x64 - 0x24];
} Truck;

typedef struct Game {
    Vec3 unk0[8][8];
    Vec3 unk300[8][8];
    Vec3 unk600[8];
    Vec3 unk660[10];
    u8 pad6D8[0x750 - 0x6D8];
    Vec3 unk750[10];
    Vec3 unk7C8;
    s32 unk7D4;
    s32 unk7D8; /* game type */
    GameNodes nodes;
    GamePath path;
    Light lights[0x12F];
    u8 pad3C2C[0x3C44 - 0x3C2C];
    u8 unk3C44[0x496C - 0x3C44];
    u8 unk496C[0x17A0]; /* the EXE's U17DC begins here and runs on to 0x6220 */
    Car *unk610C[2];
    u8 pad6114[0x6122 - 0x6114];
    u8 unk6122[2];
    u8 pad6124[0x6154 - 0x6124];
    Car *unk6154[2];
    u8 pad615C[0x6220 - 0x615C];
    Stats unk6220;
    u8 pad65F0[0xB744 - 0x65F0];
    Focus focus;
    Player players[2];
    AiPlayer ais[7];
    u8 pad10A60[4];
    Camera camera;
    s32 unk10DE4;
    u8 pad10DE8[0x10FF4 - 0x10DE8];
    u8 unk10FF4[4];
    u8 pad10FF8[0x1106D - 0x10FF8];
    u8 unk1106D;
    u8 pad1106E[0x11150 - 0x1106E];
    Player *unk11150;
    u8 pad11154[0x1136C - 0x11154];
    Lane lanes[4]; /* AIRPORT: plane lanes (unkA, unkB busy; unk6 open) */
    u8 pad117DC[0x1191C - 0x117DC];
    Truck unk1191C[3];
    u8 pad11A48[0x11C08 - 0x11A48];
    Car *unk11C08;
    u8 pad11C0C[0x11D24 - 0x11C0C];
    Car *unk11D24;
    u8 pad11D28[0x11D2C - 0x11D28];
    u8 unk11D2C;
    u8 pad11D2D[3];
    u8 pad11D30[0x12208 - 0x11D30];
    Vec3 unk12208[16];
    Car *unk122C8;
    s32 unk122CC;
    u8 pad122D0[0x122D4 - 0x122D0];
    s32 unk122D4;
    s32 unk122D8[16];
    s32 unk12318;
    s32 unk1231C;
    s32 unk12320;
    s16 unk12324[16];
    u8 unk12344[16];
    s8 unk12354;
    s8 unk12355;
    u8 pad12356[0x12357 - 0x12356];
    u8 unk12357;
    u8 pad12358[0x12380 - 0x12358];
    Rec1C unk12380[4];
    s32 unk123F0;
    u8 pad123F4[0x123F8 - 0x123F4];
    u8 unk123F8;
    u8 pad123F9[0x12408 - 0x123F9];
    struct U210 *unk12408;
    Car *unk1240C[4];
    s32 unk1241C[8];
    s32 unk1243C[7];
    Car *unk12458[10];
    u8 pad12480[0x124A8 - 0x12480];
    s32 unk124A8[10];
    u8 pad124D0[0x124D8 - 0x124D0];
    s32 unk124D8;
    s32 unk124DC;
    s32 unk124E0[8];
    s32 unk12500[8][8];
    s32 unk12600;
    s32 unk12604[10];
    u8 pad1262C[0x12654 - 0x1262C];
    s32 unk12654[10];
    s32 unk1267C;
    s32 unk12680;
    u8 pad12684[0x12688 - 0x12684];
    s32 unk12688;
    s32 unk1268C[8];
    s32 unk126AC[8];
    s32 unk126CC[8];
    s32 unk126EC[8];
    s32 unk1270C;
    s32 unk12710[2];
    s32 unk12718[4];
    s32 unk12728; /* cars in unk1240C */
    s32 unk1272C;
    s32 unk12730;
    s32 unk12734[7];
    s32 unk12750;
    s32 unk12754;
    u8 pad12758[0x1275C - 0x12758];
    s32 unk1275C;
    s32 unk12760;
    s32 unk12764[10];
    s32 unk1278C;
    s32 unk12790;
    s32 unk12794;
    s32 unk12798;
    u8 pad1279C[0x127A0 - 0x1279C];
    s32 unk127A0;
    s32 unk127A4;
    s32 unk127A8;
    u8 unk127AC;
    u8 unk127AD;
    u8 unk127AE[4];
    u8 unk127B2[4];
    u8 unk127B6[4];
    u8 unk127BA[4];
    u8 unk127BE[4];
    u8 unk127C2[4];
    u8 unk127C6[4];
    u8 unk127CA[20];
    u8 unk127DE;
    u8 unk127DF;
    u8 unk127E0;
    u8 unk127E1;
    u8 unk127E2;
    u8 unk127E3;
    u8 pad127E4[0x127E5 - 0x127E4];
    u8 unk127E5;
    u8 unk127E6;
} Game;

/* what func_8012A0B8 registers: a 4-byte base, at the start of most level objects */
struct Listener {
    u8 unk0[4];
};

/* sound request filled in before func_8013BDCC */
typedef struct SoundReq {
    Vec3 *pos;
    s32 unk4;
    s32 id;
    s32 idx;
    s32 unk10;
    s32 unk14;
    s32 unk18;
    s32 unk1C;
    s32 unk20;
    s32 unk24;
    s32 unk28;
    s32 unk2C;
    s32 unk30;
    s16 unk34;
    s16 unk36;
} SoundReq;

/* positional sound emitter */
typedef struct Sfx {
    u8 pad[0x1C];
} Sfx;

#ifdef __cplusplus
extern "C" {
#endif

extern Game *D_801C34EC;
extern s32 D_801C34F0;
extern s32 D_801C34F4;
extern Vec3 D_801C3100;
extern SoundReq D_801C31CC;

int rand(void); /* func_80154ACC */

/* main executable engine functions (names from TM2-Decomp, docs/TM2_CARRYOVER.md) */
Car *dbInitCsForAModel(Obj *model); /* a coordinate system for a model */
Car *csAlloc(void);
void mathBoundSVector(SVECTOR *v);  /* wrap angles into [-2048, 2048) */
void mathBoundAngle(s32 *a);
void mathBoundSAngle(s16 *a);

#ifdef __cplusplus
}
#endif

#endif
