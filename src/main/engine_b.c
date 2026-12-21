#include "main.h"

INCLUDE_ASM("asm/main/nonmatchings/engine_b", func_80177B1C);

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

INCLUDE_ASM("asm/main/nonmatchings/engine_b", func_80178350);

INCLUDE_ASM("asm/main/nonmatchings/engine_b", func_801784A8);

INCLUDE_ASM("asm/main/nonmatchings/engine_b", func_801785C4);

INCLUDE_ASM("asm/main/nonmatchings/engine_b", func_801786C8);

INCLUDE_ASM("asm/main/nonmatchings/engine_b", func_801787CC);

INCLUDE_ASM("asm/main/nonmatchings/engine_b", func_801787D8);

INCLUDE_ASM("asm/main/nonmatchings/engine_b", func_80178810);

INCLUDE_ASM("asm/main/nonmatchings/engine_b", func_801788A0);

/* root counter 2 plus the ticks its interrupt has counted */
u32 GetCurTics(void) {
    u32 low = GetRCnt(RCntCNT2);

    return D_801C2DF0 + low;
}

INCLUDE_ASM("asm/main/nonmatchings/engine_b", func_80178910);

INCLUDE_ASM("asm/main/nonmatchings/engine_b", func_80178A00);

INCLUDE_ASM("asm/main/nonmatchings/engine_b", func_80178A10);

INCLUDE_ASM("asm/main/nonmatchings/engine_b", func_80178A1C);

INCLUDE_ASM("asm/main/nonmatchings/engine_b", func_80178A2C);

INCLUDE_ASM("asm/main/nonmatchings/engine_b", func_80178A3C);

INCLUDE_ASM("asm/main/nonmatchings/engine_b", func_80178A70);

INCLUDE_ASM("asm/main/nonmatchings/engine_b", func_80178A80);

INCLUDE_ASM("asm/main/nonmatchings/engine_b", func_80178A8C);

INCLUDE_ASM("asm/main/nonmatchings/engine_b", func_80178AB0);

INCLUDE_ASM("asm/main/nonmatchings/engine_b", func_80178AC8);

INCLUDE_ASM("asm/main/nonmatchings/engine_b", CloseEvent);

INCLUDE_ASM("asm/main/nonmatchings/engine_b", DisableEvent);

INCLUDE_ASM("asm/main/nonmatchings/engine_b", SetRCnt);

INCLUDE_ASM("asm/main/nonmatchings/engine_b", GetRCnt);

INCLUDE_ASM("asm/main/nonmatchings/engine_b", StartRCnt);

INCLUDE_ASM("asm/main/nonmatchings/engine_b", StopRCnt);

INCLUDE_ASM("asm/main/nonmatchings/engine_b", ResetRCnt);

void func_80178CB0(void) {
}

INCLUDE_ASM("asm/main/nonmatchings/engine_b", func_80178CB8);

INCLUDE_ASM("asm/main/nonmatchings/engine_b", func_80178D44);

INCLUDE_ASM("asm/main/nonmatchings/engine_b", func_80178F7C);

INCLUDE_ASM("asm/main/nonmatchings/engine_b", func_80179064);

INCLUDE_ASM("asm/main/nonmatchings/engine_b", func_80179278);

INCLUDE_ASM("asm/main/nonmatchings/engine_b", func_8017929C);

INCLUDE_ASM("asm/main/nonmatchings/engine_b", func_801792C0);

INCLUDE_ASM("asm/main/nonmatchings/engine_b", func_801792DC);

INCLUDE_ASM("asm/main/nonmatchings/engine_b", func_801792F8);

INCLUDE_ASM("asm/main/nonmatchings/engine_b", func_80179314);

INCLUDE_ASM("asm/main/nonmatchings/engine_b", func_8017935C);

INCLUDE_ASM("asm/main/nonmatchings/engine_b", func_801793A4);

INCLUDE_ASM("asm/main/nonmatchings/engine_b", func_801793C0);

INCLUDE_ASM("asm/main/nonmatchings/engine_b", func_801793E4);

INCLUDE_ASM("asm/main/nonmatchings/engine_b", func_801793F8);

INCLUDE_ASM("asm/main/nonmatchings/engine_b", func_80179414);

INCLUDE_ASM("asm/main/nonmatchings/engine_b", func_8017942C);

INCLUDE_ASM("asm/main/nonmatchings/engine_b", func_80179454);

INCLUDE_ASM("asm/main/nonmatchings/engine_b", func_801794B8);

INCLUDE_ASM("asm/main/nonmatchings/engine_b", func_801794E4);

INCLUDE_ASM("asm/main/nonmatchings/engine_b", func_80179548);

INCLUDE_ASM("asm/main/nonmatchings/engine_b", func_801795BC);

INCLUDE_ASM("asm/main/nonmatchings/engine_b", func_80179610);

INCLUDE_ASM("asm/main/nonmatchings/engine_b", func_80179640);

INCLUDE_ASM("asm/main/nonmatchings/engine_b", func_801796BC);

INCLUDE_ASM("asm/main/nonmatchings/engine_b", func_8017976C);

INCLUDE_ASM("asm/main/nonmatchings/engine_b", func_80179778);

INCLUDE_ASM("asm/main/nonmatchings/engine_b", func_80179788);

INCLUDE_ASM("asm/main/nonmatchings/engine_b", func_801797B4);

INCLUDE_ASM("asm/main/nonmatchings/engine_b", func_801797D0);

INCLUDE_ASM("asm/main/nonmatchings/engine_b", func_80179808);

INCLUDE_ASM("asm/main/nonmatchings/engine_b", func_8017985C);

/* a second copy of memCopyWords */
void memCopyWords2(s32 *dst, s32 *src, s32 n) {
    s32 i;

    for (i = 0; i < n; i++) {
        *dst++ = *src++;
    }
}

INCLUDE_ASM("asm/main/nonmatchings/engine_b", func_80179894);

INCLUDE_ASM("asm/main/nonmatchings/engine_b", SetGeomOffset);

INCLUDE_ASM("asm/main/nonmatchings/engine_b", SetGeomScreen);

INCLUDE_ASM("asm/main/nonmatchings/engine_b", func_801798E0);

INCLUDE_ASM("asm/main/nonmatchings/engine_b", func_80179904);

INCLUDE_ASM("asm/main/nonmatchings/engine_b", func_801799C0);

INCLUDE_ASM("asm/main/nonmatchings/engine_b", func_80179B68);

INCLUDE_ASM("asm/main/nonmatchings/engine_b", func_80179BC0);

INCLUDE_ASM("asm/main/nonmatchings/engine_b", func_80179C1C);

INCLUDE_ASM("asm/main/nonmatchings/engine_b", func_80179C74);

INCLUDE_ASM("asm/main/nonmatchings/engine_b", func_80179CF8);

INCLUDE_ASM("asm/main/nonmatchings/engine_b", func_80179D08);

INCLUDE_ASM("asm/main/nonmatchings/engine_b", func_80179F30);

INCLUDE_ASM("asm/main/nonmatchings/engine_b", func_80179F3C);

INCLUDE_ASM("asm/main/nonmatchings/engine_b", func_80179F50);

INCLUDE_ASM("asm/main/nonmatchings/engine_b", func_8017A458);

INCLUDE_ASM("asm/main/nonmatchings/engine_b", func_8017A470);

/* stop the sound library and the memory card library */
void func_8017A54C(void) {
    SsEnd();
    MemCardEnd();
}

INCLUDE_ASM("asm/main/nonmatchings/engine_b", SsEnd);

INCLUDE_ASM("asm/main/nonmatchings/engine_b", MemCardInit);

INCLUDE_ASM("asm/main/nonmatchings/engine_b", MemCardEnd);

INCLUDE_ASM("asm/main/nonmatchings/engine_b", func_8017A674);

INCLUDE_ASM("asm/main/nonmatchings/engine_b", SsStart);

INCLUDE_ASM("asm/main/nonmatchings/engine_b", SsStart2);

INCLUDE_ASM("asm/main/nonmatchings/engine_b", func_8017A8E4);

INCLUDE_ASM("asm/main/nonmatchings/engine_b", func_8017A930);

INCLUDE_ASM("asm/main/nonmatchings/engine_b", SsSeqCalledTbyT);

INCLUDE_ASM("asm/main/nonmatchings/engine_b", func_8017ABF4);

INCLUDE_ASM("asm/main/nonmatchings/engine_b", func_8017AF04);

INCLUDE_ASM("asm/main/nonmatchings/engine_b", _SsSndPause);

INCLUDE_ASM("asm/main/nonmatchings/engine_b", _SsSndPlay);

INCLUDE_ASM("asm/main/nonmatchings/engine_b", _SsSeqPlay);

INCLUDE_ASM("asm/main/nonmatchings/engine_b", _SsSeqGetEof);

INCLUDE_ASM("asm/main/nonmatchings/engine_b", _SsGetSeqData);

INCLUDE_ASM("asm/main/nonmatchings/engine_b", _SsReadDeltaValue);

INCLUDE_ASM("asm/main/nonmatchings/engine_b", _SsSndNextSep);

INCLUDE_ASM("asm/main/nonmatchings/engine_b", _SsSndReplay);

INCLUDE_ASM("asm/main/nonmatchings/engine_b", _SsSndStop);

INCLUDE_ASM("asm/main/nonmatchings/engine_b", SsSeqStop);

INCLUDE_ASM("asm/main/nonmatchings/engine_b", SsSepStop);

INCLUDE_ASM("asm/main/nonmatchings/engine_b", SsSetTickMode);

INCLUDE_ASM("asm/main/nonmatchings/engine_b", _SsSndTempo);

INCLUDE_ASM("asm/main/nonmatchings/engine_b", func_8017C1C4);

INCLUDE_ASM("asm/main/nonmatchings/engine_b", _SsVmSetSeqVol);

INCLUDE_ASM("asm/main/nonmatchings/engine_b", _SsVmGetSeqVol);

INCLUDE_ASM("asm/main/nonmatchings/engine_b", _SsVmGetSeqLVol);

INCLUDE_ASM("asm/main/nonmatchings/engine_b", _SsVmGetSeqRVol);

INCLUDE_ASM("asm/main/nonmatchings/engine_b", _SsVmSeqKeyOff);

INCLUDE_ASM("asm/main/nonmatchings/engine_b", SsSetMono);

INCLUDE_ASM("asm/main/nonmatchings/engine_b", SsSetStereo);

INCLUDE_ASM("asm/main/nonmatchings/engine_b", SsSetReservedVoice);

INCLUDE_ASM("asm/main/nonmatchings/engine_b", func_8017C954);

INCLUDE_ASM("asm/main/nonmatchings/engine_b", SpuQuit);

INCLUDE_ASM("asm/main/nonmatchings/engine_b", func_8017C9F4);

INCLUDE_ASM("asm/main/nonmatchings/engine_b", func_8017CA2C);

INCLUDE_ASM("asm/main/nonmatchings/engine_b", func_8017CA60);

INCLUDE_ASM("asm/main/nonmatchings/engine_b", func_8017CAA4);

INCLUDE_ASM("asm/main/nonmatchings/engine_b", func_8017CC14);

INCLUDE_ASM("asm/main/nonmatchings/engine_b", func_8017CC78);

s32 func_8017CD30(s32 mode, u_char *result) {
    return CdSync(mode, result);
}

INCLUDE_ASM("asm/main/nonmatchings/engine_b", func_8017CD50);

INCLUDE_ASM("asm/main/nonmatchings/engine_b", func_8017CE00);

INCLUDE_ASM("asm/main/nonmatchings/engine_b", func_8017CEB4);

INCLUDE_ASM("asm/main/nonmatchings/engine_b", func_8017CF64);

INCLUDE_ASM("asm/main/nonmatchings/engine_b", func_8017D038);

INCLUDE_ASM("asm/main/nonmatchings/engine_b", func_8017D090);

void func_8017D234(void) {
}

INCLUDE_ASM("asm/main/nonmatchings/engine_b", func_8017D23C);

INCLUDE_ASM("asm/main/nonmatchings/engine_b", func_8017D248);

INCLUDE_ASM("asm/main/nonmatchings/engine_b", func_8017D254);

INCLUDE_ASM("asm/main/nonmatchings/engine_b", func_8017D260);

INCLUDE_ASM("asm/main/nonmatchings/engine_b", CdGetToc);

INCLUDE_ASM("asm/main/nonmatchings/engine_b", CdGetToc2);

void func_8017D4BC(void) {
}

/* TM2's cdPlayerBaseCtor has this shape, with the table pointer first */
CdPlayer *func_8017D4C4(CdPlayer *p) {
    p->vtbl = D_800F54F4;
    p->track = -1;
    return p;
}

INCLUDE_ASM("asm/main/nonmatchings/engine_b", func_8017D4E4);
