#ifndef GAME_MAIN_H
#define GAME_MAIN_H

/* game_main.cpp: from main (80133EC0): menus, screens, textures, the hit pass */
#include "main.h"

typedef struct LinkWord
{
    u32 unk0 : 8;
    u32 unk1 : 8;
    u32 unk2 : 8;
    u32 unk3 : 8;
} LinkWord;

#ifdef __cplusplus
/* one of the few classes with virtual functions: the pointer to them comes after its two words */
typedef struct Manager
{
    s32 unk0;
    s32 unk4;

#ifdef PLATFORM_PC
    /* gcc 2.x's layout, which cd_audio.cpp's table is written in */
    CdVEntry *vtbl;

    void call(s32 i, s32 arg) { vtbl[i].fn((u8 *)this + vtbl[i].delta, arg, 0, 0); }
    void off() { call(1, 0); }
    void play(s32 track) { call(2, track); }
    void stop(s32 how) { call(3, how); }
    void resume(s32 how) { call(4, how); }
#else
    virtual void off();
    virtual void play(s32 track);
    virtual void stop(s32 how);
    virtual void resume(s32 how);
#endif
} Manager;
#endif

/* what the options and cheats screens set */
typedef struct CarOptions
{
    u8 unk0;
    u8 music; /* volumes */
    u8 sfx;
    u8 lock;
    u8 unk4[4];
    u8 pad[2]; /* controller layout of each player */
    u8 unkA[2];
    u8 unlocked[5];
} CarOptions;

typedef struct MenuList
{
    s32 v[4];
} MenuList;

typedef struct CarModels
{
    s32 v[17];
} CarModels;

/* what a match keeps between levels: D_801B3960 */
typedef struct MatchState
{
    u8 lives[4];
    u8 level;
    u8 unk5;
    u8 unk6;           /* players */
    u8 linked;         /* 0 no link cable, 1 master, 2 slave */
    u8 unk8;
    u8 unk9;
    u8 unkA;
    u8 unkB;
    u8 unkC;
    u8 unkD;
    u8 unkE;
    s8 unkF;
    u8 unk10[4];
    u8 pad14[8];
    struct
    {
        u16 unk0, unk2, unk4, unk6;
    } vs[4];
} MatchState;

typedef struct ThreeWords
{
    s32 v[3];
} ThreeWords;

#ifdef __cplusplus
extern "C"
{
#endif

/* in this order, by address: the file lays its variables out in the order of their first declaration */
extern u8 D_801B2F1C[];
extern char *D_801B378C[];
extern char *D_801B379C[];
extern char *D_801B37D0[];
extern char *D_801B3818[];
extern char *D_801B3828[];
extern s32 D_801B386C[];
extern char *D_801B389C[];
extern char *D_801B38A8[];
extern s32 D_801B38B4[];
extern s32 D_801B38E4[4];
extern s32 D_801B38F4[18];
extern s32 D_801B393C[4];
extern s32 D_801B394C[];
extern MatchState D_801B3960;
extern struct CarOptions D_801B399C;
extern s32 D_801C3470;
extern s32 D_801C3474;
extern char D_801C34AC[];
extern Manager *D_801C34F8;
extern const MenuList D_800F39F8;
extern const MenuList D_800F3A08;
extern const CarModels D_800F3B60;
extern const ThreeWords D_800F3B30; /* where the pointer goes for each answer */

s32 func_801345EC(s32 a0);
s32 func_801347A0(s32 *mode, s32 a1);
s32 func_80134DF4(s32 a0);
void func_801351F4(u8 c);
s32 func_80135260(void);
s32 func_801352C4(s32 a, s32 b, s32 c, s32 d);
s32 func_801355CC(void);
s32 func_80135A84(s32 a0);
s32 func_80136718(s32 player, s32 car);
void func_80136840(void);
s32 func_8013689C(void);
void func_801369BC(u32 buf, char *name);
void timIntoVRAM(u_long *tim);
u32 shellTextureInit(u32 *data);
char *func_80136BC8(void);
char *func_80136C10(void);
void func_80136C58(void);
void func_80136CFC(void);
void func_80136EA4(void);
void func_801382EC(s32 i);
void func_80138368(void);
void screenDisplayImage(s32 right, u_long *tim, s32 x, s32 y);
void func_8013841C(u32 *buf, char *name, u_long **out);
void func_80138494(RenderFrame *base, RenderFrame **cur, s32 *l, s32 *r, s32 n, s32 *state);
void func_80138788(s32 frames, char *text);
s32 func_801387F0(s32 ev);
s32 func_80138DB8(void);
void func_80138F34(void);
void func_80138F8C(void);
void func_801395EC(void);
void func_8013978C(s32 i, s32 v);
void func_801397B0(void);
void func_80139994(void);
void func_80139D54(void);
s32 func_80139DB8(s32 frames, char *s, s32 x, s32 y, s32 *blink);
void func_80139F20(char *text, s32 x, s32 y, s32 *tick);
void func_80139FC4(s32 right);
s32 func_8013A06C(void);
s32 func_8013A07C(s32 player, s32 allowed);
s32 func_8013A440(s32 a, s32 b);
s32 func_8013A654(s32 a, s32 b);
void func_8013A898(s32 x, s32 y, s32 w, s32 h);
s32 func_8013A9CC(void);
u8 func_8013A9F0(s32 i);
void func_8013AA08(s32 view, RenderFrame *db);
void func_8013ACCC(void);
void func_8013AECC(u32 frames, s32 *h, s32 *m, s32 *s);
void func_8013AF34(s32 id);
void func_8013AF7C(s32 a, s32 loud);
void func_8013AFF8(void);
s32 func_8013B1FC(s32 frame, u32 end, s32 c);
s32 func_8013B28C(char *name, u32 end, s32 hires, s32 (*func)(s32, u32, s32));
void func_8013B478(s32 a, s32 y);
u8 func_8013B584(void);
u8 func_8013B594(void);
void func_8013B5A4(s32 v);
s32 func_8013B690(void);
s32 func_8013B69C(void);
void func_8013B6AC(void);
s32 func_8013B6D4(void);

#ifdef __cplusplus
}
#endif

#endif /* GAME_MAIN_H */
