#ifndef MEMC_H
#define MEMC_H

#include "game.h"

/* MEMC.BIN: types, prototypes and external globals */

#ifdef __cplusplus
extern "C" {
#endif

/* game setup shared with the main executable */
typedef struct Setup {
    u8 mode;
    u8 unk1;
    u8 unk2[2];
    u8 level;
    u8 unk5;
    u8 unk6;
    u8 link; /* link cable game */
    u8 unk8[2];
    u8 boss[2]; /* boss variant of the level */
    u8 car[3];
    u8 unkF;
    s32 unk10;
    u16 unk14;
    u16 unk16;
    u8 pad18[0x3C - 0x18];
} Setup;

/* more of the game setup, saved with it */
typedef struct Extra {
    u8 unk0[0x11];
} Extra;

/* the icon frames and clut of a save, copied out of the TIM images */
typedef struct Clut {
    u8 unk0[0x20];
} Clut;

typedef struct Icon {
    u8 unk0[0x80];
} Icon;

/* libgs image info */
typedef struct GsIMAGE {
    u32 pmode;
    s16 px, py, pw, ph;
    u32 *pixel;
    s16 cx, cy, cw, ch;
    u32 *clut;
} GsIMAGE;

/* libapi directory entry of a memory card file */
typedef struct DIRENTRY {
    char name[20];
    s32 attr;
    s32 size;
    struct DIRENTRY *next;
    s32 head;
    char system[4];
} DIRENTRY;

/* libgpu primitives */
/* libgpu primitive header */
typedef struct P_TAG {
    u32 addr : 24;
    u32 len : 8;
    u8 r0, g0, b0, code;
} P_TAG;

/* libgpu TILE: a flat rectangle */
typedef struct TILE {
    u32 addr : 24;
    u32 len : 8;
    u8 r0, g0, b0, code;
    s16 x0, y0;
    s16 w, h;
} TILE;

typedef struct SPRT_16 {
    u32 addr : 24;
    u32 len : 8;
    u8 r0, g0, b0, code;
    s16 x0, y0;
    u8 u0, v0;
    u16 clut;
} SPRT_16;

typedef struct DR_MODE {
    u32 addr : 24;
    u32 len : 8;
    u32 code[2];
} DR_MODE;

typedef struct RECT {
    s16 x, y, w, h;
} RECT;

/* the header block of a memory card save */
/* the memory card file header the BIOS reads */
typedef struct SaveHeader {
    char magic[2]; /* "SC" */
    u8 type;       /* low nibble: icon frames */
    u8 blocks;
    char title[64];
    u8 pad44[0x60 - 0x44];
    u16 clut[16];
    u8 icon[3][0x80];
} SaveHeader;

typedef struct SaveFile {
    SaveHeader hdr;
    Setup setup;
    Extra extra;
    u8 pad24D[0x250 - 0x24D];
    s32 pads[2];      /* a controller layout was saved for the pad */
    u8 pad258[0x260 - 0x258];
    s32 buttons[2][9];
    u8 pad2A8[0x2F0 - 0x2A8];
    s32 unk2F0;
    s32 unk2F4;
    u8 pad2F8[0x300 - 0x2F8];
    u8 mode;
    u8 unk301;
    u8 pad302[0x304 - 0x302];
    s32 size;
    u8 pad308[0x30D - 0x308];
    s8 ammo[2][9];
    s8 unk31F[2][9];
    u8 pad331[0x334 - 0x331];
    s32 score[2];
} SaveFile;

/* one block of a card, as shown on screen */
typedef struct Slot {
    DIRENTRY *file; /* the save this block belongs to */
    SaveFile *save;
    SPRT_16 icon;
    DR_MODE tpage;
    s32 timer;
    s32 x, y;
    s32 tx, ty;    /* icon frames in vram */
    s32 cx, cy;    /* icon clut in vram */
    u32 frame;
    u16 marked;
} Slot;

/* a text label drawn on the screen */
typedef struct Label {
    s32 x, y;
    void **image;
} Label;

extern s32 D_801B38E4[2];
extern s32 D_801B38F4[];
extern s32 D_801B393C[4];
extern Setup D_801B3960;
extern Extra D_801B399C;

void func_8013AF34(s32);
void func_80167088(s32, s32, s32, s32);
void func_8016740C(s32, s32, s32, s32);
s32 func_80120170(Game *, s32);
void func_80120064(Game *, s32, s32);
void func_8012BD20(void *, s32, s32);
void func_80136840(void);
void func_8013B7F8(char *, const char *);
s32 sprintf(char *, const char *, ...);
void *memcpy(void *, const void *, u32);
void *memset(void *, s32, u32);
void func_801593DC(u32 *, GsIMAGE *); /* GsGetTimInfo */
void func_8016C070(s32, s32);
s32 func_8016C0A4(s32, s32);
void func_8016C0CC(s32, s32, s32);
s32 func_8016C0F0(s32);
void func_80138370(s32, void *, s32, s32);
s32 func_80154A7C(DIRENTRY *, const char *);
s32 rand(void);
void func_8015A9D8(u16 *, s32, s32); /* LoadClut */
s32 func_8015B5AC(s32, s32, s32, s32); /* GetTPage */
u16 func_8015B5E8(s32, s32);         /* GetClut */
void func_8015B7B4(void *, s32);      /* SetShadeTex */
void func_8015C008(s32);             /* DrawSync */
void func_8015C2B4(RECT *, void *);   /* LoadImage */
void func_8015C5A0(void *);           /* DrawPrim */
void func_8015F9BC(void *);           /* operator delete */
u8 func_8016B6DC(s32, s32);
void func_8017DF34(s32);
void func_8017DF60(void);
void func_8017DF80(void);
void func_8017DFD0(void);
s32 func_8017F07C(s32, s32 *, s32 *);

void func_801F57E4(void *self);
void func_801F5804(void *self);

/* the slots of both memory cards' screens */
typedef struct Cards {
    Slot slot[2][15];
} Cards;

void func_801F9518(Cards *cards, s32 card);
const char *func_801F9894(void *self);
void func_801F9958(void *self, SaveHeader *save);

typedef struct DRAWENV {
    u8 pad[0x5C];
} DRAWENV;

typedef struct DISPENV {
    u8 pad[0x14];
} DISPENV;

extern DRAWENV D_801B2E3C[2];
extern DISPENV D_801B2EF4[2];

void func_80133658(void);
void func_8016BB58(void);
void func_8016BB9C(void);
void func_8013841C(void *, const char *, void **);
void func_8015C66C(DRAWENV *); /* PutDrawEnv */
void func_8015C838(DISPENV *); /* PutDispEnv */
void func_80139FC4(s32);
void func_8013B8AC(char *, const char *);
char *func_80154A9C(const char *, const char *); /* strstr */
char *strcpy(char *, const char *);
void func_8017E018(s32);
void func_8017E234(s32);
void func_8017E5EC(void);
void func_8017DE0C(void);
void func_8017EA0C(s32, DIRENTRY *, void *, s32, s32);
void func_8017EE5C(s32, const char *, DIRENTRY *, s32 *, s32, s32);
s32 func_8017F414(s32);
void func_8017EC34(s32, const char *, void *, s32, s32);
s32 func_8017F18C(s32, const char *, s32);
s32 func_8017F2F8(s32, const char *);
char *func_80154A8C(char *, const char *); /* strcpy */
s32 func_801F8874(void *self, u8 *name, s32 pad);
void func_801F8BF8(void *self, Game *game, SaveFile *save, char *buf, const char *name);
void func_80167208(s32, s32);
void func_80167228(s32, s32, s32, const char *);
s32 func_801F8708(void *self, s32 pad, s32 *sel);
void func_801F8F18(void *self, Game *game, SaveFile *save);
void func_801F9250(void *self, Slot *slots, DIRENTRY *dir, s32 n);
void func_801F9364(void *self, SaveFile *save, Slot *s);
void func_801F9438(void *self, SaveFile *save, Slot *s);
void func_801F94E4(Cards *cards);
void func_801F96E8(void *self, s32 db, u8 *show);
bool func_801F976C(Cards *cards, s32 card, s32 i);
void func_801F9810(void *self);
bool func_801F991C(void *self, SaveFile *save);
s32 func_801F9E8C(Cards *cards, s32 *card, s32 i);
s32 func_801F9FC8(Cards *cards, s32 *card, s32 i);
s32 func_801FA108(Cards *cards, s32 *card, s32 i);
s32 func_801FA244(Cards *cards, s32 *card, s32 i);
bool func_801FA38C(Cards *cards, s32 card, s32 i);
void func_801FA3C4(Cards *cards, s32 card, s32 i, s32 mark);

/* 5864's literals, which the compiler shares with this function */
extern const char D_801F54F0[]; /* "2P" */
extern const char D_801F54F4[]; /* "1P" */
extern const char D_801F54F8[]; /* "RT %s %s %s" */

#ifdef __cplusplus
}
#endif

#endif /* MEMC_H */
