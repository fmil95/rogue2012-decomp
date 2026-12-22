#ifndef TRAILS_H
#define TRAILS_H

/* trails.cpp: controller menus, skid marks and trails */
#include "main.h"
#include "particles.h"

typedef struct U12
{
    SVECTOR unk0;
    s16 unk8;
    s16 unkA;
    s16 unkC;
    u8 unkE;
    u8 unkF;
    u8 unk10;
    u8 unk11;
} U12;

/* a step count of a trail's ring, brought back into it */
#define TRAIL_WRAP(p, d) ((d) < 0 ? (s16)((d) + ((p)->unk268 + 1)) : (d))

#define TRAIL_SPRITE(out, p, dist)                                                                           \
    {                                                                                                        \
        s32 n = (p)->unk261;                                                                                 \
        s32 id = (p)->unk267;                                                                                \
        s8 a = (p)->unk25E;                                                                                  \
        s8 b = (p)->unk260;                                                                                  \
        s16 d = dist;                                                                                        \
        Rec12 *r = d < 0 ? &((Rec12 *)D_801834D8)[id + ((s16)(d + (((p)->unk268 + 1) << (p)->unk261)) >> n)] \
                         : &((Rec12 *)D_801834D8)[id + (d >> n)];                                            \
        out = r;                                                                                             \
    }

#define TRAIL_DRAG(p, v)               \
    (v)->vx -= (v)->vx >> (p)->unk269; \
    (v)->vy -= (v)->vy >> (p)->unk269; \
    (v)->vz -= (v)->vz >> (p)->unk269

/* a point of a ribbon trail: where it is, and its two edges */
typedef struct TrailSeg
{
    Vec3 pos;
    s32 unkC;
    SVECTOR unk10;
    SVECTOR unk18;
} TrailSeg;

#ifdef __cplusplus
extern "C"
{
#endif

/* in this order, by address: the file lays its variables out in the order of their first declaration */
extern Rec12 D_80180B3C[20];
extern Rec12 D_80180C2C[20];
extern U12 D_80180D1C;

void func_80111068(U1122D0 *p, s32 v);
void func_801110B0(U1122D0 *a);
void func_80111528(U1122D0 *a);
void func_80111AC4(U1122D0 *a);
void func_80111EC4(U1122D0 *a);
void func_801122A0(U1122D0 *p);
void func_801122D0(U1122D0 *p);
void func_80112308(U1122D0 *p);
void func_80112338(U1122D0 *p);
void func_80112368(Player *p);
void func_80112388(void);
void func_801123F8(void);
void func_80112484(U25A *p, Vec3 *out);
void func_801125C4(U25A *p, Spray *out, s16 i);
void func_801127C0(U25A *p, Spray *out);
U25A *func_801129F4(Vec3 *pos, MATRIX *mat, s32 c, s32 kind);
U25A *func_80112DE0(Vec3 *pos, MATRIX *mat, s32 c, Vec3 *v, s32 e, s32 f, s32 g, s32 h, s32 i);
s32 func_80112ECC(Trail *t, s32 back, Vec3 *out);
void func_8011305C(void);
void func_8011397C(void *a, s32 *b, s32 c);
void func_80113D0C(void *a);

#ifdef __cplusplus
}
#endif

#endif /* TRAILS_H */
