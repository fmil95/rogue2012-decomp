#include "main.h"

extern "C" {

/* this file's own variables: defined here, so reached through $gp */
s32 D_801C3700;
s32 D_801C3708;
s32 D_801C370C;
s32 D_801C3710;
s32 D_801C3718;

CdPlayer *cdAudioCtor(CdPlayer *p) {
    cdPlayerBaseCtor(p);
    p->vtbl = D_800F5484;
    D_801C3718 = 0;
    return p;
}

INCLUDE_ASM("asm/main/nonmatchings/cd_audio", func_8017CA2C);

INCLUDE_ASM("asm/main/nonmatchings/cd_audio", func_8017CA60);

INCLUDE_ASM("asm/main/nonmatchings/cd_audio", func_8017CAA4);

INCLUDE_ASM("asm/main/nonmatchings/cd_audio", func_8017CC14);

INCLUDE_ASM("asm/main/nonmatchings/cd_audio", func_8017CC78);

s32 func_8017CD30(s32 mode, u_char *result) {
    return CdSync(mode, result);
}

INCLUDE_ASM("asm/main/nonmatchings/cd_audio", func_8017CD50);

INCLUDE_ASM("asm/main/nonmatchings/cd_audio", func_8017CE00);

void cdAudioReadyCallback(u8 intr, u8 *result) {
    CdlLOC pos;

    if (intr == 1) {
        if (!(result[4] & 0x80)) {
            pos.minute = result[3];
            pos.second = result[4];
            pos.sector = result[5];
            D_801C3708 = CdPosToInt(&pos);
        }
        if (D_801C3708 > D_801C370C || D_801C3708 < D_801C3710) {
            cdAudioRestart(3);
            D_801C3700 = intr;
        }
    } else {
        cdAudioRestart(3);
    }
}

void cdAudioVSyncPoll(void) {
    u8 result[8];
    s32 r, v;

    if (VSync(-1) % 15 == 0) {
        r = CdSync(1, result);
        if (r == CdlDiskError) {
            cdAudioRestart(6);
        } else if (r == CdlComplete) {
            if (D_801C3708 > D_801C370C || D_801C3708 < D_801C3710) {
                cdAudioRestart(6);
            } else {
                v = CdPosToInt((CdlLOC *)&result[5]);
                if (v > 0) {
                    D_801C3708 = v;
                }
                func_8017CD30(0, 0);
                CdControlF(CdlGetlocP, 0);
            }
        }
    }
}

INCLUDE_ASM("asm/main/nonmatchings/cd_audio", cdAudioRestart);

INCLUDE_ASM("asm/main/nonmatchings/cd_audio", func_8017D090);

void func_8017D234(void) {
}

INCLUDE_ASM("asm/main/nonmatchings/cd_audio", func_8017D23C);

INCLUDE_ASM("asm/main/nonmatchings/cd_audio", func_8017D248);

INCLUDE_ASM("asm/main/nonmatchings/cd_audio", func_8017D254);

INCLUDE_ASM("asm/main/nonmatchings/cd_audio", func_8017D260);

INCLUDE_ASM("asm/main/nonmatchings/cd_audio", CdGetToc);

INCLUDE_ASM("asm/main/nonmatchings/cd_audio", CdGetToc2);

void func_8017D4BC(void) {
}

/* TM2's cdPlayerBaseCtor has this shape, with the table pointer first */
CdPlayer *cdPlayerBaseCtor(CdPlayer *p) {
    p->vtbl = D_800F54F4;
    p->track = -1;
    return p;
}

INCLUDE_ASM("asm/main/nonmatchings/cd_audio", func_8017D4E4);

} /* extern "C" */
