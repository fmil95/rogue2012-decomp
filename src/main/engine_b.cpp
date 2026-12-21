#include "main.h"

extern "C" {

INCLUDE_ASM("asm/main/nonmatchings/engine_b", hdpPush);

INCLUDE_ASM("asm/main/nonmatchings/engine_b", func_80177C2C);

INCLUDE_ASM("asm/main/nonmatchings/engine_b", func_80177C7C);

/* is point p within radius r of centre c? (a radius too large to square says yes) */
s32 hdpIsPtInSphere(s32 *p, s32 r, s32 *c) {
    s32 d[3];
    s32 sum;

    if (r <= 0xB504) {
        d[0] = p[0] - c[0];
        d[1] = p[1] - c[1];
        d[2] = p[2] - c[2];
        sum = d[0] * d[0] + d[1] * d[1] + d[2] * d[2];
        if (sum < 0 || sum >= r * r) {
            return 0;
        }
    }
    return 1;
}

INCLUDE_ASM("asm/main/nonmatchings/engine_b", func_80177D5C);

void hdpTestSphereBands(HdpBands *node, HdpProbe *pr) {
    s32 d[3];
    u32 dist;
    s32 i;
    s32 first;

    d[0] = node->pos.vx - pr->pos.vx;
    d[1] = node->pos.vy - pr->pos.vy;
    d[2] = node->pos.vz - pr->pos.vz;
    d[0] = d[0] >> pr->shift;
    d[1] = d[1] >> pr->shift;
    d[2] = d[2] >> pr->shift;
    dist = d[0] * d[0] + d[1] * d[1] + d[2] * d[2];
    first = 1;
    for (i = 0; i < (s32)node->hdr.f.count && first; i++) {
        if (dist >= node->band[i].min && dist < node->band[i].max) {
            hdpPush(node->band[i].hit, &pr->pos, pr->tag.f.type, pr->tag.f.unk2, pr->shift);
            first = 0;
        }
    }
}

INCLUDE_ASM("asm/main/nonmatchings/engine_b", func_801784A8);

INCLUDE_ASM("asm/main/nonmatchings/engine_b", func_801785C4);

INCLUDE_ASM("asm/main/nonmatchings/engine_b", func_801786C8);

INCLUDE_ASM("asm/main/nonmatchings/engine_b", func_801787CC);

INCLUDE_ASM("asm/main/nonmatchings/engine_b", func_801787D8);

} /* extern "C" */
