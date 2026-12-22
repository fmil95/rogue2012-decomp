#ifndef VIEW_H
#define VIEW_H

/* view.cpp: views: cameras, display and draw environments */
#include "main.h"

typedef struct ViewMode
{
    s32 projH;        /* 0x00 */
    s32 unk4;
    s32 geomScreen;   /* 0x08 */
    s32 unkC;
    s32 dispW, dispH; /* 0x10 */
    s32 w, h;         /* 0x18 */
    s32 x, y;         /* 0x20 */
    s16 unk28;
    s16 unk2A;
    s16 unk2C;
    u8 pad2E[0x60 - 0x2E];
} ViewMode;

#ifdef __cplusplus
extern "C"
{
#endif

/* in this order, by address: the file lays its variables out in the order of their first declaration */
extern MATRIX D_801C2E14;
extern ViewMode D_801C2E34[];

void func_80178CB0(void);
void func_80178CB8(void);
void viewCreate(ViewEnv *env, s32 mode, s32 i);
void viewLoadMode(s32 mode);
void func_80179064(s32 i);
Vec3 *func_80179278(s32 i);
Vec3 *func_8017929C(s32 i);
s32 func_801792C0(s32 i);
SVECTOR *func_801792DC(s32 i);
Vec3 *func_801792F8(s32 i);
void func_80179314(SVECTOR *rot, s32 i);
void func_8017935C(Vec3 *pos, s32 i);
Car *func_801793A4(s32 i);
View *func_801793C0(s32 i);
void func_801793E4(s32 v);
s32 func_801793F8(s32 i);
void func_80179414(s32 v, s32 i);
void func_8017942C(void);
void func_80179454(Car *cs, s32 v);
Car *func_801794B8(s32 i);
void func_801794E4(Vec3 *pos, s32 i);
void viewSetBgColor(s32 r, s32 g, s32 b);
void func_801795BC(s32 i, u8 r, u8 g, u8 b);
void func_80179610(s32 *r, s32 *g, s32 *b);
void viewGetCentre(s32 i, s32 *x, s32 *y);
void func_801796BC(s32 i, s32 *x, s32 *y, s32 *w, s32 *h);
s32 func_8017976C(void);
void func_80179778(void);
void func_80179788(DISPENV *disp);
s32 func_801797B4(s32 i);
s32 viewGetProjH(s32 i);
void viewGetDisplaySize(s32 *w, s32 *h);
s32 func_8017985C(void);
void memCopyWords2(s32 *dst, s32 *src, s32 n);
ViewEnv *func_80179894(s32 i);

#ifdef __cplusplus
}
#endif

#endif /* VIEW_H */
