#ifndef VRAM_H
#define VRAM_H

/* vram.cpp: VRAM bitmaps: textures, CLUTs, the space map, TIM containers */
#include "main.h"

/* where a texture went in VRAM: its page, its place and its CLUT's */
typedef struct TexSlot
{
    s32 tpage;
    s32 x, y;
    s32 clutX, clutY;
} TexSlot;

typedef struct BitmapRecord
{
    u32 key;
    TexSlot slot;
} BitmapRecord;

typedef struct TexModel
{
    u8 unk0;
    u8 pad1[0x3 - 0x1];
    u8 unk3;
    s32 unk4;
    s32 unk8;
    u8 *prims;
    u8 pad10[2];
    u8 count;
} TexModel;

typedef struct TexPage
{
    u8 u1, v1;
    u16 page : 5;
    u16 rest : 11;
} TexPage;

typedef struct TexWin
{
    u32 mask : 10;
    u32 x : 5;
    u32 y : 5;
    u32 code : 12;
} TexWin;

#ifdef __cplusplus
extern "C"
{
#endif

void func_80130C7C(char *name);
void func_80130CCC(TexModel *m);
s32 vramPlaceTexture(GsIMAGE *info, s32 col, s32 row);
s32 vramUploadClut(s32 w, s32 h, u_long *img, s32 col, s32 row);
void func_801313FC(s32 *f, s32 b);
void func_80131518(Obj *o, s32 delta);
void bitmapSetupStorage(void);
void func_80131AC4(void);
void func_80131B34(void);
void bitmapMarkRect(s32 x, s32 y, s32 w, s32 h);
s32 bitmapIsFreeXY(s32 x, s32 y);
s32 bitmapIsFree(s32 y, s32 x);
void bitmapMarkUsed(s32 y, s32 x);
s32 bitmapAddRecord(GsIMAGE *info, s32 index, s32 flag);
void bitmapSetKeyTable(u32 *keys);
BitmapRecord *bitmapFindRecord(u32 key);
s32 bitmapRegisterTim(u_long *tim, s32 flag, s32 index);
s32 bitmapParseContainer(u32 *data, s32 flag);

#ifdef __cplusplus
}
#endif

#endif /* VRAM_H */
