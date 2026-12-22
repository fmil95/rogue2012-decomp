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

void func_80179904(AnimPlayer *a) {
    Anim *n = a->anim;
    Anim *m = a->anim;

    a->unk4 = ((s32 *)n)[3];
    a->unk8 = ((s32 *)m)[2];
    a->anim->manual = 0xFF;
    a->unk1EC = 0;
    a->unk1F0 = 0;
    a->unk20C = 0;
    a->time = 8;
    a->unk1FC = 0;
    a->unk200 = func_80178A2C() / ((a->time >> 3) + 1);
    a->unk1F8 = 0;
    a->unk204 = 0xFF;
}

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

void func_80179BC0(AnimPlayer *a, s32 manual) {
    s32 changed = 0;

    if (a->anim) {
        changed = a->anim->manual != manual;
    }
    if (changed) {
        a->unk1EC = 0;
        a->anim->manual = manual;
        a->anim->done[1] = 0;
        a->unk1F8 = 0;
        a->unk1FC = 0;
    }
}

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

#ifdef NON_MATCHING
static inline s32 animRuns(AnimPlayer *a) {
    return a->unk1EC == 0 && a->anim != 0 && a->anim->manual != 0xFF;
}
static inline s32 animBlends(AnimPlayer *a) {
    return a->unk1FC > 0 && a->unk204 != 0xFF;
}
static inline s32 animEnded(AnimPlayer *a) {
    return a->unk1EC != 0 && a->unk1F0 != 0;
}
/* moves an animation on by one step and puts the points where it says; 1 = it has ended */
s32 func_80179F50(AnimPlayer *a) {
    MATRIX tmp;
    MATRIX *from;
    MATRIX *to;
    AnimClip *clip;
    AnimClip *cur;
    s32 *p;
    s32 t, frame, n, count;
    u32 next;

    if (animRuns(a)) {
        to = 0;
        if (animBlends(a)) {
            a->unk1FC--;
            frame = a->unk1F8 >> 5;
            t = 32 - (a->unk1FC << 5) / a->unk200;
            clip = ((U1C *)a->anim)->clips[a->unk204];
            cur = ((U1C *)a->anim)->clips[a->anim->manual];
            if (a->unk1F8 & 31) {
                from = (MATRIX *)a->padC;
            } else {
                from = &clip->m[((U1C *)a->anim)->parts * frame];
            }
            to = cur->m;
            if (a->unk1FC <= 0) {
                a->unk1F8 = 0;
            }
        } else {
            clip = ((U1C *)a->anim)->clips[a->anim->manual];
            a->unk1F8 += a->time;
            if (a->unk1F0 != 0) {
                s32 end = (clip->length - 2) << 3;

                if (end < a->unk1F8) {
                    a->unk1F8 = (clip->length - 1) << 3;
                    a->unk1EC = 1;
                    return 1;
                }
            } else {
                s32 end = clip->length << 3;

                if (a->unk1F8 >= end) {
                    a->unk1F8 -= end;
                }
            }
            frame = a->unk1F8 >> 5;
            t = a->unk1F8 & 31;
            from = &clip->m[((U1C *)a->anim)->parts * frame];
            next = frame + 1;
            if (t != 0) {
                if (next >= clip->frames) {
                    next = 0;
                }
                to = &clip->m[((U1C *)a->anim)->parts * next];
            }
        }
        {
            U1C *u = (U1C *)a->anim;

            p = (s32 *)u->unk14;
            n = u->parts;
        }
        while (n--) {
            MATRIX *m;

            count = *p++;
            if (t != 0) {
                m = &tmp;
                if (a->unk1FC == 0) {
                    m = &((MATRIX *)a->padC)[((U1C *)a->anim)->parts - n - 1];
                }
                func_80179D08(a, m, from, to, t);
            } else {
                m = from;
            }
            while (count--) {
                SVECTOR *in = &((SVECTOR *)a->unk4)[*(u16 *)p];
                SVECTOR *out = &((SVECTOR *)a->unk8)[*(u16 *)p];

                p = (s32 *)((u16 *)p + 1);
                out->vx = ((in->vx * m->m[0][0] + in->vy * m->m[1][0] + in->vz * m->m[2][0]) >> 12) + m->t[0];
                out->vy = ((in->vx * m->m[0][1] + in->vy * m->m[1][1] + in->vz * m->m[2][1]) >> 12) + m->t[1];
                out->vz = ((in->vx * m->m[0][2] + in->vy * m->m[1][2] + in->vz * m->m[2][2]) >> 12) + m->t[2];
            }
            if ((u32)p & 3) {
                p = (s32 *)((u16 *)p + 1);
            }
            from++;
            to++;
        }
    } else if (animEnded(a)) {
        return 1;
    }
    return 0;
}
#else
INCLUDE_ASM("asm/main/nonmatchings/engine_c", func_80179F50);
#endif

void func_8017A458(AnimPlayer *a, u8 v) {
    a->unk20C = a->unk1F0;
    a->unk1F0 = v;
}

void func_8017A470(void) {
    D_801C36E0 = 127;
    D_801C36F8 = 24;
    D_801C36E8 = 24;
    D_801C36E4 = 45;
    D_801C36DC = 0;
    D_801C36D4 = 127;
    D_801C36D0 = 0;
    D_801C36C8 = 127;
    D_801C36BC = 99;
    D_801C36C4 = 0;
    D_801C36B4 = 127;
    D_801C36B0 = 0;
    D_801C36A4 = 127;
    D_801C36A0 = 0;
    D_801C36F0 = 0;
    D_801C36B8 = 0;
    D_801C36AC = 128;
    D_801C36A8 = 128;
    D_801C36D8 = 127;
    D_801C36CC = 127;
    D_801C36C0 = 127;
    SsInit();
    SsSetReservedVoice((u8)D_801C36E8);
    SpuSetReverb(0);
    SsSetTickMode(5);
    SsStart2();
    SsSetMVol(D_801C36E0, D_801C36E0);
    SsGetMVol(&D_801C36FC);
    SsSetStereo();
    SpuSetNoiseClock(D_801C36E4);
}

/* stop the sound library */
void func_8017A54C(void) {
    SsEnd();
    SsQuit();
}

INCLUDE_ASM("asm/main/nonmatchings/engine_c", SsEnd);

INCLUDE_ASM("asm/main/nonmatchings/engine_c", SsInit);

INCLUDE_ASM("asm/main/nonmatchings/engine_c", SsQuit);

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
