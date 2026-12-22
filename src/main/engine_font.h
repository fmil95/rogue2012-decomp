#ifndef ENGINE_FONT_H
#define ENGINE_FONT_H

/* engine_font.cpp: SingleTrac engine (fonts, hit detection) */
#include "main.h"

/* the global hit plane: normal, distance and what a hit reports */
typedef struct HdpPlane
{
    s16 x, y, z, pad;
    s32 d;
    u8 unkC, unkD; /* unkC: 2 for a sphere */
    u16 unkE;
    s32 cx, cy, cz; /* 0x10 sphere: centre and squared radius */
    s32 r2;
} HdpPlane;

typedef struct FontState
{
    u8 w, h;     /* 0x00 */
    u8 unk2;
    u8 cellW;    /* 0x03 */
    u8 r, g, b;  /* 0x04 */
    u8 v0;       /* 0x07 */
    SPRT sprite; /* 0x08 */
    u8 unk1C[4];
    u_long unk20;
    u8 pad24[0x28 - 0x24];
} FontState;

#define UV_MAX(a, b) ((a) < (b) ? (b) : (a))

#ifdef __cplusplus
extern "C"
{
#endif

/* in this order, by address: the file lays its variables out in the order of their first declaration */
extern FontState D_801BC180[];
extern HdpPlane D_801BC1F8;

s32 fontStringWidth(s32 font, char *text);
s32 fontPrintCenteredXY(s32 font, s32 x, s32 y, char *text);
void fontSetColor(s32 i, s32 r, s32 g, s32 b);
void func_801670B4(s32 font);
void func_80167104(s32 font);
void func_80167154(s32 font);
void func_80167208(s32 font, u8 v);
void fontPrintXY(s32 font, s32 x, s32 y, char *text);
s32 fontPrint(s32 font, char *text);
void func_8016740C(s32 font, s16 x, s16 y, u8 c);
void func_80167434(s32 font, u8 c);
s32 func_801675F4(s32 font, s32 x, s32 y, char *text, TextPrims *t);
s32 func_80167620(s32 font, s32 x, s32 y, char *text, TextPrims *t);
s32 func_80167698(s32 font, char *text, TextPrims *t);
void func_80167844(void *buf, char *name);
void func_801679F0(SPRT *s, s32 font, u8 c);
u16 Load4BitClut(u_long *clut, s32 x, s32 y);
void gpuLoadImageLine(void *p, s32 x, s32 y, s32 w);
void gpuStoreImageLine(void *p, s32 x, s32 y, s32 w);
void grutilsUvBounds(u8 *uv, u16 *x0, u16 *y0, u16 *x1, u16 *y1);
s32 grutilsParseSpriteRects(SpriteSource *source, SpriteRect *rec, s32 requested);
s32 grutilsParse2DSprite(SpriteSource *source, SpriteRect *rec, s32 requested);
void func_80167F30(s32 n, SPRT *first, SpriteRect *font, u_long *ot);
void timIntoVRAM2(u_long *tim);
u32 bitmapParseContainer2(u32 *data);
void func_801683EC(Car *cs, HdpPoints *hp, s32 a, s32 b, s32 c);
void func_801685F8(s32 v);
void func_80168628(s32 v);
void func_80168634(s32 v);
void hdpSetPlane(s16 *normal, s32 d, u8 unkD, u16 unkE);
void func_80168678(Vec3 *centre, s32 r, u8 unkD, u16 unkE);
void func_801686BC(void);
void hdpTestPlane(Car *car, s32 *pos, HdpPoints *hp);
void func_80168840(Car *car, s32 *pos, HdpPoints *hp);
void func_801689D4(ObjRef *a, s32 x, s32 y, s32 z);

#ifdef __cplusplus
}
#endif

#endif /* ENGINE_FONT_H */
