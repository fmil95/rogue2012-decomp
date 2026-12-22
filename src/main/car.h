#ifndef CAR_H
#define CAR_H

/* car.cpp: cars: driving, collisions, damage */
#include "main.h"
#include "timer.h"

typedef struct GameSub
{
    u8 pad[316];
    s32 unk13C;
} GameSub;

/* a speed for the time the last frame took */
#define PER_TICK(n) ((s16)timerGetFrameTicks() * (n) / 1000 << 6)

#ifdef __cplusplus
extern "C"
{
#endif

void func_8010B7C8(Player *p);
void func_8010BCB0(Player *p);
void func_8010C098(Player *a);
void func_8010D5FC(Player *p);
void func_8010D7D0(Player *p);
void func_8010D9B0(Player *p);
void func_8010DBC4(Player *p, Vec3 *push);
void func_8010EB6C(Player *p);
s32 func_8010ED2C(Player *a, Player *b);
s32 func_8010F3CC(Player *p, s32 *want, s32 *cur);
s32 func_8010F52C(void *unused, u8 *to, u8 *cur, u8 *on);
void func_8010F5B8(Player *p, s32 i, s32 v);
void func_8010F6C0(Player *a, s32 i, Player *b);
void func_8010F7A4(void *unused, s32 *a, s32 *b);
void func_8010F828(Player *p, Vec3 *v, Vec3 *w);
void func_8010FCF0(Player *p, s32 v);
void func_8010FCFC(UDEC *a, Vec3 *v);
void func_8010FDC4(Player *p, VECTOR *v, s32 speed);
void func_8010FEB8(Player *p, Player *q);
s32 func_8010FF5C(Crasher *a, Crasher *b);
void func_80110FC8(HdpPoints *a, HdpPoints *b, s32 na, s32 nb, s32 ida, s32 idb);

#ifdef __cplusplus
}
#endif

#endif /* CAR_H */
