#ifndef ENGINE_MATH_H
#define ENGINE_MATH_H

/* engine_math.cpp: SingleTrac engine (lights, math, sound) */
#include "main.h"

typedef struct U484
{
    u8 pad0[0x3D4 - 0x0];
    s32 unk3D4;
    s32 unk3D8;
    u8 pad3DC[0x480 - 0x3DC];
    s32 unk480;
    s32 unk484;
    s32 unk488;
} U484;

typedef struct Scroll
{
    RECT rc;
    s32 speed;
    s16 unkC;
    s16 unkE;
} Scroll;

typedef struct UVoice
{
    u8 pad0[0x304];
    u8 unk304;
    u8 unk305;
    u8 unk306;
    u8 unk307;
    u8 pad308[0x330 - 0x308];
    SpuVoiceAttr attr;
} UVoice;

#ifdef __cplusplus
extern "C"
{
#endif

void hdpInitKindTable3(HdpKindFn *table);
void func_8016EB48(void *a, s32 b, s32 c, s32 d);
void func_8016EC58(s32 env, s32 l, s32 az, s32 el, s16 r, s16 g, s16 b);
void lightSetEnvDirection(s32 env, s32 l, s16 az, s16 el);
void func_8016EFC0(s32 env, s32 l, s32 r, s32 g, s16 b);
void func_8016F018(s32 env, s16 a, s16 b, s16 c);
void func_8016F064(void);
void func_8016F088(s32 i);
LightEnv *func_8016F168(s32 i);
s32 *func_8016F184(s32 env, s32 l);
Vec3 *func_8016F1B0(s32 env, s32 l);
LightEnv *func_8016F210(s32 i);
void func_8016F240(s32 a, s32 b, s32 out, s32 t);
void func_8016F490(s32 unused);
void func_8016F564(void);
void mathMulVec(MATRIX *m, VECTOR *in, VECTOR *out);
void mathMulTransVec(MATRIX *m, VECTOR *in, VECTOR *out);
void mathMulVec2(MATRIX *m, VECTOR *in, VECTOR *out);
void mathMulTransVecShort(MATRIX *m, SVECTOR *in, VECTOR *out);
void mathNormalizeVec(VECTOR *in, VECTOR *out);
s32 func_8016FC78(Vec3 *in, Vec3 *out, s32 len);
void memCopyWords(s32 *dst, s32 *src, s32 n);
s32 func_8016FDC4(Vec3 *a, Vec3 *b);
s32 func_8016FEA4(Vec3 *a, Vec3 *b);
void func_8016FEF8(s16 *a, s16 *b, u32 tpage);
void func_8016FF7C(void);
void func_8016FF8C(void *model, u16 fixed);
void func_801701E4(s16 frames);
void func_80170388(U47C *p);
s32 func_8017046C(U484 *p, s32 i, Vec3 *pos);
void func_80170598(U484 *p, SoundReq req);
s32 func_80170704(U47C *p, SoundReq req);
void func_80170C14(U47C *p, s16 n);
void func_80170C50(UVoice *v, SoundReq req, s16 voice);
void func_80170DF0(U47C *m, SoundReq r, s32 n);
void func_80171058(U47C *p, SoundReq req);
s16 func_80171500(Rec18 *p, SoundReq req, s16 pri);
void func_80171580(U47C *p, SoundReq req);
void func_80171658(U47C *p);
s32 func_801716DC(U47C *p, s32 i);
s32 func_801716F0(U47C *p);
void func_8017173C(U47C *p, s16 i);
void func_80171790(U47C *p);
s32 func_80171864(U47C *p, u_char *head, u_char *body, s16 i);
s32 func_801718D8(void *p, s16 v);
void func_801718EC(U47C *p, s16 i);
void func_8017194C(U47C *p);
void func_80171998(U47C *p, s32 v);
void func_801719A4(void *p, s16 type);
void func_801719D0(void *p, s16 depth);
void func_801719F8(void);
s32 func_80171A18(U47C *p, s32 v);

#ifdef __cplusplus
}
#endif

#endif /* ENGINE_MATH_H */
