#ifndef GAME_B_H
#define GAME_B_H

/* game_b.cpp: game code */
#include "main.h"

typedef struct Codes
{
    s32 code0;
    s32 code1;
    s32 code2;
    s32 code3;
    u8 pad10[59];
    u8 tutorial;
} Codes;

typedef struct Bank
{
    u8 pad[632];
    s32 busy[4];
} Bank;

#ifdef __cplusplus
extern "C"
{
#endif

extern u8 D_801C3354[6];

void func_8012EEA0(Player *p);
void func_8012EEE8(Player *p, u8 a, u8 b, s32 t);
void func_8012EFE4(Player *p);
void func_8012F0EC(UDEC *p, s32 node);
void func_8012F320(Player *c);
void func_8012FF6C(Player *p);
void func_80130198(Player *p, s32 *a, s32 *b, u8 *c, u8 *d);
void func_80130218(Player *p, s32 *a, s32 *b, u8 *c, u8 *d);
s32 func_801302A4(Player *p);
void func_80130430(Player *c);
void func_80130984(Player *p, s32 *t);
void func_80130A58(Player *p);
void func_80130B54(Player *p);
void func_80130C14(Player *p);

#ifdef __cplusplus
}
#endif

#endif /* GAME_B_H */
