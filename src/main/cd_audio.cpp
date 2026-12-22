#include "main.h"

extern "C" {

/* this file's own variables: defined here, so reached through $gp */
s32 D_801C3700;
s32 D_801C3704;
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

void func_8017CA2C(void) {
    func_8017D4BC();
    D_801C3700 = 0;
    SsSetSerialAttr(SS_SERIAL_A, SS_REV, SS_SON);
}

void func_8017CA60(CdPlayer *p, s32 track) {
    CdVEntry *e = &((CdVEntry *)p->vtbl)[5];

    e->fn((u8 *)p + e->delta, track, 0, 0);
}

INCLUDE_ASM("asm/main/nonmatchings/cd_audio", func_8017CAA4);

void *func_8017CC14(s32 a, void *b) {
    CdReadyCallback(0);
    func_8017CD30(0, 0);
    CdControl(CdlPause, 0, 0);
    CdIntToPos(D_801C3708, &D_801C3714);
    D_801C3718 = 4;
    return b;
}

INCLUDE_ASM("asm/main/nonmatchings/cd_audio", func_8017CC78);

s32 func_8017CD30(s32 mode, u_char *result) {
    return CdSync(mode, result);
}

/* play tracks from a to b, watched by the ready callback */
void func_8017CD50(void *unused, s32 a, s32 b) {
    u_char param[8];
    u_char result[8];
    s32 status;
    s16 vol;

    D_801C370C = b;
    D_801C3708 = D_801C3710 = a;
    D_801C3704 = 0;
    CdControl(CdlGetparam, param, result);
    status = result[1];
    param[0] = CdlModeRept | CdlModeDA;
    func_8017CD30(0, 0);
    CdControlF(CdlSetmode, param);
    if (status & 0x80) {
        VSync(3);
    }
    CdReadyCallback(cdAudioReadyCallback);
    cdAudioRestart(CdlPlay);
    SsSetSerialAttr(SS_SERIAL_A, SS_MIX, SS_SON);
    vol = D_801C36C0;
    SsSetSerialVol(SS_SERIAL_A, vol, vol);
}

/* the same with the position polled at each vertical blank */
void func_8017CE00(void *unused, s32 a, s32 b) {
    u_char param[8];
    u_char result[8];
    s32 status;
    s16 vol;

    D_801C370C = b;
    D_801C3708 = D_801C3710 = a;
    D_801C3704 = 0;
    CdControl(CdlGetparam, param, result);
    status = result[1];
    param[0] = CdlModeSpeed | CdlModeRT;
    func_8017CD30(0, 0);
    CdControlB(CdlSetmode, param, 0);
    if (status & 0x80) {
        VSync(3);
    }
    VSyncCallback(cdAudioVSyncPoll);
    cdAudioRestart(CdlReadN);
    SsSetSerialAttr(SS_SERIAL_A, SS_MIX, SS_SON);
    vol = D_801C36C0;
    SsSetSerialVol(SS_SERIAL_A, vol, vol);
}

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

/* play again from the start of the track */
void cdAudioRestart(s32 mode) {
    CdlLOC loc;

    CdIntToPos(D_801C3710, &loc);
    func_8017CD30(0, 0);
    CdControlF(mode, (u_char *)&loc);
    D_801C3708 = D_801C3710;
    D_801C3704++;
}

INCLUDE_ASM("asm/main/nonmatchings/cd_audio", func_8017D090);

void func_8017D234(void) {
}

void func_8017D23C(void) {
    D_801C3700 = 0;
}

s32 func_8017D248(void) {
    return D_801C3700;
}

s32 func_8017D254(void) {
    return D_801C3704;
}

s32 func_8017D260(void) {
    return D_801C3708;
}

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
