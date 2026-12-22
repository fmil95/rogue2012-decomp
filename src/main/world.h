#ifndef WORLD_H
#define WORLD_H

/* world.cpp: weapons, players, the mission */
#include "main.h"

/* a primitive of a sprite: length in words in the upper half of its second byte */
typedef struct SpritePrim
{
    u8 pad0;
    u8 len;
    u8 pad2[0xE - 0x2];
    u16 unkE;
    u8 pad10[2];
    u16 unk12;
} SpritePrim;

typedef struct Window8
{
    s16 x, y, w, h;
    u8 unk8;
} Window8;

typedef struct UPl18
{
    Player *player;
    u8 pad4[0x18 - 0x4];
    s32 unk18;
} UPl18;

typedef struct Tex8
{
    u8 u, v;
    u16 tpage, clut;
    u8 half, shift;
} Tex8;

typedef struct TwoCars
{
    struct SpriteObj *cs[2];
    u8 unk8, unk9, unkA, unkB;
} TwoCars;

typedef struct Pair32
{
    TwoCars c[2];
    s32 unk18;
    u16 unk1C, unk1E;
} Pair32;

typedef struct Rec4H
{
    u16 unk0;
    u16 unk2;
} Rec4H;

typedef struct ObjInfo
{
    s32 hdr;
    Vec3 pos;
    u32 unk10; /* radius */
    s32 unk14;
} ObjInfo;

/* the three nearest things that get a shadow */
typedef struct Near
{
    s16 dist;
    u8 i;
    u8 v;
} Near;

/* the way a car points, in rot; the other way round while it is upside down */
#define AIM_ROT(w, rot)                                      \
    {                                                        \
        if ((w)->owner->unkBA != 0)                          \
        {                                                    \
            (rot).vx = -(w)->owner->unk738->rot.vx;          \
            (rot).vy = (w)->owner->unk738->rot.vy;           \
            (rot).vz = (w)->owner->unk738->rot.vz + 2048;    \
        }                                                    \
        else                                                 \
        {                                                    \
            func_80125464(&(rot), &(w)->owner->unk738->rot); \
        }                                                    \
    }

/* a player of the game */
#define PLAYER(g, i) ((Player *)(((i) * sizeof(Player) + (u32)(g)) + 0xB788))
#define AI(g, i)     ((Player *)(((i) * sizeof(AiPlayer) + (u32)(g)) + 0xC8F8))

/* the path follower half of a computer car */
#define FOLLOWER(g, i) ((UDEC2 *)((u8 *)(g) + (i) * sizeof(AiPlayer) + 0xC8FC))

#ifdef __cplusplus
extern "C"
{
#endif

extern s16 D_80184018[];

void func_8011EDA0(Game *g);
void func_8011EE48(Game *g);
void func_8011F698(Game *g);
void func_8011FA30(Game *game);
void func_8011FE2C(Game *game);
void func_8011FE34(Game *g, s32 i, s32 on);
void func_8011FECC(Game *g, s32 i);
void func_8011FF4C(Game *g, s32 i);
void func_80120064(Game *g, s32 i, u32 bits);
s32 func_80120170(Game *g, s32 i);
void func_80120248(Game *g);
void func_80120288(Game *game);
void func_80120A00(Game *g);
void func_80120A48(Game *g);
void func_80120AD8(Game *g);
void func_80120B68(Game *g);
s32 func_80120EB4(Game *g, Vec3 *pos);
void func_80120F68(Game *g);
s32 func_80120FE0(u8 *p);
void func_80121008(Game *game, s32 player, s32 model, s32 view, s32 a4);
void func_801211B4(Game *game, s32 car, s32 model);
void func_801214D8(Game *g, s32 i);
void func_801215DC(Game *g, Car *cs, s32 b, s32 id);
void func_80121664(Game *g, s32 n, u8 v);
s32 func_801216F0(Game *g, s32 id);
s32 func_80121748(Game *g, s32 id);
void func_801217A0(Game *g);
void func_80121938(Game *g);
void func_80121A00(Game *g);
void func_80121C44(Game *g);
void func_80121E70(Game *g, Player *p, s32 mode);
void func_8012208C(Game *g, Player *p, s32 *first, s32 *second);
void func_8012224C(Game *g);
void func_80122398(Game *g);
void func_801223FC(Game *g);
void func_8012277C(Game *g, Player *p);
void func_80122904(Game *arg0, Player *arg1);
void func_80122C74(Game *g);
Player *func_80122E88(Game *g);
s32 func_80122F24(Game *g, Vec3 *pos, s32 range, s32 *dist);
void func_80123058(Game *g, s32 i, s32 who);
void func_8012313C(Game *g);
s32 func_801233B4(Game *g, s32 id);
s32 func_8012340C(Game *g, s32 id);
s32 func_80123464(Game *g, s32 i, s32 j);
Vec3 *func_80123488(Vec3 (*tab)[8], s32 i, s32 j);
void func_801234AC(Game *g, s32 a, s32 b);
void func_80123568(Game *g);
s32 func_80123630(Game *g, s32 id);
s32 func_80123694(Game *g, s32 id);
void func_8012376C(Game *g, Car *cs, u8 v);
void func_80123878(Game *g);
s32 func_80123940(Game *g, Player *p, s32 b, Vec3 *pos, SVECTOR *rot);
s32 func_80123A68(Game *g, Player *p, Vec3 *pos, SVECTOR *rot, s32 *range, s32 *dist);
s32 func_80123E88(Game *g, Vec3 *pos, SVECTOR *rot, s32 *range, s32 dist);
void func_801241AC(Vec3 *from, s32 speed, Car *cs, Vec3 *out);
s32 func_8012430C(s32 unused, Player *a, Player *b, s32 speed);
void func_80124480(Game *g, s32 i, Vec3 *out);
Player *func_801244FC(Game *g, s32 i);
Player *func_80124584(Game *g, s32 id, s32 v);
Player *func_8012468C(Game *g, Vec3 *pos, Car *cs);
Player *func_80124820(Game *g, Vec3 *pos, SVECTOR *rot, Player *skip, s32 range);
u8 func_80124A30(Game *g, s32 id, s32 *out);
s32 func_80124A94(Game *g, s32 id, s32 *out);
s32 func_80124AF8(void *a, s32 b);
void func_80124B80(Game *g, s32 event);
void func_80124C4C(Game *g, Vec3 *v, Vec3 *out);
Focus *func_80124CBC(Game *g);
void func_80124CF4(Vec3 *out, Vec3 *in, s32 dx, s32 dy, s32 dz);
s32 func_80124DAC(s16 x, s16 y);
void func_80124F78(SVECTOR *a, Vec3 *b, Vec3 *out);
void func_80124FC8(Vec3 *a, Vec3 *b, Vec3 *out);
void func_8012500C(SVECTOR *a, SVECTOR *b, SVECTOR *out);
void func_80125050(Vec3 *from, Vec3 *to, Vec3 *out);
s32 func_80125094(Vec3 *a, Vec3 *b);
s32 func_801250C8(Vec3 *a, Vec3 *b);
void func_801250FC(Vec3 *from, Vec3 *to, VECTOR *out);
void func_80125130(VECTOR *in, VECTOR *out);
void func_801251C0(void *a, void *b);
void func_80125214(VECTOR *in, void *out);
void func_8012538C(void *a, void *b);
void func_801253C8(Vec3 *dst, Vec3 *src);
void func_801253F4(void *b, VECTOR *in);
void func_80125420(VECTOR *out, void *a);
void func_80125464(SVECTOR *dst, SVECTOR *src);
void func_80125490(s32 *dst, s32 *src);
s32 func_801254B0(s32 v, s32 limit);
void func_801254DC(Vec3 *v, s32 x, s32 y, s32 z);
void func_801254F0(Vec3 *v);
void func_80125504(SVECTOR *v);
void func_80125518(SVECTOR *v, s16 x, s16 y, s16 z);
void func_8012552C(Vec3 *in, Vec3 *out, s32 i);
void func_801256B0(HdpPoints *hp, s32 i, SVECTOR *out, Vec3 *n, VECTOR *v, s32 pct);
s32 func_801258F4(s32 kind);
s32 func_80125990(Game *g, Player *p);
void func_80125AC4(Game *g, Car *cs);
void func_80125AE4(Game *g, s32 v);
void func_80125AF8(Game *g);
void func_80125B64(Game *g);
void func_80125CD8(Game *g);
void func_80125DA4(Game *g);
void func_801260E4(Game *g);
void func_80126250(Game *game);
void func_801268A0(Game *game, s32 mode);
s32 func_80126D8C(Game *g, Vec3 *pos);
s32 func_80126E2C(Game *g, s32 kind);
void func_80126E7C(Game *g);
void func_80126F0C(Game *g);
void func_80126FA4(Game *g);
void func_8012700C(void);
void func_80127108(SpriteSource *source, u16 unk12, u16 unkE);
void func_80127148(s32 i, SpriteSource *src);
s32 func_80127230(s32 a, s32 b);
void func_80127284(s32 a, s32 id, s32 v);
void func_80127344(void);
void func_801274CC(SpriteObj *m, MATRIX *mat);
void func_801277B4(void);
void func_80127DC4(s32 kind, s32 a, SpriteObj *m);
void func_80127F18(s32 a);
void func_80127FD0(Player *arg0);
void func_80128B24(Player *arg0);
void func_80128E80(Player *p, U4C *q);
void func_80128EF0(Player *arg0);
void func_801296F8(Marker *m);
void func_80129740(Marker *m);
void func_80129780(Marker *m, Vec3 *pos);
Vec3 *func_801297D4(Game *g, Vec3 *pos, s32 unused, s32 *which);
void func_801298E0(Game *g, Player *p, s32 i);
void func_80129AAC(Marker *m);
void func_80129E1C(Zap *z, s32 b, void *ot);
void func_8012A088(U7D0 *p);
s32 func_8012A0B8(U7D0 *p, s32 a, s32 *b, s32 c);
void func_8012A120(s32 **tab, s32 i, s32 *p, s32 v);
s32 func_8012A140(Rec14 *p, s32 i);
void func_8012A154(s32 a, Vec3 *v, s32 c, s32 d, s32 e, s32 f);
void func_8012A3F0(Weapons *w, Player *p);
void func_8012A578(UPl18 *p);
void func_8012A5F0(Weapons *a);
void func_8012AF9C(Weapons *w, s32 i, s16 n);
void func_8012B084(Weapons *w, s32 i);
void func_8012B094(Weapons *w, s32 v);
u8 func_8012B180(Weapons *w);
void func_8012B878(Weapons *w);
u8 func_8012B9AC(Weapons *w);
void *func_8012BCA8(void *p);
void func_8012BCB0(Weapons *w, s8 n);
void func_8012BD20(Weapons *w, s32 i, s32 n);
s32 func_8012BD30(Weapons *w);
void func_8012BD80(Weapons *w, s32 kind, WeaponStat *o);
void func_8012BF88(void *p, s32 kind, Window8 *win);
void func_8012BFD0(Weapons *w);
void func_8012C1BC(Weapons *w);
void func_8012C290(Weapons *w);
s32 func_8012C3BC(Weapons *w, s32 n);
void func_8012C55C(Weapons *w);
s16 func_8012C64C(Weapons *w, s8 slot);
void func_8012CCFC(U33 *p, u8 v);
s32 func_8012CD0C(Weapons *w);
void func_8012CDF4(Weapons *w, s8 i);
s32 func_8012CE70(Weapons *w);
s32 func_8012CEA8(Weapons *w);

#ifdef __cplusplus
}
#endif

#endif /* WORLD_H */
