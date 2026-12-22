#include "main.h"

extern "C" {

/* this file's own variables: defined here, so reached through $gp */
u32 *D_801C3650;
s32 D_801C3654;
s32 D_801C3658;
s32 D_801C3660;
s32 D_801C3664;
s32 D_801C3668;
RenderSpad *D_801C366C;
s32 D_801C3670;
s32 D_801C3674;
s32 D_801C3678;
static u8 D_801C3684[4]; /* the renderer also reads the four flags as one word */
s32 D_801C3888;
s32 D_801C388C;
s32 D_801C3890;
s32 D_801C3894;
s32 D_801C3898;
s32 D_801C389C;
s32 D_801C38A0;
s32 D_801C38A4;
s32 D_801C38A8;
s32 D_801C38AC;
s32 D_801C38B0;
u8 D_801C38B8;
s32 D_801C38D4;
s32 D_801C38D8;
s32 D_801C38DC;
Car *D_801C38E0;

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

void func_8016B1F0(s32 *p) {
    if (p != 0) {
        D_801C3888 = *p++;
        D_801C388C = *p++;
        D_801C3890 = *p++;
        D_801C3894 = *p++;
        D_801C3898 = *p++;
        D_801C389C = *p++;
        D_801C38A0 = *p++;
        D_801C3650 = p;
        D_801C38A4 = D_801C3894 / D_801C38A0;
        D_801C38A8 = D_801C3898 / D_801C38A0;
        D_801C38AC = D_801C389C / D_801C38A0;
        D_801C38B0 = D_801C38A4 * D_801C38A8;
    } else {
        D_801C3650 = 0;
    }
}

/* is the bit of cell (x, y, z) clear? */
s32 func_8016B320(s32 x, s32 y, s32 z) {
    s32 n = z * D_801C38B0 + y * D_801C38A4 + x;

    return (D_801C3650[n >> 5] & (1 << (n & 31))) == 0;
}

s32 func_8016B374(s32 x, s32 y, s32 z) {
    if (D_801C3650 != 0) {
        if (x > D_801C3888 && x < D_801C3888 + D_801C3894 && y > D_801C388C && y < D_801C388C + D_801C3898 &&
            z > D_801C3890 && z < D_801C3890 + D_801C389C) {
            x -= D_801C3888;
            y -= D_801C388C;
            z -= D_801C3890;
            return func_8016B320(x / D_801C38A0, y / D_801C38A0, z / D_801C38A0);
        }
        return 0;
    }
    return 0;
}

void func_8016B4CC(Rec12 *p, s32 n, s32 *last) {
    s32 i;

    for (i = 0; i < n; i++) {
        p[i].unk0 = 0;
        p[i].unk8 = -1;
        p[i].unk4 = -1;
    }
    *last = -1;
}

void func_8016B504(Rec12 *p, s32 i, s32 *head) {
    Rec12 *e = p + i;

    if (!e->unk0) {
        if (*head != -1) {
            p[*head].unk4 = i;
            e->unk8 = *head;
            e->unk4 = -1;
            *head = i;
        } else {
            *head = i;
        }
        e->unk0 = 1;
    }
}

/* take entry i out of the list of the used ones */
void func_8016B574(Rec12 *p, s32 i, s32 *head) {
    Rec12 *q = &p[i];

    if (q->unk0 == 1) {
        s32 next = q->unk8;

        if (next != -1) {
            p[next].unk4 = q->unk4;
        }
        if (i == *head) {
            *head = q->unk8;
        } else {
            p[q->unk4].unk8 = q->unk8;
        }
        q->unk8 = -1;
        q->unk4 = -1;
        q->unk0 = 0;
    }
}

static inline void matSet(s32 *w) {
    s32 j;

    for (j = 0; j < 9; j++) {
        w[j] = 0;
    }
}
void func_8016B614(void) {
    s32 i, k;

    for (i = 0;; i++) {
        if (i >= 4) {
            break;
        }
        matSet(D_801BC218[i].w);
    }
    func_8016C150(D_801BC218, &D_801BC218[1]);
    func_80162000();
    D_801C38D4 = 1;
    for (k = 0;; k++) {
        s32 j;

        if (k >= 4) {
            break;
        }
        D_801F3298[k] = 0;
        for (j = 0; j < 9; j++) {
            D_801F3208[k][j] = j;
        }
    }
}

#ifdef NON_MATCHING
u8 func_8016B6DC(s32 button, s32 v) {
    if (v == 5) {
        s32 either = 0;

        if (func_8016B6DC(button, 0) || func_8016B6DC(button, 1)) {
            either = 1;
        }
        return either;
    }
    if (D_801C38D4 == 0) {
        return 0;
    }
    if (!func_8016C10C(v)) {
        return 0;
    }
    if (D_801C38B8 == 1) {
        v = D_801C38B4[v];
    }
    if (D_801C38B8 == 0) {
        s32 analog;

        if (D_801C38CC[v]) {
            return 0;
        }
        analog = 0;
        if (func_8016BDC0(v) == 5 || func_8016BDC0(v) == 7) {
            analog = 1;
        }
        if (analog) {
            if (func_8016B9B8(button, v)) {
                D_801C38CC[v] = 1;
                return 1;
            }
        }
    } else if (D_801F3298[v]) {
        s32 k = -1;

        switch (button) {
        case 0x1:
            k = 0;
            break;
        case 0x2:
            k = 1;
            break;
        case 0x4:
            k = 2;
            break;
        case 0x8:
            k = 3;
            break;
        case 0x10:
            k = 4;
            break;
        case 0x20:
            k = 5;
            break;
        case 0x40:
            k = 6;
            break;
        case 0x80:
            k = 7;
            break;
        }
        if (k >= 0) {
            s32 look = 1;
            s32 i;

            for (i = 0; i < 8 && look; i++) {
                if (D_801F3208[v][i] == k) {
                    button = 1 << i;
                    look = 0;
                }
            }
        }
    }
    if (D_801BC218[v].b[0]) {
        return 0;
    }
    if (~(D_801BC218[v].b[2] << 8 | D_801BC218[v].b[3]) & button) {
        if (D_801C38B8 == 0) {
            D_801C38CC[v] = 1;
        }
        return 1;
    }
    return 0;
}
#else
INCLUDE_ASM("asm/main/nonmatchings/engine_anim", func_8016B6DC);
#endif

s32 func_8016B9B8(s32 button, s16 pad) {
    s32 r = 0;
    s32 rx = 128 - func_8016BE78(2, pad);
    s32 ry = 128 - func_8016BE78(3, pad);
    s32 lx = 128 - func_8016BE78(0, pad);
    s32 ly = 128 - func_8016BE78(1, pad);

    switch (button) {
        case 0x8000:
            if (rx > 120) {
                r = 1;
            }
            break;
        case 0x2000:
            if (rx < -120) {
                r = 1;
            }
            break;
        case 0x1000:
            if (ry > 120) {
                r = 1;
            }
            break;
        case 0x4000:
            if (ry < -120) {
                r = 1;
            }
            break;
        case 0x80:
            if (lx > 120) {
                r = 1;
            }
            break;
        case 0x20:
            if (lx < -120) {
                r = 1;
            }
            break;
        case 0x10:
            if (ly > 120) {
                r = 1;
            }
            break;
        case 0x40:
            if (ly < -120) {
                r = 1;
            }
            break;
    }
    return r;
}

void func_8016BB58(void) {
    for (s32 i = 0; i < 2; i++) {
        PadRec *p = &D_801BC218[i];

        for (s32 j = 0; j < 9; j++) {
            p->w[j] = 0;
        }
    }
}

void func_8016BB9C(void) {
    s32 i;

    if (D_801C38B8 == 0) {
        VSync(0);
        for (i = 0; i < 2; i++) {
            if ((u8)func_8016BF3C(i)) {
                if (D_801C38CC[i] != 0) {
                    D_801C38C4[i]++;
                    if (D_801C38C4[i] > D_801C38BC[i]) {
                        D_801C38BC[i] = 8;
                        D_801C38C4[i] = 0;
                    }
                } else {
                    D_801C38BC[i] = 16;
                    D_801C38C4[i] = 0;
                }
            } else {
                D_801C38CC[i] = 0;
                D_801C38BC[i] = 16;
                D_801C38C4[i] = 0;
            }
        }
    }
}

void func_8016BCB4(s32 w, s32 player) {
    s32 i;

    player = D_801C38B4[player];
    i = player * 9;
    {
        s32 *p = D_801BC218[0].w + i;
        *p = w;
    }
}

void func_8016BCEC(s32 w, s32 player) {
    s32 i;

    player = D_801C38B4[player];
    i = player * 9;
    {
        s32 *p = &D_801BC218[0].w[1] + i;
        *p = w;
    }
}

s32 func_8016BD24(s32 i) {
    s32 *p = &D_801BC218[D_801C38B4[i]].w[0];

    return *p;
}

s32 func_8016BD5C(s32 i) {
    s32 *p = &D_801BC218[D_801C38B4[i]].w[1];

    return *p;
}

void func_8016BD94(s32 i, u8 v) {
    D_801C38B4[i] = v;
}

s32 func_8016BDA8(s32 i) {
    return D_801C38B4[i] < 2;
}

/* the type of the controller */
s32 func_8016BDC0(s32 i) {
    PadRec *p;

    if (D_801C38B8 == 1) {
        i = D_801C38B4[i];
    }
    p = &D_801BC218[i];
    return p->b[1] >> 4;
}

void func_8016BE08(s32 on) {
    s32 i;

    if (!(D_801C38B8 = on)) {
        for (i = 0; i < 2; i++) {
            D_801C38CC[i] = 0;
            D_801C38BC[i] = 16;
            D_801C38C4[i] = 0;
        }
    }
}

s32 func_8016BE60(s32 i) {
    return D_801C38B4[i];
}

u8 func_8016BE78(s16 axis, s16 p) {
    PadRec *r;

    if (D_801C38B8 == 1) {
        p = D_801C38B4[p];
    }
    r = &D_801BC218[p];
    switch (axis) {
    case 0:
        return r->b[4];
    case 1:
        return r->b[5];
    case 2:
        return r->b[6];
    case 3:
        return r->b[7];
    }
    return 80;
}

s32 func_8016BF3C(s32 i) {
    PadRec *r;
    s32 k;

    if (func_8016C10C(i) != 0) {
        if (D_801C38B8 == 1) {
            i = D_801C38B4[i];
        }
        r = &D_801BC218[i];
        if (~(r->b[2] << 8 | r->b[3]) & 0xFFFF) {
            return 1;
        }
        if (func_8016BDC0(i) == 5 || func_8016BDC0(i) == 7) {
            for (k = 0; k < 4; k++) {
                if (ABS(128 - *(k + &r->b[4])) > 120) {
                    return 1;
                }
            }
        }
    }
    return 0;
}

void func_8016C064(s32 v) {
    D_801C38D4 = v;
}

void func_8016C070(s32 v, s32 i) {
    D_801F3298[i] = v;
}

s32 *func_8016C088(s32 i) {
    return D_801F3208[i];
}

s32 func_8016C0A4(s32 i, s32 j) {
    return D_801F3208[i][j];
}

void func_8016C0CC(s32 i, s32 j, s32 v) {
    D_801F3208[i][j] = v;
}

s32 func_8016C0F0(s32 i) {
    return D_801F3298[i];
}

/* a controller is connected */
s32 func_8016C10C(s32 i) {
    if (D_801C38B8 == 1) {
        i = D_801C38B4[i];
    }
    return D_801BC218[i].b[0] == 0;
}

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

void func_8016CBE0(RenderFrame *f, Car *car, s32 near_) {
    if (car->obj != 0) {
        D_801C3654 = D_801C3658;
        D_801C38DC = (s16)timerGetFrameTicks();
        func_8016D9A0(func_8017985C());
        if (D_801C3684[3] == 0) {
            D_801C3684[1] = 1;
        }
        *(s32 *)&D_801C366C->litEnd = D_801C3684[1];
        if (car->padE[0] == 0) {
            D_801C3684[1] = 0;
            return;
        }
        D_801C3684[1] = 0;
        *(s32 *)&D_801C366C->litEnd = 0;
        D_801C38D8 = D_801C366C->unk3C;
        SetDrawMode(&D_801C366C->plain, f->draw.dfe, f->draw.dtd, f->draw.tpage, &f->draw.tw);
        setDrawTPage(&D_801C366C->litMode, f->draw.dfe, f->draw.dtd, 0);
        D_801C366C->unk4C = D_801BC2B8;
        D_801C366C->unk88 = 0;
        D_801C366C->unk40 = 70;
        if (near_) {
            ((void (*)(RenderFrame *, LightRec *, s32, MATRIX *, s32 *))func_800F03B8)(f, D_801BD3E8, D_801C38D8, D_801BF968, D_801C0C28);
            renderNearPolys(f, D_801BC2B8, D_801C366C->numNear);
        }
    }
}

void func_8016CD60(Car *cs) {
    typedef struct { u8 pad[0x16]; u16 lights; } AnimSpad;
    s32 n;

    D_801C3684[1] = 1;
    D_801C3684[0] = 1;
    D_801C3654 = D_801C3658;
    func_8016D9A0(func_8017985C());
    ((void (*)(Car *))func_8016EB48)(cs);
    n = ((AnimSpad *)0x1F800000)->lights;
    D_801C3684[0] = 0;
    D_801C3684[1] = 0;
    D_801C38D8 = n;
    ((void (*)(LightRec *, s32, MATRIX *, s32 *))func_80166234)(D_801BD3E8, n, D_801BF968, D_801C0C28);
}

void func_8016CDEC(void) {
    func_801685F8((s32)D_801BC2B8);
    func_8016A390(D_801BC2B8);
    hdpInitKindTable3(D_801C2438);
    D_801C3684[1] = 0;
    D_801C3684[0] = 0;
    D_801C3684[3] = 0;
    D_801C3668 = 0;
    D_801C38E0 = csAlloc();
    animClearList();
}

void *func_8016CE50(void) {
    return D_801BC2B8;
}

void *func_8016CE5C(void) {
    return D_801BF968;
}

void func_8016CE68(s32 v) {
    D_801C3654 = D_801C3658 = v;
}

void func_8016CE78(s32 v) {
    D_801C3684[2] = v;
}

u8 func_8016CE84(void) {
    return D_801C3684[2];
}

void func_8016CE90(void) {
    D_801C3684[3] = 1;
}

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

void func_8016D08C(void) {
    D_801C3674 = 0;
}

void func_8016D098(void) {
    D_801C3674 = 1;
}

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

/* put a step list at step n */
void func_8016D6BC(AnimSteps *s, u32 n) {
    s32 ok = 0;

    if (s && n < s->hdr.f.count) {
        u32 k = s->hdr.word;

        k &= 0xF;
        ok = k == 9;
    }
    if (ok) {
        s32 hit;

        s->cur = n;
        hit = 0;
        if (s->child) {
            hit = s->cur == s->trigger;
        }
        if (hit) {
            animControl(s->child, s->child_frame);
        }
    }
}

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

void func_8016D9A0(s32 a) {
    u32 **q;

    q = (u32 **)D_801C366C;
    *q = D_801BC2B8;
    D_801C366C->stack = D_801C1EE8;
    D_801C366C->unkC = D_801F3518;
    D_801C366C->scene = D_801C3654;
    D_801C366C->mats = D_801BF968;
    D_801C366C->colors = D_801C0C28;
    D_801C366C->lit = D_801BD3E8;
    D_801C366C->flags = *(s32 *)D_801C3684;
    D_801C366C->litEnd = &D_801BD3E8[239];
    D_801C366C->kinds = D_801C2438;
    D_801C366C->root = D_801C38E0;
    D_801C366C->glowEnd = &D_801BE6A8[239];
    D_801C366C->glow = D_801BE6A8;
    D_801C366C->saved = (s32 *)D_801F3568;
    D_801C366C->view = func_801793C0(a);
    D_801C366C->car[1] = func_8016415C();
}

void func_8016DA7C(RenderFrame *f, s32 v) {
    RenderSpad *spad = (RenderSpad *)0x1F800000;

    func_8016D9A0(v);
    func_8016DC60();
    D_801C38D8 = spad->numLit;
    D_801C3678 = spad->numGlow;
    setDrawTPage(&D_801C366C->glowMode, f->draw.dfe, f->draw.dtd, 0);
    D_801C366C->litEnd = D_801F3568;
    D_801C366C->unk88 = 0;
    if (spad->numGlow != 0) {
        ((void (*)(RenderFrame *, LightRec *, s32, MATRIX *, s32 *))func_800F1684)(f, D_801BE6A8, spad->numGlow, D_801BF968, D_801C0C28);
    }
    SetDrawMode(&D_801C366C->plain, f->draw.dfe, f->draw.dtd, f->draw.tpage, &f->draw.tw);
    setDrawTPage(&D_801C366C->litMode, f->draw.dfe, f->draw.dtd, 0);
    D_801C366C->unk4C = D_801BC2B8;
    ((void (*)(RenderFrame *, LightRec *, s32, MATRIX *, s32 *))func_800F03B8)(f, D_801BD3E8, D_801C38D8, D_801BF968, D_801C0C28);
    renderNearPolys(f, D_801BC2B8, D_801C366C->numNear);
    animUpdateAll();
}

void func_8016DBFC(s32 v) {
    D_801C3668 = v;
}

} /* extern "C" */
