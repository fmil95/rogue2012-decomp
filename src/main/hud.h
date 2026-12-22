#ifndef HUD_H
#define HUD_H

/* hud.cpp: head-up display of both views */
#include "main.h"

typedef struct U14
{
    s32 unk0;
    s32 unk4;
    s32 unk8;
    s32 unkC;
    s32 unk10;
} U14;

/* the head-up display of both views, at Game +0x6220. Primitives are doubled: [view][buffer] */
/* one axis of two pushes put together: opposite ones cancel, else the longer wins */
#define JOIN_PUSH(to, with)              \
    {                                    \
        if ((to) * (with) < 0)           \
        {                                \
            (to) = ((to) + (with)) >> 1; \
        }                                \
        else if ((to) < 0)               \
        {                                \
            if ((with) < (to))           \
            {                            \
                (to) = (with);           \
            }                            \
        }                                \
        else if ((to) < (with))          \
        {                                \
            (to) = (with);               \
        }                                \
    }

typedef struct FontSprite
{
    u8 pad0[4];
    u8 r, g, b;
    u8 pad7[0x8 - 0x7];
    s16 unk8;
    s16 unkA;
    s16 unkC;
    s16 unkE;
    s16 unk10;
    s16 unk12;
    s16 unk14;
    s16 unk16;
    u8 pad18[0x28 - 0x18];
} FontSprite;

#ifdef __cplusplus
extern "C"
{
#endif

/* in this order, by address: the file lays its variables out in the order of their first declaration */
extern s32 D_801807B8[];
extern s32 D_80180800[];
extern s32 D_80180848[];
extern s32 D_80180890[];
extern s32 D_801808D8[];
extern s32 D_80180920[];
extern char *D_8018098C[];

void func_80100EF0(s32 a0, s32 i, s32 a, s32 b, s32 c);
void func_80100FBC(Hud *v);
void func_80101144(Hud *p, s32 v);
void func_80101150(Hud *p, u32 i, Player *pl);
void func_801011E4(Hud *h, s32 i, s32 mode, Car *obj);
void func_80101750(Hud *p, s32 i, u8 v);
void func_80101780(Hud *h);
s32 func_80102710(Hud *v, s32 i, s32 kind, HdpPoint *h);
void func_801029F4(Hud *v, s32 i);
void func_80102B34(Hud *h, s32 i, Vec3 *to);
void func_80102E88(Hud *v, s32 i, Vec3 *pos, u8 on);
void func_80102F48(Hud *h, s32 i);
void func_801032C8(Hud *v, s32 i);
void func_801033D8(Hud *t, s32 i);
void func_80103528(Hud *v, s32 i, s32 up);
void func_801035E4(Hud *p, s32 i);
void func_80103608(Hud *v);
void func_80103CE4(Hud *h, s32 view);
void func_801057B8(Hud *h, s32 view);
void func_80106E38(Hud *p, u_long *ot, s32 i, s32 buf, s32 y);
void func_80107094(Hud *h, u_long *ot, s32 buf, s32 view, s32 y);
void func_801072E0(Hud *h, s32 view);
void func_80108650(Hud *h, u_long *ot, s32 view, s32 buf, TextPrims *t, s32 y);
void func_80108A94(s32 a0, s32 n, FontSprite *f);
void func_80108B74(Hud *p, s32 i);
void func_80108B84(Hud *p, u_long *ot, s32 i, s32 buf, s32 y);
void func_80108D60(Hud *p, s32 a, Vec3 *pos, s32 i, s32 e);
void func_8010935C(Hud *p, s32 i);
void func_80109370(Hud *p, s32 i);
void func_8010938C(Hud *const p, SpriteSource *src);
void func_80109544(Hud *p, SpriteSource *src);
void func_80109680(Hud *const p, SpriteSource *src);
void func_80109AEC(Hud *p, SpriteSource *src);
void func_80109C40(Hud *const p, SpriteSource *src);
void func_80109F94(Hud *p, SpriteSource *src);
void func_8010A208(Hud *p, SpriteSource *src);
void func_8010A3B0(Hud *const p, SpriteSource *src);
void func_8010A558(Hud *p, SpriteSource *src);
void func_8010A704(Hud *p, SpriteSource *src);
void func_8010A888(Hud *const p, SpriteSource *src);
void func_8010AA84(Hud *p, SpriteSource *src);
void func_8010ACF8(Hud *const p, SpriteSource *src);
void func_8010AED0(Hud *p, SpriteSource *src);
void func_8010B048(Hud *p, SpriteSource *src);
void func_8010B1CC(Hud *p, SpriteSource *src);
void func_8010B344(Hud *p, SpriteSource *src);
Player *func_8010B4EC(Hud *v, s32 i);
void func_8010B5BC(Hud *p, s32 b);
void func_8010B62C(void *unused, s32 id, s32 level);
void func_8010B684(Hud *h);
void func_8010B71C(Player *p);

#ifdef __cplusplus
}
#endif

#endif /* HUD_H */
