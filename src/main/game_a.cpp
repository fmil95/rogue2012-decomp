#include "main.h"

extern "C" {

/* this file's own variables: defined here, so reached through $gp */
s32 D_801C32B8;
s32 D_801C32BC;
s32 D_801C32C0;
s32 D_801C32D4;
U2 *D_801C3778;
U2 *D_801C377C;
s32 D_801C3784;

INCLUDE_ASM("asm/main/nonmatchings/game_a", func_800F56B0);

INCLUDE_ASM("asm/main/nonmatchings/game_a", func_800F587C);

INCLUDE_ASM("asm/main/nonmatchings/game_a", func_800F5E1C);

INCLUDE_ASM("asm/main/nonmatchings/game_a", func_800F5EBC);

INCLUDE_ASM("asm/main/nonmatchings/game_a", func_800F6010);

INCLUDE_ASM("asm/main/nonmatchings/game_a", func_800F6340);

INCLUDE_ASM("asm/main/nonmatchings/game_a", func_800F65F4);

INCLUDE_ASM("asm/main/nonmatchings/game_a", func_800F6974);

INCLUDE_ASM("asm/main/nonmatchings/game_a", func_800F6D3C);

INCLUDE_ASM("asm/main/nonmatchings/game_a", func_800F6E14);

INCLUDE_ASM("asm/main/nonmatchings/game_a", func_800F7A58);

void func_800F7E84(UDEC *p) {
    p->unk58 = 0;
    func_800F7EA8(p);
}

void func_800F7EA8(UDEC *p) {
    p->unk824[0] = 0;
    p->unk824[1] = 0;
    p->unk824[2] = 0;
    p->unk824[3] = 0;
    p->unk824[4] = 0;
    p->unk934 = 0;
    p->unk822 = 0;
    p->unk941 = 0;
    p->unk823 = 0;
    p->unk89C = 0;
    p->unk924 = 600;
}

INCLUDE_ASM("asm/main/nonmatchings/game_a", func_800F7EE0);

INCLUDE_ASM("asm/main/nonmatchings/game_a", func_800F7F9C);

INCLUDE_ASM("asm/main/nonmatchings/game_a", func_800F810C);

void func_800F81F8(UDEC *p) {
    s32 r = 0;

    if (!p->unk954) {
        r = p->unk88C >= 1801;
    }
    if (r) {
        Game *g = D_801C34EC;

        if (g->unk7D8) {
            if (p->score < g->unk12688 * 1000) {
                p->score += (g->unk7D4 * 2 + 1) * 1000;
                p->unk954 = 1;
            }
        }
    }
}

INCLUDE_ASM("asm/main/nonmatchings/game_a", func_800F82AC);

void func_800F836C(UDEC *p) {
    p->unkAD = 1;
    func_800FF4C8(p->unk44, p->unk5C, p->unkC, p->unk4);
    func_800FECB4(p->unk44, &p->unk3C->pos, p->unk5C, p->unkC);
    func_80144FF8(p, p->unk20);
    if (func_80147B88(p)) {
        p->unk6E = 0;
        p->unk77C = 420;
    }
    p->unk874 = 0;
}

INCLUDE_ASM("asm/main/nonmatchings/game_a", func_800F840C);

INCLUDE_ASM("asm/main/nonmatchings/game_a", func_800F86A0);

INCLUDE_ASM("asm/main/nonmatchings/game_a", func_800F8774);

INCLUDE_ASM("asm/main/nonmatchings/game_a", func_800F8858);

INCLUDE_ASM("asm/main/nonmatchings/game_a", func_800F893C);

INCLUDE_ASM("asm/main/nonmatchings/game_a", func_800F8ABC);

INCLUDE_ASM("asm/main/nonmatchings/game_a", func_800F8BF4);

void func_800F90BC(UDEC *p, U20 *q) {
    if (q->unk20 != 8) {
        if (p->unk934 && p->unk8C4) {
            p->unk8CC++;
        }
    }
}

void func_800F9108(Player *p) {
    Weapons *w = &p->weapons;
    s32 n = 500 - (func_80178A70() & 0x7F);

    if (w->unk8 <= n) {
        s32 v = __builtin_abs(p->unk870);

        if (v < p->unk880) {
            p->unkB9 = 1;
        }
    }
}

INCLUDE_ASM("asm/main/nonmatchings/game_a", func_800F9178);

INCLUDE_ASM("asm/main/nonmatchings/game_a", func_800F96EC);

INCLUDE_ASM("asm/main/nonmatchings/game_a", func_800F992C);

INCLUDE_ASM("asm/main/nonmatchings/game_a", func_800FAA90);

INCLUDE_ASM("asm/main/nonmatchings/game_a", func_800FAD9C);

INCLUDE_ASM("asm/main/nonmatchings/game_a", func_800FAE38);

INCLUDE_ASM("asm/main/nonmatchings/game_a", func_800FAF70);

INCLUDE_ASM("asm/main/nonmatchings/game_a", func_800FB0A0);

INCLUDE_ASM("asm/main/nonmatchings/game_a", func_800FB234);

INCLUDE_ASM("asm/main/nonmatchings/game_a", func_800FB590);

INCLUDE_ASM("asm/main/nonmatchings/game_a", func_800FC7C8);

INCLUDE_ASM("asm/main/nonmatchings/game_a", func_800FC8A4);

INCLUDE_ASM("asm/main/nonmatchings/game_a", func_800FCA44);

INCLUDE_ASM("asm/main/nonmatchings/game_a", func_800FCC68);

INCLUDE_ASM("asm/main/nonmatchings/game_a", func_800FD138);

void func_800FD278(UDEC *p, s32 v) {
    if (v) {
        p->unk941 = 1;
    } else {
        p->unk941 = 0;
    }
    p->unk8EC = v;
}

INCLUDE_ASM("asm/main/nonmatchings/game_a", func_800FD29C);

s32 func_800FD454(UDEC *p) {
    s32 i = func_800FF594(p->unk44, &p->unk1E4);

    return i == func_800FF594(p->unk44, p->unk34);
}

INCLUDE_ASM("asm/main/nonmatchings/game_a", func_800FD498);

INCLUDE_ASM("asm/main/nonmatchings/game_a", func_800FD594);

INCLUDE_ASM("asm/main/nonmatchings/game_a", func_800FD6E0);

INCLUDE_ASM("asm/main/nonmatchings/game_a", func_800FDCE0);

void func_800FDDC8(U2 *p) {
    if (p->unk2 == 0) {
        D_801C3778 = p;
    } else if (p->unk2 == 1) {
        D_801C377C = p;
    }
}

INCLUDE_ASM("asm/main/nonmatchings/game_a", func_800FDE00);

s32 func_800FE044(s32 i, s32 j) {
    U2 *p = D_801C3918[i][j];

    if (!p) {
        return -1;
    }
    return p->unk4;
}

INCLUDE_ASM("asm/main/nonmatchings/game_a", func_800FE080);

INCLUDE_ASM("asm/main/nonmatchings/game_a", func_800FE250);

INCLUDE_ASM("asm/main/nonmatchings/game_a", func_800FE36C);

void func_800FE458(Player *p, s32 on) {
    Obj *o = D_801C3D08[p->unk7C0 >> 4][p->unk78];

    if (o) {
        if (on) {
            o->hdr.f.level = 1;
        } else {
            o->hdr.f.level = 0;
        }
    }
}

INCLUDE_ASM("asm/main/nonmatchings/game_a", func_800FE4CC);

INCLUDE_ASM("asm/main/nonmatchings/game_a", func_800FE76C);

void func_800FE848(Player *p) {
    D_801C3C78[p->unk7C0 >> 4][p->unk78]->unk4 = 0;
    D_801C3BE8[p->unk7C0 >> 4][p->unk78]->hdr.f.level = 0;
    D_801C3D08[p->unk7C0 >> 4][p->unk78]->hdr.f.level = 0;
}

INCLUDE_ASM("asm/main/nonmatchings/game_a", func_800FE8EC);

void func_800FEBAC(Player *p) {
    s32 screen = p->unk7C0 >> 4;
    s32 k = p->unk160 == 0x40;
    s32 id = D_801C3F98[k][p->unk78];

    func_801339B8(screen, id, p->unk78);
}

void func_800FEC08(U74 *p, s32 a, s32 b) {
    p->unk74 = 0;
    p->unk78 = 0;
    p->unk7C = 0;
    p->unk0 = a;
    p->unk4 = b;
}

void func_800FEC24(GamePath *p) {
    GameNodes *nodes;
    s32 i;

    p->count = func_80100C5C((Rec20 *)p->pts);
    nodes = &D_801C34EC->nodes;
    p->nodeCount = nodes->count;
    for (i = 0; i < p->nodeCount; i++) {
        GameNode *n = &nodes->node[i];

        p->nodes[i] = (struct PathNode *)n;
    }
    p->unk78 = func_80100C88((SVECTOR *)p->unk4);
    func_800FF004((U78 *)p);
}

INCLUDE_ASM("asm/main/nonmatchings/game_a", func_800FECB4);

INCLUDE_ASM("asm/main/nonmatchings/game_a", func_800FED80);

void func_800FF004(U78 *p) {
    s32 i;

    for (i = 0; i < p->unk78; i++) {
        p->unk4[i].unk2 = 0;
    }
}

INCLUDE_ASM("asm/main/nonmatchings/game_a", func_800FF040);

void func_800FF164(GamePath *p, s32 a, s32 b, PathDir *out) {
    Vec3 d;

    func_80125050(&p->pts[a].pos, &p->pts[b].pos, &d);
    out->dist = func_80125094(&d, 0);
    if (!d.vy) {
        d.vy = 1;
    }
    if (!out->dist) {
        out->dist = 1;
    }
    out->yaw = ratan2(d.vx, d.vy);
    out->pitch = -ratan2(d.vz, out->dist);
}

/* the point nearest to pos */
s32 func_800FF20C(GamePath *p, Vec3 *pos) {
    s32 best = 0x7FFFFFFF;
    s32 i, d;
    s32 r = 0;

    for (i = 0; i < p->count; i++) {
        d = func_80125094(pos, &p->pts[i].pos);
        if (d < best) {
            r = i;
            best = d;
        }
    }
    return r;
}

INCLUDE_ASM("asm/main/nonmatchings/game_a", func_800FF2B0);

INCLUDE_ASM("asm/main/nonmatchings/game_a", func_800FF380);

/* the middle of a node */
void func_800FF47C(GamePath *path, Vec3 *out, s32 i) {
    PathNode *n = path->nodes[i];

    out->vx = n->x + (n->w >> 1);
    out->vy = n->y + (n->h >> 1);
    out->vz = n->z;
}

INCLUDE_ASM("asm/main/nonmatchings/game_a", func_800FF4C8);

INCLUDE_ASM("asm/main/nonmatchings/game_a", func_800FF594);

INCLUDE_ASM("asm/main/nonmatchings/game_a", func_800FF710);

s32 func_800FF828(GamePath *path, Vec3 *pos) {
    s16 i = func_800FF594(path, pos);

    return path->nodes[i]->unk4C;
}

void func_800FF868(UDEC *p) {
    p->unkDEC = func_80100CBC(p);
}

void func_800FF890(U6C *p, s32 a, s32 b) {
    p->unk40 = b;
    p->unk38 = a;
    p->unk50 = 2;
    p->unk6C = 0;
    p->unk24 = 0;
    p->unk28 = 0;
    p->unk2C = 0;
}

INCLUDE_ASM("asm/main/nonmatchings/game_a", func_800FF8B8);

INCLUDE_ASM("asm/main/nonmatchings/game_a", func_800FF9C8);

INCLUDE_ASM("asm/main/nonmatchings/game_a", func_800FFB58);

INCLUDE_ASM("asm/main/nonmatchings/game_a", func_800FFF7C);

INCLUDE_ASM("asm/main/nonmatchings/game_a", func_80100228);

INCLUDE_ASM("asm/main/nonmatchings/game_a", func_801003CC);

s32 func_801004E4(UDEC2 *p) {
    GamePathPt *pt = p->path->pts + p->unk58;
    s32 node = pt->node;
    s32 n = func_800FF594(p->path, &p->car->pos);
    s32 r;

    if (n != node) {
        r = p->unk58;
    } else {
        r = func_801003CC(p, p->unk30, func_800FF2B0(p->path, &p->car->pos, n), n);
    }
    return r;
}

void func_8010058C(UDEC2 *p, Vec3 *out, s32 node) {
    s32 i;

    for (i = 0; i < 8; i++) {
        s16 k = func_800FF040(p->path, p->unk58, p->unk5A);
        GamePathPt *pt = &p->path->pts[k];

        if (pt->node == node) {
            func_801253C8(out, &pt->pos);
            return;
        }
    }
}

INCLUDE_ASM("asm/main/nonmatchings/game_a", func_80100630);

INCLUDE_ASM("asm/main/nonmatchings/game_a", func_8010085C);

INCLUDE_ASM("asm/main/nonmatchings/game_a", func_80100A28);

void func_80100BE0(GamePath *p, s32 n, s32 m) {
    s32 i, j;
    GamePathPt *pt = p->pts;
    Rec4B *q;

    for (i = 0; i < n; i++, pt++) {
        pt->unk1F = 0;
        pt->node = 0;
        pt->unk1E = 0;
        for (j = 0; j < 8; j++) {
            pt->link[j] = -1;
        }
        pt->unk1C = 0;
    }
    q = p->unk4;
    for (i = 0; i < m; i++) {
        q->unk0 = -1;
        q->unk2 = 0;
        q++;
    }
}

s32 func_80100C5C(Rec20 *p) {
    s32 n = 0;

    while (p->unk1C) {
        p++;
        n++;
    }
    return n;
}

s32 func_80100C88(SVECTOR *p) {
    s32 n = 0;

    while (((s16 *)p)[0] >= 0) {
        p = (SVECTOR *)((s16 *)p + 2);
        n++;
    }
    return n;
}

INCLUDE_ASM("asm/main/nonmatchings/game_a", func_80100CBC);

s32 func_80100E40(void) {
    return 17;
}

s32 func_80100E48(void) {
    return 13;
}

s32 func_80100E50(void) {
    return 27;
}

s32 func_80100E58(void) {
    return 19;
}

s32 func_80100E60(void) {
    return 1;
}

s32 func_80100E68(void) {
    return 11;
}

s32 func_80100E70(void) {
    return 9;
}

s32 func_80100E78(void) {
    return 12;
}

s32 func_80100E80(void) {
    return 10;
}

s32 func_80100E88(void) {
    return 10;
}

s32 func_80100E90(void) {
    return 4;
}

s32 func_80100E98(void) {
    return 7;
}

void func_80100EA0(Rec84 *p) {
    s32 i, j;

    for (i = 0; i < 27; i++, p++) {
        p->unk4A = 0;
        p->unk4C = -1;
        for (j = 0; j < 27; j++) {
            p->unk14[j] = 0;
            p->unk4E[j] = -1;
        }
    }
}

INCLUDE_ASM("asm/main/nonmatchings/game_a", func_80100EF0);

INCLUDE_ASM("asm/main/nonmatchings/game_a", func_80100FBC);

void func_80101144(U3EE *p, s32 v) {
    p->unk3CC = v;
}

void func_80101150(U3F4 *p, u32 i, Player *pl) {
    if (i < 2 && pl) {
        Player *o = p->players[i];

        if (o) {
            o->unk7CC = i;
            o->unk820 = 0;
        }
        p->players[i] = pl;
        o = p->players[i];
        o->unk7CC = i;
        o->unk820 = 1;
        func_801011E4((s32 *)p, i, p->unk0[i], 0);
        p->unk3F4[i] = 1;
    }
}

INCLUDE_ASM("asm/main/nonmatchings/game_a", func_801011E4);

void func_80101750(U3EE *p, s32 i, u8 v) {
    p->unk3EC[i] = v;
    p->unk98[i].unk100 = 1;
}

INCLUDE_ASM("asm/main/nonmatchings/game_a", func_80101780);

INCLUDE_ASM("asm/main/nonmatchings/game_a", func_80102710);

INCLUDE_ASM("asm/main/nonmatchings/game_a", func_801029F4);

INCLUDE_ASM("asm/main/nonmatchings/game_a", func_80102B34);

INCLUDE_ASM("asm/main/nonmatchings/game_a", func_80102E88);

INCLUDE_ASM("asm/main/nonmatchings/game_a", func_80102F48);

INCLUDE_ASM("asm/main/nonmatchings/game_a", func_801032C8);

INCLUDE_ASM("asm/main/nonmatchings/game_a", func_801033D8);

INCLUDE_ASM("asm/main/nonmatchings/game_a", func_80103528);

void func_801035E4(U3EE *p, s32 i) {
    if (i < 2) {
        p->unk3EE[i] ^= 1;
    }
}

INCLUDE_ASM("asm/main/nonmatchings/game_a", func_80103608);

INCLUDE_ASM("asm/main/nonmatchings/game_a", func_80103CE4);

INCLUDE_ASM("asm/main/nonmatchings/game_a", func_801057B8);

INCLUDE_ASM("asm/main/nonmatchings/game_a", func_80106E38);

INCLUDE_ASM("asm/main/nonmatchings/game_a", func_80107094);

INCLUDE_ASM("asm/main/nonmatchings/game_a", func_801072E0);

INCLUDE_ASM("asm/main/nonmatchings/game_a", func_80108650);

INCLUDE_ASM("asm/main/nonmatchings/game_a", func_80108A94);

void func_80108B74(U1460 *p, s32 i) {
    p->unk1460[i] = 0;
}

INCLUDE_ASM("asm/main/nonmatchings/game_a", func_80108B84);

INCLUDE_ASM("asm/main/nonmatchings/game_a", func_80108D60);

void func_8010935C(U3EE *p, s32 i) {
    p->unk3EE[i] = 1;
}

void func_80109370(U3EE *p, s32 i) {
    p->unk3EE[i] = 1 - p->unk3EE[i];
}

INCLUDE_ASM("asm/main/nonmatchings/game_a", func_8010938C);

INCLUDE_ASM("asm/main/nonmatchings/game_a", func_80109544);

INCLUDE_ASM("asm/main/nonmatchings/game_a", func_80109680);

INCLUDE_ASM("asm/main/nonmatchings/game_a", func_80109AEC);

INCLUDE_ASM("asm/main/nonmatchings/game_a", func_80109C40);

INCLUDE_ASM("asm/main/nonmatchings/game_a", func_80109F94);

INCLUDE_ASM("asm/main/nonmatchings/game_a", func_8010A208);

INCLUDE_ASM("asm/main/nonmatchings/game_a", func_8010A3B0);

INCLUDE_ASM("asm/main/nonmatchings/game_a", func_8010A558);

INCLUDE_ASM("asm/main/nonmatchings/game_a", func_8010A704);

INCLUDE_ASM("asm/main/nonmatchings/game_a", func_8010A888);

INCLUDE_ASM("asm/main/nonmatchings/game_a", func_8010AA84);

INCLUDE_ASM("asm/main/nonmatchings/game_a", func_8010ACF8);

INCLUDE_ASM("asm/main/nonmatchings/game_a", func_8010AED0);

INCLUDE_ASM("asm/main/nonmatchings/game_a", func_8010B048);

INCLUDE_ASM("asm/main/nonmatchings/game_a", func_8010B1CC);

INCLUDE_ASM("asm/main/nonmatchings/game_a", func_8010B344);

INCLUDE_ASM("asm/main/nonmatchings/game_a", func_8010B4EC);

void func_8010B5BC(Player *p, void *b) {
    if (func_80133040()) {
        if (p->unk3A8 == 1) {
            func_801072E0(p, b);
        } else {
            func_801057B8(p, b);
        }
    } else {
        func_80103CE4(p, b);
    }
}

void func_8010B62C(void *unused, s32 id, s32 level) {
    if (D_801C3FA8.unk8 >= level) {
        D_801C3FA8.unk0 = id;
        D_801C3FA8.unk10 = 100;
        D_801C3FA8.unk8 = level;
        D_801C3FA8.unk4 = D_801C34EC->unk12754;
        D_801C3FA8.unkC = 50;
    } else {
        D_801C3FA8.unk4 = id;
        D_801C3FA8.unkC = level;
    }
}

void func_8010B684(void) {
    if (--D_801C3FA8.unk10 <= 0 || D_801C3FA8.unkC < D_801C3FA8.unk8) {
        D_801C3FA8.unk10 = 100;
        D_801C3FA8.unk0 = D_801C3FA8.unk4;
        D_801C3FA8.unk8 = D_801C3FA8.unkC;
        if (!D_801C3FA8.unk0) {
            D_801C3FA8.unk0 = D_801C34EC->unk12754;
            D_801C3FA8.unk8 = 50;
        }
        D_801C3FA8.unk4 = D_801C34EC->unk12754;
        D_801C3FA8.unkC = 10;
    }
}

/* switch between the two screen splits */
void func_8010B71C(Player *p) {
    if (p->unk3A8 == 1) {
        viewCreate((ViewEnv *)func_80132ED4(), 2, 0);
        viewCreate((ViewEnv *)func_80133034(), 3, 1);
        p->unk3A8 = 2;
    } else {
        viewCreate((ViewEnv *)func_80132ED4(), 5, 0);
        viewCreate((ViewEnv *)func_80133034(), 6, 1);
        p->unk3A8 = 1;
    }
}

INCLUDE_ASM("asm/main/nonmatchings/game_a", func_8010B7C8);

INCLUDE_ASM("asm/main/nonmatchings/game_a", func_8010BCB0);

INCLUDE_ASM("asm/main/nonmatchings/game_a", func_8010C098);

INCLUDE_ASM("asm/main/nonmatchings/game_a", func_8010D5FC);

INCLUDE_ASM("asm/main/nonmatchings/game_a", func_8010D7D0);

INCLUDE_ASM("asm/main/nonmatchings/game_a", func_8010D9B0);

INCLUDE_ASM("asm/main/nonmatchings/game_a", func_8010DBC4);

INCLUDE_ASM("asm/main/nonmatchings/game_a", func_8010EB6C);

INCLUDE_ASM("asm/main/nonmatchings/game_a", func_8010ED2C);

INCLUDE_ASM("asm/main/nonmatchings/game_a", func_8010F3CC);

s32 func_8010F52C(void *unused, u8 *to, u8 *cur, u8 *on) {
    s32 t;

    if (*on) {
        t = *to;
    } else {
        t = 0x80;
    }
    *cur = func_80176CBC(*cur, t, 5);
    if (*cur == t && t != 0x80) {
        *on = 0;
    }
    return *cur != 0x80;
}

INCLUDE_ASM("asm/main/nonmatchings/game_a", func_8010F5B8);

INCLUDE_ASM("asm/main/nonmatchings/game_a", func_8010F6C0);

/* move what a has into b, at most as much as cancels it */
void func_8010F7A4(void *unused, s32 *a, s32 *b) {
    if (*b * *a >= 0) {
        if (__builtin_abs(*a) > __builtin_abs(*b)) {
            *a = *a - *b;
        } else {
            *a = 0;
        }
    }
    *b = *b + *a;
}

INCLUDE_ASM("asm/main/nonmatchings/game_a", func_8010F828);

void func_8010FCF0(Player *p, s32 v) {
    p->unk500 = v;
}

INCLUDE_ASM("asm/main/nonmatchings/game_a", func_8010FCFC);

INCLUDE_ASM("asm/main/nonmatchings/game_a", func_8010FDC4);

void func_8010FEB8(Player *p, Player *q) {
    Vec3 dir;

    func_8013FD30(p, 3, 2, 2);
    func_8013FD30(q, 4, 2, 2);
    if (q->unk7A4 < p->unkCC) {
        q->unk86 = 1;
        q->unk208.vy = q->unkCC;
        func_80125130((VECTOR *)func_80123488((Vec3 (*)[8])D_801C34EC, q->unk7C8, p->unk7C8), (VECTOR *)&dir);
        q->unk1FC.vz = dir.vz;
    }
}

INCLUDE_ASM("asm/main/nonmatchings/game_a", func_8010FF5C);

INCLUDE_ASM("asm/main/nonmatchings/game_a", func_80110FC8);

void func_80111068(U1122D0 *p, s32 v) {
    p->unk10 = v;
    p->unk4B = 0;
    func_801122A0(p);
    func_801122D0(p);
    func_80112308(p);
    func_80112338(p);
}

INCLUDE_ASM("asm/main/nonmatchings/game_a", func_801110B0);

INCLUDE_ASM("asm/main/nonmatchings/game_a", func_80111528);

INCLUDE_ASM("asm/main/nonmatchings/game_a", func_80111AC4);

INCLUDE_ASM("asm/main/nonmatchings/game_a", func_80111EC4);

void func_801122A0(U1122D0 *p) {
    p->unk24[0] = 0;
    p->unk24[1] = 0;
    p->unk24[2] = 0;
    p->unk24[3] = 0;
    p->unk24[4] = 0;
    p->unk24[5] = 0;
    p->unk24[6] = 0;
    p->unk2C = 0;
    p->unk0 = -1;
}

void func_801122D0(U1122D0 *p) {
    p->unk2D[0] = 0;
    p->unk2D[1] = 0;
    p->unk2D[2] = 0;
    p->unk2D[3] = 0;
    p->unk2D[4] = 0;
    p->unk2D[5] = 0;
    p->unk2D[6] = 0;
    p->unk2D[7] = 0;
    p->unk2D[8] = 0;
    p->unk4 = -1;
    p->unk4A = 0;
}

void func_80112308(U1122D0 *p) {
    p->unk36[0] = 0;
    p->unk36[1] = 0;
    p->unk36[2] = 0;
    p->unk36[3] = 0;
    p->unk36[4] = 0;
    p->unk36[5] = 0;
    p->unk36[6] = 0;
    p->unk36[7] = 0;
    p->unk8 = -1;
}

void func_80112338(U1122D0 *p) {
    p->unk3E[0] = 0;
    p->unk3E[1] = 0;
    p->unk3E[2] = 0;
    p->unk3E[3] = 0;
    p->unk3E[4] = 0;
    p->unk3E[5] = 0;
    p->unk3E[6] = 0;
    p->unk3E[7] = 0;
    p->unkC = -1;
}

void func_80112368(Player *p) {
    if (p) {
        p->unk254 |= 0x800;
    }
}

void func_80112388(void) {
    if (D_80180D1C.unk10) {
        func_80125518(&D_80180D1C.unk0, 0, -16, 8);
        D_80180D1C.unk8 = 50;
        D_80180D1C.unkF = 3;
        D_80180D1C.unkC = 16;
        D_80180D1C.unkE = 0;
        D_80180D1C.unkA = 0;
        D_80180D1C.unk10 = 0;
        D_80180D1C.unk11 = 2;
    }
}

void func_801123F8(void) {
    s32 i;

    func_8016B4CC(D_80180B3C, 20, &D_801C32A8);
    func_8016B4CC(D_80180C2C, 20, &D_801C32AC);
    D_80180D1C.unk10 = 1;
    func_80112388();
    for (i = 0; i < 20; i++) {
        func_8016B504(D_80180C2C, i, &D_801C32AC);
    }
}

INCLUDE_ASM("asm/main/nonmatchings/game_a", func_80112484);

INCLUDE_ASM("asm/main/nonmatchings/game_a", func_801125C4);

INCLUDE_ASM("asm/main/nonmatchings/game_a", func_801127C0);

INCLUDE_ASM("asm/main/nonmatchings/game_a", func_801129F4);

INCLUDE_ASM("asm/main/nonmatchings/game_a", func_80112DE0);

INCLUDE_ASM("asm/main/nonmatchings/game_a", func_80112ECC);

INCLUDE_ASM("asm/main/nonmatchings/game_a", func_8011305C);

INCLUDE_ASM("asm/main/nonmatchings/game_a", func_8011397C);

INCLUDE_ASM("asm/main/nonmatchings/game_a", func_80113D0C);

INCLUDE_ASM("asm/main/nonmatchings/game_a", func_8011425C);

/* a coordinate system for a model, added to the active list */
Car *dbInitCsForAModel(Obj *model) {
    Car *cs = csAlloc();

    func_80164168(cs);
    func_80164274(cs, model);
    return cs;
}

void func_801143B0(void) {
}

INCLUDE_ASM("asm/main/nonmatchings/game_a", func_801143B8);

void func_801161F8(s32 v) {
    D_801C3784 = v;
}

INCLUDE_ASM("asm/main/nonmatchings/game_a", func_80116204);

INCLUDE_ASM("asm/main/nonmatchings/game_a", func_801168B4);

void func_801174C8(UDEC2 *p, SVECTOR *rot) {
    func_80164F34(p->car->obj, &p->car->pos, rot, 20, 80);
    func_8013CAE0(D_801C34F4, 15, &p->car->pos);
    func_8011D5A0(&p->car->pos, 0, 31, 7, 12, 15, 0x49, 5, 0xC0, 6);
    p->car->unkC = 0;
}

INCLUDE_ASM("asm/main/nonmatchings/game_a", func_80117578);

INCLUDE_ASM("asm/main/nonmatchings/game_a", func_80117AEC);

INCLUDE_ASM("asm/main/nonmatchings/game_a", func_80117F80);

/* a random walk of up to 7 steps along the path */
s32 func_80118174(UDEC2 *p, s32 at) {
    s32 n = rand() & 7;
    s32 i;

    for (i = 0; i < n; i++) {
        at = func_800FF040(p->path, at, -1);
    }
    return at;
}

INCLUDE_ASM("asm/main/nonmatchings/game_a", func_801181F0);

INCLUDE_ASM("asm/main/nonmatchings/game_a", func_80118484);

INCLUDE_ASM("asm/main/nonmatchings/game_a", func_801187A0);

INCLUDE_ASM("asm/main/nonmatchings/game_a", func_80118980);

INCLUDE_ASM("asm/main/nonmatchings/game_a", func_80118D04);

INCLUDE_ASM("asm/main/nonmatchings/game_a", func_80118F78);

INCLUDE_ASM("asm/main/nonmatchings/game_a", func_801196F8);

INCLUDE_ASM("asm/main/nonmatchings/game_a", func_80119A4C);

void func_80119BBC(U309 *p) {
    p->unk309 = 1;
    p->unk2AC = 0;
    p->unk2B0 = p->unk38->unk24 + p->unk2E6;
    p->unk2B4 = 0;
    p->unk2B8 = 0;
}

INCLUDE_ASM("asm/main/nonmatchings/game_a", func_80119BF4);

INCLUDE_ASM("asm/main/nonmatchings/game_a", func_80119E24);

INCLUDE_ASM("asm/main/nonmatchings/game_a", func_80119F04);

INCLUDE_ASM("asm/main/nonmatchings/game_a", func_8011A0F4);

void func_8011A1D4(void) {
    D_801C32BC = 0;
    func_8011ADE4();
}

void func_8011A1F8(Obj *o, void *b) {
    if (OBJ_KIND(o) == 9) {
        func_8011A308(&D_80180D30[D_801C32BC], o, b);
        if (OBJ_TYPE(o) == 0x1FC) {
            D_801C32B8 = D_801C32BC;
        }
        D_801C32BC++;
    } else if (OBJ_KIND(o) == 0) {
        Rec32 *r = &D_80180D30[D_801C32B8];

        r->unk14 = o;
    }
}

void func_8011A2A8(Obj *a, Vec3 *b, s16 c, u16 d, s32 e) {
    func_8011A430(&D_80180D30[D_801C32BC], a, b, c, d, e);
    D_801C32BC++;
}

INCLUDE_ASM("asm/main/nonmatchings/game_a", func_8011A308);

void func_8011A430(Rec32 *r, Obj *o, Vec3 *pos, s16 c, u16 d, s32 e) {
    r->unk1C = c;
    r->unk1E = d;
    r->obj = o;
    r->unk18 = e;
    r->unk14 = 0;
    func_801253C8(&r->pos, pos);
    r->obj->hdr.f.unk2 = func_8012A0B8((U7D0 *)D_801C34F0, 27, (s32 *)r, (s32)&r->pos);
}

INCLUDE_ASM("asm/main/nonmatchings/game_a", func_8011A4AC);

void *func_8011ABF8(u8 *p) {
    return p + 4;
}

u8 func_8011AC00(Obj *o) {
    return o->unk10->hdr.f.unk2;
}

INCLUDE_ASM("asm/main/nonmatchings/game_a", func_8011AC14);

void func_8011ADE4(void) {
    s32 i;

    for (i = 0; i < 5; i++) {
        D_801C7030[i].unkF8 = 0x3E80 + i * 0x40;
        D_801C7030[i].unkFC = 0;
        D_801C7030[i].unkFE = i + 250;
        D_801C7030[i].unk103 = 0;
    }
}

INCLUDE_ASM("asm/main/nonmatchings/game_a", func_8011AE24);

INCLUDE_ASM("asm/main/nonmatchings/game_a", func_8011B0B0);

void func_8011B4F0(s32 i, SpriteSource *source) {
    s32 n = source->count;

    if (D_801C32C0 + n < 240) {
        grutilsParseSpriteRects(source, (SpriteRect *)&D_801834D8[D_801C32C0], n);
        D_801833E0[i].sub = n;
        D_801833E0[i].id = D_801C32C0;
        D_801C32C0 += n;
    }
}

INCLUDE_ASM("asm/main/nonmatchings/game_a", func_8011B57C);

void func_8011B7A4(s32 i, u8 *id, u8 *sub) {
    *id = D_801833E0[i].id;
    *sub = D_801833E0[i].sub;
}

INCLUDE_ASM("asm/main/nonmatchings/game_a", func_8011B7D4);

void func_8011B8DC(Unk3798 *p) {
    D_801C3798[p->unk2] = p;
    D_801C3798[p->unk2]->unk4 = 0;
}

void func_8011B918(u8 v, s32 i) {
    D_801C3798[i]->unk4 = v;
}

void func_8011B93C(u32 i) {
    if (i < 150) {
        func_8016B574(D_801823F0, i, &D_801C3788);
        func_8016B504(D_80182AF8, i, &D_801C378C);
    }
}

void func_8011B994(U3D *p) {
    s32 ok = 0;

    if (p && p->slot >= 0) {
        ok = p->slot < 20;
    }
    if (ok) {
        func_8016B574(D_80183200, p->slot, &D_801C3790);
        func_8016B504(D_801832F0, p->slot, &D_801C3794);
    }
}

Rec12 *func_8011BA28(s32 i) {
    return &D_801834D8[D_801833E0[i].id];
}

/* a point of a car (in bytes) in the world */
void func_8011BA5C(Vec3 *out, Car *car, s8 *at) {
    SVECTOR v;

    v.vx = at[0];
    v.vy = at[1];
    v.vz = at[2];
    mathMulTransVecShort(&car->mat, &v, (VECTOR *)out);
    out->vx = out->vx + car->pos.vx;
    out->vy = out->vy + car->pos.vy;
    out->vz = out->vz + car->pos.vz;
}

INCLUDE_ASM("asm/main/nonmatchings/game_a", func_8011BB04);

INCLUDE_ASM("asm/main/nonmatchings/game_a", func_8011BC6C);

void func_8011D3A4(s32 i, u8 v) {
    if (i != -1) {
        D_801C7580[i].unk55 = v;
        D_801C7580[i].unk24 |= 0x80;
    }
}

void func_8011D3E4(s32 i, u8 v) {
    D_801C7580[i].unk4E = v;
}

INCLUDE_ASM("asm/main/nonmatchings/game_a", func_8011D40C);

INCLUDE_ASM("asm/main/nonmatchings/game_a", func_8011D5A0);

INCLUDE_ASM("asm/main/nonmatchings/game_a", func_8011D704);

INCLUDE_ASM("asm/main/nonmatchings/game_a", func_8011D8AC);

INCLUDE_ASM("asm/main/nonmatchings/game_a", func_8011DA64);

INCLUDE_ASM("asm/main/nonmatchings/game_a", func_8011DDD0);

INCLUDE_ASM("asm/main/nonmatchings/game_a", func_8011E990);

void func_8011EDA0(Game *g) {
    s32 i;

    g->unk127E3 = 1;
    for (i = 0; i < 4; i++) {
        g->unk127AE[i] = 1;
        g->unk127B2[i] = 0;
        g->unk127B6[i] = 0;
        g->unk127BA[i] = 0;
        g->unk127C2[i] = 0;
        g->unk127BE[i] = 0;
        g->unk127C6[i] = 0;
    }
    g->unk12794 = 0;
    memset(g->players, 0, sizeof(g->players));
    memset(g->ais, 0, sizeof(g->ais));
}

INCLUDE_ASM("asm/main/nonmatchings/game_a", func_8011EE48);

INCLUDE_ASM("asm/main/nonmatchings/game_a", func_8011F698);

INCLUDE_ASM("asm/main/nonmatchings/game_a", func_8011FA30);

void func_8011FE2C(void) {
}

void func_8011FE34(Game *g, s32 i, s32 on) {
    Player *p;

    g->unk127B2[i] = on;
    g->unk127B6[i] = on;
    g->unk127BA[i] = on;
    g->unk127C2[i] = on;
    p = &g->players[i];
    p->unk19D = on;
    p->unk19E = !on;
    p->unk19F = on;
    p->unk1A1 = on;
    p->weapons.unk3E = on;
    if (on) {
        func_8012BCB0(&p->weapons, -1);
        p->weapons.unk40 = 2;
    } else {
        func_8012BFD0(&p->weapons);
    }
}

void func_8011FECC(Game *g, s32 i) {
    if (g->unk127B2[i]) {
        func_8011FE34(g, i, 1);
    } else if (g->unk127BA[i]) {
        func_8012BCB0(&g->players[i].weapons, -1);
    }
}

INCLUDE_ASM("asm/main/nonmatchings/game_a", func_8011FF4C);

INCLUDE_ASM("asm/main/nonmatchings/game_a", func_80120064);

INCLUDE_ASM("asm/main/nonmatchings/game_a", func_80120170);

void func_80120248(Game *g) {
    s32 i;

    for (i = 0; i < 4; i++) {
        g->unk127B2[i] = 0;
        g->unk127B6[i] = 0;
        g->unk127BA[i] = 0;
        g->unk127C2[i] = 0;
        g->unk127BE[i] = 0;
        g->unk127C6[i] = 0;
    }
}

INCLUDE_ASM("asm/main/nonmatchings/game_a", func_80120288);

void func_80120A00(Game *g) {
    s32 i;

    g->unk1270C = 0;
    for (i = 0; i < 8; i++) {
        g->unk1241C[i] = 0;
        g->unk1268C[i] = 0;
        g->unk126AC[i] = 0;
        g->unk126CC[i] = 0;
        g->unk126EC[i] = 0;
    }
}

void func_80120A48(Game *g) {
    s32 i;

    g->unk12728 = 0;
    for (i = 0; i < 4; i++) {
        g->unk1240C[i] = 0;
        g->unk12718[i] = -1;
        func_8012EEA0(&g->players[i]);
    }
}

void func_80120AD8(Game *g) {
    s32 i;

    g->unk12750 = 0;
    for (i = 0; i < 7; i++) {
        g->unk1243C[i] = 0;
        g->unk12734[i] = -1;
    }
    g->unk124D8 = 0;
    g->unk124DC = 0;
    func_801254DC(&g->unk7C8, 0, 0, 0);
    g->unk127E6 = 0;
    g->unk127AC = 0;
    g->unk127AD = 0;
    g->unk127A4 = 0;
}

INCLUDE_ASM("asm/main/nonmatchings/game_a", func_80120B68);

s32 func_80120EB4(Game *g, Vec3 *pos) {
    s32 r = g->unk1267C;

    if (g->unk12688 == 9) {
        if (pos->vy < 0) {
            r = __builtin_abs(pos->vy) / 4 + 0x230;
        } else if (pos->vy > 0x2F80) {
            r = 0x970;
        } else {
            r = pos->vy * 0x740 / 0x2F80 + 0x230;
        }
    }
    return r;
}

void func_80120F68(Game *g) {
    s32 i;

    for (i = 0; i < g->unk12728; i++) {
        func_8012EEA0(&g->players[i]);
    }
}

s32 func_80120FE0(u8 *p) {
    return (s16)func_800FED80(p + 0x15CC, 1);
}

INCLUDE_ASM("asm/main/nonmatchings/game_a", func_80121008);

INCLUDE_ASM("asm/main/nonmatchings/game_a", func_801211B4);

INCLUDE_ASM("asm/main/nonmatchings/game_a", func_801214D8);

void func_801215DC(Game *g, Car *cs, s32 b, s32 id) {
    g->unk1241C[g->unk1270C] = (s32)cs;
    g->unk1268C[g->unk1270C] = b;
    g->unk126CC[g->unk1270C] = id;
    g->focus.unk24[g->unk1270C] = 0;
    cs->unkC = 0;
    g->unk1270C++;
}

INCLUDE_ASM("asm/main/nonmatchings/game_a", func_80121664);

s32 func_801216F0(Game *g, s32 id) {
    s32 r = -1;
    s32 i;

    for (i = 0; i < g->unk12728; i++) {
        if (g->unk12718[i] == id) {
            r = i;
            break;
        }
    }
    return r;
}

s32 func_80121748(Game *g, s32 id) {
    s32 r = -1;
    s32 i;

    for (i = 0; i < g->unk12750; i++) {
        if (g->unk12734[i] == id) {
            r = i;
            break;
        }
    }
    return r;
}

INCLUDE_ASM("asm/main/nonmatchings/game_a", func_801217A0);

INCLUDE_ASM("asm/main/nonmatchings/game_a", func_80121938);

INCLUDE_ASM("asm/main/nonmatchings/game_a", func_80121A00);

INCLUDE_ASM("asm/main/nonmatchings/game_a", func_80121C44);

INCLUDE_ASM("asm/main/nonmatchings/game_a", func_80121E70);

INCLUDE_ASM("asm/main/nonmatchings/game_a", func_8012208C);

INCLUDE_ASM("asm/main/nonmatchings/game_a", func_8012224C);

void func_80122398(Game *g) {
    Camera *cam = &g->camera;
    Player *p;

    g->unk127E1 = 0;
    g->unk1275C = 180;
    p = cam->unk330;
    if (p && p->unk7B8 == 1) {
        func_80121E70(g, p, 0x12);
    }
}

INCLUDE_ASM("asm/main/nonmatchings/game_a", func_801223FC);

INCLUDE_ASM("asm/main/nonmatchings/game_a", func_8012277C);

INCLUDE_ASM("asm/main/nonmatchings/game_a", func_80122904);

INCLUDE_ASM("asm/main/nonmatchings/game_a", func_80122C74);

/* the player with the most of unk10C */
Player *func_80122E88(Game *g) {
    Player *r;

    if (!g->unk7D8) {
        Camera *c = &g->camera;

        r = c->unk330;
    } else {
        s32 best = 0;
        s32 i;

        r = 0;
        for (i = 0; i < g->unk12728; i++) {
            if ((g->players + i)->unk10C > best) {
                r = g->players + i;
                best = (g->players + i)->unk10C;
            }
        }
    }
    return r;
}

INCLUDE_ASM("asm/main/nonmatchings/game_a", func_80122F24);

INCLUDE_ASM("asm/main/nonmatchings/game_a", func_80123058);

INCLUDE_ASM("asm/main/nonmatchings/game_a", func_8012313C);

s32 func_801233B4(Game *g, s32 id) {
    s32 r = -1;
    s32 i;

    for (i = 0; i < g->unk1270C; i++) {
        if (g->unk126CC[i] == id) {
            r = i;
            break;
        }
    }
    return r;
}

s32 func_8012340C(Game *g, s32 id) {
    s32 r = -1;
    s32 i;

    for (i = 0; i < g->unk1270C; i++) {
        if (g->unk1241C[i] == id) {
            r = i;
            break;
        }
    }
    return r;
}

s32 func_80123464(Game *g, s32 i, s32 j) {
    return g->unk12500[i][j];
}

Vec3 *func_80123488(Vec3 (*tab)[8], s32 i, s32 j) {
    return &tab[i][j];
}

INCLUDE_ASM("asm/main/nonmatchings/game_a", func_801234AC);

INCLUDE_ASM("asm/main/nonmatchings/game_a", func_80123568);

s32 func_80123630(Game *g, s32 id) {
    s32 i;
    s32 r = 0;

    for (i = 0; i < g->unk1278C; i++) {
        if (g->unk12764[i] == id) {
            r = g->unk12654[i];
            break;
        }
    }
    return r;
}

INCLUDE_ASM("asm/main/nonmatchings/game_a", func_80123694);

INCLUDE_ASM("asm/main/nonmatchings/game_a", func_8012376C);

INCLUDE_ASM("asm/main/nonmatchings/game_a", func_80123878);

INCLUDE_ASM("asm/main/nonmatchings/game_a", func_80123940);

INCLUDE_ASM("asm/main/nonmatchings/game_a", func_80123A68);

INCLUDE_ASM("asm/main/nonmatchings/game_a", func_80123E88);

INCLUDE_ASM("asm/main/nonmatchings/game_a", func_801241AC);

INCLUDE_ASM("asm/main/nonmatchings/game_a", func_8012430C);

/* the far corner opposite to a player */
void func_80124480(Game *g, s32 i, Vec3 *out) {
    out->vx = 16000;
    out->vy = 16000;
    out->vz = 3200;
    if ((g->players + i)->unk1E4.vx > 0) {
        out->vx = -out->vx;
    }
    if ((g->players + i)->unk1E4.vy > 0) {
        out->vy = -out->vy;
    }
}

/* the player or computer player i */
Player *func_801244FC(Game *g, s32 i) {
    if (g->focus.unk24[i] == 1) {
        Player *p = g->players;

        return &p[g->unk126EC[i]];
    } else {
        AiPlayer *a = g->ais;

        return &a[g->unk126EC[i]].p;
    }
}

INCLUDE_ASM("asm/main/nonmatchings/game_a", func_80124584);

INCLUDE_ASM("asm/main/nonmatchings/game_a", func_8012468C);

INCLUDE_ASM("asm/main/nonmatchings/game_a", func_80124820);

u8 func_80124A30(Game *g, s32 id, s32 *out) {
    u8 found = 0;
    s32 i;

    for (i = 0; i < g->unk1270C; i++) {
        if (g->unk1241C[i] == id) {
            found = 1;
            *out = i;
            break;
        }
    }
    return found;
}

s32 func_80124A94(Game *g, s32 id, s32 *out) {
    u8 found = 0;
    s32 i;

    for (i = 0; i < g->unk1270C; i++) {
        if (g->unk126CC[i] == id) {
            found = 1;
            *out = i;
            break;
        }
    }
    return found;
}

INCLUDE_ASM("asm/main/nonmatchings/game_a", func_80124AF8);

INCLUDE_ASM("asm/main/nonmatchings/game_a", func_80124B80);

/* the path point nearest to v */
void func_80124C4C(Game *g, Vec3 *v, Vec3 *out) {
    GamePath *path = &g->path;

    func_801253C8(out, &path->pts[func_800FF2B0(path, v, func_800FF594(path, v))].pos);
}

Focus *func_80124CBC(Game *g) {
    Focus *f = &g->focus;

    memset(f, 0, 0x24);
    return f;
}

INCLUDE_ASM("asm/main/nonmatchings/game_a", func_80124CF4);

INCLUDE_ASM("asm/main/nonmatchings/game_a", func_80124DAC);

void func_80124F78(SVECTOR *a, Vec3 *b, Vec3 *out) {
    out->vx = a->vx + b->vx;
    out->vy = a->vy + b->vy;
    out->vz = a->vz + b->vz;
}

void func_80124FC8(Vec3 *a, Vec3 *b, Vec3 *out) {
    out->vx = a->vx + b->vx;
    out->vy = a->vy + b->vy;
    out->vz = a->vz + b->vz;
}

void func_8012500C(SVECTOR *a, SVECTOR *b, SVECTOR *out) {
    out->vx = a->vx + b->vx;
    out->vy = a->vy + b->vy;
    out->vz = a->vz + b->vz;
}

void func_80125050(Vec3 *from, Vec3 *to, Vec3 *out) {
    out->vx = to->vx - from->vx;
    out->vy = to->vy - from->vy;
    out->vz = to->vz - from->vz;
}

INCLUDE_ASM("asm/main/nonmatchings/game_a", func_80125094);

INCLUDE_ASM("asm/main/nonmatchings/game_a", func_801250C8);

void func_801250FC(Vec3 *from, Vec3 *to, VECTOR *out) {
    Vec3 d;

    func_80125050(from, to, &d);
    func_80125130((VECTOR *)&d, out);
}

/* pitch and yaw of a direction */
void func_80125130(VECTOR *in, VECTOR *out) {
    Vec3 zero;
    s32 dist;

    zero.vx = zero.vy = zero.vz = 0;
    dist = func_8016FEA4((Vec3 *)in, &zero);
    if (!in->vy) {
        in->vy = 1;
    }
    if (!dist) {
        dist = 1;
    }
    out->vx = -ratan2(in->vz, dist);
    out->vy = 0;
    out->vz = ratan2(in->vx, in->vy);
}

void func_801251C0(void *a, void *b) {
    VECTOR w;
    VECTOR v;

    func_80125420(&v, a);
    func_80125130(&v, &w);
    func_801253F4(b, &w);
}

INCLUDE_ASM("asm/main/nonmatchings/game_a", func_80125214);

void func_8012538C(void *a, void *b) {
    VECTOR v;

    func_80125420(&v, a);
    func_80125214(&v, b);
}

void func_801253C8(Vec3 *dst, Vec3 *src) {
    dst->vx = src->vx;
    dst->vy = src->vy;
    dst->vz = src->vz;
}

void func_801253F4(void *b, VECTOR *in) {
    SVECTOR *out = (SVECTOR *)b;

    out->vx = in->vx;
    out->vy = in->vy;
    out->vz = in->vz;
}

void func_80125420(VECTOR *out, void *a) {
    SVECTOR *in = (SVECTOR *)a;

    out->vx = in->vx;
    out->vy = in->vy;
    out->vz = in->vz;
}

void func_80125464(SVECTOR *dst, SVECTOR *src) {
    dst->vx = src->vx;
    dst->vy = src->vy;
    dst->vz = src->vz;
}

void func_80125490(s32 *dst, s32 *src) {
    memCopyWords(dst, src, 8);
}

/* clamp to [-limit, limit] */
s32 func_801254B0(s32 v, s32 limit) {
    if (v < -limit) {
        v = -limit;
    } else if (v > limit) {
        v = limit;
    }
    return v;
}

void func_801254DC(Vec3 *v, s32 x, s32 y, s32 z) {
    v->vx = x;
    v->vy = y;
    v->vz = z;
}

void func_801254F0(Vec3 *v) {
    v->vx = 0;
    v->vy = 0;
    v->vz = 0;
}

void func_80125504(SVECTOR *v) {
    v->vx = 0;
    v->vy = 0;
    v->vz = 0;
}

void func_80125518(SVECTOR *v, s16 x, s16 y, s16 z) {
    v->vx = x;
    v->vy = y;
    v->vz = z;
}

INCLUDE_ASM("asm/main/nonmatchings/game_a", func_8012552C);

INCLUDE_ASM("asm/main/nonmatchings/game_a", func_801256B0);

INCLUDE_ASM("asm/main/nonmatchings/game_a", func_801258F4);

INCLUDE_ASM("asm/main/nonmatchings/game_a", func_80125990);

void func_80125AC4(Game *g, Car *cs) {
    g->unk122C8 = cs;
    g->unk122C8->unkC = 0;
}

void func_80125AE4(Game *g, s32 v) {
    g->unk122CC = v;
}

void func_80125AF8(Game *g) {
    s32 i;

    g->unk12320 = 0;
    g->unk12355 = -1;
    if (g->unk7D8 == 5) {
        g->unk12318 = 1250;
        g->unk1231C = 250;
    } else {
        g->unk12318 = 2500;
        g->unk1231C = 500;
    }
    for (i = 0; i < 16; i++) {
        g->unk12344[i] = 0;
    }
}

INCLUDE_ASM("asm/main/nonmatchings/game_a", func_80125B64);

INCLUDE_ASM("asm/main/nonmatchings/game_a", func_80125CD8);

INCLUDE_ASM("asm/main/nonmatchings/game_a", func_80125DA4);

INCLUDE_ASM("asm/main/nonmatchings/game_a", func_801260E4);

INCLUDE_ASM("asm/main/nonmatchings/game_a", func_80126250);

INCLUDE_ASM("asm/main/nonmatchings/game_a", func_801268A0);

s32 func_80126D8C(Game *g, Vec3 *pos) {
    s32 i;
    s32 best = func_801250C8(pos, &((Car *)g->unk6220.vals[0xE4])->pos);
    Stats *st;

    i = 1;
    st = &g->unk6220;
    while (i < st->count) {
        s32 d = func_801250C8(pos, &((Car *)g->unk6220.vals[0xE4])->pos);

        if (d < best) {
            best = d;
        }
        i++;
    }
    return best;
}

s32 func_80126E2C(Game *g, s32 kind) {
    if (g->unk7D8 == 1 || g->unk7D8 == 3) {
        if (kind == 4 || kind == 10) {
            return 1;
        }
    }
    return 0;
}

INCLUDE_ASM("asm/main/nonmatchings/game_a", func_80126E7C);

INCLUDE_ASM("asm/main/nonmatchings/game_a", func_80126F0C);

void func_80126FA4(Game *g) {
    Camera *cam = &g->camera;
    Player *p = cam->unk330;

    if (p) {
        func_8014936C(p);
    }
    func_80140BBC(cam, &g->path);
    func_80179904(&g->unk10DE4);
}

INCLUDE_ASM("asm/main/nonmatchings/game_a", func_8012700C);

void func_80127108(SpriteSource *source, u16 unk12, u16 unkE) {
    SpritePrim *prim = (SpritePrim *)source->prims;
    s32 n;

    for (n = source->count; n; n--) {
        prim->unkE = unkE;
        prim->unk12 = unk12;
        prim = (SpritePrim *)((u32 *)prim + (prim->len >> 4));
    }
}

INCLUDE_ASM("asm/main/nonmatchings/game_a", func_80127148);

/* a number for (a, b), given out the first time it's asked for */
u8 func_80127230(s32 a, s32 b) {
    u8 *p = &D_8018456C[a][b];

    if (*p == 0xFF) {
        *p = D_801C32D4;
        D_801C32D4++;
    }
    return *p;
}

INCLUDE_ASM("asm/main/nonmatchings/game_a", func_80127284);

INCLUDE_ASM("asm/main/nonmatchings/game_a", func_80127344);

INCLUDE_ASM("asm/main/nonmatchings/game_a", func_801274CC);

INCLUDE_ASM("asm/main/nonmatchings/game_a", func_801277B4);

INCLUDE_ASM("asm/main/nonmatchings/game_a", func_80127DC4);

INCLUDE_ASM("asm/main/nonmatchings/game_a", func_80127F18);

INCLUDE_ASM("asm/main/nonmatchings/game_a", func_80127FD0);

INCLUDE_ASM("asm/main/nonmatchings/game_a", func_80128B24);

void func_80128E80(Player *p, U4C *q) {
    q->unk4C = 1;
    q->unk34 = 10;
    q->unk3A = q->unk8;
    q->unk36 = p->unk244.vz / p->unk7D4;
    q->unk3C = -1;
    q->unk38 = 0;
}

INCLUDE_ASM("asm/main/nonmatchings/game_a", func_80128EF0);

void func_801296F8(Marker *m) {
    if (m->unk16 > 0 && m->unk18) {
        func_80129AAC(m);
    }
}

void func_80129740(Marker *m) {
    m->unk10 = 0;
    func_801254DC(&m->pos, 0, 0, 0);
    m->unk16 = 0;
    m->unk18 = 0;
}

void func_80129780(Marker *m, Vec3 *pos) {
    D_801C34EC->unk123F0++;
    m->unk10 = 1;
    m->pos.vx = pos->vx;
    m->pos.vy = pos->vy;
    m->pos.vz = pos->vz;
}

INCLUDE_ASM("asm/main/nonmatchings/game_a", func_801297D4);

INCLUDE_ASM("asm/main/nonmatchings/game_a", func_801298E0);

INCLUDE_ASM("asm/main/nonmatchings/game_a", func_80129AAC);

INCLUDE_ASM("asm/main/nonmatchings/game_a", func_80129E1C);

void func_8012A088(U7D0 *p) {
    s32 i;

    for (i = 0; i < 250; i++) {
        p->unk0[i] = 0;
        p->unk3E8[i] = 0;
    }
    p->unk7D0 = 2;
}

s32 func_8012A0B8(U7D0 *p, s32 a, s32 *b, s32 c) {
    p->unk3E8[p->unk7D0] = a;
    p->unk0[p->unk7D0] = b;
    if (b) {
        *p->unk0[p->unk7D0] = c;
    }
    p->unk7D0++;
    return p->unk7D0 - 1;
}

void func_8012A120(s32 **tab, s32 i, s32 *p, s32 v) {
    tab += i;
    *tab = p;
    **tab = v;
}

s32 func_8012A140(Rec14 *p, s32 i) {
    return p->unk0[i];
}

INCLUDE_ASM("asm/main/nonmatchings/game_a", func_8012A154);

INCLUDE_ASM("asm/main/nonmatchings/game_a", func_8012A3F0);

void func_8012A578(UPl18 *p) {
    switch (p->player->unk7C0) {
    case 0x50:
    case 0xA0:
    case 0xB0:
        p->unk18 = 1200;
        break;
    case 0xF0:
        p->unk18 = 300;
        break;
    default:
        p->unk18 = 1500;
        break;
    }
}

INCLUDE_ASM("asm/main/nonmatchings/game_a", func_8012A5F0);

INCLUDE_ASM("asm/main/nonmatchings/game_a", func_8012AF9C);

void func_8012B084(Weapons *w, s32 i) {
    w->unk43[i] = 0;
}

INCLUDE_ASM("asm/main/nonmatchings/game_a", func_8012B094);

INCLUDE_ASM("asm/main/nonmatchings/game_a", func_8012B180);

INCLUDE_ASM("asm/main/nonmatchings/game_a", func_8012B878);

INCLUDE_ASM("asm/main/nonmatchings/game_a", func_8012B9AC);

void *func_8012BCA8(void *p) {
    return p;
}

/* n of every weapon */
void func_8012BCB0(Weapons *w, s8 n) {
    s32 i;

    if (n == -1) {
        w->unk28 = 1000;
    }
    for (i = 0; i < 9; i++) {
        func_8012BD20(w, i, n);
    }
}

void func_8012BD20(Weapons *w, s32 i, s32 n) {
    w->unk43[i] = n;
}

/* shots of all the weapons together; 1000 when one has no limit */
s32 func_8012BD30(Weapons *w) {
    s32 n = 0;
    s32 i;

    for (i = 1; i < 9; i++) {
        if (w->unk43[i] < 0) {
            n = 1000;
            break;
        }
        n += w->unk43[i];
    }
    return n;
}

INCLUDE_ASM("asm/main/nonmatchings/game_a", func_8012BD80);

void func_8012BF88(void *p, s32 kind, Window8 *win) {
    win->x = 800;
    win->y = 240;
    win->w = 227;
    win->h = 0;
    win->unk8 = 0;
    if (kind == 53) {
        win->x = 1200;
        win->y = 400;
        win->w = 56;
    }
}

INCLUDE_ASM("asm/main/nonmatchings/game_a", func_8012BFD0);

INCLUDE_ASM("asm/main/nonmatchings/game_a", func_8012C1BC);

INCLUDE_ASM("asm/main/nonmatchings/game_a", func_8012C290);

INCLUDE_ASM("asm/main/nonmatchings/game_a", func_8012C3BC);

INCLUDE_ASM("asm/main/nonmatchings/game_a", func_8012C55C);

INCLUDE_ASM("asm/main/nonmatchings/game_a", func_8012C64C);

void func_8012CCFC(U33 *p, u8 v) {
    p->unk33 = v;
    p->unk4 = 0;
}

INCLUDE_ASM("asm/main/nonmatchings/game_a", func_8012CD0C);

/* use one shot of weapon i */
void func_8012CDF4(Weapons *w, s8 i) {
    if (w->unk43[i] != -1) {
        w->unk43[i]--;
        if (w->unk43[i] <= 0) {
            func_8012B084(w, i);
            func_8012B094(w, 1);
        }
    }
}

s32 func_8012CE70(Weapons *w) {
    s32 found = 0;
    s32 i;

    for (i = 1; i < 9; i++) {
        if (w->unk4C[i]) {
            found = 1;
            break;
        }
    }
    return found;
}

/* a weapon in use, looked for from a random one */
s32 func_8012CEA8(Weapons *w) {
    s32 r = -1;
    s32 k = rand() & 7;
    s32 i;

    for (i = 1; i < 9; i++) {
        if (w->unk4C[k]) {
            r = k;
            break;
        }
        k++;
        if (k >= 9) {
            k = 1;
        }
    }
    return r;
}

} /* extern "C" */
