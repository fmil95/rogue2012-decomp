#include "main.h"

extern "C" {

/* this file's own variables: defined here, so reached through $gp */
Rec18 *D_801C368C;
s32 D_801C3690;
Rec18 *D_801C3694;
s32 D_801C38F4;

INCLUDE_ASM("asm/main/nonmatchings/engine_b", hdpPush);

s32 func_80177C2C(Rec18 **out) {
    s32 i = --D_801C38F4;

    if (i >= 0) {
        if (i < 41) {
            *out = &D_801C3694[i];
        } else {
            *out = &D_801C368C[i];
        }
    }
    return D_801C38F4;
}

void func_80177C7C(s32 *type, s32 *sub, HdpProbe *pr, s32 a, s32 b) {
    if (!a) {
        *type = pr->tag.f.type;
        *sub = pr->tag.f.unk2;
    } else {
        *type = a;
        *sub = b;
    }
}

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

void func_801787CC(s32 v) {
    D_801C3690 = v;
}

void func_801787D8(s32 a, s32 *b) {
    s32 list = D_801C3690;

    *b = 0;
    if (list) {
        func_80177D5C(list, a, b);
    }
}

} /* extern "C" */
