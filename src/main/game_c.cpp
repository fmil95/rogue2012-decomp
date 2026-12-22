#include "main.h"

extern "C" {

/* this file's own variables: defined here, so reached through $gp */
s32 D_801C35D8;
s32 D_801C35C0;
s32 D_801C3854;
s32 D_801C3858;
s16 D_801C385C;
s16 D_801C385E;

u8 func_8013B69C(void) {
    return D_801B3966;
}

void func_8013B6AC(void) {
    func_801F57BC(D_801B2F1C, 2);
}

/* TM2's gameGetLevel calls sessionGetLevel(&sessionSettings) here; Rogue Trip calls into the overlay */
s32 func_8013B6D4(void) {
    return func_801F5794(D_801B2F1C);
}

/* an ASCII digit or letter as Shift-JIS */
s32 func_8013B6F8(u8 c) {
    s32 k;

    if (c >= '0' && c <= '9') {
        k = 0;
    } else if (c >= 'A' && c <= 'Z') {
        k = 1;
    } else if (c >= 'a' && c <= 'z') {
        k = 2;
    } else {
        return 0x8140;
    }
    return (u16)(D_801B3A44[k][0] + c - D_801B3A44[k][1]);
}

/* Shift-JIS (as stored) to an ASCII digit or letter */
s32 func_8013B770(u16 raw) {
    u16 c = ((raw & 0xFF00) >> 8) | ((raw & 0xFF) << 8);
    s32 k;

    if (c >= 0x824F && c <= 0x8258) {
        k = 0;
    } else if (c >= 0x8260 && c <= 0x8279) {
        k = 1;
    } else if (c >= 0x8281 && c <= 0x829A) {
        k = 2;
    } else {
        return ' ';
    }
    return (u8)(D_801B3A44[k][1] + (c - D_801B3A44[k][0]));
}

void func_8013B7F8(u8 *dst, u8 *src) {
    u8 *p;
    u16 c;

    if (dst && src) {
        p = dst;
        while (*src) {
            if (p >= dst + 64) {
                return;
            }
            c = func_8013B6F8(*src++);
            *p++ = c >> 8;
            *p++ = c;
        }
        if (p < dst + 64) {
            *p++ = 0;
            *p = 0;
        }
    }
}

void func_8013B8AC(u8 *dst, u16 *src) {
    if (src && dst) {
        u16 *end = src + 32;

        while (*src && src != end) {
            *dst++ = func_8013B770(*src++);
        }
        *dst = 0;
    }
}

static inline void cycleInit(Cycle *c, s32 max) {
    c->cur = 1;
    c->max = max;
}

void func_8013B928(SoundBank *b) {
    s32 i;

    SsSetMVol(95, 95);
    func_8017D4E8(b);
    b->unk4 = 0x80010000;
    for (i = 0; i < 31; i++) {
        b->unk8[i] = 0;
    }
    b->unk84 = 0;
    b->unk88 = 0;
    func_8013CEA0(&b->unk8C[0], 0x24);
    func_8013CEA0(&b->unk8C[1], 0x12);
    func_8013CEA0(&b->unk8C[2], 0x13);
    func_8013CEA0(&b->unk8C[3], 0x14);
    func_8013CEA0(&b->unk8C[4], 0x16);
    func_8013CEA0(&b->unk8C[5], 0x17);
    func_8013CEA0(&b->unk8C[6], 0x1C);
    func_8013CEA0(&b->unk8C[7], 0x26);
    func_8013CEA0(&b->unk8C[8], 0x38);
    func_8013CEA0(&b->unk8C[9], 0x3A);
    func_8013CEA0(&b->unk8C[10], 0x3B);
    func_8013CEA0(&b->unk8C[11], 0x41);
    func_8013CEA0(&b->unk8C[12], 0x46);
    func_8013CEA0(&b->unk8C[13], 0x4E);
    b->unk268[0] = 0;
    b->unk268[1] = 0;
    b->unk268[2] = 0;
    b->unk268[3] = 0;
    b->unk280[0] = 0;
    b->unk280[1] = 0;
    b->unk214 = -1;
    cycleInit(&b->unk218[0], D_801B3A94[9].unk8);
    cycleInit(&b->unk218[1], D_801B3A94[10].unk8);
    cycleInit(&b->unk218[2], D_801B3A94[11].unk8);
    b->unk230[0] = -1;
    b->unk230[1] = -1;
    b->unk230[2] = -1;
    cycleInit(&b->unk23C[0], D_801B3A94[14].unk8);
    cycleInit(&b->unk23C[1], D_801B3A94[15].unk8);
    cycleInit(&b->unk23C[2], D_801B3A94[16].unk8);
    b->unk264 = -1;
    cycleInit(&b->unk288[0], D_801B3A94[24].unk8);
    cycleInit(&b->unk288[4], D_801B3A94[33].unk8);
    cycleInit(&b->unk288[1], D_801B3A94[35].unk8);
    cycleInit(&b->unk288[2], D_801B3A94[42].unk8);
    cycleInit(&b->unk288[3], D_801B3A94[57].unk8);
    b->unk254 = 10;
    b->unk258 = 0;
    b->unk25C = 0;
    b->unk260 = 127;
    b->unk278[0] = 0;
    b->unk278[1] = 0;
    b->unk2B0[0] = 0;
    b->unk2B0[1] = 0;
    b->unk2B0[2] = 0;
}

INCLUDE_ASM("asm/main/nonmatchings/game_c", func_8013BB4C);

INCLUDE_ASM("asm/main/nonmatchings/game_c", func_8013BDCC);

void func_8013BEA8(s32 unused) {
    if (D_801C31CC.id != -1) {
        func_8017DB4C();
    }
}

INCLUDE_ASM("asm/main/nonmatchings/game_c", func_8013BED8);

INCLUDE_ASM("asm/main/nonmatchings/game_c", func_8013C120);

void func_8013C530(VoiceSet *p, s32 i) {
    p->unk8[i] = 0;
    func_801718EC(D_801C34E8, i);
}

static inline Car *StatsCar(Stats *s, s32 i) {
    s32 *p = &s->vals[i];

    return (Car *)p[0xE4];
}

/* the distance to the nearer view */
s32 func_8013C568(s32 unused, Vec3 *pos) {
    s32 best;

    if (func_80133040()) {
        s32 d;

        best = func_801250C8(&StatsCar(&D_801C34EC->unk6220, 0)->pos, pos);
        d = func_801250C8(&StatsCar(&D_801C34EC->unk6220, 1)->pos, pos);
        if (d < best) {
            best = d;
        }
    } else {
        best = func_801250C8(&StatsCar(&D_801C34EC->unk6220, 0)->pos, pos);
    }
    return best;
}

INCLUDE_ASM("asm/main/nonmatchings/game_c", func_8013C61C);

void func_8013C824(s32 *bank, s32 id, Vec3 *pos, s32 d) {
    s32 n = -1;

    switch (id) {
    case 0:
        n = 2;
        break;
    case 1:
        n = 1;
        break;
    case 3:
        n = 5;
        break;
    case 4:
        n = 3;
        break;
    case 2:
    case 5:
        n = 0;
        break;
    case 7:
        n = 4;
        break;
    case 10:
        n = 6;
        break;
    case 13:
        n = 7;
        break;
    case 15:
        n = 9;
        break;
    case 19:
        n = 10;
        break;
    case 14:
        n = 8;
        break;
    case 22:
        n = 11;
        break;
    case 23:
        n = 12;
        break;
    }
    if (n == 3) {
        func_8013CEBC((SfxDue *)&((SoundBank *)bank)->unk8C[4], pos, (u16)(d + 1));
    } else if (n != -1) {
        func_8013CEBC((SfxDue *)&((SoundBank *)bank)->unk8C[n + 1], pos, (u16)d);
    }
}

s32 func_8013C918(void *b, s32 kind) {
    s32 r = -1;

    switch (kind) {
    case 1:
    case 2:
    case 4:
    case 6:
    case 7:
    case 14:
        r = 15;
        break;
    case 0:
    case 15:
    case 22:
    case 23:
    case 24:
        r = 14;
        break;
    }
    return r;
}

INCLUDE_ASM("asm/main/nonmatchings/game_c", func_8013C958);

INCLUDE_ASM("asm/main/nonmatchings/game_c", func_8013C98C);

void func_8013C9C0(U298 *p, s32 id, Vec3 *pos, s32 vol) {
    if (((U214 *)p)->unk214 <= 0) {
        ((U214 *)p)->unk214 = (rand() & 3) + 1;
        D_801C31CC.id = id;
        D_801C31CC.idx = cycleNext(&((U214 *)p)->unk1D0[id]);
        if (pos == 0) {
            D_801C31CC.unk4 |= 1;
        } else {
            soundSetPos(pos);
        }
        if (vol != -1) {
            D_801C31CC.unk18 = vol;
        }
        D_801C31CC.unk4 |= 8;
        func_8013BDCC((s32)p, 0, 0);
    }
}

static inline void bankStop(SoundBank *b, s32 id) {
    D_801C31CC.id = id;
    func_8013BEA8((s32)b);
}

void func_8013CAE0(SoundBank *b, s32 id, Vec3 *pos) {
    if (id == 17) {
        if (func_8017D580(24) > 0) {
            bankStop(b, 24);
        }
        if (func_8017D580(14) > 0) {
            bankStop(b, 14);
        }
        if (func_8017D580(15) > 0) {
            bankStop(b, 15);
        }
        if (func_8017D580(16) > 0) {
            bankStop(b, 16);
        }
        if (func_8017D580(5) > 0) {
            bankStop(b, 5);
        }
        D_801C31CC.id = id;
        D_801C31CC.idx = id;
        if (pos == 0) {
            D_801C31CC.unk4 |= 1;
        } else {
            soundSetPos(pos);
        }
        D_801C31CC.unk4 |= 8;
        func_8013BDCC((s32 *)b, 0, 0);
    } else if (b->unk230[id - 14] <= 0) {
        if (id == 14) {
            b->unk230[id - 14] = (rand() & 3) + 4;
        } else if (id == 15) {
            b->unk230[id - 14] = (rand() & 7) + 4;
        } else {
            b->unk230[id - 14] = (rand() & 15) + 4;
        }
        D_801C31CC.id = id;
        D_801C31CC.idx = cycleNext(&b->unk23C[id - 14]);
        if (pos == 0) {
            D_801C31CC.unk4 |= 1;
        } else {
            soundSetPos(pos);
        }
        D_801C31CC.unk4 |= 12;
        func_8013BDCC((s32 *)b, 0, 0);
    }
}

void func_8013CD5C(U25C *p, s32 v, Vec3 *pos, s32 d) {
    s32 id = 37;

    D_801C31CC.id = id;
    D_801C31CC.idx = id;
    D_801C3100.vx = pos->vx;
    D_801C3100.vy = pos->vy;
    D_801C3100.vz = pos->vz;
    D_801C31CC.pos = &D_801C3100;
    D_801C31CC.unk18 = v;
    p->unk260 = v;
    p->unk254 = d;
    p->unk25C = 1;
    p->unk258 = 0;
    func_8013BDCC((s32)p, 0, 0);
}

/* the next number from 1 to max */
void func_8013CDD4(U298 *p, Vec3 *pos) {
    if (p->unk264 <= 0) {
        s32 id = 42;

        D_801C31CC.id = id;
        D_801C31CC.idx = cycleNext(&p->unk298);
        D_801C3100.vx = pos->vx;
        D_801C3100.vy = pos->vy;
        D_801C3100.vz = pos->vz;
        D_801C31CC.pos = &D_801C3100;
        D_801C31CC.unk4 |= 12;
        func_8013BDCC(p->bank, 0, 0);
        p->unk264 = (rand() & 15) + 6;
    }
}

void func_8013CEA0(U18 *p, s32 v) {
    p->unk0 = v;
    p->unk10 = -1;
    p->unk14 = 0;
    p->unk18 = 0;
}

INCLUDE_ASM("asm/main/nonmatchings/game_c", func_8013CEBC);

void func_8013CF68(SfxDue *s) {
    if (s->unk14 != 0) {
        D_801C31CC.id = s->id;
        D_801C31CC.idx = s->id;
        soundSetPos(&s->pos);
        if (s->flags & 1) {
            D_801C31CC.unk4 |= 1;
        }
        if (s->flags & 2) {
            D_801C31CC.unk4 |= 2;
        }
        if (s->flags & 8) {
            D_801C31CC.unk4 |= 8;
        }
        func_8013BDCC(D_801C34F4, 0, 0);
    } else {
        D_801C31CC.id = s->id;
        D_801C31CC.idx = s->id;
        func_8013BEA8(D_801C34F4);
    }
    s->unk10 = -1;
    s->unk14 = 0;
    s->flags = 0;
}

void func_8013D090(void) {
    SVECTOR up;
    s32 i;

    func_8016B4CC(D_801E24E0, 200, &D_801C3854);
    func_8016B4CC(D_801E2E40, 200, &D_801C3858);
    up.vx = 0;
    up.vy = 0;
    up.vz = -0x1000;
    for (i = 0; i < 200; i++) {
        D_801E37A0[i] = 0;
        func_8016B504(D_801E2E40, i, &D_801C3858);
    }
}

INCLUDE_ASM("asm/main/nonmatchings/game_c", func_8013D134);

void func_8013D7BC(Player *p, s32 i) {
    VECTOR half, side;
    s32 done = 0;
    s32 on, k, n;
    s32 most;
    Wheel *w = &p->wheels[i];

    on = p->unk829 != 0 && func_8013DB18(p, (U4C *)w) != 0;
    if (on) {
        if (p->unk738->rot.vz != p->unk1F8) {
            mathMulTransVec(&p->unk738->mat, (VECTOR *)&w->unk24, (VECTOR *)&w->pos);
            func_80124FC8(&p->unk738->pos, &w->pos, &w->pos);
        }
        if (w->unk48 >= 0) {
            done = func_8013DD50(p, w);
        }
        if (done == 0) {
            k = D_801C3858;
            if (k == -1) {
                n = 0;
                most = n;
                for (k = D_801C3854; k != -1; k = D_801E24E0[k].unk8) {
                    if (D_801E37A0[k] > most) {
                        most = D_801E37A0[k];
                        n = k;
                    }
                }
                k = n;
            } else {
                func_8016B574(D_801E2E40, k, &D_801C3858);
                func_8016B504(D_801E24E0, k, &D_801C3854);
            }
            if (p->unk208.vy == 0) {
                func_8013DBB4(p, (U4E *)w, k);
            } else {
                half.vx = p->unk170 >> 1;
                half.vy = 0;
                half.vz = 0;
                mathMulTransVec(&p->unk1A4, &half, &side);
                D_801E3EB0[k] = 0;
                if (p->unk208.vy > 0) {
                    func_80125050((Vec3 *)&side, &w->pos, &D_801DFF60[k][0]);
                    func_80124FC8((Vec3 *)&side, &w->pos, &D_801DFF60[k][1]);
                    func_80124FC8((Vec3 *)&side, &w->unkC, &D_801DFF60[k][3]);
                    func_80125050((Vec3 *)&side, &w->unkC, &D_801DFF60[k][2]);
                    D_801E3DE0[k] = 1;
                } else {
                    func_80125050((Vec3 *)&side, &w->pos, &D_801DFF60[k][3]);
                    func_80124FC8((Vec3 *)&side, &w->pos, &D_801DFF60[k][2]);
                    func_80124FC8((Vec3 *)&side, &w->unkC, &D_801DFF60[k][1]);
                    func_80125050((Vec3 *)&side, &w->unkC, &D_801DFF60[k][0]);
                    D_801E3DE0[k] = 0;
                }
                D_801E3930[k] = p->unk738->rot.vz;
            }
            w->unk48 = k;
            D_801E3C50[k] = w->unk4A;
            D_801E37A0[k] = 0;
            D_801E3AC0[k] = 0;
        }
    }
}

s32 func_8013DB18(Player *p, U4C *q) {
    s32 r = 1;

    if (q->unk4C) {
        r = 0;
    } else {
        switch (q->unk4A) {
        case 2:
        case 7:
        case 8:
        case 9:
            r = 0;
            break;
        }
    }
    if (D_801C34EC->unk12688 == 7) {
        s32 in = 0;

        if (p->unk1E4.vy > 0xA00) {
            in = p->unk1E4.vz < 400;
        }
        if (in) {
            r = 0;
        }
    }
    return r;
}

/* the ribbon i gets the segment from p to at */
void func_8013DBB4(Player *p, U4E *at, s32 i) {
    Vec3 v;
    VECTOR w;
    s32 flip;

    D_801E3930[i] = p->unk70E;
    D_801E3EB0[i] = 1;
    if (at->unk4E == 0) {
        at->unk4F = p->unk70E > 0;
        flip = at->unk4F;
    } else {
        flip = at->unk4F == 0;
    }
    v.vx = 0;
    v.vy = 8;
    v.vz = 0;
    mathMulTransVec(&p->unk3C->mat, (VECTOR *)&v, &w);
    if (flip) {
        func_80125050((Vec3 *)&w, &at->unk0, &D_801DFF60[i][0]);
        func_80124FC8((Vec3 *)&w, &at->unk0, &D_801DFF60[i][1]);
        func_80124FC8((Vec3 *)&w, &at->unkC, &D_801DFF60[i][3]);
        func_80125050((Vec3 *)&w, &at->unkC, &D_801DFF60[i][2]);
    } else {
        func_80125050((Vec3 *)&w, &at->unk0, &D_801DFF60[i][3]);
        func_80124FC8((Vec3 *)&w, &at->unk0, &D_801DFF60[i][2]);
        func_80124FC8((Vec3 *)&w, &at->unkC, &D_801DFF60[i][1]);
        func_80125050((Vec3 *)&w, &at->unkC, &D_801DFF60[i][0]);
    }
}

INCLUDE_ASM("asm/main/nonmatchings/game_c", func_8013DD50);

void func_8013E2D0(void *ot) {
    void *spad = (void *)0x1F800000;
    s16 last;
    s32 i, j, c;

    func_800F0318(spad, 3);
    func_800F0220(spad, 1);
    func_800F01E8((struct Prim *)spad, 0, -2);
    last = -1;
    i = D_801C3854;
    while (1) {
        if (i == -1) {
            break;
        }
        D_801E37A0[i] += timerGetFrameTicks();
        if (D_801E37A0[i] > 480) {
            func_8016B574(D_801E24E0, i, &D_801C3854);
            func_8016B504(D_801E2E40, i, &D_801C3858);
        } else {
            if (D_801E3C50[i] != last) {
                last = D_801E3C50[i];
                switch (last) {
                case 0:
                case 2:
                case 4:
                case 6:
                case 7:
                case 8:
                case 9:
                default:
                    c = 0xF0F0F;
                    break;
                case 1:
                    switch (D_801C34EC->unk12688) {
                    case 1:
                    default:
                        c = 0x11142A;
                        break;
                    case 6:
                    case 7:
                        c = 0xF0F40;
                        break;
                    case 2:
                        c = 0x152850;
                        break;
                    }
                    break;
                case 3:
                    c = 0x527C94;
                    break;
                case 5:
                    c = 0x527C94;
                    if (D_801C34EC->unk12688 == 10) {
                        c = 0x264064;
                    }
                    break;
                case 10:
                    c = 0xAAAACC;
                    break;
                case 11:
                    c = 0x234D4F;
                    break;
                case 12:
                    c = 0x505050;
                    break;
                }
                func_800F012C(spad, c);
            }
            for (j = 0; j < 4; j++) {
                func_800F0154(spad, j, &D_801DFF60[i][j]);
            }
            func_8016679C(ot, spad);
        }
        i = D_801E24E0[i].unk8;
    }
}

void func_8013E560(void) {
    s32 i;

    D_801C385E = 0;
    D_801C385C = 0;
    for (i = 0; i < 16; i++) {
        D_801E3F78[i].unk24 = 3;
        D_801E3F78[i].cs = 0;
    }
}

void func_8013E598(Obj *o) {
    if (OBJ_TYPE(o) < 0x488) {
        D_801E3F78[OBJ_TYPE(o) - 0x474].obj = o;
        D_801C385C++;
    } else if (D_801C385E < 7) {
        D_801E3F78[D_801C385E++ + 9].obj = o;
    }
}

void func_8013E62C(void) {
    s32 i;

    for (i = 0; i < 16; i++) {
        if (i < 7) {
            D_801E3F78[i].cs = dbInitCsForAModel(0);
            if (D_801E3F78[i].cs) {
                D_801E3F78[i].cs->unkD = 0;
                D_801E3F78[i].cs->unkC = 0;
            }
        } else {
            D_801E3F78[i].cs = D_801E3F78[i - 7].cs;
        }
    }
}

void func_8013E6C8(Rec28 *r) {
    switch (r->unk24) {
    case 0:
        break;
    case 1:
        func_8011B994((Particle *)r->unk8);
        break;
    case 2:
        func_80112368((Player *)r->unk8);
        break;
    }
    if (r->cs) {
        func_8011BC6C(&r->cs->pos, 0, 10, 0x48, 0, 0);
        r->cs->unkC = 0;
        r->cs->obj = 0;
    }
    r->unk24 = 3;
}

INCLUDE_ASM("asm/main/nonmatchings/game_c", func_8013E77C);

INCLUDE_ASM("asm/main/nonmatchings/game_c", func_8013ED18);

INCLUDE_ASM("asm/main/nonmatchings/game_c", func_8013EEFC);

void func_8013EF98(s32 a, Obj *o, s32 b) {
    s32 n = o->hdr.f.unk2;

    if (n != 0) {
        n--;
    }
    if (OBJ_KIND(o) == 5) {
        D_801E4438[a][n][b] = o->unk20;
    } else if (OBJ_KIND(o) == 4) {
        D_801E4438[a][n][b] = o->unkC;
    } else {
        n = 0;
    }
    D_801E41F8[a][n][b] = o;
}

INCLUDE_ASM("asm/main/nonmatchings/game_c", func_8013F050);

void func_8013F4DC(Player *p) {
    MATRIX m;
    VECTOR at;
    VECTOR out;
    SVECTOR rot;
    s32 i, on, v, least;
    Wheel *w;

    rot.vx = p->unk6F0 + p->unk704;
    rot.vy = p->unk6F2 + p->unk706;
    rot.vz = 0;
    RotMatrixYXZ(&rot, &m);
    for (i = 0; i < 4; i++) {
        w = &p->wheels[i];
        if (w->unk4C != 0) {
            if (w->unk34 > 60) {
                w->unk46 = 0;
                w->unk44 = p->unk6B8;
            } else {
                on = p->unk81 != 0 || w->unk34 > 20;
                if (on) {
                    w->unk46 = func_80176CBC(w->unk46, 0, 5);
                    w->unk44 = func_80176CBC(w->unk44, p->unk6B8, 9);
                }
            }
        } else {
            at.vx = w->unk24.vx;
            at.vy = w->unk24.vy;
            at.vz = w->unk24.vz;
            mathMulTransVec(&m, &at, &out);
            w->unk44 = (w->unk24.vz - out.vz) << 4;
            v = (w->pos.vz - w->unk30) / p->unk7D4 >> 1;
            if (w->unk42 < v) {
                w->unk42 = MIN(v, p->unk6B4);
                w->unk40 = -w->unk42;
                w->unk4D = 1;
            }
            if (w->unk42 != 0) {
                least = 64;
                v = ABS(w->unk42) >> 1;
                if (v >= least) {
                    least = v;
                }
                v = least;
                if (w->unk4D != 0) {
                    w->unk46 += v;
                    if (w->unk46 + w->unk44 > w->unk42) {
                        w->unk46 = w->unk42 - w->unk44;
                        w->unk4D = 0;
                    }
                } else {
                    w->unk46 >>= 1;
                    w->unk42 = w->unk46;
                }
            }
            w->unk44 += w->unk46;
            if (w->unk44 > p->unk6B4) {
                w->unk44 = p->unk6B4;
            } else if (w->unk44 < p->unk6B8) {
                w->unk44 = p->unk6B8;
            }
        }
    }
}

INCLUDE_ASM("asm/main/nonmatchings/game_c", func_8013F810);

void func_8013FD30(Player *p, s32 a, s32 b, s32 c) {
    s32 on, amp, mask, k;

    if (p->unk6F8 <= 0) {
        p->unk6C8 = a;
        p->unk6D0 = b;
    }
    on = p->unk6CC >= a && p->unk6FA > 0;
    if (!on) {
        p->unk6CC = a;
        p->unk6F8 = c;
        p->unk6FA = c;
        p->unk6FC = 0;
        switch (a) {
        case 5:
            amp = 113;
            mask = 31;
            k = 0;
            break;
        case 4:
            amp = 68;
            mask = 31;
            k = 0;
            break;
        case 3:
            amp = 45;
            mask = 15;
            k = 1;
            break;
        case 2:
            amp = 22;
            mask = 7;
            k = 3;
            break;
        case 1:
        default:
            amp = 5;
            mask = 1;
            k = 5;
            break;
        }
        p->unk6FA = (rand() & k) + 1;
        if (b == 0 || b == 2) {
            if (rand() & 1) {
                amp = -amp;
            }
            p->unk6E0 = amp;
        } else {
            p->unk6E0 = 0;
        }
        if (b == 1 || b == 2) {
            if (rand() & 1) {
                amp = -amp;
            }
            p->unk6E2 = amp;
        } else {
            p->unk6E2 = 0;
        }
        p->unk700 = 342;
        p->unk702 = 342;
        if (p->unk6E0 > 0) {
            p->unk6E8 = p->unk6E0 - (rand() & mask);
        } else if (p->unk6E0 < 0) {
            p->unk6E8 = p->unk6E0 + (rand() & mask);
        }
        if (p->unk6E2 > 0) {
            p->unk6EA = p->unk6E2 - (rand() & mask);
        } else if (p->unk6E2 < 0) {
            p->unk6EA = p->unk6E2 + (rand() & mask);
        }
    }
}

void func_8013FF74(void) {
    s32 i;
    UnkB4 *p = D_801B454C;

    for (i = 0; i < 5; i++, p++) {
        p->unkAC = 0;
        p->unk0 = 0;
        p->unk8 = 0;
        p->unk4 = 0;
        p->unkC = 0;
        p->unk1C = p->unk1E = p->unk20 = 0;
        p->unkAE = 0;
        p->unkB3 = 8;
    }
}

UnkB4 *func_8013FFD0(void) {
    s32 i;

    for (i = 0; i < 5; i++) {
        if (D_801B454C[i].unkAC <= 0) {
            return &D_801B454C[i];
        }
    }
    return 0;
}

UnkB4 *func_80140008(s32 i) {
    return &D_801B454C[i];
}

INCLUDE_ASM("asm/main/nonmatchings/game_c", func_8014002C);

INCLUDE_ASM("asm/main/nonmatchings/game_c", func_80140444);

void func_80140500(UnkB4 *p) {
    s32 n;

    p->unkB2 = 32 - Lzc(rand() & 0xFF);
    n = 8;
    if (p->unkAF == 0x11) {
        n = 24;
    }
    p->unkB3 = n;
    func_80140444(p);
    func_8014002C(p);
}

void func_80140564(void) {
    UnkB4 *p = D_801B454C;
    s32 i, on, n;

    D_801C35C0 = 0;
    for (i = 5; i != 0; i--, p++) {
        func_80140444(p);
        on = p->unkAF != 0 && p->unkAC > 0;
        if (on) {
            D_801C35C0++;
            switch (p->unkAE) {
            case 1:
                p->unkB2 = 0;
                p->unkAE = 2;
                func_8014002C(p);
                p->unkB3 = 0x48;
                break;
            case 2:
                p->unkAE = 3;
                p->unkB3 = 0x30;
                break;
            case 3:
                p->unkAE = 0;
                p->unkB3 = 0x18;
                break;
            case 0:
                on = p->unkAF == 17 && (rand() & 15) == 0;
                if (on) {
                    p->unkAE = 4;
                } else {
                    p->unkB2 = rand() & 7;
                }
                p->unkB1--;
                if (p->unkB1 == 0) {
                    func_8014002C(p);
                }
                n = 8;
                if (p->unkAF == 17) {
                    n = 0x18;
                }
                p->unkB3 = n;
                break;
            case 4:
                p->unkAE = 5;
                break;
            case 5:
                p->unkAE = 0;
                break;
            }
        }
    }
}

INCLUDE_ASM("asm/main/nonmatchings/game_c", func_80140720);

void func_80140A84(Camera *p) {
    p->unk320 = 0;
    p->unk324 = 0;
    p->unk330 = 0;
    p->unk350[0] = 40;
    p->unk350[1] = 40;
    p->unk350[2] = 40;
    p->unk350[3] = 60;
    p->unk370[0] = 20;
    p->unk370[1] = 20;
    p->unk370[2] = 20;
    p->unk370[3] = 8;
    p->unk360[0] = 32;
    p->unk360[1] = 32;
    p->unk360[2] = 32;
    p->unk360[3] = 24;
}

void func_80140AE0(U320 *p, Obj *o) {
    p->unk320 = dbInitCsForAModel(o);
    p->unk320->light = func_8016F210(2);
    p->unk3C = D_801C34EC->unk1240C[rand() & D_801C34EC->unk12728];
    if (p->unk3C != 0) {
        p->unk30 = &p->unk3C->pos;
    }
    func_8012A0B8(D_801C34F0, 25, p != 0 ? p->unk74 : 0, &p->unk320->pos);
}

void func_80140BA4(Player *p, Obj *o) {
    p->unk328 = o;
    p->unk328->state = 0;
}

INCLUDE_ASM("asm/main/nonmatchings/game_c", func_80140BBC);

INCLUDE_ASM("asm/main/nonmatchings/game_c", func_80140D70);

INCLUDE_ASM("asm/main/nonmatchings/game_c", func_80141270);

static inline s32 playerGone(Player *p) { return p->unk10C <= 0 || p->unkA0 != 0; }

static inline s32 playerDown(Player *p) {
    return p->unk1A2 != 0 || p->unk8B != 0;
}

static inline s32 cameraLost(Camera *c) {
    if (c->unk330 == 0) {
        return 0;
    }
    if (playerGone(c->unk330)) {
        return 1;
    }
    return !playerDown(c->unk330);
}

void func_8014245C(Camera *c) {
    if (cameraLost(c)) {
        c->unk334 = 5;
        c->unk58 = func_800FF20C(c->unk40, &c->unk320->pos);
        c->unk5C = pathPt(c->unk58, c->unk40)->link[0];
        c->unk5A = c->unk5C;
        func_800FECB4(c->unk40, &c->unk320->pos, c->unk5C, (PathStep *)c->unk8);
        func_800FF164(c->unk40, c->unk58, c->unk5C, (PathDir *)c->unk8);
        c->unk66 = 0;
        c->unk278 = 0;
        c->unk27C = 30;
        c->unk284 = 30;
        func_80118484(c);
        c->unk338 = 0;
        c->unk33C = 0;
        func_8010B62C(&D_801C34EC->unk6220, 37, 1);
    }
}

void func_801425C8(Camera *c) {
    c->unk334 = 3;
    c->unk5A = c->unk58;
    c->unk58 = func_800FF20C(c->unk40, &c->unk320->pos);
    func_800FECB4(c->unk40, &c->unk320->pos, c->unk58, (PathStep *)c->unk8);
    c->unk27C = func_801426A0(c);
    c->unk284 = c->unk27C;
    func_80118484(c);
    c->unk33C = rand() % 1200 + 600;
    c->unk338 = c->unk33C;
}

s32 func_801426A0(Camera *p) {
    return p->unk350[func_8013B690(p)];
}

s32 func_801426D0(Camera *p) {
    return p->unk360[func_8013B690(p)];
}

s32 func_80142700(Camera *p) {
    return p->unk370[func_8013B690(p)];
}

void func_80142730(Player *p, s32 on) {
    if (p->unk32C) {
        p->unk32C->state = on & 1;
    }
}

s32 func_80142754(Camera *c) {
    s32 best = 0x7FFFFFFF;
    s32 ang = 0;
    s32 i, d, a, e;
    Vec3 v;

    i = D_801C34EC->unk12728 + D_801C34EC->unk12750;
    while (--i != -1) {
        Player *p = func_801244FC(D_801C34EC, i);

        if (p->unk8C == 0) {
            VECTOR *rot = (VECTOR *)&p->unk1F0;

            func_80125050(&p->unk1E4, &c->unk320->pos, &v);
            d = func_801250C8(&v, 0);
            if (d < 2400 && d < best) {
                a = ratan2(v.vx, v.vy);
                e = a - rot->vz;
                mathBoundAngle(&e);
                if (__builtin_abs(e) < 1137) {
                    best = d;
                    ang = a;
                }
            }
        }
    }
    ang += 2048;
    mathBoundAngle(&ang);
    return ang;
}

void func_801428A8(U428E4 *p) {
    p->unk4 = 0;
    func_801254DC(&p->pos, 0, 0, 0);
    p->unk14 = 0;
}

void func_801428E4(U428E4 *p, Vec3 *v) {
    p->unk4 = 1;
    p->pos.vx = v->vx;
    p->pos.vy = v->vy;
    p->pos.vz = v->vz;
}

void func_80142918(UDEC *a) {
    Player *p = (Player *)a;
    s32 a0 = p->unk19E & 0xFF;
    s32 a1 = p->unk1A3 & 0xFF;
    s32 a2 = p->unk196 & 0xFF;
    s32 a3 = p->unk197 & 0xFF;
    s32 a4 = p->unk198 & 0xFF;
    s32 i;

    memset((u8 *)p + 0xBC, 0, 0xE8);
    p->unk19E = a0;
    p->unk1A3 = a1;
    p->unk196 = a2;
    p->unk197 = a3;
    p->unk198 = a4;
    memset((u8 *)p + 0x7C, 0, 0x2B);
    p->unk1A2 = 0;
    func_80147934(p);
    p->unk19C = 1;
    p->unk19E = 1;
    p->unk34 = 0;
    p->unk7E0 = 0;
    p->unk7E4 = 0;
    p->unk7E8 = 0;
    p->unk7EC = 0;
    p->unk7F0 = 0;
    p->unk7F4 = 0;
    p->unk7F8 = 0;
    p->unk804 = 0;
    p->unk784 = (rand() & 0xFF) + 1800;
    p->unk10C = 0;
    func_80142AF8(p);
    func_80147D10(p);
    func_8010B7C8(p);
    p->unk500 = 0;
    p->unk508 = 1200;
    p->unk10C = p->unk110;
    p->unk162 = p->unk160;
    p->unk537 = 0;
    p->unk504 = 0;
    p->unk208.vx = 0;
    p->unk208.vy = 0;
    p->unk208.vz = 0;
    p->unk214.vx = 0;
    p->unk214.vy = 0;
    p->unk214.vz = 0;
    for (i = 0; i < 4; i++) {
        p->wheels[i].unk34 = 0;
        p->wheels[i].unk36 = -1;
    }
    p->unk260 = 0;
    func_80144150(p);
    for (i = 0; i < 4; i++) {
        p->wheels[i].unk48 = -1;
        p->wheels[i].unk4E = 0;
        p->wheels[i].unk50 = 0;
        p->wheels[i].unk51 = 0;
    }
    func_8012A3F0(&p->weapons, p);
    if (func_8013A06C() == 0) {
        func_80149BA4((U17DC *)D_801C34EC->unk496C);
    }
}

LATE_INCLUDE_RODATA("asm/main/nonmatchings/game_c", D_800F4308);

INCLUDE_ASM("asm/main/nonmatchings/game_c", func_80142AF8);

INCLUDE_ASM("asm/main/nonmatchings/game_c", func_80144150);

void func_801446AC(Player *p, s32 v) {
    p->unk15C = p->unk1A2 + v;
    func_80144150(p);
}

INCLUDE_ASM("asm/main/nonmatchings/game_c", func_801446DC);

void func_80144BC8(Player *p, s32 a, s32 b) {
    s32 z;

    if (p->unk88 != 0) {
        p->unk88 = 0;
        func_8011B994(p->unk740);
    }
    if (p->unkA0 != 0) {
        func_8011D704(&p->unk1E4);
    } else {
        z = func_80133AE0(p->unk7C0, p->unk78);
        func_8013E77C(&p->unk738->pos, &p->unk738->mat, z, p->unk7C0 >> 4);
        func_8011BC6C(&p->unk738->pos, 0, 8, 7, 0, 0);
        func_8011BC6C(&p->unk738->pos, 0, 40, 14, 0, 0);
        func_8011BC6C(&p->unk738->pos, 0, 10, 72, 0, 0);
        func_8011BC6C(&p->unk738->pos, 0, 15, 73, 0, 0);
        if (p->unkF4 != 0) {
            p->unk738->pos.vz = z;
            func_8011BC6C(&p->unk738->pos, 0, 10, 24, 200, 1);
            p->unk738->pos.vy += 48;
            func_8011BC6C(&p->unk738->pos, 0, 6, 24, 150, 1);
            p->unk738->pos.vx -= 48;
            p->unk738->pos.vy -= 80;
            func_8011BC6C(&p->unk738->pos, 0, 5, 24, 120, 1);
            p->unk738->pos.vx += 80;
            func_8011BC6C(&p->unk738->pos, 0, 4, 24, 100, 1);
        }
    }
    func_8013CAE0((SoundBank *)D_801C34F4, 17, &p->unk738->pos);
    p->unk738->unkC = 0;
    p->unk19C = 0;
    if (p->unk7C0 == 0x10) {
        D_801C34EC->unk610C[p->unk78]->unkC = 0;
    }
    if (p->unk7C0 == 0x50) {
        D_801C34EC->unk6154[p->unk78]->unkC = 0;
    }
    D_801C31CC.id = p->unk7D8;
    D_801C31CC.idx = p->unk7C4;
    func_8013BEA8((s32)D_801C34F4);
    D_801C31CC.id = 5;
    D_801C31CC.idx = p->unk7C4;
    func_8013BEA8((s32)D_801C34F4);
    p->unk9D = 1;
    func_80133B08(p);
    p->unk19C = 0;
    func_80147764(p, 600);
}

INCLUDE_ASM("asm/main/nonmatchings/game_c", func_80144EC0);

s32 func_80144EE8(Player *p, s32 a, s32 b, s32 max) {
    Vec3 d, to;
    VECTOR ang;

    func_801241AC(&p->unk1E4, b, a, &to);
    func_80125050(&p->unk1E4, &to, &d);
    func_80125130((VECTOR *)&d, &ang);
    d.vz = ang.vz - p->unk738->rot.vz;
    mathBoundAngle(&d.vz);
    d.vx = ang.vx - p->unk738->rot.vx;
    mathBoundAngle(&d.vx);
    if (__builtin_abs(d.vz) < max && __builtin_abs(d.vx) < max) {
        func_80144FF8((UDEC *)p, ang.vz);
        return 1;
    }
    return 0;
}

void func_80144FF8(UDEC *p, s32 v) {
    s32 ang = v - (p->unk1F8 + (p->unk21C >> 3));

    mathBoundAngle(&ang);
    ang *= 8;
    if (ABS(ang) <= 112) {
        p->unk1F8 = func_80176C1C(p->unk1F8, v, 5);
        p->unk21C = 0;
        return;
    }
    if (p->unk7A4 > p->unkC8) {
        if (ang > p->unkE4) {
            ang = p->unkE4;
        } else if (ang < -p->unkE4) {
            ang = -p->unkE4;
        }
    }
    ang = ang * 127 / p->unkE0;
    if (ABS(ang) > 127) {
        p->unkA9 = 1;
        if (ang > 0) {
            ang = 127;
        } else {
            ang = -127;
        }
    }
    if (ang > 0) {
        if (p->unkA9 != 0) {
            p->unkAF = 1;
        } else {
            p->unkAF = func_80176CBC(p->unkB3, ang, 5);
        }
    } else if (ang < 0) {
        p->unkAE = p->unkA9 != 0 ? 1 : func_80176CBC(p->unkB2, -ang, 5);
    }
}

INCLUDE_ASM("asm/main/nonmatchings/game_c", func_801451E0);

s32 func_80145FDC(Player *p) {
    s32 r = 0;
    s32 moving = 0;

    if (p->unk84) {
        moving = 1;
    } else {
        s32 v = __builtin_abs(p->unk214.vz);

        if (p->unkE4 < v) {
            moving = 1;
        }
    }
    if (moving && p->unk7A4 > p->unkCC) {
        r = 1;
    }
    return r;
}

INCLUDE_ASM("asm/main/nonmatchings/game_c", func_80146040);

void func_8014645C(Player *p) {
    Vec3 v;
    SVECTOR r;

    if (p->unk85 == 0) {
        func_801253C8(&p->unk220, &p->unk1E4);
        func_801253C8(&p->unk22C, (Vec3 *)&p->unk1F0);
        func_80125490((s32 *)&p->unk1C4, (s32 *)&p->unk738->mat);
    }
    p->unk1F0 += p->unk214.vx >> 3;
    p->unk1F4 += p->unk214.vy >> 3;
    if (ABS(p->unk1F0) < 1536) {
        p->unk1F8 += p->unk214.vz >> 3;
    } else {
        p->unk1F8 -= p->unk214.vz >> 3;
    }
    mathBoundAngle(&p->unk1F0);
    mathBoundAngle(&p->unk1F4);
    mathBoundAngle(&p->unk1F8);
    func_801253F4(&r, (VECTOR *)&p->unk1F0);
    RotMatrixYXZ(&r, &p->unk738->mat);
    if (p->unk86 == 0) {
        func_801253C8(&p->unk1FC, (Vec3 *)&p->unk1F0);
    }
    func_801253F4(&r, (VECTOR *)&p->unk1FC);
    RotMatrixYXZ(&r, &p->unk1A4);
    v.vx = p->unk208.vx >> 6;
    v.vy = (p->unk208.vy + p->unk260) >> 6;
    v.vz = p->unk208.vz >> 6;
    mathMulTransVec(&p->unk1A4, (VECTOR *)&v, (VECTOR *)&p->unk244);
    p->unk1E4.vx += p->unk244.vx;
    p->unk1E4.vy += p->unk244.vy;
    p->unk1E4.vz += p->unk244.vz;
    func_801253C8(&p->unk738->pos, &p->unk1E4);
}

INCLUDE_ASM("asm/main/nonmatchings/game_c", func_8014662C);

static inline Player *ViewPlayer(U3F4 *v, s32 i) { return v->players[i]; }
static inline s32 viewLock(Game *g) {
    U3F4 *v = (U3F4 *)&g->unk6220;

    return func_8012468C(g, &ViewPlayer(v, 0)->unk1E4, ViewPlayer(v, 0)->unk738);
}

void func_80146E4C(Player *p) {
    s32 kind = p->unk7C0;
    s32 hit;

    func_800FDE00(p);
    func_800FE080(p);
    hit = p->unk8B != 0 || p->unk192 != 0;
    if (hit) {
        p->unk192 -= p->unk7D4;
        if ((s16)p->unk192 <= 0) {
            p->unk192 = 0;
            p->unk8B = 0;
            func_800FE250(p, 0);
        }
    }
    if (((s8)p->unkAC ^ p->unk7D) != 0) {
        if (p->unkAC != 0) {
            p->unk208.vy += p->unkC4 * 2;
        }
        func_800FE36C((UDEC *)p, (s8)p->unkAC);
        p->unk7D = p->unkAC;
    }
    func_800FE4CC((UDEC *)p);
    if (p->unk820 != 0) {
        goto own;
    }
    if ((s32)p == viewLock(D_801C34EC)) {
own:
        func_80146FA4(p);
    } else {
        p->unk804 = 0;
    }
}

INCLUDE_ASM("asm/main/nonmatchings/game_c", func_80146FA4);

void func_80147348(Player *p) {
    s32 v, on;

    if (func_80178A70() & 1) {
        if (p->unkAA != 0) {
            on = p->unk804 != 0;
            if (p->unk91 != 0) if (p->unk6C4 > 30) {
                on = 1;
            }
            if (p->unk96 != 0) {
                on = 1;
            }
            if (on) {
                if (p->unk804 != 0) {
                    if (p->unk7FC == 4) {
                        v = p->unk7F8;
                        p->unk804 = 0;
                    } else if (p->unk804 == 1) {
                        v = p->unk7F8 + 256;
                        p->unk804++;
                    } else {
                        v = p->unk7F8 - 256;
                        p->unk804 = 0;
                    }
                } else {
                    v = func_80176CBC(p->unk7F8, p->unk120, 9);
                }
            } else if (p->unk7FC == 0) {
                v = p->unk124;
            } else if (p->unk7FC == 1) {
                v = p->unk124 + p->unk7A4 * p->unk128 / p->unk114;
            } else if (p->unk7FC == 2) {
                v = p->unk12C + (p->unk7A4 - p->unk114) * p->unk130 / (p->unk118 - p->unk114);
            } else if (p->unk7FC == 3) {
                v = p->unk134 + (p->unk7A4 - p->unk118) * p->unk138 / (p->unk11C - p->unk118);
            } else {
                v = p->unk13C + (rand() & 0x7F);
            }
            p->unk7F8 = v;
        } else {
            p->unk804 = 0;
            if (p->unkAB != 0) {
                v = p->unk140 + p->unk7A4 * p->unk144 / p->unkCC;
            } else {
                v = p->unk148 + p->unk7A4 * p->unk14C / (p->unk25C * 2);
            }
            p->unk7F8 = func_80176CBC(p->unk7F8, v, 5);
        }
        p->unk800 = func_80176CBC(p->unk800, 25, 5);
    }
}

void func_801476C0(Player *p) {
    func_80144EC0(p);
    p->unkAD = 1;
    p->unk154 -= p->unk7D4;
    if (p->unk154 < 0) {
        p->unk87 = 0;
        func_800FE458(p, 0);
    }
}

void func_80147724(Player *car) {
    func_80147764(car, 180);
    car->unk818 = 0;
}

void func_80147750(Player *p, s32 unused, s16 v) {
    p->unk8F = 1;
    p->unk17E = v;
}

void func_80147764(Player *p, s32 frames) {
    p->unk154 = frames;
    p->unk87 = 1;
}

void func_80147778(Player *p) {
    p->unk154 = 0;
}

static inline void heliSetPlayer(Heli *h, Player *p) { h->unk15C = p; }
static inline void heliTo(Game *g, s32 i, s32 on) {
    Heli *h = (Heli *)g->unk10FF4;

    func_801F54C8(h);
    h->unk78 = on;
    heliSetPlayer(h, &g->players[i]);
}

void func_80147784(Player *p) {
    s32 i, alone;

    if (p->unk7B8 == 1) {
        for (i = 0; i < 10; i++) {
            s32 d;

            if (p->unk7C0 == 0xF0) {
                heliTo(D_801C34EC, p->unk7D0, 1);
            }
            func_8012EB68(p, p->unk738, p->unk750, p->unk7C0, (GamePath *)p->unk44, p->unk7C4);
            func_8011FF4C(D_801C34EC, p->unk7D0);
            d = func_801250C8(&p->unk1E4, &func_8012468C(D_801C34EC, &p->unk1E4, p->unk738)->unk1E4);
            if (d > 1200) {
                break;
            }
        }
        p->unk738->unkC = 1;
        alone = D_801C34EC->unk12728 > 1 && D_801C34EC->unk127E5 == 0;
        if (alone) {
            p->score = 3000;
        } else {
            p->score = 0;
        }
        func_800FE848(p);
        func_80179414(220, p->unk7CC);
        D_801C34EC->unk127E2 = 0;
    }
}

void func_80147934(Player *p) {
    p->unk15C = 100;
    if (p->unk7B8 == 2) {
        switch (D_801C34EC->unk7D4) {
        case 0:
            p->unk15C = p->unk15C * 3 >> 2;
            break;
        case 2:
            p->unk15C = p->unk15C * 5 >> 2;
            break;
        }
    }
    func_801446AC(p, p->unk15C);
    p->unk15E = p->unk15C;
}

void func_801479F0(Player *p, u8 on) {
    if (on || p->unk1A2) {
        p->unk15C = p->unk15E;
        p->unk1A2 = 0x21;
        p->unk1A3 = 1;
    } else {
        p->unk15C = p->unk15E;
        p->unk1A2 = 0;
        p->unk1A3 = 0;
    }
    func_801446AC(p, p->unk15E);
}


/* aim at a point dist ahead of the car */
void func_80147A6C(UDEC *a, s32 dist) {
    VECTOR out;
    Vec3 v;

    v.vx = 0;
    if (__builtin_abs(dist) > 800) {
        v.vy = dist * a->unk7A4 / a->unk25C;
    } else {
        v.vy = dist;
    }
    v.vz = 0;
    mathMulTransVec(&a->unk738->mat, (VECTOR *)&v, &out);
    func_80124FC8((Vec3 *)&out, &a->unk1E4, (Vec3 *)&out);
    out.vz = a->unk1E4.vz;
    a->unk60 = func_800FF2B0(a->unk44, (Vec3 *)&out, func_800FF594(a->unk44, &a->unk1E4));
    func_800FF9C8(UdecFollower(a));
    func_800FFB58(UdecFollower(a), -1);
    a->unk68 = 1;
}

static inline s32 angleNear(s32 d, s32 t, s32 lim) {
    s32 e = d - t;

    if (t * e < 0) {
        return 1;
    }
    return ABS(e) < lim;
}

s32 func_80147B88(UDEC *p) {
    VECTOR a, b;
    s32 d, r;

    d = p->step.yaw - p->unk1F8;
    mathBoundAngle(&d);
    r = angleNear(d, (p->unk21C * 2) >> 3, p->unk7D4 * 45);
    if (r == 0) {
        if (p->unk71 == 0) {
            u8 k = pathPt(p->unk60, p->unk44)->unk1F - 1;

            if (k >= 2) {
                func_801481F0(p, &a, 1);
                func_801481F0(p, &b, 0);
                if (a.vx * a.vx + a.vy * a.vy > b.vx * b.vx + b.vy * b.vy) {
                    func_800FF9C8(UdecFollower(p));
                    func_800FFB58(UdecFollower(p), -1);
                    func_80147DD0(p);
                }
            }
        }
    }
    return r;
}

void func_80147D10(Player *p) {
    s32 v = p->unk758 * p->unk15C / 100;

    p->unk768 = v * 4;
    p->unk76C = v * 8;
    p->unk770 = v * 960 / 100;
    p->unk774 = v * 1040 / 100;
    p->unk778 = v * 1440 / 100;
}

INCLUDE_ASM("asm/main/nonmatchings/game_c", func_80147DD0);

void func_801481F0(UDEC *p, VECTOR *out, u8 which) {
    GamePathPt *a, *b;
    s32 dx, dy, ax, ay, both, mx, my, x0, y0;

    if (which) {
        b = p->unk44->pts + p->unk5C;
        a = p->unk44->pts + p->unk5E;
    } else {
        b = p->unk44->pts + p->unk60;
        a = p->unk44->pts + p->unk5C;
    }
    dx = b->pos.vx - a->pos.vx;
    ax = ABS(dx) < 40;
    dy = b->pos.vy - a->pos.vy;
    ay = ABS(dy) < 40;
    both = !ax && !ay;
    if (both) {
        mx = a->pos.vx + (dx >> 1);
        my = a->pos.vy + (dy >> 1);
    } else if (ax) {
        mx = a->pos.vx;
        my = 0;
    } else {
        mx = 0;
        my = a->pos.vy;
    }
    x0 = a->pos.vx;
    y0 = a->pos.vy;
    if (both) {
        if (dy != 0) {
            out->vx = p->unk1E4.vx - x0 - dx * (p->unk1E4.vy - y0) / dy;
        } else {
            out->vx = 0;
        }
        if (dx != 0) {
            out->vy = p->unk1E4.vy - y0 - dy * (p->unk1E4.vx - x0) / dx;
            if (ABS(out->vx) > ABS(out->vy)) {
                out->vx = 0;
            } else {
                out->vy = 0;
            }
        } else {
            out->vy = 0;
        }
    } else if (ax) {
        out->vx = p->unk1E4.vx - mx;
        out->vy = 0;
    } else {
        out->vx = 0;
        out->vy = p->unk1E4.vy - my;
    }
}

void func_80148420(Player *p, s32 v) {
    s32 moved = 0;
    VECTOR d;
    s32 goal;

    if (p->unk96 != 0) {
        if (v == 0) {
            p->unk712 = 0;
            p->unk70C = 0;
            p->unk710 = p->unk18A - (p->unk18A >> 1) * p->unk208.vy / p->unkD0;
            if (rand() & 1) {
                p->unk70A = 32;
            } else {
                p->unk70A = -32;
            }
        }
        if (p->unk80 != 0) {
            goal = -1024;
            if (p->unk214.vz > 0) {
                goal = 1024;
            }
            p->unk70C = func_80176C1C(p->unk70C, goal, 5);
            if (p->unk710 < p->unk18A) {
                p->unk710 = func_80176CBC(p->unk710, p->unk18A, 1);
            }
        } else {
            if (p->unk214.vz > 0) {
                p->unk70A = 32;
            } else if (p->unk214.vz < 0) {
                p->unk70A = -32;
            }
            p->unk70C += p->unk70A * p->unk7D4;
            if (ABS(p->unk70C) > 1024) {
                p->unk70C += p->unk70A * p->unk7D4;
            }
        }
        if (ABS(p->unk70C) >= 4096) {
            p->unk710 -= p->unk710 >> 2;
            p->unk70C = 0;
        }
        p->unk70E = rsin(p->unk70C) * p->unk710 >> 12;
        moved = 1;
    } else if (p->unk70E != 0) {
        p->unk70E = func_80176C1C(p->unk70E, 0, 5);
        moved = 1;
    }
    if (moved) {
        d.vx = -rsin(p->unk70E) * p->unk166 >> 12;
        d.vy = 0;
        d.vz = 0;
        mathMulTransVec(&p->unk738->mat, &d, (VECTOR *)&p->unk6D4);
        p->unk712 += timerGetFrameTicks();
    }
}

INCLUDE_ASM("asm/main/nonmatchings/game_c", func_80148704);

INCLUDE_ASM("asm/main/nonmatchings/game_c", func_80148A00);

void func_80148DB0(Player *p) {
    s32 amt, on, v;

    if (p->unkF4 == 0) {
        p->unk9A = 0;
        p->unk9B = 0;
        p->unk214.vy = 0;
        return;
    }
    switch (p->unk194) {
    case 5:
        amt = 227;
        break;
    case 6:
    case 7:
        amt = 56;
        break;
    case 2:
    case 3:
    case 4:
    case 8:
    case 9:
    case 10:
        amt = 341;
        break;
    case 0:
    case 1:
    default:
        amt = 455;
        break;
    }
    if (p->unk90 == 0) {
        p->unk95 = 1;
        func_80148A00((UDEC *)p, 3);
    }
    if (p->unk9A != 0) {
        if (p->unk214.vy > 0) {
            p->unk1F4 += amt;
            p->unk188 = p->unk1F4;
        } else {
            p->unk1F4 -= amt;
            p->unk188 = p->unk1F4;
        }
        mathBoundSAngle(&p->unk188);
        if (p->unk1F4 * p->unk188 < 0) {
            p->unk18C++;
        }
    }
    if (p->unk9B != 0) {
        if (p->unk214.vy > 0) {
            p->unk1F0 += amt;
            p->unk186 = p->unk1F0;
        } else {
            p->unk1F0 -= amt;
            p->unk186 = p->unk1F0;
        }
        mathBoundSAngle(&p->unk186);
        if (p->unk1F0 * p->unk186 < 0) {
            p->unk18C++;
        }
    }
    on = p->unk7A4 < p->unkC8 && p->unk18C > 0;
    if (on) {
        if (p->unk9B != 0) {
            if (ABS(p->unk1F0) < amt * 3) {
                p->unk9B = 0;
                p->unk214.vy = 0;
                p->unk1F0 = 0;
                p->unk188 = 0;
                p->unk186 = 0;
                p->unk18C = 0;
            }
        } else {
            if (ABS(p->unk1F4) < amt * 3) {
                p->unk9A = 0;
                p->unk214.vy = 0;
                p->unk1F4 = 0;
                p->unk188 = 0;
                p->unk186 = 0;
                p->unk18C = 0;
            }
        }
    } else {
        v = p->unkEC;
        if (p->unk18C < 3) {
            v >>= 3 - p->unk18C;
        }
        if (p->unk208.vy != 0) {
            if (p->unk208.vy > 0) {
                p->unk208.vy -= v;
            } else {
                p->unk208.vy += v;
            }
        }
        p->unk1FC.vz = p->unk18E;
        p->unk86 = 1;
        p->unk1F8 = func_80176C1C(p->unk1F8, p->unk190, 3);
    }
}

void func_801490D4(Player *p) {
    s32 on, weak;

    p->unk738->rot.vx += p->unk6F0;
    p->unk738->rot.vx += p->unk704;
    p->unk738->rot.vy += p->unk6F2;
    p->unk738->rot.vy += p->unk706;
    p->unk738->rot.vy += p->unk70E >> 1;
    p->unk738->rot.vz += p->unk70E;
    RotMatrixYXZ(&p->unk738->rot, &p->unk738->mat);
    func_801253C8(&p->unk738->pos, &p->unk1E4);
    func_80124FC8(&p->unk6D4, &p->unk738->pos, &p->unk738->pos);
    if (p->unkA4 != 0) {
        p->unk738->pos.vz += p->unk16C - p->unk16C * p->unk738->unkA / 128;
        weak = p->unk10C >= 2 && p->unk19E != 0;
        if (weak && (func_80178A70() & 3) == 1) {
            p->unk10C--;
        }
    }
    on = p->unk7AC < 2000 && p->unk7C0 != 0xF0 && p->unk160 != 0x40;
    if (on) {
        func_8013D134(p);
    }
    if (p->unk7C0 == 0x10) {
        if (D_801C34EC->unk6122[p->unk78] == 0) {
            func_8014945C(p);
        }
    }
    if (p->unk85 != 0) {
        if (p->unk89 != 0) {
        func_801253C8(&((Car **)p->unk74C)[5]->pos, &p->unk1E4);
        func_8014EAA8((U17DC *)D_801C34EC->unk496C, p->unk74C);
        p->unk74C = 0;
        p->unk89 = 0;
        func_8011B994(p->unk740);
    }
    }
}

void func_8014936C(Player *p) {
    p->unk82A = 0;
    if (p->unk7B8 == 2) {
        func_800F7E84((UDEC *)p);
    }
}

void func_801493A0(Player *p, U5C *q) {
    s32 big = q->unk5C > 14;

    if (big) {
        p->unk7E4++;
        p->unk7F0 += q->unk48;
    } else {
        func_800F90BC((UDEC *)p, (U20 *)q);
    }
    p->unk7EC += q->unk48;
    p->unk7E8++;
}

void func_80149444(Player *p, s32 v) {
    p->unk7F4 += v;
}

INCLUDE_ASM("asm/main/nonmatchings/game_c", func_8014945C);

void func_80149628(Player *p) {
    VECTOR at;
    VECTOR ofs;
    Vec3 vel;
    s32 on, r, skip, off;

    on = p->unk829 == 0 || p->unk10C > p->unk110 >> 1;
    if (!on) {
        r = rand();
        if (p->unk7B8 == 1) {
            skip = (r & 7) != 0;
        } else {
            skip = r & 1;
        }
        if (!skip) {
            vel.vx = p->unk244.vx;
            vel.vy = p->unk244.vy;
            vel.vz = p->unk244.vz + 2;
            ofs.vx = p->unk744[0];
            ofs.vy = p->unk744[1];
            ofs.vz = p->unk744[2];
            mathMulTransVec(&p->unk738->mat, &ofs, &at);
            at.vx += p->unk1E4.vx - vel.vx;
            at.vy += p->unk1E4.vy - vel.vy;
            at.vz += p->unk1E4.vz - vel.vz;
            if (p->unk10C < p->unk110 >> 2) {
                r = func_8011BC6C((Vec3 *)&at, &vel, (u16)((((p->unk110 >> 2) - p->unk10C) >> 4) + 4), 9, 0, 0);
            } else {
                r = func_8011BC6C((Vec3 *)&at, &vel, (u16)(9 - (p->unk10C >> 4)), 11, 0, 0);
            }
            func_8011D3E4(r, 7);
            on = p->unk10C < p->unk110 >> 3 && p->unk208.vy >> 9 > 0;
            if (on) {
                off = p->unk90 != 0 || p->unk9A != 0 || p->unk9B != 0 || p->unk8A != 0 || p->unk9F != 0;
                if (!off) {
                    s32 jitter = (rand() & 0x1F) - 16;

                    ofs.vx = p->unk748[0] + jitter;
                    ofs.vy = p->unk748[1];
                    ofs.vz = p->unk748[2];
                    mathMulTransVec(&p->unk738->mat, &ofs, &at);
                    vel.vx >>= 1;
                    at.vx += p->unk1E4.vx - vel.vx;
                    vel.vy >>= 1;
                    at.vy += p->unk1E4.vy - vel.vy;
                    vel.vz >>= 1;
                    at.vz += p->unk1E4.vz - vel.vz;
                    func_8011BC6C((Vec3 *)&at, &vel, (u16)(p->unk208.vy >> 9), 20, 0, 0);
                }
            }
        }
    }
}

void func_80149950(Player *p, s32 v) {
    p->unk808 = 1800;
    p->unk82B = 1;
    p->unk73C = v;
}

void func_8014996C(U17DC *u) {
    s32 i;
    Car *cs;

    func_8016B4CC(u->unk10B8, 40, &u->unk174C);
    func_8016B4CC(u->unk1298, 40, &u->unk1750);
    for (i = 0; i < 40; i++) {
        func_8016B504(u->unk1298, i, &u->unk1750);
        cs = csAlloc();
        csReset(cs);
        func_80164168(cs);
        cs->unkC = 0;
        cs->unkD = 0;
        func_80164274(cs, 0);
        u->unk1C[i].car = cs;
        if (u->unk1C[i].unk0 != 0) {
            u->unk1C[i].unk0->unk254 = 0x1000;
        }
        if (u->unk1C[i].unk4 != 0) {
            u->unk1C[i].unk4->unk254 = 0x1000;
        }
        u->unk1C[i].unk4 = 0;
        u->unk1C[i].unk0 = u->unk1C[i].unk4;
    }
    cs = csAlloc();
    csReset(cs);
    func_80164168(cs);
    cs->unkC = 0;
    cs->unkD = 0;
    u->unk1064 = cs;
    u->unk1760 = 0;
    u->unk173C = csAlloc();
    csReset(u->unk173C);
    func_80164168(u->unk173C);
    u->unk173C->unkC = 1;
    u->unk173C->unkD = 0;
    for (i = 0; i < 28; i++) {
        u->unk1658[i][0] = 0;
        u->unk1658[i][1] = 0;
    }
    u->unk1738 = 0;
    switch (D_801C34EC->unk7D4) {
    case 0:
        u->unk1758 = 15;
        u->unk175C = 15;
        break;
    case 2:
        u->unk1758 = 3;
        u->unk175C = 3;
        break;
    default:
        u->unk1758 = 7;
        u->unk175C = 7;
        break;
    }
    for (i = 0; i < 2; i++) {
        u->unk17A0[i] = 0;
        u->unk17A8[i] = 0;
        u->unk17B8[i] = 0;
        u->unk17C0[i] = 0;
        u->unk17E0[i] = 0;
        u->unk17E8[i] = 0;
        u->unk1818[i] = 0;
        u->unk1820[0][i] = 0;
        u->unk1820[1][i] = 0;
        u->unk1820[2][i] = 0;
        u->unk1820[3][i] = 0;
        u->unk1854[i] = 0;
        u->unk185C[i] = 0;
        u->unk1864[i] = 0;
        u->unk1884[i] = 0;
        u->unk188C[i] = 0;
        u->unk1894[i] = 0;
        u->unk18A4[i] = 0;
        u->unk1768 = 0;
    }
    func_80149BA4(u);
}

void func_80149BA4(U17DC *u) {
    s32 i;

    u->unk1764 = 0;
    u->unk176C = 0;
    for (i = 0; i < 2; i++) {
        Player *p;

        u->unk17A8[i] = 0;
        u->unk17B0[i] = 0;
        u->unk17B4[i] = 0;
        u->unk17B6[i] = 0;
        u->unk17C8[i] = 0;
        u->unk17D0[i] = 0;
        u->unk17D2[i] = 0;
        u->unk17D4[i] = 0;
        u->unk17D8[i] = 0;
        u->unk17DA[i] = 0;
        u->unk17DC[i] = 0;
        u->unk17F0[i] = 0;
        u->unk17F4[i] = 0;
        u->unk17F6[i] = 0;
        u->unk17F8[i] = 0;
        func_8016D6BC(u->unk16D8[0], 0);
        func_8016D6BC(u->unk16D8[1], 0);
        if (u->unk17E8[i] != 0) {
            u->unk17E8[i]->unkC = 0;
            if (u->unk17E0[i] != 0) {
                p = func_80124584(D_801C34EC, 80, i);
                if (p != 0 && p->unk8C == 0) {
                    u->unk17E0[i]->unkC = 1;
                }
            }
        }
        u->unk17FC[i] = 0;
        u->unk1840[i] = 0;
        u->unk1850[i] = 0;
        if (u->unk1820[0][i] != 0) {
            u->unk1820[0][i]->unkC = 0;
            u->unk1820[1][i]->unkC = 0;
            u->unk1820[2][i]->unkC = 0;
        }
        u->unk185C[i] = 0;
        u->unk1864[i] = 0;
        u->unk186C[i] = 0;
        u->unk1872[i] = 0;
        u->unk188C[i] = 0;
        u->unk1894[i] = 0;
        u->unk189C[i] = 0;
        u->unk18A0[i] = 0;
        u->unk18A4[i] = 0;
        u->unk18AC[i] = 0;
        u->unk18B0[i] = 0;
        u->unk18B2[i] = 0;
    }
}

void func_80149D40(U17DC *p, s32 i, s32 v, s32 j) {
    if (i == 8) {
        if (j == 2) {
            p->unk1738 = v;
        } else {
            p->unk1658[i][j] = v;
        }
    } else {
        p->unk1658[i][j] = v;
    }
}

INCLUDE_ASM("asm/main/nonmatchings/game_c", func_80149D84);

u8 func_8014A344(U17DC *u, s32 kind, Vec3 *pos, SVECTOR *rot, Car *on, s32 id, s32 who, s32 alt) {
    u8 ok = 0;
    s32 i;
    FocusTarget *t;
    s32 flat;

    timerGetFrameTicks();
    i = u->unk1750;
    if (i != -1) {
        func_8016B574(u->unk1298, i, &u->unk1750);
        func_8016B504(u->unk10B8, i, &u->unk174C);
        t = (FocusTarget *)(u->pad0 + 0x10 + i * 0x68);
        t->unk20 = kind;
        if (id >= 0x10 && id < 0x120) {
            t->unk1C = func_801244FC(D_801C34EC, func_801233B4(D_801C34EC, who));
        } else {
            t->unk1C = 0;
        }
        t->unk18 = on;
        t->unk2C = -1;
        t->unk5E = 0;
        t->unk64 = 0;
        t->unk50 = id;
        t->unk52 = who;
        t->unk0.vx = 0;
        t->unk0.vy = 0;
        t->unk0.vz = 0;
        if (alt) {
            t->unk61 = 1;
        } else {
            t->unk61 = 0;
        }
        if (t->unk18 != 0) {
            func_8014D1F8(u, (U5E *)t);
        }
        t->unk4C = 0;
        t->unk5C = 0;
        flat = t->unk20 == 3 || t->unk20 == 14 || t->unk20 == 11;
        if (flat) {
            t->unk32 = 0;
        } else {
            t->unk32 = 20;
        }
        t->unk58 = i;
        t->unk5A = D_801C35D8++;
        func_801253C8(&t->unk14->pos, pos);
        func_80125464(&t->unk14->rot, rot);
        RotMatrixYXZ(&t->unk14->rot, &t->unk14->mat);
        t->unk5F = 0;
        t->unk60 = 0;
        ok = func_8014A5F8(u, t);
        if (ok) {
            func_80164274(t->unk14, (Obj *)u->unk1658[t->unk20][t->unk61]);
            if (t->unk14->obj != 0) {
                t->unk14->unkC = 1;
            }
            func_8014D260(u, (U5E *)t);
        } else {
            func_8016B574(u->unk10B8, i, &u->unk174C);
            func_8016B504(u->unk1298, i, &u->unk1750);
        }
    }
    return ok;
}

LATE_INCLUDE_RODATA("asm/main/nonmatchings/game_c", D_800F43D4);
LATE_INCLUDE_RODATA("asm/main/nonmatchings/game_c", D_800F43E0);
LATE_INCLUDE_RODATA("asm/main/nonmatchings/game_c", D_800F43EC);
LATE_INCLUDE_RODATA("asm/main/nonmatchings/game_c", D_800F43F8);

INCLUDE_ASM("asm/main/nonmatchings/game_c", func_8014A5F8);

s32 func_8014B7BC(void *p, s32 i) {
    return D_801B48D0[i];
}

void func_8014B7D8(void *a, s32 b, s32 *range) {
    range[1] = 8000;
    range[0] = 3000;
    switch (b) {
    case 1:
    case 3:
    case 6:
        range[1] = 2400;
        range[0] = 1000;
        break;
    case 7:
        range[1] = 16000;
        range[0] = 2048;
        break;
    case 0:
    case 2:
    case 4:
    case 5:
        break;
    }
}

INCLUDE_ASM("asm/main/nonmatchings/game_c", func_8014B840);

void func_8014C2C4(U17DC *u, FocusTarget *t) {
    Vec3 d;
    VECTOR up;
    VECTOR out;

    if (t->unk18 != 0) {
        func_80125050(&t->unk14->pos, &t->unk18->pos, &d);
        if (t->unk5F != 0) {
            up.vx = 0;
            up.vy = 320;
            up.vz = 0;
            mathMulTransVec(&t->unk18->mat, &up, &out);
            func_80124FC8((Vec3 *)&out, &d, &d);
        }
        if (t->unk60 != 0) {
            d.vz += 96;
        }
        func_8014C57C(u, t, &d);
    } else if (t->unk20 != 19) {
        t->unk14->rot.vy = func_80176CBC(t->unk14->rot.vy, 0, 3);
    }
    if (t->unk54 > 0) {
        if (t->unk18 != 0) {
        if (rand() & 1) {
            t->unk14->rot.vx += rand() % (t->unk54 >> 1);
        } else {
            t->unk14->rot.vx -= rand() % (t->unk54 >> 1);
        }
        if (rand() & 1) {
            t->unk14->rot.vz += rand() % t->unk54;
        } else {
            t->unk14->rot.vz -= rand() % t->unk54;
        }
    }
    }
    func_8014F1BC(u, t);
}

void func_8014C57C(U17DC *u, FocusTarget *t, Vec3 *d) {
    VECTOR a;
    SVECTOR *rot;
    s32 far;

    func_80125130((VECTOR *)d, &a);
    d->vz = a.vz - t->unk14->rot.vz;
    mathBoundAngle(&d->vz);
    d->vx = a.vx - t->unk14->rot.vx;
    mathBoundAngle(&d->vx);
    rot = &t->unk14->rot;
    far = ABS(d->vz) >= 1366 || ABS(d->vx) >= 1366;
    if (far) {
        func_8014D250(u, (U5E *)t);
        t->unk3C = 0;
        t->unk3E = 0;
        return;
    }
    t->unk3C = func_80176CBC(t->unk3C, t->unk44, 5);
    t->unk3E = func_80176CBC(t->unk3E, t->unk44, 9);
    if (t->unk20 != 21) {
        if (d->vz > t->unk3C) {
            rot->vz += t->unk3C;
            if (t->unk20 == 2) {
                rot->vy = func_80176CBC(rot->vy, -512, 3);
            }
        } else if (d->vz < -t->unk3C) {
            rot->vz -= t->unk3C;
            if (t->unk20 == 2) {
                rot->vy = func_80176CBC(rot->vy, 512, 3);
            }
        } else {
            rot->vz += d->vz;
            if (t->unk20 == 2) {
                rot->vy = func_80176CBC(rot->vy, 0, 3);
            }
        }
    }
    if (d->vx > t->unk3E) {
        rot->vx += t->unk3E;
    } else if (d->vx < -t->unk3E) {
        rot->vx -= t->unk3E;
    } else {
        rot->vx += d->vx;
    }
}

void func_8014C81C(U17DC *u, FocusTarget *t) {
    Vec3 d;
    Vec3 at;
    VECTOR up;
    VECTOR out;

    if (t->unk18 != 0) {
        s32 speed = t->unk38 * 2;

        func_801241AC(&t->unk14->pos, speed, t->unk18, &at);
        func_80125050(&t->unk14->pos, &at, &d);
        if (t->unk5F != 0) {
            up.vx = 0;
            up.vy = 320;
            up.vz = 0;
            mathMulTransVec(&t->unk18->mat, &up, &out);
            func_80124FC8((Vec3 *)&out, &d, &d);
        }
        if (t->unk60 != 0) {
            d.vz += 96;
        }
        func_8014C57C(u, t, &d);
        if (t->unk14->rot.vy != 0) {
            t->unk14->rot.vy = func_80176CBC(t->unk14->rot.vy, 0, 5);
        }
    } else if (t->unk20 == 7) {
        func_8014EAA8(u, (s32)t);
    }
    if (t->unk54 > 0) {
        if (t->unk18 != 0) {
            if (func_801250C8(&t->unk14->pos, &t->unk18->pos) > 800) {
                if (rand() & 1) {
                    t->unk14->rot.vx += rand() % (t->unk54 >> 2);
                } else {
                    t->unk14->rot.vx -= rand() % (t->unk54 >> 2);
                }
                if (rand() & 1) {
                    t->unk14->rot.vz += rand() % t->unk54;
                } else {
                    t->unk14->rot.vz -= rand() % t->unk54;
                }
            }
        }
    }
    func_8014F1BC(u, t);
}

INCLUDE_ASM("asm/main/nonmatchings/game_c", func_8014CB30);

void func_8014D1F8(void *unused, U5E *p) {
    if (func_80124A30(D_801C34EC, p->unk18, &p->unk2C)) {
        p->unk5E = 1;
    } else {
        p->unk2C = -1;
        p->unk5E = 0;
    }
}

void func_8014D250(void *p, U5E *q) {
    q->unk5E = 0;
    q->unk18 = 0;
}

INCLUDE_ASM("asm/main/nonmatchings/game_c", func_8014D260);

void func_8014D2E0(void *a, U5C *q) {
    if (q->unk1C) {
        if (q->unk28 == 3) {
            s32 n;

            switch (q->unk20) {
            case 1:
                n = 10;
                break;
            case 7:
                n = 15;
                break;
            case 5:
                n = 40;
                break;
            default:
                n = 30;
                break;
            }
            func_8011BC6C(&q->cs->pos, (Vec3 *)q, n, q->unk4E, 0, 0);
        }
    }
}

INCLUDE_ASM("asm/main/nonmatchings/game_c", func_8014D388);

void func_8014E81C(void *p, FocusTarget *t, VECTOR *v, Player *o) {
    Focus *f = &D_801C34EC->focus;
    s32 held;

    t->unk46 = MAX(t->unk46, 300);
    t->unk48 += t->unk48 >> 1;
    held = f->unk21 != 0 && t->unk1C != 0;
    if (held) {
        if (t->unk24 == 3) {
            func_80130A58(t->unk1C);
            if (o->unk7B8 == 1) {
                func_80130984(o, (s32 *)t);
                t->unk46 = 1800;
            } else {
                t->unk24 = 2;
                t->unk46 = 240;
            }
        }
        t->unk18 = t->unk1C->unk738;
        t->unk2C = t->unk1C->unk7C8;
    } else {
        s32 is = t->unk1C != 0 && t->unk1C->unk7B8 == 1;

        if (is) {
            Player *q = t->unk1C;

            if (q->unk890 == (s32 *)t) {
                func_80130A58(q);
            }
        }
        t->unk24 = 0;
        t->unk46 = 240;
        func_8014D250(p, (U5E *)t);
    }
    func_801253F4(&t->unk14->rot, v);
    RotMatrixYXZ(&t->unk14->rot, &t->unk14->mat);
    t->unk1C = o;
    t->unk50 = o->unk7C0;
    t->unk52 = o->unk7C4;
    t->unk4C = 0;
}

INCLUDE_ASM("asm/main/nonmatchings/game_c", func_8014E9F4);

INCLUDE_ASM("asm/main/nonmatchings/game_c", func_8014EAA8);

void func_8014F1BC(void *unused, FocusTarget *p) {
    SVECTOR *rot = &p->unk14->rot;
    MATRIX *mat = &p->unk14->mat;

    mathBoundSAngle(&rot->vx);
    mathBoundSAngle(&rot->vz);
    RotMatrixYXZ(rot, mat);
}

/* the point of plane i nearest to the origin */
void func_8014F214(void *unused, Vec3 *out, Plane20 *planes, s16 i) {
    Plane20 *p = &planes[i];

    out->vx = (p->d * -p->n.vx) >> 12;
    out->vy = (p->d * -p->n.vy) >> 12;
    out->vz = (p->d * -p->n.vz) >> 12;
}

void func_8014F27C(U17DC *p, Car *cs, s32 i) {
    p->unk17A0[i] = cs;
    p->unk17A0[i]->unkC = 0;
    p->unk17A0[i]->unkD = 0;
    p->unk1770[i].unk0 = 0;
    p->unk1770[i].unk4 = 160;
    p->unk1770[i].unk8 = 24;
}

INCLUDE_ASM("asm/main/nonmatchings/game_c", func_8014F2CC);

INCLUDE_ASM("asm/main/nonmatchings/game_c", func_8014F35C);

INCLUDE_ASM("asm/main/nonmatchings/game_c", func_8015027C);

void func_8015069C(U17DC *p, Car *cs, s32 i) {
    p->unk17B8[i] = cs;
    p->unk17B8[i]->unkC = 0;
    p->unk17B8[i]->unkD = 0;
    p->unk17B8[i]->unk48 = 2;
    func_80125518(&p->unk17B8[i]->unk4C, 0, 0, -56);
    func_80125518(&p->unk17B8[i]->unk54, 0, 0, -24);
}

void func_80150710(U17DC *g, Player *p, s32 i) {
    Car *cs;

    cs = g->unk17B8[i];
    g->unk17D0[i] = 1;
    g->unk17C8[i] = 0;
    g->unk17D4[i] = 0;
    g->unk17D6[i] = 0;
    cs->unkC = 1;
    g->unk17C0[i] = p;
    func_801253C8(&cs->pos, &p->unk738->pos);
    func_80125464(&cs->rot, &p->unk738->rot);
    if (p->unkBA != 0) {
        cs->rot.vx = 0;
        cs->rot.vz += 0x800;
    }
    cs->rot.vx -= p->unk6F0 + p->unk704;
    cs->rot.vy = 0;
    RotMatrixYXZ(&cs->rot, &cs->mat);
}

INCLUDE_ASM("asm/main/nonmatchings/game_c", func_801507E0);

static inline void grabCar(U17DC *u, Car *cs, s32 side) {
    func_801253C8(&u->unk1064->pos, &cs->pos);
    *(Player **)((u8 *)u + 0x106C) = u->unk17C0[side];
    *(s32 *)((u8 *)u + 0x1070) = 13;
    *(s16 *)((u8 *)u + 0x1098) = 20;
    *(s16 *)((u8 *)u + 0x109A) = 600;
    *(s16 *)((u8 *)u + 0x10AA) = 0;
    cs->pos.vz -= 56;
    func_8014EAA8(u, (s32)((u8 *)u + 0x1050));
    u->unk17D2[side] = 1;
    u->unk17C8[side] = 0;
}

void func_80150BB8(U17DC *u, s32 side, s32 b, s32 c) {
    Vec3 push;
    HdpHits h;
    Car *cs = u->unk17B8[side];

    func_801683EC(cs, (HdpPoints *)&h, 1, b, c);
    if (h.pts[1].hit != 0 && h.pts[1].unk1E >= 400 && h.pts[1].unk1E < 419) {
        h.pts[0].hit = 0;
        h.pts[1].hit = 0;
    }
    if (h.pts[0].hit != 0 && h.pts[0].unk1C != u->unk17C0[side]->unk738->obj->hdr.f.unk2) {
        func_8014F214(u, &push, (Plane20 *)&h, 0);
        cs->pos.vx += push.vx;
        cs->pos.vy += push.vy;
        cs->pos.vz += push.vz;
        if (h.pts[0].nz >= -2047 || (h.pts[0].unk1C != 0 && h.pts[0].unk1E != 0x284 && h.pts[0].unk1E != 0x285)) {
            grabCar(u, cs, side);
        }
    } else {
        cs->pos.vz -= 2;
    }
    if (h.pts[1].hit != 0) if (h.pts[1].unk1C != u->unk17C0[side]->unk738->obj->hdr.f.unk2) if (u->unk17D2[side] == 0) if (h.pts[1].unk1C != 0) if (h.pts[1].unk1E != 0x284) if (h.pts[1].unk1E != 0x285) {
        grabCar(u, cs, side);
        if (u->unk17D6[side] == 0) {
            func_8012CDF4((Weapons *)((u8 *)u->unk17C0[side] + 0x264), 0);
            u->unk17D6[side] = 1;
        }
    }
}

void func_80150E7C(U17DC *p, s32 i) {
    p->unk17DC[i] = 1;
    p->unk17DA[i] = 0;
    p->unk1760 = 0;
}

void func_80150E98(U17DC *u, s32 i) {
    Player *p = func_80124584(D_801C34EC, 64, i);

    if (p->unk8C != 0) {
        u->unk17DC[i] = 0;
        u->unk1760 = 0;
        return;
    }
    if (p->unk87 == 0) {
        p->weapons.unk4 = 0;
        p->weapons.unk33 = 0;
        if (u->unk17DA[i]++ > 25) {
            u->unk17DC[i] = 0;
            u->unk1760 = 0;
        }
        if ((s8)(u->unk17DA[i] % 5) == 0) {
            if (u->unk1760 != 0) {
                u->unk1760 = 0;
            } else {
                u->unk1760 = 1;
            }
            if (func_8016B6DC(0x10, p->unk750)) {
                p->unkBA = 1;
            }
            func_80149D84(u, 15, p, &p->unk714, 0, 0);
        }
    }
}

void func_80150FE0(U17DC *p, Car *cs, s32 i) {
    p->unk17E8[i] = cs;
    p->unk17E8[i]->unkC = 0;
    p->unk17E8[i]->unkD = 0;
}

void func_8015100C(U17DC *p, Car *cs, s32 i) {
    Car *own = p->unk17E8[i];
    s32 id = 60;

    p->unk17F8[i] = 1;
    p->unk17F0[i] = 0;
    p->unk17F6[i] = 1;
    p->unk17F4[i] = 0;
    p->unk17E0[i] = cs;
    p->unk17E0[i]->unkC = 0;
    own->unkC = 1;
    own->unkD = 1;
    own->obj->hdr.f.unk2 = p->unk17E0[i]->obj->hdr.f.unk2;
    func_801253C8(&own->pos, &p->unk17E0[i]->pos);
    func_80125464(&own->rot, &p->unk17E0[i]->rot);
    RotMatrixYXZ(&own->rot, &own->mat);
    func_8016D6BC((AnimSteps *)p->unk16D8[i], 1);
    D_801C31CC.id = id;
    D_801C31CC.idx = id;
    soundSetPos(&p->unk17E0[i]->pos);
    func_8013BDCC(D_801C34F4, 0, 0);
}

INCLUDE_ASM("asm/main/nonmatchings/game_c", func_8015112C);

void func_80151864(U17DC *p, s32 id, s32 on, s32 i) {
    p->unk17FC[i] = 1;
    p->unk17FA[i] = 0;
    if (on) {
        func_80153E34(p, func_801244FC(D_801C34EC, func_8012340C(D_801C34EC, id)), on, 17);
    } else {
        func_80153E34(p, func_801244FC(D_801C34EC, func_8012340C(D_801C34EC, id)), 0, 17);
    }
}

void func_8015190C(U17DC *p, Car *cs, s32 i, s32 j) {
    p->unk1820[i][j] = cs;
    p->unk1820[i][j]->unkC = 0;
    p->unk1820[i][j]->unkD = 0;
    p->unk1840[j] = 0;
}

void func_80151944(U17DC *u, Car *cs, s32 a, s32 i) {
    VECTOR v, w;
    s32 j;
    Car *c;
    Player *p = func_801244FC(D_801C34EC, func_8012340C(D_801C34EC, (s32)cs));

    u->unk1850[i] = 1;
    u->unk1820[3][i] = (Car *)a;
    u->unk1840[i] = 0;
    u->unk1818[i] = cs;
    if (p->unk208.vy > 0) {
        u->unk1800[i].vy += p->unk208.vy / (s16)timerGetFrameTicks() >> 6;
    }
    for (j = 0; j < 3; j++) {
        c = u->unk1820[j][i];
        c->unkC = 1;
        func_801253C8(&c->pos, &cs->pos);
        func_80125464(&c->rot, &cs->rot);
        c->rot.vx = 0;
        if (p->unkBA != 0) {
            c->rot.vz += 0x800;
        }
        RotMatrixYXZ(&c->rot, &c->mat);
        if (j == 0) {
            v.vx = -40;
            v.vy = 80;
            v.vz = 0;
        } else if (j == 1) {
            v.vx = 0;
            v.vy = 120;
            v.vz = 0;
        } else {
            v.vx = 40;
            v.vy = 80;
            v.vz = 0;
        }
        mathMulTransVec(&c->mat, &v, &w);
        func_80124FC8(&c->pos, (Vec3 *)&w, &c->pos);
        c->unk48 = 2;
        c->unk4C.vx = 0;
        c->unk4C.vy = 0;
        c->unk4C.vz = -32;
        c->unk54.vx = 0;
        c->unk54.vy = 0;
        c->unk54.vz = 0;
    }
}

INCLUDE_ASM("asm/main/nonmatchings/game_c", func_80151B60);

INCLUDE_ASM("asm/main/nonmatchings/game_c", func_801520B4);

void func_80152404(U17DC *p, Car *cs, s32 i) {
    p->unk1854[i] = cs;
    p->unk1854[i]->unkC = 0;
    p->unk1854[i]->unkD = 0;
    p->unk186C[i] = 0;
}

INCLUDE_ASM("asm/main/nonmatchings/game_c", func_80152434);

INCLUDE_ASM("asm/main/nonmatchings/game_c", func_801526E4);

void func_80152BB4(U17DC *p, Car *cs, s32 i) {
    p->unk1884[i] = cs;
    p->unk1884[i]->unkC = 0;
    p->unk1884[i]->unkD = 0;
    p->unk189C[i] = 0;
}

INCLUDE_ASM("asm/main/nonmatchings/game_c", func_80152BE4);

INCLUDE_ASM("asm/main/nonmatchings/game_c", func_80152EB0);

void func_80153260(U17DC *p, Car *cs, s32 i) {
    if (p->unk18B0[i]) {
        if (p->unk18A4[i]) {
            p->unk18A4[i]->unk8 = 0x80;
            p->unk18A4[i]->unk9 = 0x80;
            p->unk18A4[i]->unkA = 0x80;
        }
    }
    p->unk18B0[i] = 1;
    p->unk18AC[i] = 0;
    p->unk18B2[i] = 0;
    p->unk18A4[i] = cs;
}

INCLUDE_ASM("asm/main/nonmatchings/game_c", func_801532DC);

void func_8015367C(U17DC *p, Vec3 *pos) {
    Vec3 v;
    s32 i;

    pos->vz -= 80;
    for (i = 0; i < 2; i++) {
        func_80124CF4(&v, pos, 255, 255, 0);
        func_8011BC6C(&v, 0, (rand() & 15) + 25, 24, (rand() & 31) + 40, 1);
    }
    pos->vz += 80;
    i = func_8015378C(p);
    if (i < 30) {
        p->unk1478[i].unk0 = 1;
        p->unk1478[i].unk2 = 0;
        p->unk1478[i].pos.vx = pos->vx;
        p->unk1478[i].pos.vy = pos->vy;
        p->unk1478[i].pos.vz = pos->vz;
    }
}

s32 func_8015378C(U17DC *p) {
    s32 n;

    for (n = 0; p->unk1478[n].unk0; n++) {
        if (n >= 30) {
            break;
        }
    }
    return n;
}

static inline void trapSound(Vec3 *pos) { func_8013CEBC((SfxDue *)&((SoundBank *)D_801C34F4)->unk8C[0], pos, 0); }

void func_801537C0(U17DC *u) {
    Decoy *d = (Decoy *)D_801C34EC->unk10FF4;
    s32 n = D_801C34EC->unk1270C;
    s32 i, j, on, gone;

    i = 0;
    while (1) {
        Player *p;

        if (!(i < 30)) {
            break;
        }
        if (u->unk1478[i].unk0 != 0) {
            if (u->unk1478[i].unk2++ >= 60) {
                u->unk1478[i].unk0 = 0;
            } else {
                trapSound(&u->unk1478[i].pos);
                for (j = 0; j < n; j++) {
                    p = func_801244FC(D_801C34EC, j);
                    if (p->unk8C == 0) if (func_801250C8(&u->unk1478[i].pos, &p->unk1E4) < 280) {
                        if (p->unk89 != 0) {
                            func_801548C8(u, p);
                        }
                        func_801547DC(u, p);
                    }
                }
            }
        }
        i++;
    }
    j = 0;
    while (1) {
        Player *p;

        if (!(j < n)) {
            break;
        }
        p = func_801244FC(D_801C34EC, j);
        if (p->unk88 != 0) {
            func_8013CEBC((SfxDue *)&((SoundBank *)D_801C34F4)->unk8C[0], &p->unk1E4, 0);
            if (p->unk89 != 0) {
                func_801548C8(u, p);
            }
            on = (rand() & 15) == 15 && p->unk10C >= 6;
            if (on) {
                ((HitRec *)func_80124CBC(D_801C34EC))->pos = &p->unk1E4;
                func_8012A154(D_801C34F0, 0, 1, 29, p->unk7C4, 0);
            }
            gone = p->unk182++ >= 200 || p->unk8B != 0 || p->unk7D != 0;
            if (gone) {
                p->unk88 = 0;
                func_8011BC6C(&p->unk1E4, 0, 10, 8, 0, 0);
                func_8011B994(p->unk740);
            }
            if (p->unk8C != 0) {
                p->unk88 = 0;
                func_8011B994(p->unk740);
            }
        }
        if (p->unk89 != 0) {
            if (p->unk184++ >= 100) {
                p->unk89 = 0;
                p->unk184 = 0;
                func_8011B994(p->unk740);
            }
        }
        if (d->unk88 != 0) {
            if (d->unkB0++ >= 100) {
                d->unk88 = 0;
                d->unkB0 = 0;
                func_8011B994(d->unk158);
            }
        }
        j++;
    }
}

void func_80153B20(U17DC *p, Vec3 *pos, SVECTOR *rot, s32 i) {
    func_80164274(p->unk173C, (Obj *)p->unk1658[i][0]);
    p->unk173C->unkC = 1;
    p->unk1740 = pos->vz + 112;
    p->unk1744 = 16;
    func_801253C8(&p->unk173C->pos, pos);
    func_80125464(&p->unk173C->rot, rot);
    RotMatrixYXZ(&p->unk173C->rot, &p->unk173C->mat);
    if (D_801C34EC->unk12408->unk820 != 0) {
        func_8010B62C(&D_801C34EC->unk6220, i + 27, 1);
    }
    s32 id = 33;

    D_801C31CC.id = id;
    D_801C31CC.idx = cycleNext(&((U2A8 *)D_801C34F4)->unk2A8);
    soundSetPos(&p->unk173C->pos);
    D_801C31CC.unk4 |= 8;
    func_8013BDCC(D_801C34F4, 0, 0);
}

void func_80153CA0(U17DC *p, s32 i) {
    if (p->unk173C->unkC != 0) {
        p->unk173C->pos.vz += p->unk1744;
        if (p->unk173C->pos.vz > p->unk1740) {
            if (p->unk1658[i][1] != 0) {
                func_80164274(p->unk173C, (Obj *)p->unk1658[i][1]);
            }
            p->unk1744 = -24;
            func_8011BC6C(&p->unk173C->pos, 0, 5, 14, 0, 0);
            func_8011BC6C(&p->unk173C->pos, 0, 9, 14, 0, 0);
        }
        if (p->unk1740 - p->unk173C->pos.vz > 112) {
            p->unk173C->unkC = 0;
            D_801C34EC->unk12408->unk210 = 1024;
        }
    }
}

void func_80153DC8(U17DC *p, UnkB4 *q) {
    if (q->unkAF == 0x11) {
        p->unk17FC[q->unk0->unk78] = 0;
    } else {
        p->unk1768->unkC = 0;
    }
    q->unk0->weapons.unk4 = 0;
    q->unkAC = 0;
    q->unkAF = 0;
    q->unkAE = 0;
    q->unk0 = 0;
    q->unk4 = 0;
    q->unk8 = 0;
    q->unkC = 0;
}

s32 func_80153E34(U17DC *p, Player *pl, Car *on, s32 v) {
    UnkB4 *s = func_8013FFD0();
    s32 id;
    s16 t;

    if (s != 0) {
        s->unkAF = v;
        t = 180;
        if (v == 9) {
            t = 120;
        }
        s->unkAC = t;
        s->unk0 = pl;
        s->unk4 = pl->unk738;
        if (on == 0 || func_80125094(&pl->unk1E4, &on->pos) > 1600) {
            s->unk8 = 0;
            s->unkAC >>= 2;
        } else {
            if (func_80124A30(D_801C34EC, (s32)on, &id)) {
                s->unk8 = func_801244FC(D_801C34EC, id);
            } else {
                s->unk8 = 0;
            }
            s->unkC = on;
        }
        func_80140500(s);
        return 1;
    }
    return 0;
}

INCLUDE_ASM("asm/main/nonmatchings/game_c", func_80153F38);

void func_801544D8(U17DC *p, Car *cs) {
    p->unk1768 = cs;
    p->unk1768->unkC = 0;
    p->unk1768->unkD = 0;
}

void func_801544FC(U17DC *p, Vec3 *pos, s32 v) {
    p->unk176C = 1;
    p->unk1768->unkC = 1;
    func_801253C8(&p->unk1768->pos, pos);
    p->unk1764 = v;
}

void func_8015454C(U17DC *p) {
    p->unk1768->pos.vx = func_80176CBC(p->unk1768->pos.vx, ((Vec3 *)p->unk1764)->vx, 3);
    p->unk1768->pos.vy = func_80176CBC(p->unk1768->pos.vy, ((Vec3 *)p->unk1764)->vy, 3);
    p->unk1768->pos.vz = func_80176CBC(p->unk1768->pos.vz, ((Vec3 *)p->unk1764)->vz, 3);
    if (func_80125094(&p->unk1768->pos, (Vec3 *)p->unk1764) < 200) {
        s32 id = 30;

        p->unk176C = 0;
        p->unk1768->unkC = 0;
        D_801C31CC.id = id;
        soundSetPos(&p->unk1768->pos);
        func_8013BDCC(D_801C34F4, 0, 0);
    }
}

INCLUDE_ASM("asm/main/nonmatchings/game_c", func_8015464C);

void func_801547DC(void *unused, Player *p) {
    if (p->unk88 == 0 && p->unk8B == 0 && p->unk7D == 0) {
        p->unk88 = 1;
        p->unk182 = 0;
        func_8011B994(p->unk740);
        p->unk740 = func_8011D40C(&p->unk244, 200, p->unk738, 0x44);
        p->unk740->vel.vx = 0;
        p->unk740->vel.vy = 0;
        p->unk740->vel.vz = 4;
        p->unk740->unk33 = 3;
        p->unk740->unk34 = 10;
        p->unk740->unk35 = 0;
        p->unk740->unk36 = 0;
        p->unk740->unk37 = 2;
        p->unk740->unk38 = 0;
    }
}

void func_801548C8(U17DC *p, Player *pl) {
    func_801253C8(&p->unk1064->pos, &pl->unk1E4);
    func_8014EAA8(p, pl->unk74C);
    pl->unk74C = 0;
    pl->unk89 = 0;
}

void func_80154918(void *unused, U15C *p) {
    func_8011BC6C(&p->cs->pos, 0, 5, 7, 0, 0);
    func_8011BC6C(&p->cs->pos, 0, 15, 14, 0, 0);
    func_8011BC6C(&p->cs->pos, 0, 30, 0x49, 0, 0);
    func_8011B994(p->unk158);
    p->unk88 = 0;
}

} /* extern "C" */
