#include "main.h"

extern "C" {

/* this file's own variables: defined here, so reached through $gp */
s32 D_801C36A0;
s32 D_801C36A4;
s32 D_801C36A8;
s32 D_801C36AC;
s32 D_801C36B0;
s32 D_801C36B4;
s32 D_801C36B8;
s32 D_801C36BC;
s32 D_801C36C0;
s32 D_801C36C4;
s32 D_801C36C8;
s32 D_801C36CC;
s32 D_801C36D0;
s32 D_801C36D4;
s32 D_801C36D8;
s32 D_801C36DC;
s32 D_801C36E0;
s32 D_801C36E4;
s32 D_801C36E8;
s32 D_801C36F0;
s32 D_801C36F8;
SndVolume D_801C36FC;

INCLUDE_ASM("asm/main/nonmatchings/engine_c", SetGeomOffset);

INCLUDE_ASM("asm/main/nonmatchings/engine_c", SetGeomScreen);

void func_801798E0(s32 *p, s32 v) {
    *p = v;
    func_80179904((AnimPlayer *)p);
}

INCLUDE_ASM("asm/main/nonmatchings/engine_c", func_80179904);

static inline s32 notBelowZero(s32 v) {
    if (v < 0) {
        v = 0;
    }
    return v;
}

void func_801799C0(AnimPlayer *a, s32 n) {
    s32 changed = a->anim != 0 && a->anim->manual != n;
    s32 t;

    if (changed) {
        a->unk1EC = 0;
        if (n == 0xFF || a->unk1FC != 0) {
            goto stop;
        }
        if (a->anim->manual != 0xFF) {
            t = func_80178A2C();
            a->unk1FC = t / ((a->time >> 3) + 1);
            a->unk1FC = notBelowZero(a->unk1FC);
            a->unk1FC = MIN(a->unk1FC, t);
            a->unk200 = a->unk1FC;
        } else {
        stop:
            a->anim->done[1] = 0;
            a->unk1F8 = 0;
            a->unk1FC = 0;
            a->unk200 = func_80178A2C() / ((a->time >> 3) + 1);
        }
        a->unk204 = a->anim->manual;
        a->anim->manual = n;
    }
}

#define FROM_BCD(b) (((b) & 15) + ((b) >> 4) * 10)
#define TO_BCD(n) (((n) / 10 << 4) | ((n) % 10))

void func_80179B68(AnimPlayer *a, s32 b, s32 c, s32 d) {
    func_80179F30(a, c);
    func_8017A458(a, d);
    func_801799C0(a, b);
}

INCLUDE_ASM("asm/main/nonmatchings/engine_c", func_80179BC0);

void func_80179C1C(AnimPlayer *a, s32 b, s32 c, s32 d) {
    func_80179F30(a, c);
    func_8017A458(a, d);
    func_80179BC0(a, b);
}

/* offsets to addresses */
void func_80179C74(U1C *p, s32 base) {
    s32 i;

    p->unk8 += base;
    p->unkC += base;
    p->unk14 += base;
    for (i = 0; i < p->count; i++) {
        if (p->unk18[i]) {
            p->unk18[i] += base;
        }
    }
}

void func_80179CF8(AnimPlayer *a, u8 v) {
    a->unk1EC = v;
}

void func_80179D08(void *unused, MATRIX *out, MATRIX *a, MATRIX *b, u32 t) {
    s32 n;

    n = a->m[0][0];
    out->m[0][0] = n + ((b->m[0][0] - n) * t >> 5);
    n = a->m[1][0];
    out->m[1][0] = n + ((b->m[1][0] - n) * t >> 5);
    n = a->m[2][0];
    out->m[2][0] = n + ((b->m[2][0] - n) * t >> 5);
    n = a->m[0][1];
    out->m[0][1] = n + ((b->m[0][1] - n) * t >> 5);
    n = a->m[1][1];
    out->m[1][1] = n + ((b->m[1][1] - n) * t >> 5);
    n = a->m[2][1];
    out->m[2][1] = n + ((b->m[2][1] - n) * t >> 5);
    n = a->m[0][2];
    out->m[0][2] = n + ((b->m[0][2] - n) * t >> 5);
    n = a->m[1][2];
    out->m[1][2] = n + ((b->m[1][2] - n) * t >> 5);
    n = a->m[2][2];
    out->m[2][2] = n + ((b->m[2][2] - n) * t >> 5);
    n = a->t[0];
    out->t[0] = n + ((b->t[0] - n) * t >> 5);
    n = a->t[1];
    out->t[1] = n + ((b->t[1] - n) * t >> 5);
    n = a->t[2];
    out->t[2] = n + ((b->t[2] - n) * t >> 5);
}

void func_80179F30(AnimPlayer *a, s32 time) {
    a->time = time;
}

void func_80179F3C(AnimPlayer *a, s32 frame, s32 sub) {
    a->time = (frame << 3) + sub;
}

INCLUDE_ASM("asm/main/nonmatchings/engine_c", func_80179F50);

void func_8017A458(AnimPlayer *a, u8 v) {
    a->unk20C = a->unk1F0;
    a->unk1F0 = v;
}

INCLUDE_ASM("asm/main/nonmatchings/engine_c", func_8017A470);

/* stop the sound library and the memory card library */
void func_8017A54C(void) {
    SsEnd();
    MemCardEnd();
}

INCLUDE_ASM("asm/main/nonmatchings/engine_c", SsEnd);

INCLUDE_ASM("asm/main/nonmatchings/engine_c", MemCardInit);

INCLUDE_ASM("asm/main/nonmatchings/engine_c", MemCardEnd);

INCLUDE_ASM("asm/main/nonmatchings/engine_c", func_8017A674);

INCLUDE_ASM("asm/main/nonmatchings/engine_c", SsStart);

INCLUDE_ASM("asm/main/nonmatchings/engine_c", SsStart2);

INCLUDE_ASM("asm/main/nonmatchings/engine_c", func_8017A8E4);

INCLUDE_ASM("asm/main/nonmatchings/engine_c", func_8017A930);

INCLUDE_ASM("asm/main/nonmatchings/engine_c", SsSeqCalledTbyT);

INCLUDE_ASM("asm/main/nonmatchings/engine_c", func_8017ABF4);

INCLUDE_ASM("asm/main/nonmatchings/engine_c", func_8017AF04);

INCLUDE_ASM("asm/main/nonmatchings/engine_c", _SsSndPause);

INCLUDE_ASM("asm/main/nonmatchings/engine_c", _SsSndPlay);

INCLUDE_ASM("asm/main/nonmatchings/engine_c", _SsSeqPlay);

INCLUDE_ASM("asm/main/nonmatchings/engine_c", _SsSeqGetEof);

INCLUDE_ASM("asm/main/nonmatchings/engine_c", _SsGetSeqData);

INCLUDE_ASM("asm/main/nonmatchings/engine_c", _SsReadDeltaValue);

INCLUDE_ASM("asm/main/nonmatchings/engine_c", _SsSndNextSep);

INCLUDE_ASM("asm/main/nonmatchings/engine_c", _SsSndReplay);

INCLUDE_ASM("asm/main/nonmatchings/engine_c", _SsSndStop);

INCLUDE_ASM("asm/main/nonmatchings/engine_c", SsSeqStop);

INCLUDE_ASM("asm/main/nonmatchings/engine_c", SsSepStop);

INCLUDE_ASM("asm/main/nonmatchings/engine_c", SsSetTickMode);

INCLUDE_ASM("asm/main/nonmatchings/engine_c", _SsSndTempo);

INCLUDE_ASM("asm/main/nonmatchings/engine_c", func_8017C1C4);

INCLUDE_ASM("asm/main/nonmatchings/engine_c", _SsVmSetSeqVol);

INCLUDE_ASM("asm/main/nonmatchings/engine_c", _SsVmGetSeqVol);

INCLUDE_ASM("asm/main/nonmatchings/engine_c", _SsVmGetSeqLVol);

INCLUDE_ASM("asm/main/nonmatchings/engine_c", _SsVmGetSeqRVol);

INCLUDE_ASM("asm/main/nonmatchings/engine_c", _SsVmSeqKeyOff);

INCLUDE_ASM("asm/main/nonmatchings/engine_c", SsSetMono);

INCLUDE_ASM("asm/main/nonmatchings/engine_c", SsSetStereo);

INCLUDE_ASM("asm/main/nonmatchings/engine_c", SsSetReservedVoice);

INCLUDE_ASM("asm/main/nonmatchings/engine_c", func_8017C954);

INCLUDE_ASM("asm/main/nonmatchings/engine_c", SpuQuit);

} /* extern "C" */
