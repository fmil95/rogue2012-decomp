#include "main.h"

extern "C" {

/* this file's own variables: defined here, so reached through $gp */
s32 D_801C3688;
s16 D_801C38EC;
s16 D_801C38EE;

/* the third walker's handler for each of the 16 node kinds. They are labels in
 * hdp_walk3.s; the kinds it does not handle share an address */
void hdpInitKindTable3(HdpKindFn *table) {
    table[0] = hdp3Kind0;
    table[1] = hdp3Kind1;
    table[2] = hdp3Kind2;
    table[3] = hdp3Kind3;
    table[4] = hdp3Kind4;
    table[5] = hdp3Kind5;
    table[6] = hdp3Kind6;
    table[7] = hdp3Kind7;
    table[8] = hdp3Kind8;
    table[9] = hdp3Kind9;
    table[10] = hdp3Kind10;
    table[11] = hdp3Kind11;
    table[12] = hdp3Kind12;
    table[13] = hdp3Kind13;
    table[14] = hdp3Kind14;
    table[15] = hdp3Kind15;
}

INCLUDE_ASM("asm/main/nonmatchings/engine_math", func_8016EB48);

INCLUDE_ASM("asm/main/nonmatchings/engine_math", func_8016EC58);

void lightSetEnvDirection(s32 env, s32 l, s16 az, s16 el) {
    s32 x, y, z;

    if (env < 5 && l < 3) {
        D_801F37C8[env].angles[l][0] = el;
        D_801F37C8[env].angles[l][1] = 0;
        D_801F37C8[env].angles[l][2] = az;
        x = -(rsin((az << 12) / 360) * rcos((el << 12) / 360)) / 4096;
        y = -(rcos((az << 12) / 360) * rcos((el << 12) / 360)) / 4096;
        z = rsin((-el << 12) / 360);
        D_801F37C8[env].light.m[l][0] = -x;
        D_801F37C8[env].light.m[l][1] = -y;
        D_801F37C8[env].light.m[l][2] = -z;
    }
}

/* the colour of a light: a column of the environment's colour matrix */
void func_8016EFC0(s32 env, s32 l, s32 r, s32 g, s16 b) {
    if (env < 5 && l < 3) {
        D_801F37C8[env].color.m[0][l] = r << 4;
        D_801F37C8[env].color.m[1][l] = g << 4;
        D_801F37C8[env].color.m[2][l] = b << 4;
    }
}

void func_8016F018(s32 env, s16 a, s16 b, s16 c) {
    if (env < 5) {
        D_801F37C8[env].unk0[0] = a;
        D_801F37C8[env].unk0[1] = b;
        D_801F37C8[env].unk0[2] = c;
    }
}

void func_8016F064(void) {
    D_801C3688 = 0;
    func_8016F088(0);
}

INCLUDE_ASM("asm/main/nonmatchings/engine_math", func_8016F088);

LightEnv *func_8016F168(s32 i) {
    return &D_801F37C8[i];
}

s32 *func_8016F184(s32 env, s32 l) {
    return D_801F37C8[env].angles[l];
}

Vec3 *func_8016F1B0(s32 env, s32 l) {
    D_801F3748.vx = D_801F37C8[env].color.m[0][l] >> 4;
    D_801F3748.vy = D_801F37C8[env].color.m[1][l] >> 4;
    D_801F3748.vz = D_801F37C8[env].color.m[2][l] >> 4;
    return &D_801F3748;
}

LightEnv *func_8016F210(s32 i) {
    if (i < 4) {
        return &D_801F37C8[i];
    } else {
        return D_801F37C8;
    }
}

INCLUDE_ASM("asm/main/nonmatchings/engine_math", func_8016F240);

INCLUDE_ASM("asm/main/nonmatchings/engine_math", func_8016F490);

/* the first light environment's */
void func_8016F564(void) {
    D_801F3758[0] = 160;
    D_801F3758[1] = 160;
    D_801F3758[2] = 200;
    D_801F3768[0][2] = -100;
    D_801F3768[0][0] = 10;
    D_801F3768[0][1] = 0;
    D_801F3798[0][0] = 255;
    D_801F3798[0][1] = 225;
    D_801F3798[0][2] = 195;
    D_801F3768[1][2] = -170;
    D_801F3768[1][0] = 20;
    D_801F3768[1][1] = 0;
    D_801F3798[1][1] = 235;
    D_801F3798[1][2] = 215;
    D_801F3798[1][0] = 255;
    D_801F3768[2][2] = 90;
    D_801F3768[2][0] = 10;
    D_801F3768[2][1] = 0;
    D_801F3798[2][0] = 32;
    D_801F3798[2][1] = 64;
    D_801F3798[2][2] = 255;
}

/* out = m * in / 4096 */
void mathMulVec(MATRIX *m, VECTOR *in, VECTOR *out) {
    out->vx = (in->vx * m->m[0][0] + in->vy * m->m[0][1] + in->vz * m->m[0][2]) / 4096;
    out->vy = (in->vx * m->m[1][0] + in->vy * m->m[1][1] + in->vz * m->m[1][2]) / 4096;
    out->vz = (in->vx * m->m[2][0] + in->vy * m->m[2][1] + in->vz * m->m[2][2]) / 4096;
}

/* out = transpose(m) * in / 4096 */
void mathMulTransVec(MATRIX *m, VECTOR *in, VECTOR *out) {
    out->vx = (in->vx * m->m[0][0] + in->vy * m->m[1][0] + in->vz * m->m[2][0]) / 4096;
    out->vy = (in->vx * m->m[0][1] + in->vy * m->m[1][1] + in->vz * m->m[2][1]) / 4096;
    out->vz = (in->vx * m->m[0][2] + in->vy * m->m[1][2] + in->vz * m->m[2][2]) / 4096;
}

/* a second copy of mathMulVec */
void mathMulVec2(MATRIX *m, VECTOR *in, VECTOR *out) {
    out->vx = (in->vx * m->m[0][0] + in->vy * m->m[0][1] + in->vz * m->m[0][2]) / 4096;
    out->vy = (in->vx * m->m[1][0] + in->vy * m->m[1][1] + in->vz * m->m[1][2]) / 4096;
    out->vz = (in->vx * m->m[2][0] + in->vy * m->m[2][1] + in->vz * m->m[2][2]) / 4096;
}

/* out = transpose(m) * in / 4096, for a halfword vector */
void mathMulTransVecShort(MATRIX *m, SVECTOR *in, VECTOR *out) {
    out->vx = (in->vx * m->m[0][0] + in->vy * m->m[1][0] + in->vz * m->m[2][0]) / 4096;
    out->vy = (in->vx * m->m[0][1] + in->vy * m->m[1][1] + in->vz * m->m[2][1]) / 4096;
    out->vz = (in->vx * m->m[0][2] + in->vy * m->m[1][2] + in->vz * m->m[2][2]) / 4096;
}

/* out = in scaled to length 4096 (the zero vector when the length is not positive) */
void mathNormalizeVec(VECTOR *in, VECTOR *out) {
    s32 len;

    len = SquareRoot0(in->vx * in->vx + in->vy * in->vy + in->vz * in->vz);
    if (len > 0) {
        out->vx = (in->vx << 12) / len;
        out->vy = (in->vy << 12) / len;
        out->vz = (in->vz << 12) / len;
    } else {
        out->vx = 0;
        out->vy = 0;
        out->vz = 0;
    }
}

INCLUDE_ASM("asm/main/nonmatchings/engine_math", func_8016FC78);

/* copy n words */
void memCopyWords(s32 *dst, s32 *src, s32 n) {
    s32 i;

    for (i = 0; i < n; i++) {
        *dst++ = *src++;
    }
}

INCLUDE_ASM("asm/main/nonmatchings/engine_math", func_8016FDC4);

/* the approximate distance on two axes: the longer one plus half the other */
s32 func_8016FEA4(Vec3 *a, Vec3 *b) {
    s32 dx = a->vx - b->vx;
    s32 dy = a->vy - b->vy;

    dx = __builtin_abs(dx);
    dy = __builtin_abs(dy);
    if (dy < dx) {
        return dx + (dy >> 1);
    }
    return dy + (dx >> 1);
}

/* scale a pair down by the texture page's colour mode */
void func_8016FEF8(s16 *a, s16 *b, u32 tpage) {
    s32 mode = (tpage >> 7) & 3;

    switch (mode) {
    case 0:
        *a >>= 2;
        *b >>= 2;
        break;
    case 1:
        *a >>= 1;
        *b >>= 1;
        break;
    case 2:
        break;
    }
}

void func_8016FF7C(void) {
    D_801C38EC = D_801C38EE = 0;
}

INCLUDE_ASM("asm/main/nonmatchings/engine_math", func_8016FF8C);

INCLUDE_ASM("asm/main/nonmatchings/engine_math", func_801701E4);

INCLUDE_ASM("asm/main/nonmatchings/engine_math", func_80170388);

INCLUDE_ASM("asm/main/nonmatchings/engine_math", func_8017046C);

INCLUDE_ASM("asm/main/nonmatchings/engine_math", func_80170598);

INCLUDE_ASM("asm/main/nonmatchings/engine_math", func_80170704);

void func_80170C14(U47C *p, s16 n) {
    s32 i;

    for (i = 0; i < n; i++) {
        p->unk240[i].unk0 = -1;
        p->unk240[i].unk2 = -1;
        p->unk240[i].unk4 = -1;
        p->unk240[i].unk6 = -1;
    }
}

INCLUDE_ASM("asm/main/nonmatchings/engine_math", func_80170C50);

INCLUDE_ASM("asm/main/nonmatchings/engine_math", func_80170DF0);

INCLUDE_ASM("asm/main/nonmatchings/engine_math", func_80171058);

/* the voice playing a request, or -1 */
s16 func_80171500(Rec18 *p, SoundReq req) {
    s32 i;
    s32 found = -1;
    s32 same;

    for (i = 0; i < 24; i++, p++) {
        same = 0;
        if (p->unk0 == req.id) {
            if (p->unk4 == req.idx) {
                same = p->unk10 == req.unk38;
            }
        }
        if (same) {
            found = i;
            break;
        }
    }
    return (s16)found;
}

INCLUDE_ASM("asm/main/nonmatchings/engine_math", func_80171580);

void func_80171658(U47C *p) {
    s32 i;

    for (i = 0; i < 24; i++) {
        SpuSetVoiceRR(i, 5);
        SsUtKeyOffV(i);
        func_8017173C(p, i);
        p->unk370[i] = 0;
    }
    SsUtFlush();
}

s32 func_801716DC(U47C *p, s32 i) {
    return p->unk370[i];
}

s32 func_801716F0(U47C *p) {
    s32 i;

    for (i = 0; i < 24; i++) {
        if (p->unk0[i].unk0 == -1) {
            p->unk3D0--;
            return i;
        }
    }
    return -1;
}

void func_8017173C(U47C *p, s16 i) {
    Rec18 *r;

    p->unk3D0++;
    r = &p->unk0[i];
    r->unk14 = 0;
    if (r->unk0 != -1) {
        r->unk0 = -1;
        r->unk4 = -1;
        r->unk8 = -1;
        r->unk10 = -1;
        r->unkC = -1;
    }
}

INCLUDE_ASM("asm/main/nonmatchings/engine_math", func_80171790);

s32 func_80171864(U47C *p, u_char *head, u_char *body, s16 i) {
    p->unk3DC[i] = SsVabTransfer(head, body, -1, 1);
    if (p->unk3DC[i] < 0) {
        return 0;
    }
    SsVabTransCompleted(SS_WAIT_COMPLETED);
    return 1;
}

s32 func_801718D8(void *p, s16 v) {
    return v != -1;
}

void func_801718EC(U47C *p, s16 i) {
    if (func_801718D8(p, p->unk3DC[i])) {
        SsVabClose(p->unk3DC[i]);
        p->unk3DC[i] = -1;
    }
}

void func_8017194C(U47C *p) {
    s32 i;

    for (i = 0; i < 40; i++) {
        func_801718EC(p, i);
    }
}

void func_80171998(U47C *p, s32 v) {
    p->unk47C = v;
}

void func_801719A4(void *p, s16 type) {
    SsUtSetReverbType(type);
    func_8017240C();
}

void func_801719D0(void *p, s16 depth) {
    SsUtSetReverbDepth(depth, depth);
}

void func_801719F8(void) {
    func_801723EC();
}

s32 func_80171A18(U47C *p, s32 v) {
    s32 i;

    for (i = 0; i < 24; i++) {
        if (p->unk0[i].unk0 == v) {
            return p->unk0[i].unkC;
        }
    }
    return -1;
}

} /* extern "C" */
