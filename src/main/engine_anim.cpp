#include "main.h"

extern "C" {

/* this file's own variables: defined here, so reached through $gp */
s32 D_801C3660;
s32 D_801C3664;
s32 D_801C3670;
s32 D_801C3674;
s32 D_801C38DC;

/* the second walker's handler for each of the 16 node kinds. They are labels in
 * hdp_walk2.s; the kinds it does not handle share an address */
void hdpInitKindTable2(HdpKindFn *table) {
    table[0] = hdp2Kind0;
    table[1] = hdp2Kind1;
    table[2] = hdp2Kind2;
    table[3] = hdp2Kind3;
    table[4] = hdp2Kind4;
    table[5] = hdp2Kind5;
    table[6] = hdp2Kind6;
    table[7] = hdp2Kind7;
    table[8] = hdp2Kind8;
    table[9] = hdp2Kind9;
    table[10] = hdp2Kind10;
    table[11] = hdp2Kind11;
    table[12] = hdp2Kind12;
    table[13] = hdp2Kind13;
    table[14] = hdp2Kind14;
    table[15] = hdp2Kind15;
}

INCLUDE_ASM("asm/main/nonmatchings/engine_anim", func_8016B1F0);

INCLUDE_ASM("asm/main/nonmatchings/engine_anim", func_8016B320);

INCLUDE_ASM("asm/main/nonmatchings/engine_anim", func_8016B374);

INCLUDE_ASM("asm/main/nonmatchings/engine_anim", func_8016B4CC);

INCLUDE_ASM("asm/main/nonmatchings/engine_anim", func_8016B504);

INCLUDE_ASM("asm/main/nonmatchings/engine_anim", func_8016B574);

INCLUDE_ASM("asm/main/nonmatchings/engine_anim", func_8016B614);

INCLUDE_ASM("asm/main/nonmatchings/engine_anim", func_8016B6DC);

INCLUDE_ASM("asm/main/nonmatchings/engine_anim", func_8016B9B8);

INCLUDE_ASM("asm/main/nonmatchings/engine_anim", func_8016BB58);

INCLUDE_ASM("asm/main/nonmatchings/engine_anim", func_8016BB9C);

INCLUDE_ASM("asm/main/nonmatchings/engine_anim", func_8016BCB4);

INCLUDE_ASM("asm/main/nonmatchings/engine_anim", func_8016BCEC);

INCLUDE_ASM("asm/main/nonmatchings/engine_anim", func_8016BD24);

INCLUDE_ASM("asm/main/nonmatchings/engine_anim", func_8016BD5C);

INCLUDE_ASM("asm/main/nonmatchings/engine_anim", func_8016BD94);

INCLUDE_ASM("asm/main/nonmatchings/engine_anim", func_8016BDA8);

INCLUDE_ASM("asm/main/nonmatchings/engine_anim", func_8016BDC0);

INCLUDE_ASM("asm/main/nonmatchings/engine_anim", func_8016BE08);

INCLUDE_ASM("asm/main/nonmatchings/engine_anim", func_8016BE60);

INCLUDE_ASM("asm/main/nonmatchings/engine_anim", func_8016BE78);

INCLUDE_ASM("asm/main/nonmatchings/engine_anim", func_8016BF3C);

INCLUDE_ASM("asm/main/nonmatchings/engine_anim", func_8016C064);

INCLUDE_ASM("asm/main/nonmatchings/engine_anim", func_8016C070);

INCLUDE_ASM("asm/main/nonmatchings/engine_anim", func_8016C088);

s32 func_8016C0A4(s32 i, s32 j) {
    return D_801F3208[i][j];
}

void func_8016C0CC(s32 i, s32 j, s32 v) {
    D_801F3208[i][j] = v;
}

INCLUDE_ASM("asm/main/nonmatchings/engine_anim", func_8016C0F0);

INCLUDE_ASM("asm/main/nonmatchings/engine_anim", func_8016C10C);

INCLUDE_ASM("asm/main/nonmatchings/engine_anim", func_8016C150);

INCLUDE_ASM("asm/main/nonmatchings/engine_anim", func_8016C2A0);

INCLUDE_ASM("asm/main/nonmatchings/engine_anim", func_8016C308);

INCLUDE_ASM("asm/main/nonmatchings/engine_anim", func_8016C3E0);

INCLUDE_ASM("asm/main/nonmatchings/engine_anim", func_8016C49C);

INCLUDE_ASM("asm/main/nonmatchings/engine_anim", func_8016C718);

INCLUDE_ASM("asm/main/nonmatchings/engine_anim", func_8016C750);

INCLUDE_ASM("asm/main/nonmatchings/engine_anim", bzero);

INCLUDE_ASM("asm/main/nonmatchings/engine_anim", func_8016C780);

INCLUDE_ASM("asm/main/nonmatchings/engine_anim", func_8016C7A4);

INCLUDE_ASM("asm/main/nonmatchings/engine_anim", func_8016C86C);

INCLUDE_ASM("asm/main/nonmatchings/engine_anim", func_8016CAD0);

INCLUDE_ASM("asm/main/nonmatchings/engine_anim", func_8016CBA8);

INCLUDE_ASM("asm/main/nonmatchings/engine_anim", func_8016CBE0);

INCLUDE_ASM("asm/main/nonmatchings/engine_anim", func_8016CD60);

INCLUDE_ASM("asm/main/nonmatchings/engine_anim", func_8016CDEC);

INCLUDE_ASM("asm/main/nonmatchings/engine_anim", func_8016CE50);

INCLUDE_ASM("asm/main/nonmatchings/engine_anim", func_8016CE5C);

INCLUDE_ASM("asm/main/nonmatchings/engine_anim", func_8016CE68);

INCLUDE_ASM("asm/main/nonmatchings/engine_anim", func_8016CE78);

INCLUDE_ASM("asm/main/nonmatchings/engine_anim", func_8016CE84);

INCLUDE_ASM("asm/main/nonmatchings/engine_anim", func_8016CE90);

void animClearList(void) {
    s32 i;

    D_801C3670 = 0;
    D_801C3674 = 0;
    for (i = 0; i < 100; i++) {
        D_801F35B8[i] = 0;
    }
}

void animUpdateAll(void) {
    s32 i;
    Anim *a;

    if (D_801C3674 == 0) {
        return;
    }
    for (i = 0; i < D_801C3670; i++) {
        a = D_801F35B8[i];
        a->done[D_801C3664] = 0;
        if (a->done[D_801C3660] == 0) {
            if (a->mode == 0) {
                animStepLoop(a);
            } else if (a->mode == 1) {
                animStepPingPong(a);
            } else if (a->mode == 2) {
                animStepRandom(a);
            } else if (a->mode == 3) {
                animStepWeightedRandom(a);
            }
            a->done[D_801C3660] = 1;
        }
    }
}

void animRegister(Anim *a) {
    s32 i;

    if (a == 0) {
        return;
    }
    if (D_801C3670 >= 100) {
        printf(D_800F5370);
        return;
    }
    for (i = 0; i < D_801C3670; i++) {
        if (D_801F35B8[i] == a) {
            return;
        }
    }
    D_801F35B8[D_801C3670] = a;
    D_801C3670++;
}

INCLUDE_ASM("asm/main/nonmatchings/engine_anim", func_8016D08C);

INCLUDE_ASM("asm/main/nonmatchings/engine_anim", func_8016D098);

void animUpdateOne(Anim *a) {
    if (a->manual == 0) {
        a->done[D_801C3664] = 0;
        if (a->done[D_801C3660] == 0) {
            if (a->mode == 0) {
                animStepLoop(a);
            } else if (a->mode == 1) {
                animStepPingPong(a);
            } else if (a->mode == 2) {
                animStepRandom(a);
            } else if (a->mode == 3) {
                animStepWeightedRandom(a);
            }
            a->done[D_801C3660] = 1;
        }
    }
}

void animStepLoop(Anim *a) {
    a->elapsed = a->elapsed + D_801C38DC;
    if (a->elapsed > a->period) {
        if (a->frame == 0) {
            animPickPeriod(a, 1);
        }
        a->frame++;
        if (a->frame > a->last_frame) {
            a->frame = a->first_frame;
        }
        if (a->child && a->frame == a->trigger_frame) {
            animControl(a->child, a->child_frame);
        }
        if (a->frame == 0) {
            animPickPeriod(a, 0);
        }
        a->elapsed = 0;
    }
}

void animStepPingPong(Anim *a) {
    a->elapsed = a->elapsed + D_801C38DC;
    if (a->elapsed > a->period) {
        if (a->frame == 0) {
            animPickPeriod(a, 1);
        }
        a->frame = a->frame + a->direction;
        if (a->frame == 0) {
            animPickPeriod(a, 0);
        }
        if (a->frame == a->last_frame) {
            a->direction = -1;
        } else if (a->frame == a->first_frame) {
            a->direction = 1;
        }
        if (a->child && a->frame == a->trigger_frame) {
            animControl(a->child, a->child_frame);
        }
        a->elapsed = 0;
    }
}

void animStepRandom(Anim *a) {
    a->elapsed = a->elapsed + D_801C38DC;
    if (a->elapsed > a->period) {
        a->frame = (u32)rand() % (a->hdr.f.count - 1);
        if (a->frame == 0) {
            animPickPeriod(a, 0);
        } else {
            animPickPeriod(a, 1);
        }
        if (a->child && a->frame == a->trigger_frame) {
            animControl(a->child, a->child_frame);
        }
        a->elapsed = 0;
    }
}

void animStepWeightedRandom(Anim *a) {
    s32 n, k, i, sum, r, acc;

    a->elapsed = a->elapsed + D_801C38DC;
    if (a->elapsed <= a->period) {
        return;
    }
    k = a->hdr.f.count - 1;
    sum = 0;
    n = k;
    for (i = 1; i <= n; i++) {
        sum += i;
    }
    r = rand() % sum;
    acc = 0;
    for (i = 0; i < n; i++) {
        acc += n - i;
        if (r < acc) {
            k = i + 1;
            break;
        }
    }
    a->frame = k;
    if (a->child && a->frame == a->trigger_frame) {
        animControl(a->child, a->child_frame);
    }
}

/* the next period: random in [min, max] of the on or off phase */
void animPickPeriod(Anim *a, s32 on) {
    u16 v;

    if (on == 0) {
        if (a->max_off - a->min_off >= 2) {
            v = rand() % (a->max_off + 1 - a->min_off) + a->min_off;
        } else {
            v = a->min_off;
        }
    } else {
        if (a->max_on - a->min_on >= 2) {
            v = rand() % (a->max_on + 1 - a->min_on) + a->min_on;
        } else {
            v = a->min_on;
        }
    }
    a->period = v;
}

INCLUDE_ASM("asm/main/nonmatchings/engine_anim", func_8016D6BC);

void animControl(void *p, s32 mode) {
    AnimSteps *s = (AnimSteps *)p;

    if ((s->hdr.word & 0xF) == 3) {
        Anim *a = (Anim *)p;

        if (mode == 0) {
            a->elapsed = 0;
            a->frame = 0;
        } else if (mode == 1) {
            a->elapsed = a->period + 1;
            if (a->mode == 0) {
                animStepLoop(a);
            } else if (a->mode == 1) {
                animStepPingPong(a);
            } else if (a->mode == 2) {
                animStepRandom(a);
            } else if (a->mode == 3) {
                animStepWeightedRandom(a);
            }
        } else if (mode == 2) {
            a->elapsed = 0;
            a->frame = a->hdr.f.count - 1;
        }
        if (mode != 1) {
            if (a->child && a->frame == a->trigger_frame) {
                animControl(a->child, a->child_frame);
            }
        }
    } else if ((s->hdr.word & 0xF) == 9) {
        if (mode == 0) {
            s->cur = 0;
        }
        if (mode == 2) {
            s->cur = s->hdr.f.count - 1;
        }
        if (mode == 1) {
            s->cur++;
            if (s->cur >= s->hdr.f.count) {
                s->cur = 0;
            }
        }
        if (s->child && s->cur == s->trigger) {
            animControl(s->child, s->child_frame);
        }
    }
}

void renderFlipFrame(void) {
    D_801C3664 = D_801C3660;
    D_801C3660 = D_801C3660 == 0;
    D_801C38DC = (s16)timerGetFrameTicks();
}

INCLUDE_ASM("asm/main/nonmatchings/engine_anim", func_8016D9A0);

INCLUDE_ASM("asm/main/nonmatchings/engine_anim", func_8016DA7C);

INCLUDE_ASM("asm/main/nonmatchings/engine_anim", func_8016DBFC);

} /* extern "C" */
