#include "main.h"

extern "C" {

/* this file's own variables: defined here, so reached through $gp */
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

INCLUDE_ASM("asm/main/nonmatchings/game_c", func_8013B928);

INCLUDE_ASM("asm/main/nonmatchings/game_c", func_8013BB4C);

INCLUDE_ASM("asm/main/nonmatchings/game_c", func_8013BDCC);

void func_8013BEA8(void) {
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

INCLUDE_ASM("asm/main/nonmatchings/game_c", func_8013C824);

INCLUDE_ASM("asm/main/nonmatchings/game_c", func_8013C918);

INCLUDE_ASM("asm/main/nonmatchings/game_c", func_8013C958);

INCLUDE_ASM("asm/main/nonmatchings/game_c", func_8013C98C);

INCLUDE_ASM("asm/main/nonmatchings/game_c", func_8013C9C0);

INCLUDE_ASM("asm/main/nonmatchings/game_c", func_8013CAE0);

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

INCLUDE_ASM("asm/main/nonmatchings/game_c", func_8013CDD4);

void func_8013CEA0(U18 *p, s32 v) {
    p->unk0 = v;
    p->unk10 = -1;
    p->unk14 = 0;
    p->unk18 = 0;
}

INCLUDE_ASM("asm/main/nonmatchings/game_c", func_8013CEBC);

INCLUDE_ASM("asm/main/nonmatchings/game_c", func_8013CF68);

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

INCLUDE_ASM("asm/main/nonmatchings/game_c", func_8013D7BC);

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

INCLUDE_ASM("asm/main/nonmatchings/game_c", func_8013DBB4);

INCLUDE_ASM("asm/main/nonmatchings/game_c", func_8013DD50);

INCLUDE_ASM("asm/main/nonmatchings/game_c", func_8013E2D0);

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
        func_8011B994((U3D *)r->unk8);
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

INCLUDE_ASM("asm/main/nonmatchings/game_c", func_8013EF98);

INCLUDE_ASM("asm/main/nonmatchings/game_c", func_8013F050);

INCLUDE_ASM("asm/main/nonmatchings/game_c", func_8013F4DC);

INCLUDE_ASM("asm/main/nonmatchings/game_c", func_8013F810);

INCLUDE_ASM("asm/main/nonmatchings/game_c", func_8013FD30);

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

INCLUDE_ASM("asm/main/nonmatchings/game_c", func_80140564);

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

INCLUDE_ASM("asm/main/nonmatchings/game_c", func_80140AE0);

void func_80140BA4(Player *p, Obj *o) {
    p->unk328 = o;
    p->unk328->state = 0;
}

INCLUDE_ASM("asm/main/nonmatchings/game_c", func_80140BBC);

INCLUDE_ASM("asm/main/nonmatchings/game_c", func_80140D70);

INCLUDE_ASM("asm/main/nonmatchings/game_c", func_80141270);

INCLUDE_ASM("asm/main/nonmatchings/game_c", func_8014245C);

INCLUDE_ASM("asm/main/nonmatchings/game_c", func_801425C8);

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

INCLUDE_ASM("asm/main/nonmatchings/game_c", func_80142754);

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

INCLUDE_ASM("asm/main/nonmatchings/game_c", func_80142918);

INCLUDE_ASM("asm/main/nonmatchings/game_c", func_80142AF8);

INCLUDE_ASM("asm/main/nonmatchings/game_c", func_80144150);

void func_801446AC(Player *p, s32 v) {
    p->unk15C = p->unk1A2 + v;
    func_80144150(p);
}

INCLUDE_ASM("asm/main/nonmatchings/game_c", func_801446DC);

INCLUDE_ASM("asm/main/nonmatchings/game_c", func_80144BC8);

INCLUDE_ASM("asm/main/nonmatchings/game_c", func_80144EC0);

INCLUDE_ASM("asm/main/nonmatchings/game_c", func_80144EE8);

INCLUDE_ASM("asm/main/nonmatchings/game_c", func_80144FF8);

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

INCLUDE_ASM("asm/main/nonmatchings/game_c", func_8014645C);

INCLUDE_ASM("asm/main/nonmatchings/game_c", func_8014662C);

INCLUDE_ASM("asm/main/nonmatchings/game_c", func_80146E4C);

INCLUDE_ASM("asm/main/nonmatchings/game_c", func_80146FA4);

INCLUDE_ASM("asm/main/nonmatchings/game_c", func_80147348);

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

INCLUDE_ASM("asm/main/nonmatchings/game_c", func_80147784);

INCLUDE_ASM("asm/main/nonmatchings/game_c", func_80147934);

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

INCLUDE_ASM("asm/main/nonmatchings/game_c", func_80147A6C);

INCLUDE_ASM("asm/main/nonmatchings/game_c", func_80147B88);

INCLUDE_ASM("asm/main/nonmatchings/game_c", func_80147D10);

INCLUDE_ASM("asm/main/nonmatchings/game_c", func_80147DD0);

INCLUDE_ASM("asm/main/nonmatchings/game_c", func_801481F0);

INCLUDE_ASM("asm/main/nonmatchings/game_c", func_80148420);

INCLUDE_ASM("asm/main/nonmatchings/game_c", func_80148704);

INCLUDE_ASM("asm/main/nonmatchings/game_c", func_80148A00);

INCLUDE_ASM("asm/main/nonmatchings/game_c", func_80148DB0);

INCLUDE_ASM("asm/main/nonmatchings/game_c", func_801490D4);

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

INCLUDE_ASM("asm/main/nonmatchings/game_c", func_80149628);

void func_80149950(Player *p, s32 v) {
    p->unk808 = 1800;
    p->unk82B = 1;
    p->unk73C = v;
}

INCLUDE_ASM("asm/main/nonmatchings/game_c", func_8014996C);

INCLUDE_ASM("asm/main/nonmatchings/game_c", func_80149BA4);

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

INCLUDE_ASM("asm/main/nonmatchings/game_c", func_8014A344);

INCLUDE_ASM("asm/main/nonmatchings/game_c", func_8014A5F8);

s32 func_8014B7BC(void *p, s32 i) {
    return D_801B48D0[i];
}

INCLUDE_ASM("asm/main/nonmatchings/game_c", func_8014B7D8);

INCLUDE_ASM("asm/main/nonmatchings/game_c", func_8014B840);

INCLUDE_ASM("asm/main/nonmatchings/game_c", func_8014C2C4);

INCLUDE_ASM("asm/main/nonmatchings/game_c", func_8014C57C);

INCLUDE_ASM("asm/main/nonmatchings/game_c", func_8014C81C);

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

INCLUDE_ASM("asm/main/nonmatchings/game_c", func_8014E81C);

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

INCLUDE_ASM("asm/main/nonmatchings/game_c", func_80150710);

INCLUDE_ASM("asm/main/nonmatchings/game_c", func_801507E0);

INCLUDE_ASM("asm/main/nonmatchings/game_c", func_80150BB8);

void func_80150E7C(U17DC *p, s32 i) {
    p->unk17DC[i] = 1;
    p->unk17DA[i] = 0;
    p->unk1760 = 0;
}

INCLUDE_ASM("asm/main/nonmatchings/game_c", func_80150E98);

void func_80150FE0(U17DC *p, Car *cs, s32 i) {
    p->unk17E8[i] = cs;
    p->unk17E8[i]->unkC = 0;
    p->unk17E8[i]->unkD = 0;
}

INCLUDE_ASM("asm/main/nonmatchings/game_c", func_8015100C);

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

INCLUDE_ASM("asm/main/nonmatchings/game_c", func_80151944);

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

INCLUDE_ASM("asm/main/nonmatchings/game_c", func_8015367C);

s32 func_8015378C(U17DC *p) {
    s32 n;

    for (n = 0; p->unk1478[n].unk0; n++) {
        if (n >= 30) {
            break;
        }
    }
    return n;
}

INCLUDE_ASM("asm/main/nonmatchings/game_c", func_801537C0);

INCLUDE_ASM("asm/main/nonmatchings/game_c", func_80153B20);

INCLUDE_ASM("asm/main/nonmatchings/game_c", func_80153CA0);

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

INCLUDE_ASM("asm/main/nonmatchings/game_c", func_80153E34);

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

INCLUDE_ASM("asm/main/nonmatchings/game_c", func_8015454C);

INCLUDE_ASM("asm/main/nonmatchings/game_c", func_8015464C);

INCLUDE_ASM("asm/main/nonmatchings/game_c", func_801547DC);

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
