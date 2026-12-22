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

s32 func_8017CAA4(CdTrack *t, s32 n, s32 from, s32 len) {
    CdlLOC a, b;
    u8 changed = t->track != n;

    t->track = n;
    if (D_801C3718 == 0 || D_801C3718 == 1 || D_801C3718 == 4 || changed) {
        func_8017CD30(0, 0);
        CdGetToc(D_801F5120);
        if (from != 0 && len != 0) {
            memcpy(&a, &D_801F5120[n], 4);
            memcpy(&b, &D_801F5120[n], 4);
            func_8017D090(&a, from);
            func_8017D090(&b, len);
            func_8017CD50(t, CdPosToInt(&a), CdPosToInt(&b));
        } else {
            func_8017CD50(t, CdPosToInt(&D_801F5120[n]), CdPosToInt(&D_801F5120[n + 1]) - 150);
        }
        D_801C3718 = 1;
        CdIntToPos(D_801C3708, &D_801C3714);
    }
    D_801C3700 = 0;
    return n;
}

void *func_8017CC14(s32 a, void *b) {
    CdReadyCallback(0);
    func_8017CD30(0, 0);
    CdControl(CdlPause, 0, 0);
    CdIntToPos(D_801C3708, &D_801C3714);
    D_801C3718 = 4;
    return b;
}

s32 func_8017CC78(CdPlayer *p, s32 v) {
    u8 param[8];
    u8 result[8];

    s32 mode;

    if (D_801C3718 == 4) {
        CdControl(CdlSetmode + 1, param, result);
        mode = result[1];
        param[0] = 5;
        func_8017CD30(0, 0);
        CdControl(CdlSetmode, param, 0);
        if (mode & 0x80) {
            VSync(3);
        }
        CdReadyCallback((CdlCB)cdAudioReadyCallback);
        func_8017CD30(0, 0);
        CdControl(CdlPlay, (u8 *)&D_801C3714, 0);
        D_801C3718 = 1;
    }
    return v;
}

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
    vol = (s16)D_801C36C0;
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
    vol = (s16)D_801C36C0;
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

void func_8017D090(CdlLOC *l, CdlLOC *n) {
    u8 m = FROM_BCD(l->minute);
    u8 s = FROM_BCD(l->second);
    u8 f = FROM_BCD(l->sector);

    m += FROM_BCD(n->minute);
    s += FROM_BCD(n->second);
    f += FROM_BCD(n->sector);
    if (f >= 75) {
        s++;
        f -= 75;
    }
    if (s >= 60) {
        m++;
        s -= 60;
    }
    l->minute = TO_BCD(m);
    l->second = TO_BCD(s);
    l->sector = TO_BCD(f);
}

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

#ifdef NON_MATCHING
/* stops in the debugger: a lone break instruction */
void func_8017D4E4(void) {
}
#else
INCLUDE_ASM("asm/main/nonmatchings/cd_audio", func_8017D4E4);
#endif

} /* extern "C" */
