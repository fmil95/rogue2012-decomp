#include "main.h"

extern "C" {

/* this file's own variables: defined here, so reached through $gp */
s32 D_801C364C;
void *D_801C3884;

/* the first walker's handler for each of the 16 node kinds. They are labels in
 * hdp_walk.s; the kinds it does not handle share an address */
void hdpInitKindTable(HdpKindFn *table) {
    table[0] = hdpKind0;
    table[1] = hdpKind1;
    table[2] = hdpKind2;
    table[3] = hdpKind3;
    table[4] = hdpKind4;
    table[5] = hdpKind5;
    table[6] = hdpKind6;
    table[7] = hdpKind7;
    table[8] = hdpKind8;
    table[9] = hdpKind9;
    table[10] = hdpKind10;
    table[11] = hdpKind11;
    table[12] = hdpKind12;
    table[13] = hdpKind13;
    table[14] = hdpKind14;
    table[15] = hdpKind15;
}

INCLUDE_ASM("asm/main/nonmatchings/engine_hdp", func_80169F08);

INCLUDE_ASM("asm/main/nonmatchings/engine_hdp", func_8016A274);

void func_8016A390(void *p) {
    D_801C3884 = p;
    hdpInitKindTable2(D_801F3188);
}

void func_8016A3B8(s32 v) {
    D_801C364C = v;
}

s32 func_8016A3C4(ObjRef *a, s32 shift, s32 id, s32 kind) {
    SVECTOR p, q;
    s32 d = 0;
    Vec3 *v = &HDP_SPAD->pos;
    HitOut *hit = HDP_SPAD->hit;

    if (func_80169F08(a, &HDP_SPAD->pos, shift, &p, &q) != 0) {
        if (!(((u16 *)*(void **)((u8 *)a + 4))[9] & 1)) {
            d = PLANE_DIST(p, v);
        } else {
            d = PLANE_DIST(p, v);
            if (d >= 0) {
                d = PLANE_DIST(q, v);
            }
        }
        if (d < 0) {
            if (d > -50 << shift) {
                hit->unk0 = 1;
                hit->depth = d;
                hit->id = id;
                hit->kind = kind;
            }
        }
    }
    return d;
}

/* is the point behind the hit plane? */
void func_8016A5A0(s32 *pos, U14B *out) {
    if ((pos[0] * D_801BC1F8.x + pos[1] * D_801BC1F8.y + pos[2] * D_801BC1F8.z) / 4096 + D_801BC1F8.d > 0) {
        out->unk0 = 1;
        out->unk2 = D_801BC1F8.unkE;
        out->unk1 = 0;
        out->unk14 = 0;
    }
}

void func_8016A630(void) {
}

} /* extern "C" */
