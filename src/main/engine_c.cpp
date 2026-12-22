#include "main.h"

extern "C" {

INCLUDE_ASM("asm/main/nonmatchings/engine_c", SetGeomOffset);

INCLUDE_ASM("asm/main/nonmatchings/engine_c", SetGeomScreen);

void func_801798E0(s32 *p, s32 v) {
    *p = v;
    func_80179904(p);
}

INCLUDE_ASM("asm/main/nonmatchings/engine_c", func_80179904);

INCLUDE_ASM("asm/main/nonmatchings/engine_c", func_801799C0);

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

INCLUDE_ASM("asm/main/nonmatchings/engine_c", func_80179D08);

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
