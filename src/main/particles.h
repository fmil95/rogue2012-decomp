#ifndef PARTICLES_H
#define PARTICLES_H

/* particles.cpp: particles and sparks */
#include "main.h"

/* a sprite of a smoke, fire, spark... (88 bytes) */
typedef struct Rec58
{
    Vec3 pos;
    union
    {
        s16 vel[3];
        struct
        {
            struct Car *car; /* flag 0x100: at a point of this car */
            s8 at[4];
        } on;
    } u;
    u32 unk14;
    s32 unk18;
    s16 unk1C;
    s16 unk1E;
    s16 unk20;
    u8 pad22[0x24 - 0x22];
    u16 unk24;
    u16 unk26;
    u16 unk28;
    u8 pad2A[0x2C - 0x2A];
    s32 unk2C;
    s32 floor;
    u32 unk34;
    u16 unk38;
    u16 unk3A;
    u16 unk3C;
    s16 unk3E;
    s16 unk40;
    s16 unk42;
    u16 unk44;
    u8 unk46;
    u8 unk47;
    u8 unk48;
    u8 unk49;
    u8 unk4A;
    u8 unk4B;
    u8 unk4C;
    u8 unk4D;
    u8 unk4E;
    u8 unk4F;
    u8 unk50;
    s8 unk51;
    u8 unk52;
    u8 unk53;
    u8 unk54;
    s8 unk55;
    u8 pad56[0x58 - 0x56];
} Rec58;

typedef struct Rec110
{
    s32 words[0x34];
    ObjHead head;  /* 0xD0 */
    ObjNode *unkF4;
    s16 unkF8;
    u16 unkFA;
    u16 unkFC;
    u16 unkFE;
    u8 unk100;
    u8 unk101;
    u8 unk102;
    u8 unk103;
    Vec3 pos;      /* 0x104 */
} Rec110;

typedef struct IdPair
{
    u16 id;
    u16 sub;
} IdPair;

typedef struct Spark
{
    Vec3 pos;
    u8 padC[0x18 - 0xC];
    s32 size;
    u8 pad1C[4];
    s16 unk20;
    u8 pad22[2];
    u16 unk24;
    u8 pad26[2];
    s16 unk28;
    u8 pad2A[6];
    s32 floor;
    u8 pad34[0x46 - 0x34];
    u8 unk46;
    u8 unk47;
    u8 pad48[7];
    u8 unk4F;
    u8 pad50[4];
    u8 unk54;
} Spark;

/* a primitive as the model files have it: how long it is comes first */
typedef struct ModelPrim
{
    u32 unk0 : 12;
    u32 len : 4;
    u32 unk2 : 16;
} ModelPrim;

typedef struct SpinUv
{
    s16 dx, dy, dz;
    u8 pad6[2];
    s16 unk8;
    u8 padA[2];
    SVECTOR *unkC;
    SVECTOR *unk10;
    s32 *unk14;
    s16 unk18;
    u8 pad1A[2];
    s32 unk1C;
    u8 unk20;
    u8 pad21[3];
} SpinUv;

#ifdef __cplusplus
extern "C"
{
#endif

/* in this order, by address: the file lays its variables out in the order of their first declaration */
extern u8 D_801823B0[];
extern Rec12 D_801823F0[];
extern Rec12 D_80182AF8[];
extern Rec12 D_80183200[20];
extern Rec12 D_801832F0[20];
#ifdef PLATFORM_PC
/* one block: kinds from 62 on are looked up past the end of the first */
typedef struct SpriteTables
{
    IdPair ids[62];
    SpriteRect rects[240];
} SpriteTables;
extern SpriteTables rt_sprites;
#define D_801833E0 rt_sprites.ids
#define D_801834D8 rt_sprites.rects
#else
extern IdPair D_801833E0[];
extern SpriteRect D_801834D8[];
#endif
extern u8 D_801C32D0[4];

void func_8011AC14(ObjRef *a, Vec3 *pos);
void func_8011ADE4(void);
void func_8011AE24(void);
void func_8011B0B0(void);
void func_8011B4F0(s32 i, SpriteSource *source);
void func_8011B57C(s32 kind, SpriteObj *m);
void func_8011B7A4(s32 i, u8 *id, u8 *sub);
void func_8011B7D4(Vec3 *pos, s32 size, s32 kind);
void func_8011B8DC(Unk3798 *p);
void func_8011B918(u8 v, s32 i);
void func_8011B93C(u32 i);
void func_8011B994(Particle *p);
SpriteRect *func_8011BA28(s32 i);
void func_8011BA5C(Vec3 *out, Car *car, s8 *at);
s32 func_8011BB04(Spark *s, s32 a);
s32 func_8011BC6C(Vec3 *pos, Vec3 *vel, u16 size, s32 kind, s32 e, s32 f);
void func_8011D3A4(s32 i, s32 v);
void func_8011D3E4(s32 i, u8 v);
Particle *func_8011D40C(void *at, s32 life, s32 moves, s32 kind);
void func_8011D5A0(Vec3 *pos, Vec3 *vel, s32 spread, s32 up, s32 size, s32 rnd, s32 kind, s32 other, s32 odds, s32 n);
void func_8011D704(Vec3 *pos);
void func_8011D8AC(Vec3 *pos, MATRIX *m);
void func_8011DA64(void);
void func_8011DDD0(s32 a);
void func_8011E990(void *a);

#ifdef __cplusplus
}
#endif

#endif /* PARTICLES_H */
