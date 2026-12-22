#ifndef GAME_A_H
#define GAME_A_H

/* game_a.cpp: game code */
#include "main.h"

typedef struct Rec4
{
    u8 pad0[2];
    u8 unk2;
    u8 pad3;
} Rec4;

typedef struct U78
{
    u8 pad0[4];
    Rec4 *unk4;
    u8 pad8[0x78 - 0x8];
    s32 unk78;
} U78;

/* the step to a point: what func_801250FC gives */
typedef struct PathTurn
{
    s32 dist;
    s32 unk4;
    s16 yaw;
    s16 pitch;
} PathTurn;

typedef struct ObjGroup
{
    u8 pad0[0x18];
    Obj *child[1];
} ObjGroup;

typedef struct TexStrip
{
    u8 pad0[3];
    u8 unk3;
    u8 unk4;
} TexStrip;

/* the strips of a kind of car, for each of the two players */
typedef struct StripSet
{
    TexStrip *strips[4][2];
} StripSet;

#ifdef __cplusplus
extern "C"
{
#endif

void func_800F56B0(UDEC *a, Car *car, s32 id, s32 kind, void *path, s32 n);
void func_800F587C(UDEC *a);
void func_800F5E1C(UDEC *a, Car *cs);
void func_800F5EBC(UDEC *a);
void func_800F6010(UDEC *a);
void func_800F6340(UDEC *a);
void func_800F65F4(UDEC *a);
void func_800F6974(UDEC *a);
void func_800F6D3C(UDEC *a, s32 i);
s16 func_800F6E14(UDEC *a, s32 i, Vec3 *pos);
void func_800F7A58(UDEC *a);
void func_800F7E84(UDEC *p);
void func_800F7EA8(UDEC *p);
void func_800F7EE0(UDEC *a);
s32 func_800F7F9C(UDEC *a);
void func_800F810C(UDEC *a);
void func_800F81F8(UDEC *p);
void func_800F82AC(UDEC *a);
void func_800F836C(UDEC *p);
void func_800F840C(UDEC *a);
void func_800F86A0(UDEC *a);
void func_800F8774(UDEC *a);
void func_800F8858(UDEC *a);
void func_800F893C(UDEC *a);
void func_800F8ABC(UDEC *a);
void func_800F8BF4(UDEC *a);
void func_800F90BC(UDEC *p, U20 *q);
void func_800F9108(Player *p);
void func_800F9178(UDEC *a, s32 v);
void func_800F96EC(UDEC *a);
s32 func_800F992C(UDEC *arg0, s32 *arg1);
s32 func_800FAA90(UDEC *a);
s32 func_800FAD9C(UDEC *a);
s32 func_800FAE38(Player *p, s32 b, s32 *yaw, s32 *pitch, s32 kind);
u8 func_800FAF70(UDEC *a);
s32 func_800FB0A0(UDEC *a);
s32 func_800FB234(UDEC *a);
u8 func_800FB590(UDEC *a);
s32 func_800FC7C8(UDEC *a);
void func_800FC8A4(UDEC *a);
void func_800FCA44(UDEC *a);
void func_800FCC68(UDEC *p, Vec3 *a1, s32 damage, s32 cause);
void func_800FD138(UDEC *a);
void func_800FD278(UDEC *p, s32 v);
void func_800FD29C(UDEC *a);
s32 func_800FD454(UDEC *p);
s32 func_800FD498(UDEC *a);
void func_800FD594(void);
void func_800FD6E0(s32 a, Obj *b, s32 c);
void func_800FDCE0(Obj *o);
void func_800FDDC8(U2 *p);
void func_800FDE00(Player *p);
s32 func_800FE044(s32 i, s32 j);
void func_800FE080(Player *p);
void func_800FE250(Player *p, s32 on);
void func_800FE36C(UDEC *a, s32 on);
void func_800FE458(Player *p, s32 on);
void func_800FE4CC(UDEC *a);
s32 func_800FE76C(UDEC *a);
void func_800FE848(Player *p);
void func_800FE8EC(Player *p);
void func_800FEBAC(Player *p);
void func_800FEC08(U74 *p, s32 a, s32 b);
void func_800FEC24(GamePath *p);
void func_800FECB4(GamePath *path, Vec3 *pos, s32 i, PathStep *out);
s32 func_800FED80(GamePath *p, s32 random);
void func_800FF004(U78 *p);
s16 func_800FF040(GamePath *path, s16 a, s16 b);
void func_800FF164(GamePath *p, s32 a, s32 b, PathDir *out);
s32 func_800FF20C(GamePath *p, Vec3 *pos);
s32 func_800FF2B0(GamePath *path, Vec3 *pos, s32 i);
s32 func_800FF380(GamePath *path, Vec3 *pos, s32 node);
void func_800FF47C(GamePath *path, Vec3 *out, s32 i);

static inline s32 carsOut(U17DC *u) { return u->unk1754; };

#ifdef __cplusplus
}
#endif

#endif /* GAME_A_H */
