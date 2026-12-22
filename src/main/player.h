#ifndef PLAYER_H
#define PLAYER_H

/* player.cpp: the player: driving input, engine, damage, mission state */
#include "main.h"

typedef struct Heli
{
    u8 pad0[0x78];
    u8 unk78;
    u8 pad79[0x15C - 0x79];
    Player *unk15C;
} Heli;

typedef struct Slot
{
    u8 pad[22];
    s16 unk16;
    s8 *unk18;
} Slot;

/* let the speed run down by step, and stop at 0 */
#define COAST(p, step)                \
    if ((p)->unk208.vy != 0)          \
    {                                 \
        if ((p)->unk208.vy > 0)       \
        {                             \
            (p)->unk208.vy -= (step); \
            if ((p)->unk208.vy < 0)   \
            {                         \
                (p)->unk208.vy = 0;   \
            }                         \
        }                             \
        else                          \
        {                             \
            (p)->unk208.vy += (step); \
            if ((p)->unk208.vy > 0)   \
            {                         \
                (p)->unk208.vy = 0;   \
            }                         \
        }                             \
    }

/* a control is 0 off, 1 or -1 for a button, or how far a stick is pushed (to 127) */
#define BY_STICK(v, stick)             \
    if ((u8)((stick) + 1) > 2)         \
    {                                  \
        (v) = (s8)(stick) * (v) / 127; \
    }

#ifdef __cplusplus
extern "C"
{
#endif

extern const Vec3 D_800F4308;

void func_80142918(UDEC *a);
void func_80142AF8(Player *p);
void func_80144150(Player *p);
void func_801446AC(Player *p, s32 v);
void func_801446DC(Player *p);
void func_80144BC8(Player *p, s32 a, s32 b);
void func_80144EC0(Player *p);
s32 func_80144EE8(Player *p, s32 a, s32 b, s32 max);
void func_80144FF8(UDEC *p, s32 v);
void func_801451E0(Player *a);
s32 func_80145FDC(Player *p);
void func_80146040(Player *a);
void func_8014645C(Player *p);
void func_8014662C(Player *p, Vec3 *src, s32 dmg, s32 type);
void func_80146E4C(Player *p);
void func_80146FA4(Player *p);
void func_80147348(Player *p);
void func_801476C0(Player *p);
void func_80147724(Player *car);
void func_80147750(Player *p, s32 unused, s16 v);
void func_80147764(Player *car, s32 frames);
void func_80147778(Player *p);
void func_80147784(Player *p);
void func_80147934(Player *p);
void func_801479F0(Player *p, u8 on);
void func_80147A6C(UDEC *a, s32 dist);
s32 func_80147B88(UDEC *p);
void func_80147D10(Player *p);
void func_80147DD0(UDEC *p);
void func_801481F0(UDEC *p, VECTOR *out, u8 which);
void func_80148420(Player *p, s32 v);
void func_80148704(Player *p);
void func_80148A00(Player *p, s32 v);
void func_80148DB0(Player *p);
void func_801490D4(Player *p);
void func_8014936C(Player *p);
void func_801493A0(Player *p, U5C *q);
void func_80149444(Player *p, s32 v);
void func_8014945C(Player *p);
void func_80149628(Player *p);
void func_80149950(Player *p, s32 v);

#ifdef __cplusplus
}
#endif

#endif /* PLAYER_H */
