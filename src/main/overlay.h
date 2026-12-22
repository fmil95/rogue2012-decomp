#ifndef OVERLAY_H
#define OVERLAY_H

/* overlay.cpp: where the overlays are loaded, and what the game calls in them */
#include "main.h"

typedef struct AirportEngine
{ /* AIRPORT's: the plane's engine */
    u8 pad0[0x10];
    s32 unk10;
    s32 unk14;
    s16 unk18;
} AirportEngine;

#ifdef __cplusplus
extern "C"
{
#endif

extern const u32 D_800F4580;
extern AirportEngine D_801F901C;

void func_801F5414(void);
void func_801F5420(void *l, s16 i);
void func_801F5424(void *a);
void func_801F542C(void *a);
void func_801F5438(void *p);
void func_801F5440(void);
void func_801F544C(void *a);
void func_801F5450(void);
void func_801F5458(void *p);
void func_801F5460(void *a);
void func_801F5468(Obj *o, s32 kind);
void func_801F5470(Obj *o, s32 kind);
void func_801F5478(void *p);
void func_801F5490(void *a, void *b);
void func_801F54A0(void *a);
void func_801F54A4(Obj *o, s32 kind);
void func_801F54A8(void);
void func_801F54B4(void *a);
void func_801F54B8(void *a, void *b);
void func_801F54C0(void *a, void *b);
void func_801F54C4(void *a, void *b);
void func_801F54C8(void *p);
void func_801F54D0(void *a, void *b);
void func_801F54DC(void *a, void *b);
s32 func_801F54FC(void *a);
void func_801F5500(void *a, void *b);
void func_801F550C(void);
void func_801F550C_g(void); /* the same address in another overlay */
void func_801F552C(void *a, void *b);
void func_801F5550(void *p, Vec3 *v, s32 c, s32 d);
void func_801F556C(void *p, Vec3 *v, s32 c, s32 d);
void func_801F5578(void *a, void *b);
void func_801F557C(void *a, void *b);
void func_801F55B8(void *p, Vec3 *v, s32 c, s32 d);
void func_801F55C8(void *p, Vec3 *v, s32 c, s32 d);
void func_801F55E4(void *a);
void func_801F5608(void *a);
s32 func_801F56DC(s32 i);
void func_801F56F8(void *a, s32 b);
void func_801F5708(void *a);
void func_801F5750(void *a);
void func_801F5760(void *a);
s32 func_801F5794(void *settings); /* MEMC.BIN has a function there */
s32 func_801F57BC(void *settings, s32);
void func_801F57E4(void *settings);
void func_801F581C(void *a);
void func_801F5840(void *a, s16 b);
void func_801F585C(Lane *l, s16 i);
s32 func_801F5864(void *a, void *b, s32 c);
void func_801F5868(void *a);
void func_801F58A8(void *a, void *b);
void func_801F58D0(void *p, Vec3 *v, s32 c, s32 d);
void func_801F5918(void *a);
void func_801F592C(void *p);
void func_801F599C(void *a, void *b);
void func_801F59A8(void *p, Vec3 *v, s32 c, s32 d);
void func_801F59C8(void *a, void *b);
void func_801F59F0(void *a);
void func_801F59F8(void);
s32 func_801F5A0C(s32 a, s32 b);
void func_801F5A34(void *a, void *b);
void func_801F5A58(void *p, Vec3 *v, s32 c, s32 d);
void func_801F5B94(void *a);
void func_801F5C30(void *a);
void func_801F5C78(void *a, void *b);
void func_801F5C90(void *a);
void func_801F5CD0(void *a);
void func_801F5CF0(void *p);
void func_801F5D1C(void *a, s32 b);
void func_801F5D5C(void *a);
void func_801F5D68(void *p);
void func_801F5D9C(void *a, void *b);
void func_801F5DA0(void *p, Vec3 *v, s32 c, s32 d);
void func_801F5DDC(void *a, void *b);
void func_801F5DE0(void);
void func_801F5DE8(void *p, Vec3 *v, s32 c, s32 d);
void func_801F5E34(Obj *o, s32 kind);
void func_801F5E5C(void *a, void *b);
void func_801F5E8C(void);
void func_801F5E94(void);
void func_801F5EC4(void *a, void *b);
void func_801F5ECC(void *a, void *b);
void func_801F5ED0(void *a, void *b);
void func_801F5EE4(Obj *o, s32 kind);
void func_801F5EF8(void *a, void *b);
void func_801F5F14(void);
void func_801F5F18(void *a, void *b);
void func_801F5F20(void *a, void *b);
void func_801F5F2C(void *a);
void func_801F5F34(void *a);
void func_801F5F38(void);
void func_801F5F44(void *a);
void func_801F5F9C(void *a, void *b);
void func_801F5FC0(void *a, void *b);
void func_801F5FD8(void *a, void *b);
void func_801F5FF0(void *a, void *b);
void func_801F5FFC(void *a);
void func_801F627C(void *a);
void func_801F6420(void);
void func_801F648C(void *a);
void func_801F64AC(Obj *o, s32 kind);
void func_801F64F0(void *a, void *b);
void func_801F6514(void);
void func_801F6530(void *a, void *b);
void func_801F6548(void *a, void *b);
void func_801F65C0(void *p, Vec3 *v, s32 c, s32 d);
void func_801F66AC(void *a);
void func_801F66CC(void *p);
void func_801F6724(void *a);
void func_801F67BC(void *p, Vec3 *v, s32 c, s32 d);
void func_801F67D4(void *p, Vec3 *v, s32 c, s32 d);
void func_801F6804(void *a, void *b, s32 c);
void func_801F6818(void *a, void *b);
void func_801F6824(void *a, void *b);
void func_801F6848(void *a, void *b);
void func_801F6854(void *a);
void func_801F6B20(void *a);
void func_801F6B3C(void *a, void *b);
void func_801F6B88(void *p, Vec3 *v, s32 c, s32 d);
void func_801F6CE8(void *a);
void func_801F6D58(void *a);
void func_801F6DC4(void *a, void *b);
void func_801F6E04(void *a, void *b);
void func_801F6E10(void *a, void *b);
void func_801F6E1C(void *a);
void func_801F6F34(void *p, Vec3 *v, s32 c, s32 d);
void func_801F7080(void *a, s32 b);
void func_801F7104(void *a);
void func_801F7144(void *a, void *b);
void func_801F71B0(void *a, void *b);
void func_801F71E8(void *a, Player *p);
void func_801F7254(void *p, Vec3 *v, s32 c, s32 d);
s32 func_801F725C(void *settings, Game *g, s32 v);
void func_801F73F0(void *a);
void func_801F7538(void);
void func_801F7568(void *a);
void func_801F7578(void *p);
void func_801F75EC(Obj *o, s32 kind);
void func_801F763C(void);
void func_801F769C(void *a);
void func_801F76A0(void *a, void *b);
void func_801F76B8(void *p, Vec3 *v, s32 c, s32 d);
void func_801F76D8(void *a, void *b);
void func_801F76F0(void *a, void *b);
void func_801F771C(void *a, void *b);
void func_801F7728(void *a);
void func_801F7788(void *a);
void func_801F77C8(void *a);
void func_801F7A54(void *p, Vec3 *v, s32 c, s32 d);
void func_801F7B44(void);
void func_801F7B98(Obj *o, s32 kind);
void func_801F7BF8(void);
u32 func_801F7D80(s32 a);
s32 func_801F7F00(void *a);
void func_801F7F28(void);
void func_801F7F84(Obj *o, s32 kind);
void func_801F7FD4(void);
void func_801F80A8(Camera *c);
void func_801F80B0(void);
void func_801F8138(void *a, s32 b);
void func_801F8234(void *a);
void func_801F8258(void);
void func_801F82A4(Obj *o);
s32 func_801F82C0(s32 *a, void *b, s32 c);
void func_801F82E4(void);
void func_801F8374(s32 a);
s32 func_801F8420(s32 a, void *b, void *c, void *d);
void func_801F8498(void *a);
void func_801F85EC(void *a);
void func_801F8610(void *a, void *b);
s32 func_801F8658(s32 *a, void *b, s32 c);
void func_801F86C4(void *a, void *b);
void func_801F8778(void *a, void *b);
void func_801F8784(void *p, Vec3 *v, s32 c, s32 d);
void func_801F8A28(void *a);
s32 func_801F8A78(void *a);
void func_801F8C38(void *p, Vec3 *v, s32 c, s32 d);
void func_801F8D40(Camera *cam, Vec3 *v, s32 c, s32 d);
s32 func_801F8F70(s32 a, s32 b, s32 c);
void func_801F9A20(void *a);
void func_801F9AA0(void *a, void *b);
void func_801F9B10(void *a, void *b);
void func_801F9B90(void *a, void *b);
void func_801F9C0C(void *a, void *b);
void func_801F9C7C(void *a, void *b);
void func_801F9CD8(void *a, void *b);
void func_801F9D34(void *a, void *b);
void func_801F9D9C(void *p, Vec3 *v, s32 c, s32 d);
void func_801FA008(void *a);
void func_801FA318(void *p);
s32 func_801FA4EC(void *a);
void func_801FA9E8(void *a, s32 b);
void func_801FAB5C(void *a, void *b);
void func_801FAB68(void *a, void *b);
void func_801FAC24(void *p, Vec3 *v, s32 c, s32 d);
void func_801FADFC(void *a);
void func_801FB448(void *a, s32 b);
void func_801FB510(void *a, void *b);
void func_801FB550(void *a, void *b);
void func_801FB598(void *a, void *b);
void func_801FB5E0(void *a, void *b);
void func_801FB628(void *a, void *b);
void func_801FB668(void *p, Vec3 *v, s32 c, s32 d);
void func_801FB940(void *a, s32 b);

#ifdef __cplusplus
}
#endif

#endif /* OVERLAY_H */
