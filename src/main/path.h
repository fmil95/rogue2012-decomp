#ifndef PATH_H
#define PATH_H

/* path.cpp: computer cars following the paths */
#include "main.h"

struct BxC0
{
    u8 b[0xC0];
};

struct Bx20
{
    u8 b[0x20];
};

struct Bx40
{
    u8 b[0x40];
};

#ifdef __cplusplus
extern "C"
{
#endif

/* in this order, by address: the file lays its variables out in the order of their first declaration */
extern char D_801806C8[][20];
extern SVECTOR D_801C3240[];

void func_800FF4C8(GamePath *path, s32 i, Vec3 *out, s32 v);
s32 func_800FF594(GamePath *path, Vec3 *pos);
s32 func_800FF710(GamePath *path, Vec3 *pos, s32 i, s32 angle);
s32 func_800FF828(GamePath *path, Vec3 *pos);
void func_800FF868(UDEC *p);
void func_800FF890(U6C *p, s32 a, s32 b);
void func_800FF8B8(UDEC2 *p, s16 i);
void func_800FF9C8(UDEC2 *p);
void func_800FFB58(UDEC2 *p, s32 a);
s32 func_800FFF7C(UDEC2 *p, Vec3 *out, s32 want);
s32 func_80100228(UDEC2 *p, Vec3 *pos, s32 i, s32 c);
s32 func_801003CC(UDEC2 *p, Vec3 *pos, s32 b, s32 c);
s32 func_801004E4(UDEC2 *p);
void func_8010058C(UDEC2 *p, Vec3 *out, s32 node);
void func_80100630(UDEC2 *p);
void func_8010085C(void);
void func_80100A28(void);
void func_80100BE0(GamePath *p, s32 n, s32 m);
s32 func_80100C5C(Rec20 *p);
s32 func_80100C88(SVECTOR *p);
s32 func_80100CBC(UDEC *p);
s32 func_80100E40(UDEC *p);
s32 func_80100E48(UDEC *p);
s32 func_80100E50(UDEC *p);
s32 func_80100E58(UDEC *p);
s32 func_80100E60(UDEC *p);
s32 func_80100E68(UDEC *p);
s32 func_80100E70(UDEC *p);
s32 func_80100E78(UDEC *p);
s32 func_80100E80(UDEC *p);
s32 func_80100E88(UDEC *p);
s32 func_80100E90(UDEC *p);
s32 func_80100E98(UDEC *p);
void func_80100EA0(Rec84 *p);

#ifdef __cplusplus
}
#endif

#endif /* PATH_H */
