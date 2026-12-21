#include "main.h"

extern "C" {

/* this file's own variables: defined here, so reached through $gp */
s32 D_801C3688;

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

INCLUDE_ASM("asm/main/nonmatchings/engine_math", func_8016EFC0);

INCLUDE_ASM("asm/main/nonmatchings/engine_math", func_8016F018);

void func_8016F064(void) {
    D_801C3688 = 0;
    func_8016F088(0);
}

INCLUDE_ASM("asm/main/nonmatchings/engine_math", func_8016F088);

INCLUDE_ASM("asm/main/nonmatchings/engine_math", func_8016F168);

INCLUDE_ASM("asm/main/nonmatchings/engine_math", func_8016F184);

INCLUDE_ASM("asm/main/nonmatchings/engine_math", func_8016F1B0);

INCLUDE_ASM("asm/main/nonmatchings/engine_math", func_8016F210);

INCLUDE_ASM("asm/main/nonmatchings/engine_math", func_8016F240);

INCLUDE_ASM("asm/main/nonmatchings/engine_math", func_8016F490);

INCLUDE_ASM("asm/main/nonmatchings/engine_math", func_8016F564);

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

INCLUDE_ASM("asm/main/nonmatchings/engine_math", func_8016FEA4);

INCLUDE_ASM("asm/main/nonmatchings/engine_math", func_8016FEF8);

INCLUDE_ASM("asm/main/nonmatchings/engine_math", func_8016FF7C);

INCLUDE_ASM("asm/main/nonmatchings/engine_math", func_8016FF8C);

INCLUDE_ASM("asm/main/nonmatchings/engine_math", func_801701E4);

INCLUDE_ASM("asm/main/nonmatchings/engine_math", func_80170388);

INCLUDE_ASM("asm/main/nonmatchings/engine_math", func_8017046C);

INCLUDE_ASM("asm/main/nonmatchings/engine_math", func_80170598);

INCLUDE_ASM("asm/main/nonmatchings/engine_math", func_80170704);

INCLUDE_ASM("asm/main/nonmatchings/engine_math", func_80170C14);

INCLUDE_ASM("asm/main/nonmatchings/engine_math", func_80170C50);

INCLUDE_ASM("asm/main/nonmatchings/engine_math", func_80170DF0);

INCLUDE_ASM("asm/main/nonmatchings/engine_math", func_80171058);

INCLUDE_ASM("asm/main/nonmatchings/engine_math", func_80171500);

INCLUDE_ASM("asm/main/nonmatchings/engine_math", func_80171580);

INCLUDE_ASM("asm/main/nonmatchings/engine_math", func_80171658);

INCLUDE_ASM("asm/main/nonmatchings/engine_math", func_801716DC);

INCLUDE_ASM("asm/main/nonmatchings/engine_math", func_801716F0);

INCLUDE_ASM("asm/main/nonmatchings/engine_math", func_8017173C);

INCLUDE_ASM("asm/main/nonmatchings/engine_math", func_80171790);

INCLUDE_ASM("asm/main/nonmatchings/engine_math", func_80171864);

INCLUDE_ASM("asm/main/nonmatchings/engine_math", func_801718D8);

INCLUDE_ASM("asm/main/nonmatchings/engine_math", func_801718EC);

INCLUDE_ASM("asm/main/nonmatchings/engine_math", func_8017194C);

INCLUDE_ASM("asm/main/nonmatchings/engine_math", func_80171998);

INCLUDE_ASM("asm/main/nonmatchings/engine_math", func_801719A4);

INCLUDE_ASM("asm/main/nonmatchings/engine_math", func_801719D0);

void func_801719F8(void) {
    func_801723EC();
}

INCLUDE_ASM("asm/main/nonmatchings/engine_math", func_80171A18);

} /* extern "C" */
