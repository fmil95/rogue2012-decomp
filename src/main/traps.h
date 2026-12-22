#ifndef TRAPS_H
#define TRAPS_H

/* traps.cpp: the moving things of the levels that attack or carry cars */
#include "main.h"

typedef struct U5E
{
    u8 pad0[0x14 - 0x0];
    void *unk14;
    s32 unk18;
    u8 pad1C[0x24 - 0x1C];
    s32 unk24;
    u8 pad28[0x2C - 0x28];
    s32 unk2C;
    u8 pad30[0x5E - 0x30];
    u8 unk5E;
} U5E;

/* a plane: normal and distance */
typedef struct Plane20
{
    u8 pad0[8];
    Vec3 n;
    s32 d;
    u8 pad18[8];
} Plane20;

typedef struct U2A8
{
    u8 pad0[0x2A8];
    Cycle unk2A8;
} U2A8;

#define MAX(a, b) ((a) > (b) ? (a) : (b))

typedef struct Decoy
{
    u8 pad0[0x88];
    u8 unk88;
    u8 pad89[0xB0 - 0x89];
    s16 unkB0;
    u8 padB2[0x158 - 0xB2];
    Particle *unk158;
} Decoy;

typedef struct HdpHits
{
    s32 unk0;
    HdpPoint pts[12];
} HdpHits;

/* the ground and the things that belong to it */
#define IS_GROUND(id) ((id) == 1 || (id) == 1100 || (id) == 1130 || ((id) >= 500 && (id) <= 828))

/* the club of func_8014F35C: move it to this place in its car's hand */
#define CLUB_HOLD(x, y, z)                                           \
    at.vx = func_80176CBC(D_801B493C.vx, (x), 9);                    \
    at.vy = func_80176CBC(D_801B493C.vy, (y), 9);                    \
    at.vz = func_80176CBC(D_801B493C.vz, (z), 9);                    \
    func_801253C8(&D_801B493C, &at);                                 \
    mathMulTransVec(&p->unk738->mat, (VECTOR *)&at, (VECTOR *)&off); \
    cs->pos.vx = p->unk738->pos.vx + off.vx;                         \
    cs->pos.vy = p->unk738->pos.vy + off.vy;                         \
    cs->pos.vz = p->unk738->pos.vz + off.vz

/* turn it, and find where its head is */
#define CLUB_HEAD()                                                         \
    RotMatrixYXZ(&cs->rot, &cs->mat);                                       \
    mathMulTransVec(&cs->mat, (VECTOR *)&u->unk1770[side], (VECTOR *)&off); \
    u->unk1788[side].vx = cs->pos.vx + off.vx;                              \
    u->unk1788[side].vy = cs->pos.vy + off.vy;                              \
    u->unk1788[side].vz = cs->pos.vz + off.vz

#ifdef __cplusplus
extern "C"
{
#endif

/* in this order, by address: the file lays its variables out in the order of their first declaration */
extern s32 D_801B48D0[];
extern Vec3 D_801B493C;
extern SVECTOR D_801C35DC;
extern SVECTOR D_801C35E4[];
extern s16 D_801C35EC[2];
extern SVECTOR D_801C35F0[];

void func_8014996C(U17DC *u);
void func_80149BA4(U17DC *u);
void func_80149D40(U17DC *p, s32 i, s32 v, s32 j);
u8 func_80149D84(U17DC *u, s32 kind, Player *p, Vec3 *pos, s32 target, s32 alt);
u8 func_8014A344(U17DC *u, s32 kind, Vec3 *pos, SVECTOR *rot, Car *on, s32 id, s32 who, s32 alt);
s32 func_8014A5F8(U17DC *u, FocusTarget *t);
s32 func_8014B7BC(void *p, s32 i);
void func_8014B7D8(void *a, s32 b, s32 *range);
void func_8014B840(U17DC *u);
void func_8014C2C4(U17DC *u, FocusTarget *t);
void func_8014C57C(U17DC *u, FocusTarget *t, Vec3 *d);
void func_8014C81C(U17DC *u, FocusTarget *t);
void func_8014CB30(U17DC *arg0, FocusTarget *arg1);
void func_8014D1F8(void *unused, U5E *p);
void func_8014D250(void *p, U5E *q);
void func_8014D260(void *unused, U5E *p);
void func_8014D2E0(void *a, U5C *q);
u8 func_8014D388(U17DC *u, FocusTarget *t);
void func_8014E81C(void *p, FocusTarget *t, VECTOR *v, Player *o);
void func_8014E9F4(U17DC *arg0, s32 arg1);
void func_8014EAA8(U17DC *u, FocusTarget *t);
void func_8014F1BC(void *unused, FocusTarget *p);
void func_8014F214(void *unused, Vec3 *out, Plane20 *planes, s16 i);
void func_8014F27C(U17DC *p, Car *cs, s32 i);
void func_8014F2CC(U17DC *p, s32 i);
void func_8014F35C(U17DC *u, s32 side);
void func_8015027C(U17DC *u, s32 i);
void func_8015069C(U17DC *p, Car *cs, s32 i);
void func_80150710(U17DC *g, Player *p, s32 i);
void func_801507E0(U17DC *arg0, s32 arg1);
void func_80150BB8(U17DC *u, s32 side, s32 b, s32 c);
void func_80150E7C(U17DC *p, s32 i);
void func_80150E98(U17DC *u, s32 i);
void func_80150FE0(U17DC *p, Car *cs, s32 i);
void func_8015100C(U17DC *p, Car *cs, s32 i);
void func_8015112C(U17DC *u, s32 side);
void func_80151864(U17DC *p, s32 id, s32 on, s32 i);
void func_8015190C(U17DC *p, Car *cs, s32 i, s32 j);
void func_80151944(U17DC *u, Car *cs, s32 a, s32 i);
void func_80151B60(U17DC *arg0, s32 arg1);
void func_801520B4(U17DC *u, s32 kind, s32 side, MATRIX *m, Vec3 *old);
void func_80152404(U17DC *p, Car *cs, s32 i);
void func_80152434(U17DC *u, Car *cs, Obj **o, s32 side);
void func_801526E4(U17DC *arg0, s32 arg1);
void func_80152BB4(U17DC *p, Car *cs, s32 i);
void func_80152BE4(U17DC *w, Player *car, Car *obj, SVECTOR *a3, s32 idx);
void func_80152EB0(U17DC *u, s32 side);
void func_80153260(U17DC *p, Car *cs, s32 i);
void func_801532DC(U17DC *t, s32 i);
void func_8015367C(U17DC *p, Vec3 *pos);
s32 func_8015378C(U17DC *p);
void func_801537C0(U17DC *u);
void func_80153B20(U17DC *p, Vec3 *pos, SVECTOR *rot, s32 i);
void func_80153CA0(U17DC *p, s32 i);
void func_80153DC8(U17DC *p, UnkB4 *q);
s32 func_80153E34(U17DC *p, Player *pl, Car *on, s32 v);
void func_80153F38(U17DC *arg0);
void func_801544D8(U17DC *p, Car *cs);
void func_801544FC(U17DC *p, Vec3 *pos, s32 v);
void func_8015454C(U17DC *p);
void func_8015464C(s32 a, Vec3 *pos);
void func_801547DC(void *unused, Player *p);
void func_801548C8(U17DC *p, Player *pl);
void func_80154918(void *unused, U15C *p);

#ifdef __cplusplus
}
#endif

#endif /* TRAPS_H */
