#include "main.h"

extern "C" {

/* this file's own variables: defined here, so reached through $gp */
s32 D_801C32B8;
s32 D_801C32BC;
s32 D_801C32C0;
s16 D_801C32CC;
s32 D_801C32D4;
u16 D_801C32D8;
s32 D_801C32DC;
s32 D_801C3720;
s32 D_801C3724;
static Obj *D_801C3758[2];
static U2 *D_801C3760[2];
static U2 *D_801C3768[2];
static Car *D_801C3770[2];
U2 *D_801C3778;
U2 *D_801C377C;
s32 D_801C3780;
s32 D_801C3784;
s32 D_801C3794;
s32 D_801C37A4;
s32 D_801C37AC;
s32 D_801C37B0;
s32 D_801C37B4;
s32 D_801C37B8;
s32 D_801C37C0;
s32 D_801C37C4;

void func_800F56B0(UDEC *a, Car *car, s16 id, s32 kind, void *path, s32 n) {
    a->unk7B8 = 2;
    a->unk738 = car;
    a->unk750 = -1;
    a->unk7C0 = kind;
    a->unk7C4 = n;
    a->unk7C8 = func_801233B4(D_801C34EC, n);
    a->unk7D0 = id;
    a->unk860 = 200;
    func_8012A120((s32 **)D_801C34F0, n, (s32 *)a, (s32)&a->unk1E4);
    func_800FF890(a != 0 ? (U6C *)&a->unk4 : 0, (s32)a->unk738, (s32)path);
    a->unk4 = 0;
    a->unk894 = -1;
    a->unk93B = 0;
    a->unk8B8 = 0;
    a->unk8D0 = 0;
    a->score = 0;
    a->unk62 = func_800FED80(path, 1);
    func_800FF8B8(a != 0 ? (UDEC2 *)&a->unk4 : 0, a->unk62);
    func_80125420((VECTOR *)&a->unk1F0, &a->unk738->rot);
    func_801253C8(&a->unk1E4, &a->unk738->pos);
    a->unk1E4.vz -= a->unk16C;
    a->unk77C = 420;
    a->unk8D8 = 1680;
    func_80142918(a);
    func_800F587C(a);
    a->unk15E = a->unk15C;
    if (a->unk7C0 == 0xD0) {
        D_801C3724 = 0;
        a->unk19E = 0;
        D_801C3720 = 0;
        a->unk3C->unk8 = 0;
        a->unk3C->unk9 = 0;
        a->unk3C->unkA = 0;
    }
    func_8014645C((Player *)a);
    a->unk947 = 1;
}

INCLUDE_ASM("asm/main/nonmatchings/game_a", func_800F587C);

INCLUDE_ASM("asm/main/nonmatchings/game_a", func_800F5E1C);

void func_800F5EBC(UDEC *a) {
    PathTurn s;
    s32 busy;

    func_80144EC0((Player *)a);
    a->unk84 = 0;
    a->unk920 += a->unk7D4;
    if (a->unk8B != 0) {
        a->unk920 = 0;
    }
    func_800F6010(a);
    func_800F6340(a);
    func_800F840C(a);
    func_800FD138(a);
    busy = (a->unk537 != 0 || a->unk538 != 0) && a->unk7A4 > a->unkC8;
    if (!busy) {
        if (a->unk6E != 0) {
            func_800F836C(a);
        } else if (a->unk944 != 0) {
            func_801250FC(&a->unk1E4, a->unk34, &s);
            a->step.yaw = s.yaw;
            func_80144FF8(a, a->step.yaw);
        } else {
            func_80100630(UdecFollower(a));
        }
    }
    if (a->unk7C0 == 0xD0 && D_801C3724 == 0) {
        func_800FD29C(a);
    }
}

void func_800F6010(UDEC *a) {
    VECTOR ang;
    s32 i, n, on, d;

    a->unk78C = func_80123464(D_801C34EC, a->unk7C8, a->unk884);
    a->unk788 = func_80123464(D_801C34EC, a->unk7C8, a->unk888);
    a->unk931 = 0;
    a->unk932 = 0;
    a->unk945 = a->unk78C < 4000;
    if (a->unk829 == 0) {
        a->unk88C += a->unk7D4;
    }
    func_80125130((VECTOR *)func_80123488(D_801C34EC->unk0, a->unk7C8, a->unk884), &ang);
    a->unk868 = ang.vz - ((Car *)a->unk40)->rot.vz;
    mathBoundAngle(&a->unk868);
    func_80125130((VECTOR *)func_80123488(D_801C34EC->unk0, a->unk884, a->unk7C8), &ang);
    a->unk86C = ang.vz - a->unk1F8;
    mathBoundAngle(&a->unk86C);
    a->unk870 = ang.vx - a->unk1F0;
    mathBoundAngle(&a->unk870);
    if (a->unk78C < 4800) {
        if (a->unk78C < 1600) {
            a->unk931 = 1;
        }
        if (ABS(a->unk868) < 853) {
            a->unk932 = 1;
            a->unk931 = 1;
            goto near;
        }
    }
    if (a->unk928 != 0) {
        a->unk928--;
    }
near:
    on = a->unk58 < 7 || a->unk8D != 0;
    if (!on) {
        a->unk85C = (s16)((u16 *)a->unk44->nodes[a->unk44->pts[a->unk5C].node])[0x25];
        if (func_80125094(&a->unk1E4, a->unk34) < a->step.dist) if (__builtin_abs(a->unk1E4.vz - a->unk34->vz) > 240) {
            a->unk85C = 0;
        }
    } else {
        a->unk85C = 0;
    }
    a->unk878 = a->unk788;
    a->unk8DC = 0;
    n = D_801C34EC->unk12728;
    i = 1;
    if (n > 1) {
        while (1) {
            Player *p;

            if (!(i < n)) {
                break;
            }
            p = &D_801C34EC->players[i];
            d = func_80123464(D_801C34EC, a->unk7C8, p->unk7C8);
            if (d < a->unk878) {
                a->unk8DC = p->unk7D0;
                a->unk878 = d;
            }
            i++;
        }
    }
}

void func_800F6340(UDEC *a) {
    s32 on;

    if (a->unk7C0 >= 0xD0) {
        a->unk780 += a->unk7D4;
        if (a->unk780 > 1200) {
            Player *p;

            a->unk8 = 3;
            a->unk58 = 18;
            p = func_80122E88(D_801C34EC);
            if (p != 0) {
                func_800F5E1C(a, p->unk738);
                a->unk780 = 0;
            }
        }
    } else {
        if (a->unk82A != 0) {
            func_800F7A58(a);
        }
        a->unk780 += a->unk7D4;
        if (a->unk942 != 0) {
            func_800F65F4(a);
        } else {
            func_800F6974(a);
        }
        if (a->unk82B != 0) {
            a->unk808 -= a->unk7D4;
            on = a->unk808 <= 0 || a->unk73C == 0;
            if (on) {
                a->unk808 = 0;
                a->unk82B = 0;
                a->unk73C = 0;
                a->unk780 = a->unk784 + 1;
            } else if (a->unk58 != 18) {
                a->unk8 = 3;
                a->unk58 = 18;
                a->unk34 = &a->unk73C->pos;
                if (a->unk73C == (Car *)a->unk40) {
                    UdecFollower(a)->unk6C = 1;
                } else {
                    UdecFollower(a)->unk6C = 0;
                }
            }
        }
    }
    on = a->unk6A == 0 && a->unk822 == 0 && a->unk6F != 0;
    if (on) {
        func_800F7EE0(a);
    }
    if (a->unk58 != a->unk8BC) {
        a->unk93B = 0;
        a->unk8BC = a->unk58;
        a->pad943[0] = 0;
    }
    a->unk938 = 0;
    if (D_801C34EC->unk12688 > 0) {
        on = a->unk58 >= 11 || a->unk878 < 3200;
        if (on && a->unk7B0 < a->step.dist) {
            Weapons *w = &a->weapons;

            if (w->unk28 > 166) {
                a->unk938 = 1;
            }
        }
    }
}

INCLUDE_ASM("asm/main/nonmatchings/game_a", func_800F65F4);

INCLUDE_ASM("asm/main/nonmatchings/game_a", func_800F6974);

void func_800F6D3C(UDEC *a, s32 i) {
    Vec3 pos;
    s32 flee;

    a->unk66 = func_800F6E14(a, i, &pos);
    a->unk8 = 3;
    a->unk58 = 14;
    a->unk780 = 0;
    a->unk900 = func_800FF2B0(a->unk44, &pos, a->unk66);
    a->unk34 = &a->unk44->pts[a->unk900].pos;
    UdecFollower(a)->unk6C = 0;
    func_800F7EA8(a);
    flee = a->unk951 != 0 && (rand() & 1);
    if (flee) {
        a->unk58 = 16;
        a->unk34 = &((Car *)a->unk40)->pos;
        UdecFollower(a)->unk6C = 1;
    }
}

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

void func_800F7EE0(UDEC *a) {
    if (a->unk58 == 18 && a->unk78C < a->unk85C * 2) {
        Vec3 *pos = &a->unk844;

        if (func_801250C8(a->unk34, pos) > 800) {
            func_801253C8(pos, a->unk34);
            if (a->unk78C < func_801250C8(a->unk34, &a->unk44->pts[a->unk5C].pos)) {
                a->unk941 = 1;
                a->unk8EC = 420;
            }
        }
    }
}

s32 func_800F7F9C(UDEC *a) {
    s32 r = 0;

    if (D_801C34EC->unk7D4 > 0) {
        if (a->unk10C < a->unk110 >> 1) {
            if (a->score < 1000) {
                func_800F81F8(a);
            }
            if (a->score >= 1000) {
                Vec3 *q = func_801297D4(D_801C34EC, &a->unk1E4, 1000, &a->unk8E0);

                if (q != 0) {
                    r = 1;
                    a->unk34 = q;
                    a->unk8 = 3;
                    a->unk58 = 8;
                    a->unk918 = 0;
                }
            }
            if (r == 0) {
                if (func_8012BD30(&a->weapons) >= 2) {
                    a->unk8 = 3;
                    a->unk58 = 9;
                    func_80124480(D_801C34EC, a->unk8DC, &a->unk72C);
                    if ((rand() & 3) == 1) {
                        a->unk72C.vx = -a->unk72C.vx;
                    } else if ((rand() & 3) == 1) {
                        a->unk72C.vy = -a->unk72C.vy;
                    }
                    a->unk34 = &a->unk72C;
                    func_8012E544(a->unk34, &a->unk72C, 0, 1);
                    r = 1;
                }
            }
        }
    }
    return r;
}

void func_800F810C(UDEC *a) {
    s32 i, n;

    if (a->unk88C > 1800) {
        if (a->unk820 == 0 && (D_801C34EC->unk7D8 != 0 || func_8012BD30(&a->weapons) < D_801C34EC->unk12688 * 2)) {
            n = D_801C34EC->unk7D4 + 1;
            for (i = 0; i < n; i++) {
                func_8012C3BC(&a->weapons, 2);
            }
        }
        a->unk58 = 0;
    }
}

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

static inline Rec1C *GameRec1C(Game *g, s16 i) { return &g->unk12380[i]; }

void func_800F82AC(UDEC *a) {
    if (D_801C34EC->unk7D8 != 0) {
        s32 step = a->unk110 >> 3;

        if (GameRec1C(D_801C34EC, a->unk8E0) != 0) {
            while (a->score > 0 && a->unk10C < a->unk110) {
                a->score -= 1000;
                if (a->score < 0) {
                    a->score = 0;
                }
                a->unk10C += step;
            }
        }
    }
}

void func_800F836C(UDEC *p) {
    p->unkAD = 1;
    func_800FF4C8(p->unk44, p->unk5C, &p->step.ofs, p->unk4);
    func_800FECB4(p->unk44, &p->unk3C->pos, p->unk5C, &p->step);
    func_80144FF8(p, p->step.yaw);
    if (func_80147B88(p)) {
        p->unk6E = 0;
        p->unk77C = 420;
    }
    p->unk874 = 0;
}

void func_800F840C(UDEC *a) {
    s32 on, low;

    if (a->unk58 == 5) {
        a->unk8B0 += a->unk7D4;
        if (a->unk8B0 > 900) {
            a->unk58 = 0;
        }
    } else if (a->unk58 == 11) {
        func_800F86A0(a);
    } else if (a->unk58 == 12) {
        func_800F893C(a);
    } else if (a->unk58 == 8) {
        func_800F8774(a);
    } else if (a->unk58 == 10) {
        func_800F8ABC(a);
    } else if (a->unk58 == 1) {
        func_800F8858(a);
    } else if (a->unk824[0] != 0) {
        if (a->unk8D >= 2) {
            func_80147A6C(a, -800);
        } else {
            func_80147A6C(a, 2400);
        }
        func_80147DD0(a);
        a->unk824[0] = 0;
    }
    if (a->unk824[3] != 0) {
        on = D_801C34EC->unk123F8 != 0 && (UDEC *)D_801C34EC->unk12408 == a;
        if (on) {
            low = func_8012BD30(&a->weapons) <= 0 || a->score < 1000;
            if (low && ((U17DC *)D_801C34EC->unk496C)->unk173C->unkC == 0) {
                a->unk58 = 0;
            }
            if (a->unk8E4 == 0) {
                func_800F9178(a, a->unk58);
                if (a->unk894 == -1) {
                    a->unk58 = 0;
                    a->unk780 = 0;
                    a->unk824[3] = 0;
                }
            }
            a->unk8E4 += a->unk7D4;
            if (a->unk8E4 > a->unk17A) {
                Weapons *w = &a->weapons;

                if (w->unk33 != 0) {
                    w->unk41 = a->unk894;
                    a->unkB8 = 1;
                    a->unk8E4 = 0;
                }
            }
        } else {
            a->unk8E4 = 0;
        }
    } else {
        func_800F8BF4(a);
    }
}

void func_800F86A0(UDEC *a) {
    if (a->unk790 < a->unk85C && a->unk6F != 0) {
        a->unk824[0] = 1;
    } else if (a->unk824[0] != 0) {
        if (a->unk790 > a->unk85C || a->unk6F == 0) {
            if (a->unk8D >= 2) {
                func_80147A6C(a, -800);
            } else {
                func_80147A6C(a, 2400);
            }
            func_80147DD0(a);
            a->unk824[0] = 0;
        }
    }
}

void func_800F8774(UDEC *a) {
    a->unk798 = func_801250C8(&a->unk1E4, a->unk34);
    if (a->unk798 < a->step.dist && a->unk6F != 0) {
        a->unk824[2] = 1;
    } else if (a->unk824[2] != 0) {
        if (a->unk798 > a->unk85C || a->unk6F == 0) {
            if (a->unk8D >= 2) {
                func_80147A6C(a, -800);
            } else {
                func_80147A6C(a, 2400);
            }
            func_80147DD0(a);
            a->unk824[2] = 0;
        }
    }
}

void func_800F8858(UDEC *a) {
    a->unk7A0 = func_801250C8(&a->unk1E4, a->unk34);
    if (a->unk7A0 < a->step.dist && a->unk6F != 0) {
        a->unk824[4] = 1;
    } else if (a->unk824[4] != 0) {
        if (a->unk7A0 > a->unk85C || a->unk6F == 0) {
            if (a->unk8D >= 2) {
                func_80147A6C(a, -800);
            } else {
                func_80147A6C(a, 2400);
            }
            func_80147DD0(a);
            a->unk824[4] = 0;
        }
    }
}

void func_800F893C(UDEC *a) {
    a->unk794 = func_801250C8(&a->unk1E4, a->unk34);
    if (a->unk794 < a->step.dist && a->unk6F != 0) {
        if (a->unk824[1] == 0) {
            a->unk8E8 = 0;
        }
        a->unk824[1] = 1;
        if (a->unk508 == 0) {
            a->unk8E8++;
            if (a->unk8E8 > 2) {
                a->unk780 = a->unk784 - 900;
                a->unk8 = 1;
                a->unk58 = 5;
                a->unk34 = (Vec3 *)(a->unk40 + 0x1C);
                a->unk8B0 = 0;
                a->unk64 = func_800FF828(a->unk44, &a->unk1E4);
                a->unk824[1] = 0;
            }
        }
    } else if (a->unk824[1] != 0) {
        if (a->unk794 > a->unk85C || a->unk6F == 0) {
            if (a->unk8D >= 2) {
                func_80147A6C(a, -800);
            } else {
                func_80147A6C(a, 2400);
            }
            func_80147DD0(a);
            a->unk824[1] = 0;
        }
    }
}

void func_800F8ABC(UDEC *a) {
    if (a->unk506 < 300) {
        if (a->unk824[3] != 0) {
            func_80147A6C(a, -800);
            a->unk824[3] = 0;
        }
    } else {
        a->unk79C = func_801250C8(&a->unk1E4, a->unk34);
        if (a->unk79C < a->step.dist && a->unk6F != 0) {
            a->unk824[3] = 1;
        } else if (a->unk824[3] != 0) {
            if (a->unk79C > a->unk85C || a->unk6F == 0 || func_8012BD30(&a->weapons) <= 0) {
                if (a->unk8D >= 2) {
                    func_80147A6C(a, -800);
                } else {
                    func_80147A6C(a, 2400);
                }
                func_80147DD0(a);
                a->unk824[3] = 0;
            }
        }
    }
}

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

static inline s32 weaponSlot(Weapons *w, s32 i) { return w->unk4C[i]; }

s32 func_800FAA90(UDEC *a) {
    s32 pick = -1;
    Weapons *w = &a->weapons;
    s8 *c = w->unk43;
    s32 best, on;
    s8 m;

    if (a->unk820 == 0) if (func_8012BD30(w) < 5) {
        func_8012C3BC(w, 2);
    }
    best = c[2] < c[5] ? c[5] : c[2];
    best = best < c[3] ? c[3] : best;
    best = best < c[1] ? c[1] : best;
    if (a->unk78C > 1200) {
        best = best < c[7] ? c[7] : best;
        if (a->unk937 == 0) {
            best = best < c[0] ? c[0] : best;
        }
    } else {
        on = a->unk937 != 0 && a->unk78C < 400;
        if (on) {
            best = best < c[0] ? c[0] : best;
        }
    }
    if (best != 0) {
        if (a->unk78C > 1200) {
            on = a->unk937 == 0 && c[0] == best;
            if (on) {
                pick = 0;
            } else if (c[7] == best) {
                pick = 7;
            }
        } else {
            on = a->unk937 != 0 && a->unk78C < 400;
            if (on) if (c[0] == best) {
                pick = 0;
            }
        }
        if (pick == -1) {
            if (c[2] == best) {
                pick = 2;
            } else if (c[5] == best) {
                pick = 5;
            } else if (c[3] == best) {
                pick = 3;
            } else if (c[1] == best) {
                pick = 1;
            }
        }
    }
    if (pick != -1) {
        a->unk93F = weaponSlot(&a->weapons, pick);
    }
    return pick;
}

INCLUDE_ASM("asm/main/nonmatchings/game_a", func_800FAD9C);

/* how far a player's shot at something is from where it points, in both angles */
static inline s32 WeaponsLocked(Weapons *w) { return w->unk33; }

/* how far a player's shot at something is from where it points, in both angles */
s32 func_800FAE38(Player *p, s32 b, s32 *yaw, s32 *pitch, s32 kind) {
    Vec3 to, d;
    VECTOR ang;
    s32 r = 0;

    if (WeaponsLocked(&p->weapons) != 0) {
        func_801241AC(&p->unk1E4, func_801258F4(kind), b, &to);
        func_80125050(&p->unk1E4, &to, &d);
        func_80125130((VECTOR *)&d, &ang);
        *yaw = ang.vz - p->unk738->rot.vz;
        mathBoundAngle(yaw);
        *yaw = __builtin_abs(*yaw);
        *pitch = ang.vx - p->unk738->rot.vx;
        mathBoundAngle(pitch);
        *pitch = __builtin_abs(*pitch);
    } else {
        r = 1;
    }
    return r;
}

INCLUDE_ASM("asm/main/nonmatchings/game_a", func_800FAF70);

static inline s32 weaponLeft(Weapons *w, s32 i) {
    return w->unk43[i] > 0;
}

static inline s32 udecArmed(UDEC *a) {
    return a->unk894 != -1 && weaponLeft(&a->weapons, a->unk894);
}

static inline s32 udecHunting(UDEC *a) {
    return a->unk8 == 3 && a->unk58 >= 13;
}

static inline s32 udecInRange(UDEC *a) {
    return a->unk78C < a->unk830 && a->unk78C > a->unk832;
}

static inline s32 weaponReady(Weapons *w, UDEC *a) {
    return w->unk33 != 0 && func_800FAD9C(a) != 0;
}

s32 func_800FB0A0(UDEC *a) {
    s32 r = 0;
    s32 ang;

    if (a->unk822 == 0) {
        if (udecArmed(a)) {
            if (udecHunting(a)) {
                if (udecInRange(a)) {
                    if (ABS(a->unk868) < 512) {
                        if (weaponReady(&a->weapons, a)) {
                            Player *p = func_801244FC(D_801C34EC, a->unk884);

                            if (p->unk542 == 0) {
                                if (p->unk7A4 < p->unkC8) {
                                    r = 1;
                                    a->unkAD = r;
                                    a->unkAA = 0;
                                    a->unkAC = 0;
                                    ang = a->unk86C + a->unk1F8;
                                    mathBoundAngle(&ang);
                                    func_80144FF8(a, ang);
                                }
                            }
                        }
                    }
                }
            }
        }
    }
    return r;
}

INCLUDE_ASM("asm/main/nonmatchings/game_a", func_800FB234);

INCLUDE_ASM("asm/main/nonmatchings/game_a", func_800FB590);

s32 func_800FC7C8(UDEC *a) {
    s32 r = 0;

    if (a->unk8 == 3 && a->unk58 > 12) {
        if (a->unk78C < 4000) {
            if (a->unk940 != 0 && a->unkD0 >> 1 < a->unk7A4) {
                Player *p = func_801244FC(D_801C34EC, a->unk884);

                if (p->unk542 == 0) {
                    if (p->unk7A4 < a->unk7A4 >> 1) {
                        r = 1;
                    }
                }
            }
        }
    }
    return r;
}

void func_800FC8A4(UDEC *a) {
    Vec3 v;
    s32 ang, ok, node;

    a->unk821 = 0;
    if (func_8012BD30(&a->weapons) < 12) {
        if (a->unk58 != 10) {
        if (a->unk506 > 900) {
        if (a->unk7AC < 2800) {
        if (a->unk58 == 8) {
            Vec3 *q = func_801297D4(D_801C34EC, &a->unk1E4, 3000, &a->unk8E0);

            if (q != 0) {
                ok = 1;
                a->unk34 = q;
                func_801253C8(&a->unk72C, a->unk34);
            } else {
                a->unk58 = 0;
                ok = 0;
            }
        } else {
            ok = func_8012E544(&a->unk1E4, &a->unk72C, 0, 0);
        }
        if (ok) {
            func_80125050(&a->unk1E4, &a->unk72C, &v);
            if (func_801250C8(&v, 0) < a->step.dist) {
                ang = a->unk1F8 - ratan2(v.vx, v.vy);
                mathBoundAngle(&ang);
                if (ABS(ang) < 341) {
                    node = func_800FF594(a->unk44, &a->unk1E4);
                    if (func_800FF594(a->unk44, &a->unk72C) == node) {
                        a->unk821 = 1;
                    }
                }
            }
        }
    }
    }
    }
    }
    a->unk69 = 1;
}

void func_800FCA44(UDEC *a) {
    Vec3 *pos = &a->unk1E4;

    if (func_801250C8(&a->unk854->unk738->pos, pos) < 1600) {
        a->unkAD = 1;
    } else {
        s32 from = func_800FF594(a->unk44, pos);
        s32 to = func_800FF594(a->unk44, &a->unk854->unk738->pos);

        if (from == to) {
            a->unkAA = 1;
        } else {
            Rec84 *r = (Rec84 *)a->unk44->nodes[from];
            s32 n = r->unk14[to];
            s32 m = r->unk4E[to];

            if (n < 0 || m < 0) {
                a->unkAA = 1;
            }
        }
    }
    func_80144EE8((Player *)a, (s32)a->unk854->unk738, 50 * ((s16)timerGetFrameTicks() * 195) / 1000, 0x800);
    if (a->unk7C0 == 0x90) {
        s32 idle = a->unk90 == 0 && a->unk87 == 0;

        if (idle && (rand() & 0x3F) == 42) {
            func_80148A00(a, 1);
            a->unk81 = 1;
        }
    }
    a->unk89C -= a->unk7D4;
    if (a->unk89C <= 0) {
        a->unk934 = 0;
        func_80147A6C(a, 0x960);
        func_80147DD0(a);
        if (D_801C34EC->unk7D8 == 0) {
            a->unk780 = a->unk784;
        }
        if (a->unk94E != 0) {
            a->unk946 = 1;
            a->unk874 = 0;
            a->unk8D = 1;
        }
    } else if (a->unk89C < 120) {
        a->unkAA = 1;
    }
}

INCLUDE_ASM("asm/main/nonmatchings/game_a", func_800FCC68);

void func_800FD138(UDEC *a) {
    s32 d;

    if (a->unk85 == 0) {
        d = a->unk1F8 - a->unk234;
        mathBoundAngle(&d);
        a->unk874 += __builtin_abs(d);
    } else if (a->unk533 > 5) {
        func_80147A6C(a, -800);
        a->unk6E = 1;
        a->unk874 = 0;
        a->unk533 = 0;
    }
    if (a->unk874 > 4096 && a->unk946 == 0) {
        a->unk77C = 420;
        func_80147A6C(a, 800);
        a->unk6E = 1;
        a->unk874 = 0;
    }
    a->unk77C -= a->unk7D4;
    if (a->unk77C < 0) {
        if (a->unk8D != 0) {
            func_80147A6C(a, 800);
        } else {
            func_80147A6C(a, 2400);
        }
        a->unk68 = 1;
        a->unk77C = 420;
    }
}

void func_800FD278(UDEC *p, s32 v) {
    if (v) {
        p->unk941 = 1;
    } else {
        p->unk941 = 0;
    }
    p->unk8EC = v;
}

void func_800FD29C(UDEC *a) {
    s32 c;

    a->unkAD = 1;
    c = a->unk3C->unkA;
    if (D_801C3720 == 0) {
        if (c == 0) {
            func_8010B62C(&D_801C34EC->unk6220, 104, 0);
        }
        c += 10;
        if (c > 240) {
            D_801C3720++;
        }
    } else if (D_801C3720 == 1) {
        c -= 10;
        if (c < 50) {
            D_801C3720 = 2;
        }
    } else if (D_801C3720 == 2) {
        c += 10;
        if (c > 240) {
            D_801C3720 = 3;
        }
    } else if (D_801C3720 == 3) {
        c -= 10;
        if (c < 50) {
            D_801C3720 = 4;
        }
    } else if (D_801C3720 == 4) {
        c += 10;
        if (c > 240) {
            D_801C3720 = 5;
        }
    } else if (D_801C3720 == 5) {
        c -= 10;
        if (c < 128) {
            D_801C3720 = 6;
        }
    } else {
        a->unk19E = 1;
        D_801C3724 = 1;
        c = 128;
        func_80147778(a);
        a->unk8 = 3;
        a->unk58 = 18;
        func_800F5E1C(a, ((Player *)func_80122E88(D_801C34EC))->unk738);
        a->unk780 = 0;
    }
    a->unk3C->unk8 = a->unk3C->unk9 = a->unk3C->unkA = c;
}

s32 func_800FD454(UDEC *p) {
    s32 i = func_800FF594(p->unk44, &p->unk1E4);

    return i == func_800FF594(p->unk44, p->unk34);
}

s32 func_800FD498(UDEC *a) {
    s32 on = 0;
    s32 n = func_800FF594(a->unk44, (Vec3 *)&a->unk1E4);

    switch (D_801C34EC->unk12688) {
    case 0:
        if (n < 10) {
            on = 1;
        }
        break;
    case 1:
        if (n == 11 || (n >= 5 && n < 9)) {
            on = 1;
        }
        break;
    case 2:
        if (n < 8) {
            on = 1;
        }
        break;
    case 5:
        if (n < 4) {
            on = 1;
        }
        break;
    case 6:
        if (n == 8) {
            on = 1;
        }
        break;
    case 7:
        if (n < 4 || n == 5) {
            on = 1;
        }
        break;
    case 8:
        if (n < 2) {
            on = 1;
        }
        break;
    case 9:
        if (n < 2 || (n >= 4 && n < 8)) {
            on = 1;
        }
        break;
    case 3:
    case 4:
    case 11:
        break;
    case 10:
        if (n < 3) {
            on = 1;
        }
        break;
    }
    return on;
}

void func_800FD594(void) {
    s32 i = 0;

    while (1) {
        s32 j;

        if (!(i < 18)) {
            break;
        }
        for (j = 0; j < 2; j++) {
            D_801C3918[i][j] = 0;
            D_801C39A8[i].unk0[j] = 0;
            D_801C39A8[i].unk8[j] = 0;
            D_801C39A8[i].unk10[j] = 0;
            D_801C39A8[i].unk18[j] = 0;
            D_801C3BE8[i][j] = 0;
            D_801C3C78[i][j] = 0;
            D_801C3D08[i][j] = 0;
            D_801C3D98[i][j] = 0;
            D_801C3E28[i][j] = 0;
            D_801C3EB8[i][j] = 0;
            D_801C3F08[i][j] = 0;
        }
        i++;
    }
    D_801C3F98[0][0] = 0;
    D_801C3758[0] = 0;
    D_801C3758[1] = 0;
    D_801C3F98[0][1] = 0;
    D_801C3F98[1][0] = 0;
    D_801C3F98[1][1] = 0;
    D_801C3768[0] = 0;
    D_801C3770[1] = 0;
    D_801C3760[0] = 0;
    D_801C3760[1] = 0;
    func_8013EEFC();
}

INCLUDE_ASM("asm/main/nonmatchings/game_a", func_800FD6E0);

void func_800FDCE0(Obj *o) {
    s32 i;
    Obj *l, *c;

    l = o->unk10;
    for (i = 0; i < (s32)OBJ_LEVEL(l); i++) {
        c = ((ObjGroup *)l)->child[i];
        if (OBJ_KIND(c) == 4) {
            c->unk10 = (Obj *)D_801C3778;
        }
    }
    if (OBJ_LEVEL(o) >= 3) {
        l = o->unk14;
        for (i = 0; i < (s32)OBJ_LEVEL(l); i++) {
            c = ((ObjGroup *)l)->child[i];
            if (OBJ_KIND(c) == 4) {
                c->unk10 = (Obj *)D_801C377C;
            }
        }
    }
}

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

void func_800FE080(Player *p) {
    s32 row = p->unk7C0 >> 4;
    TexStrip *t = D_801C39A8[row].unk0[p->unk78];

    if (t != 0) {
        s32 d = p->unk260 + p->unk208.vy;

        p->unk7A8 += ABS(d);
        if (p->unk7A8 > 320) {
            if (d > 0) {
                u8 n;
                s32 past;

                t->unk4++;
                n = t->unk4;
                past = n >= (t->unk3 & 0x7F);
                if (past) {
                    t->unk4 = 0;
                }
            } else {
                t->unk4 = (t->unk4 == 0 ? t->unk3 & 0x7F : t->unk4) - 1;
            }
            if (D_801C39A8[row].unk8[p->unk78] != 0) {
                D_801C39A8[row].unk8[p->unk78]->unk4 = t->unk4;
            }
            if (D_801C39A8[row].unk10[p->unk78] != 0) {
                D_801C39A8[row].unk10[p->unk78]->unk4 = t->unk4;
            }
            if (D_801C39A8[row].unk18[p->unk78] != 0) {
                D_801C39A8[row].unk18[p->unk78]->unk4 = t->unk4;
            }
        }
        p->unk7A8 = 0;
    }
}

INCLUDE_ASM("asm/main/nonmatchings/game_a", func_800FE250);

void func_800FE36C(UDEC *a, s32 on) {
    U2 *w = D_801C3C78[a->unk7C0 >> 4][a->unk78];

    if (a->unk7C0 == 0xE0 && a->unk160 == 64) {
        w = D_801C3760[a->unk78];
    }
    if (w != 0) {
        if (on != 0 && a->unkAB != 0) {
            w->unk4 = 2;
        } else {
            w->unk4 = on;
        }
    }
    if (on == 0) {
        s32 id = 5;

        D_801C31CC.id = id;
        D_801C31CC.idx = a->unk7C4;
        func_8013BEA8(D_801C34F4);
    }
}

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

void func_800FE4CC(UDEC *a) {
    SVECTOR r;
    Obj *o = D_801C3D08[a->unk7C0 >> 4][a->unk78];
    s32 row, raised, moved;
    U2 *part;
    Car *cs;
    s16 *ang;
    s32 goal;
    s16 now;

    if (o != 0 && o->hdr.f.level != 0) {
        func_8013C824(D_801C34F4, 10, &a->unk1E4, 0);
    }
    row = a->unk7C0 >> 4;
    raised = a->unk7C0 == 0xE0 && a->unk160 == 0x40;
    if (raised) {
        part = D_801C3768[a->unk78];
        cs = D_801C3770[a->unk78];
    } else {
        part = (U2 *)D_801C3D98[row][a->unk78];
        cs = (Car *)D_801C3E28[row][a->unk78];
    }
    ang = &D_801C3EB8[row][a->unk78];
    if (cs != 0 && part != 0) {
        moved = 0;
        now = *ang;
        if (func_800FE76C(a) != 0) {
            goal = -910;
            if (a->unk7C0 == 0xE0) {
                goal = -682;
            }
            if (now != goal) {
                *ang = func_80176C1C(now, goal + 227, 9);
                if (now < goal) {
                    *ang = goal;
                }
                moved = 1;
            }
        } else if (now != 0) {
            *ang = func_80176C1C(now, 341, 9);
            if (now > 0) {
                *ang = 0;
            }
            moved = 1;
        }
        if (moved) {
            if (*ang != 0) {
                part->unk4 = 1;
            } else {
                part->unk4 = 0;
            }
            r.vy = 0;
            if (a->unk7C0 == 0xE0) {
                r.vx = 0;
                r.vy = -*ang;
                r.vz = 0;
            } else if (a->unk7C0 == 0x40) {
                r.vx = *ang;
                r.vz = 0;
            } else {
                r.vx = 0;
                r.vz = *ang;
            }
            RotMatrixYXZ(&r, (MATRIX *)((s32 *)cs + 1));
        }
    }
}

s32 func_800FE76C(UDEC *a) {
    s32 r = 0;
    Game *g = D_801C34EC;
    Camera *cam = &g->camera;
    Vec3 *pos = &cam->unk38->pos;
    u32 *flag = &D_801C3F08[a->unk7C0 >> 4][a->unk78];

    if (g->unk127DE != 0) {
        a->unk790 = func_801250C8(&a->unk1E4, pos);
        if (a->unk790 < 1200) {
            r = 1;
            if (a->unk7D != 0) {
                r = *flag < r;
            } else {
                *flag = r;
            }
            return r;
        }
    }
    *flag = 0;
    return r;
}

void func_800FE848(Player *p) {
    D_801C3C78[p->unk7C0 >> 4][p->unk78]->unk4 = 0;
    D_801C3BE8[p->unk7C0 >> 4][p->unk78]->hdr.f.level = 0;
    D_801C3D08[p->unk7C0 >> 4][p->unk78]->hdr.f.level = 0;
}

void func_800FE8EC(Player *p) {
    SVECTOR r;

    if (D_801C3738[p->unk78] != 0) {
        D_801C3750[p->unk78] += p->unk208.vy * 762 / p->unk25C;
        mathBoundAngle(&D_801C3750[p->unk78]);
        r.vx = D_801C3750[p->unk78];
        r.vy = 0;
        r.vz = 0;
        RotMatrixYXZ(&r, (MATRIX *)((s32 *)D_801C3738[p->unk78] + 1));
    }
    if (D_801C3730[p->unk78] != 0) {
        if (p->unk214.vz > p->unkE0) {
            r.vz = 512;
        } else if (p->unk214.vz < -p->unkE0) {
            r.vz = -512;
        } else {
            r.vz = (p->unk214.vz << 9) / p->unkE0;
        }
        if (p->unk208.vy < 0) {
            r.vz = -r.vz;
        }
        D_801C3740[p->unk78] = func_80176C1C(D_801C3740[p->unk78], r.vz, 5);
        r.vx = p->unk1F0 - p->unk22C.vx;
        mathBoundSAngle(&r.vx);
        r.vx <<= 2;
        D_801C3748[p->unk78] = func_80176C1C(D_801C3748[p->unk78], r.vx, 9);
        r.vx = D_801C3748[p->unk78];
        r.vy = 0;
        r.vz = D_801C3740[p->unk78];
        RotMatrixYXZ(&r, (MATRIX *)((s32 *)D_801C3730[p->unk78] + 1));
    }
}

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

void func_800FECB4(GamePath *path, Vec3 *pos, s32 i, PathStep *out) {
    Vec3 a, b;
    s32 d;

    func_80124FC8(&path->pts[i].pos, &out->ofs, &b);
    func_80125050(pos, &b, &a);
    out->dist = func_801250C8(&a, 0);
    d = func_801250C8(&a, 0);
    if (a.vy == 0) {
        a.vy = 1;
    }
    if (d == 0) {
        d = 1;
    }
    out->yaw = ratan2(a.vx, a.vy);
    out->pitch = -ratan2(a.vz, d);
}

s32 func_800FED80(GamePath *p, s32 random) {
    Rec4B *recs = p->unk4;
    s32 n = p->unk78;
    s32 i = 0;
    s32 k;

    if (n != 0) {
        if (random) {
            i = rand() % n;
            k = 0;
            while (recs[i].unk2 != 0 && k < n) {
                i = rand() % n;
                k++;
            }
            k = 0;
            while (recs[i].unk2 != 0 && k < n) {
                i++;
                if (i >= n) {
                    i = 0;
                }
                if (recs[i].unk2 == 0) {
                    break;
                }
                k++;
            }
            if (recs[i].unk2 != 0 || k >= n) {
                func_800FF004((U78 *)p);
                i = rand() % n;
            }
        } else {
            for (k = 0; i < n; k++, i++) {
                if (recs[i].unk2 == 0) {
                    break;
                }
            }
            if (k >= n) {
                func_800FF004((U78 *)p);
                i = rand() % n;
            }
        }
    } else if (p->count > 0) {
        recs[0].unk0 = rand() % p->count;
    } else {
        recs[0].unk0 = -1;
    }
    recs[i].unk2 = 1;
    return recs[i].unk0;
}

void func_800FF004(U78 *p) {
    s32 i;

    for (i = 0; i < p->unk78; i++) {
        p->unk4[i].unk2 = 0;
    }
}

/* a link of point a other than b, picked at random */
s16 func_800FF040(GamePath *path, s16 a, s16 b) {
    GamePathPt *pt = path->pts + a;
    s32 i = 0;

    if (pt->unk1E > 1) {
        u8 same = 1;
        s32 n = 0;

        do {
            if (pt->unk1E != 0) {
                i = rand() % pt->unk1E;
            } else {
                i = 0;
            }
            if (pt->link[i] != b) {
                same = 0;
                break;
            }
        } while (++n < 8);
        if (same) {
            i = 0;
        }
    }
    return pt->link[i];
}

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

s32 func_800FF2B0(GamePath *path, Vec3 *pos, s32 node) {
    s32 best = 0x7FFFFFFF;
    s32 i, d;
    s32 r = 0;

    for (i = 0; i < path->count; i++) {
        if (node == path->pts[i].node) {
            d = func_80125094(pos, &path->pts[i].pos);
            if (d < best) {
                r = i;
                best = d;
            }
        }
    }
    return r;
}

s32 func_800FF380(GamePath *path, Vec3 *pos, s32 node) {
    s32 best = -1;
    s32 dist = 0x7FFFFFFF;
    s32 i;

    for (i = 0; i < path->count; i++) {
        if (node == path->pts[i].node) {
            if (path->pts[i].unk1F == 3) {
                if (func_80125094(pos, &path->pts[i].pos) < dist) {
                    best = i;
                    if (rand() & 1) {
                        break;
                    }
                }
            }
        }
    }
    return best;
}

/* the middle of a node */
void func_800FF47C(GamePath *path, Vec3 *out, s32 i) {
    PathNode *n = path->nodes[i];

    out->vx = n->x + (n->w >> 1);
    out->vy = n->y + (n->h >> 1);
    out->vz = n->z;
}

INCLUDE_ASM("asm/main/nonmatchings/game_a", func_800FF4C8);

s32 func_800FF594(GamePath *path, Vec3 *pos) {
    s32 r = -1;
    s32 i;

    for (i = 0; i < path->nodeCount; i++) {
        s32 in;

        if (path->nodes[i]->z < pos->vz) {
            if (D_801C34EC->unk12688 == 8 && i == 3) {
                if (func_800FF710(path, pos, 3, -512) != 0) {
                    r = 3;
                    break;
                }
            } else {
                s32 x = (*(path->nodes + i))->x;

                in = x < pos->vx && x + (*(path->nodes + i))->w >= pos->vx;
                if (in) {
                    s32 y = (*(path->nodes + i))->y;

                    in = y < pos->vy && y + (*(path->nodes + i))->h >= pos->vy;
                    if (in) {
                        r = i;
                        break;
                    }
                }
            }
        }
    }
    if (r == -1) {
        r = 0;
    }
    return r;
}

/* is a point inside of node i, turned by angle? */
s32 func_800FF710(GamePath *path, Vec3 *pos, s32 i, s32 angle) {
    s32 r = 0;
    s32 dx = pos->vx - path->nodes[i]->x;
    s32 dy = pos->vy - path->nodes[i]->y;
    s32 c = rcos(angle);
    s32 s = rsin(angle);
    s32 x = (dx * c - dy * s) / 4096;
    s32 y = (dy * c + dx * s) / 4096;

    if (x >= 0 && y >= 0 && x <= path->nodes[i]->w && y <= path->nodes[i]->h) {
        r = 1;
    }
    return r;
}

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

void func_800FF8B8(UDEC2 *p, s16 i) {
    if (i >= 0) {
        GamePathPt *pt = p->path->pts + i;

        func_801253C8(&p->car->pos, &pt->pos);
        p->unk58 = i;
        p->unk5C = pt->link[0];
        func_800FECB4(p->path, &p->car->pos, p->unk5C, &p->step);
        func_800FF164(p->path, p->unk58, p->unk5C, (PathDir *)&p->step);
        p->car->rot.vx = p->step.pitch;
        p->car->rot.vy = 0;
        p->car->rot.vz = p->step.yaw;
        RotMatrixYXZ(&p->car->rot, &p->car->mat);
    } else {
        p->unk5A = 0;
        p->unk58 = 0;
        p->unk5C = 0;
    }
    p->unk66 = 0;
}

void func_800FF9C8(UDEC2 *p) {
    GamePathPt *pt;

    p->unk5A = p->unk58;
    p->unk58 = p->unk5C;
    p->unk5C = p->unk5A;
    p->unk64 = 0;
    p->unk65 = 0;
    func_800FF4C8(p->path, p->unk58, &p->step.ofs, p->unk0);
    func_800FECB4(p->path, &p->car->pos, p->unk58, &p->step);
    func_800FF164(p->path, p->unk58, p->unk5C, (PathDir *)&p->step);
    p->unk44 = p->step.dist + 1;
    pt = p->path->pts + p->unk58;
    p->unk34 = pt;
    p->unk6D = 0;
    p->unk6E = 0;
    if (pt->unk1F < 3) {
        p->unk6D = pt->unk1F;
    } else if (pt->unk1F == 3) {
        p->unk6E = 1;
    }
    if (pt->node == func_800FF594(p->path, &p->car->pos)) {
        p->unk6B = 1;
    }
    if (pt->pos.vz < p->car->pos.vz) {
        p->unk48 = pt->pos.vz;
    } else {
        p->unk48 = p->car->pos.vz - 8;
    }
}

INCLUDE_ASM("asm/main/nonmatchings/game_a", func_800FFB58);

INCLUDE_ASM("asm/main/nonmatchings/game_a", func_800FFF7C);

s32 func_80100228(UDEC2 *p, Vec3 *pos, s32 i, s32 c) {
    s32 best = 0x7FFFFFFF;
    s32 k;
    GamePathPt *from = &p->path->pts[i];
    s32 r = from->link[0];

    for (k = 0; k < from->unk1E; k++) {
        s32 id = from->link[k];
        GamePathPt *pt = pathPt(id, p->path);
        s32 dx, dy, d, no6;

        if (c < 0 || pt->node == c) {
            s32 no5 = pt->unk1C == 5 && p->unk70 == 0;

            if (no5) {
                continue;
            }
            no6 = pt->unk1C >= 6 && p->unk71 == 0;
            if (!no6) {
                dx = pos->vx - pt->pos.vx;
                dy = pos->vy - pt->pos.vy;
                d = dx * dx + dy * dy;
                if (d < best) {
                    if (id != p->unk5A) {
                        r = id;
                        best = d;
                    } else if (p->unk4C < p->unk50) {
                        s32 ok = p->unk0 != 1 || p->unk54 == 18;
                        if (ok) {
                            r = id;
                            best = d + 80;
                        }
                    }
                }
            }
        }
    }
    return r;
}

s32 func_801003CC(UDEC2 *p, Vec3 *pos, s32 b, s32 c) {
    s32 r = func_80100228(p, pos, b, c);
    GamePathPt *pt = &p->path->pts[b];
    s32 best, done;

    if (pt->unk1C == 4) {
        best = func_801250C8(pos, &pt->pos);
        done = 0;
        while (!done) {
            pt = &p->path->pts[r];
            done = 1;
            if (pt->unk1C == 4) {
                s32 next = func_80100228(p, pos, r, -1);
                s32 d = func_801250C8(pos, &pt->pos);

                if (d < best) {
                    r = next;
                    best = d;
                    done = 0;
                }
            }
        }
    }
    return r;
}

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

static inline UDEC *followerCar(UDEC2 *p) { return p != 0 ? (UDEC *)((u8 *)p - 4) : 0; }

static inline s32 followerArrived(UDEC2 *p) {
    if (p->unk0 == 0) {
        return func_800FB590(followerCar(p));
    } else if (p->unk0 == 1) {
        return func_80117AEC(p);
    }
    return 1;
}

void func_80100630(UDEC2 *p) {
    s32 yaw, pitch;

    if (p->step.dist > p->unk44) {
        p->unk69 = 1;
    } else {
        p->unk69 = 0;
    }
    p->unk44 = p->step.dist;
    func_800FECB4(p->path, &p->car->pos, p->unk58, &p->step);
    if (p->unk66 != 0) {
        if (p->unk0 == 0) {
            p->unk66 = func_800FAF70(followerCar(p));
        } else if (p->unk0 == 1) {
            p->unk66 = func_80117578(p);
        } else {
            p->unk66 = 0;
        }
    } else if (!followerArrived(p)) {
        p->unk66 = 1;
        func_800FF9C8(p);
        p->unk6F = 0;
        yaw = p->step.yaw - p->car->rot.vz;
        mathBoundAngle(&yaw);
        pitch = p->step.pitch - p->car->rot.vx;
        mathBoundAngle(&pitch);
        if (ABS(yaw) > 0x600 || ABS(pitch) > 0x600) {
            s32 kind;

            p->unk67 = 1;
            kind = pathPt(p->unk5A, p->path)->unk1C;
            if (kind == 1) {
                p->unk6F = kind;
            }
        } else {
            p->unk67 = 0;
        }
    }
}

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

s32 func_80100E40(UDEC *p) {
    return 17;
}

s32 func_80100E48(UDEC *p) {
    return 13;
}

s32 func_80100E50(UDEC *p) {
    return 27;
}

s32 func_80100E58(UDEC *p) {
    return 19;
}

s32 func_80100E60(UDEC *p) {
    return 1;
}

s32 func_80100E68(UDEC *p) {
    return 11;
}

s32 func_80100E70(UDEC *p) {
    return 9;
}

s32 func_80100E78(UDEC *p) {
    return 12;
}

s32 func_80100E80(UDEC *p) {
    return 10;
}

s32 func_80100E88(UDEC *p) {
    return 10;
}

s32 func_80100E90(UDEC *p) {
    return 4;
}

s32 func_80100E98(UDEC *p) {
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

void func_80100EF0(s32 a0, s32 i, s32 a, s32 b, s32 c) {
    Stats *st;

    if (func_80133040() != 0) {
        D_80180848[i] = a;
        D_80180890[i] = b;
    } else {
        D_801807B8[i] = a;
        D_80180800[i] = b;
    }
    D_801808D8[i] = c;
    st = &D_801C34EC->unk6220;
    func_801011E4(st->vals, a0, st->vals[a0], 0);
}

void func_80100FBC(U3F4 *v) {
    s32 i;

    for (i = 0; i < 2; i++) {
        v->unk390[i] = func_801793A4(i);
        v->players[i] = 0;
        if (v->unk390[i] != 0) {
            v->unk390[i]->unk48 = 3;
            func_80125518(&v->unk390[i]->unk4C, 0, -56, 0);
            func_80125518(&v->unk390[i]->unk54, 88, 0, 0);
            func_80125518(&v->unk390[i]->unk5C, -88, 0, 0);
            func_80125518(&v->unk390[i]->unk64, 0, 0, 40);
            func_80125518(&v->unk390[i]->unk6C, 0, 0, -40);
            v->unk8[i].unk190 = 0;
            v->unk380[i].vy = 0;
        }
        func_801011E4((s32 *)v, i, 1, 0);
        v->unk3D8[i] = 0;
        v->unk3E8[i] = 0;
        v->unk0[i] = 1;
        v->unk3EC[i] = 0;
        v->unk3EE[i] = 1;
        v->unk3D0[i] = 0;
        v->unk3F0[i] = 0;
        v->unk3F2[i] = 0;
        v->unk3E0[i] = 0;
        v->unk3F4[i] = 1;
    }
    func_80103608(v);
    v->unk3CC = 1;
    v->unk3A8 = 2;
    v->unk1AE4 = 0;
}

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

LATE_INCLUDE_RODATA("asm/main/nonmatchings/game_a", D_800F2888);
LATE_INCLUDE_RODATA("asm/main/nonmatchings/game_a", D_800F310C);
LATE_INCLUDE_RODATA("asm/main/nonmatchings/game_a", D_800F3118);

INCLUDE_ASM("asm/main/nonmatchings/game_a", func_801011E4);

void func_80101750(U3EE *p, s32 i, u8 v) {
    p->unk3EC[i] = v;
    p->unk98[i].unk100 = 1;
}

INCLUDE_ASM("asm/main/nonmatchings/game_a", func_80101780);

s32 func_80102710(U3F4 *v, s32 i, s32 kind, HdpPoint *h) {
    VECTOR in, out;
    s32 done = 0;
    s32 id = h->unk1E;
    s32 turn;

    if ((id >= 16 && !(id >= 500 && id <= 700)) || ABS(h->nz) > 3500) {
        done = 1;
    }
    if (!done) {
        in.vx = -h->nx;
        in.vy = -h->ny;
        in.vz = -h->nz;
        mathMulVec(&v->players[i]->unk738->mat, &in, &out);
        turn = v->unk350[i].vz != v->unk3B4[i] && ABS(h->nz) > 2048;
        if (turn) {
            done = 1;
            v->unk350[i].vz = func_80176CBC(v->unk350[i].vz, v->unk3B4[i], 5);
        } else if (kind == 0) {
            if (out.vy < 2048) {
                in.vx = 0;
                in.vy = -4096;
                in.vz = 0;
                mathMulTransVec(&v->players[i]->unk738->mat, &in, (VECTOR *)&h->nx);
                h->depth = func_801250C8(&v->players[i]->unk244, 0);
                if (h->depth < 8) {
                    h->depth = 8;
                }
            }
        } else if (kind == 1) {
            if (out.vx >= -2047) {
                if (v->unk8[i].unk4 != 0) {
                    done = 1;
                } else {
                    in.vx = 4096;
                    in.vy = 0;
                    in.vz = 0;
                    mathMulTransVec(&v->players[i]->unk738->mat, &in, (VECTOR *)&h->nx);
                    h->depth = 8;
                }
            } else if (h->nz != 0) {
                h->nz >>= 2;
            }
        } else if (kind == 2) {
            if (out.vx < 2048) {
                if (v->unk8[i].unk4 != 0) {
                    done = 1;
                } else {
                    in.vx = -4096;
                    in.vy = 0;
                    in.vz = 0;
                    mathMulTransVec(&v->players[i]->unk738->mat, &in, (VECTOR *)&h->nx);
                    h->depth = func_801250C8(&v->players[i]->unk244, 0);
                    h->depth = 8;
                }
            } else if (h->nz != 0) {
                h->nz >>= 2;
            }
        }
    }
    return done;
}

void func_801029F4(U3F4 *v, s32 i) {
    Car *cs = v->unk390[i];
    s32 pitch, d;

    if (cs != 0 && v->players[i] != 0) {
        pitch = v->players[i]->unk1F0;
        if (func_80133040() != 0) {
            if (i == 0) {
                pitch += 56;
            } else {
                pitch += 91;
            }
        }
        d = v->unk380[i].vx - pitch;
        mathBoundAngle(&d);
        v->unk380[i].vx = func_80176C1C(v->unk380[i].vx, pitch, 9);
        v->unk380[i].vz = v->players[i]->unk1F8;
        v->unk380[i].vy = 0;
        func_80125464(&cs->rot, &v->unk380[i]);
        cs->rot.vz += v->unk3E8[i];
        mathBoundSAngle(&cs->rot.vz);
        RotMatrixYXZ(&cs->rot, &cs->mat);
    }
}

INCLUDE_ASM("asm/main/nonmatchings/game_a", func_80102B34);

void func_80102E88(U3F4 *v, s32 i, Vec3 *pos, u8 on) {
    v->unk3F0[i] = on;
    if (v->unk3F0[i] != 0) {
        if (pos != 0) {
            func_801253C8(&v->unk368[i], pos);
            func_801253C8(&v->unk390[i]->pos, pos);
        } else {
            func_801253C8(&v->unk368[i], &v->unk390[i]->pos);
        }
        v->unk3F2[i] = 0;
    } else {
        v->unk3F2[i] = 0;
    }
}

INCLUDE_ASM("asm/main/nonmatchings/game_a", func_80102F48);

void func_801032C8(U3F4 *v, s32 i) {
    Car *cs = v->unk390[i];

    if (v->unk3F2[i] != 0) {
        v->unk368[i].vx = (v->players[i]->unk214.vz >> 3) * v->unk3BC[i] / v->players[i]->unkE0;
        v->unk368[i].vy = v->unk3AC[i];
        v->unk368[i].vz = v->unk3B4[i];
    }
    cs->pos.vx = func_80176CBC(cs->pos.vx, v->unk368[i].vx, 1);
    cs->pos.vy = func_80176CBC(cs->pos.vy, v->unk368[i].vy, 1);
    cs->pos.vz = func_80176CBC(cs->pos.vz, v->unk368[i].vz, 1);
}

void func_801033D8(U3F4 *t, s32 i) {
    s32 *p;

    if (i < 2) {
        p = &t->unk0[i];
        if (*p == 0) {
            *p = 1;
        } else if (*p == 1) {
            *p = 2;
        } else if (*p == 2) {
            if (t->unk3F4[i] != 0) {
                s16 id = ((Player **)p)[232]->unk7D0;

                if (func_8016BDA8(id) && func_8016B6DC(4, id) && func_8016B6DC(2, id) != 0) {
                    t->unk0[i] = 3;
                    t->unk3F4[i] = 0;
                } else {
                    t->unk0[i] = 0;
                }
            } else {
                *p = 3;
            }
        } else {
            *p = 0;
        }
        func_801011E4((s32 *)t, i, t->unk0[i], 0);
    }
}

void func_80103528(U3F4 *v, s32 i, s32 up) {
    if (i < 2) {
        if (up != 0) {
            v->unk3E8[i] += (s16)timerGetFrameTicks() * 22;
        } else {
            v->unk3E8[i] -= (s16)timerGetFrameTicks() * 22;
        }
        mathBoundSAngle(&v->unk3E8[i]);
    }
}

void func_801035E4(U3EE *p, s32 i) {
    if (i < 2) {
        p->unk3EE[i] ^= 1;
    }
}

INCLUDE_ASM("asm/main/nonmatchings/game_a", func_80103608);

INCLUDE_ASM("asm/main/nonmatchings/game_a", func_80103CE4);

INCLUDE_ASM("asm/main/nonmatchings/game_a", func_801057B8);

void func_80106E38(U1458 *p, u_long *ot, s32 i, s32 buf, s32 y) {
    func_80108B84(p, ot, i, buf, y);
    if (func_80133040() != 0) {
        setXY0(&p->unk10D8[0].s[buf][i], 3, y - 8);
        setXY0(&p->unk10D8[1].s[buf][i], 9, y - 7);
        setXY0(&p->unk10D8[2].s[buf][i], 28, y + 18);
        setXY0(&p->unk10D8[3].s[buf][i], 68, y - 7);
        setXY0(&p->unk10D8[4].s[buf][i], 9, y + 21);
        setXY0(&p->unk10D8[5].s[buf][i], 12, y + 67);
        setXY0(&p->unk10D8[6].s[buf][i], 85, y + 21);
    }
    AddPrim(ot, &p->unk10D8[0].s[buf][i]);
    AddPrim(ot, &p->unk10D8[0].m[buf][i]);
    AddPrim(ot, &p->unk10D8[1].s[buf][i]);
    AddPrim(ot, &p->unk10D8[1].m[buf][i]);
    AddPrim(ot, &p->unk10D8[2].s[buf][i]);
    AddPrim(ot, &p->unk10D8[2].m[buf][i]);
    AddPrim(ot, &p->unk10D8[3].s[buf][i]);
    AddPrim(ot, &p->unk10D8[3].m[buf][i]);
    AddPrim(ot, &p->unk10D8[4].s[buf][i]);
    AddPrim(ot, &p->unk10D8[4].m[buf][i]);
    AddPrim(ot, &p->unk10D8[5].s[buf][i]);
    AddPrim(ot, &p->unk10D8[5].m[buf][i]);
    AddPrim(ot, &p->unk10D8[6].s[buf][i]);
    AddPrim(ot, &p->unk10D8[6].m[buf][i]);
}

INCLUDE_ASM("asm/main/nonmatchings/game_a", func_80107094);

INCLUDE_ASM("asm/main/nonmatchings/game_a", func_801072E0);

INCLUDE_ASM("asm/main/nonmatchings/game_a", func_80108650);

void func_80108A94(s32 a0, s32 n, FontSprite *f) {
    if (n < 5) {
        f->r = func_80176CBC(f->r, 255, 13);
        f->g = func_80176CBC(f->g, 0, 13);
        f->b = func_80176CBC(f->b, 0, 13);
    } else if (n < 9) {
        f->r = func_80176CBC(f->r, 255, 5);
        f->g = func_80176CBC(f->g, 255, 5);
        f->b = func_80176CBC(f->b, 0, 5);
    } else {
        f->r = func_80176CBC(f->r, 30, 3);
        f->g = func_80176CBC(f->g, 200, 3);
        f->b = func_80176CBC(f->b, 30, 3);
    }
}

void func_80108B74(U1460 *p, s32 i) {
    p->unk1460[i] = 0;
}

void func_80108B84(U1458 *p, u_long *ot, s32 i, s32 buf, s32 y) {
    s32 j;

    for (j = 0; j < (s8)p->unk1460[i]; j++) {
        AddPrim(ot, &p->unk458[j][buf][i]);
    }
    if (func_80133040() != 0) {
        setXY2(&p->cross[buf][i][0], 47, y + 44, 51, y + 44);
        setXY2(&p->cross[buf][i][1], 49, y + 43, 49, y + 45);
        setXY4(&p->frame[buf][i], 12, y + 21, 85, y + 21, 12, y + 67, 85, y + 67);
    }
    AddPrim(ot, &p->cross[buf][i][0]);
    AddPrim(ot, &p->cross[buf][i][1]);
    AddPrim(ot, &p->frame[buf][i]);
    func_80108B74((U1460 *)p, i);
}

INCLUDE_ASM("asm/main/nonmatchings/game_a", func_80108D60);

void func_8010935C(U3EE *p, s32 i) {
    p->unk3EE[i] = 1;
}

void func_80109370(U3EE *p, s32 i) {
    p->unk3EE[i] = 1 - p->unk3EE[i];
}

void func_8010938C(UIcons *const p, SpriteSource *src) {
    SpriteRect r;
    s32 i, j;
    s32 dy = 0;

    grutilsParse2DSprite(src, &r, 1);
    for (i = 0; i < 2; i++) {
        if (i == 1) {
            dy = -12;
        }
        for (j = 0; j < 2; j++) {
            setSprt(&p->unk10D8.sprt[j][i]);
            p->unk10D8.sprt[j][i].clut = r.clut;
            setUV0(&p->unk10D8.sprt[j][i], r.u, r.v);
            setWH(&p->unk10D8.sprt[j][i], r.w, r.h);
            func_8015B7B4(&p->unk10D8.sprt[j][i], 1);
            SetSemiTrans(&p->unk10D8.sprt[j][i], 1);
            setXY0(&p->unk10D8.sprt[j][i], 3, dy - 8);
            setRGB0(&p->unk10D8.sprt[j][i], r.r, r.g, r.b);
            SetDrawMode(&p->unk10D8.mode[j][i], 0, 0, r.tpage, 0);
        }
    }
}

void func_80109544(UIcons *const p, SpriteSource *src) {
    SpriteRect r;
    s32 i, j;

    grutilsParse2DSprite(src, &r, 1);
    for (i = 0; i < 2; i++) {
        for (j = 0; j < 2; j++) {
            setSprt(&p->unk1464.sprt[j][i]);
            p->unk1464.sprt[j][i].clut = r.clut;
            setUV0(&p->unk1464.sprt[j][i], r.u, r.v);
            setWH(&p->unk1464.sprt[j][i], r.w, r.h);
            setXY0(&p->unk1464.sprt[j][i], 88, -8);
            setRGB0(&p->unk1464.sprt[j][i], r.r, r.g, r.b);
            SetDrawMode(&p->unk1464.mode[j][i], 0, 0, r.tpage, 0);
        }
    }
}

void func_80109680(UIcons *const p, SpriteSource *src) {
    SpriteRect r[6];
    s32 dy = 0;
    s32 j, i;

    grutilsParse2DSprite(src, r, 6);
    for (i = 0; i < 2; i++) {
        if (i == 1) {
            dy = -12;
        }
        for (j = 0; j < 2; j++) {
            setSprt(&p->unk1158[0].sprt[j][i]);
            p->unk1158[0].sprt[j][i].clut = r[0].clut;
            setUV0(&p->unk1158[0].sprt[j][i], r[0].u, r[0].v);
            setWH(&p->unk1158[0].sprt[j][i], r[0].w, r[0].h);
            setXY0(&p->unk1158[0].sprt[j][i], 9, dy - 7);
            setRGB0(&p->unk1158[0].sprt[j][i], r[0].r, r[0].g, r[0].b);
            SetDrawMode(&p->unk1158[0].mode[j][i], 0, 0, r[0].tpage, 0);
            setSprt(&p->unk1158[1].sprt[j][i]);
            p->unk1158[1].sprt[j][i].clut = r[1].clut;
            setUV0(&p->unk1158[1].sprt[j][i], r[1].u, r[1].v);
            setWH(&p->unk1158[1].sprt[j][i], r[1].w, r[1].h);
            setXY0(&p->unk1158[1].sprt[j][i], 28, dy + 18);
            setRGB0(&p->unk1158[1].sprt[j][i], r[1].r, r[1].g, r[1].b);
            SetDrawMode(&p->unk1158[1].mode[j][i], 0, 0, r[1].tpage, 0);
            setSprt(&p->unk1158[2].sprt[j][i]);
            p->unk1158[2].sprt[j][i].clut = r[2].clut;
            setUV0(&p->unk1158[2].sprt[j][i], r[2].u, r[2].v);
            setWH(&p->unk1158[2].sprt[j][i], r[2].w, r[2].h);
            setXY0(&p->unk1158[2].sprt[j][i], 68, dy - 7);
            setRGB0(&p->unk1158[2].sprt[j][i], r[2].r, r[2].g, r[2].b);
            SetDrawMode(&p->unk1158[2].mode[j][i], 0, 0, r[2].tpage, 0);
            setSprt(&p->unk1158[3].sprt[j][i]);
            p->unk1158[3].sprt[j][i].clut = r[3].clut;
            setUV0(&p->unk1158[3].sprt[j][i], r[3].u, r[3].v);
            setWH(&p->unk1158[3].sprt[j][i], r[3].w, r[3].h);
            setXY0(&p->unk1158[3].sprt[j][i], 9, dy + 21);
            setRGB0(&p->unk1158[3].sprt[j][i], r[3].r, r[3].g, r[3].b);
            SetDrawMode(&p->unk1158[3].mode[j][i], 0, 0, r[3].tpage, 0);
            setSprt(&p->unk1158[4].sprt[j][i]);
            p->unk1158[4].sprt[j][i].clut = r[4].clut;
            setUV0(&p->unk1158[4].sprt[j][i], r[4].u, r[4].v);
            setWH(&p->unk1158[4].sprt[j][i], r[4].w, r[4].h);
            setXY0(&p->unk1158[4].sprt[j][i], 12, dy + 67);
            setRGB0(&p->unk1158[4].sprt[j][i], r[4].r, r[4].g, r[4].b);
            SetDrawMode(&p->unk1158[4].mode[j][i], 0, 0, r[4].tpage, 0);
            setSprt(&p->unk1158[5].sprt[j][i]);
            p->unk1158[5].sprt[j][i].clut = r[5].clut;
            setUV0(&p->unk1158[5].sprt[j][i], r[5].u, r[5].v);
            setWH(&p->unk1158[5].sprt[j][i], r[5].w, r[5].h);
            setXY0(&p->unk1158[5].sprt[j][i], 85, dy + 21);
            setRGB0(&p->unk1158[5].sprt[j][i], r[5].r, r[5].g, r[5].b);
            SetDrawMode(&p->unk1158[5].mode[j][i], 0, 0, r[5].tpage, 0);
        }
    }
}

void func_80109AEC(UIcons *const p, SpriteSource *src) {
    SpriteRect r[12];
    s32 i, j;

    grutilsParse2DSprite(src, r, 12);
    for (i = 0; i < 2; i++) {
        for (j = 0; j < 12; j++) {
            setSprt(&p->unk1AE8[j][i]);
            p->unk1AE8[j][i].clut = r[j].clut;
            setUV0(&p->unk1AE8[j][i], r[j].u, r[j].v);
            setWH(&p->unk1AE8[j][i], r[j].w, r[j].h);
            setXY0(&p->unk1AE8[j][i], 103, 28);
            setRGB0(&p->unk1AE8[j][i], r[j].r, r[j].g, r[j].b);
            SetDrawMode(&p->unk1CC8[j][i], 0, 0, r[j].tpage, 0);
        }
    }
}

void func_80109C40(UIcons *const p, SpriteSource *src) {
    SpriteRect r[4];
    s32 j, i;

    grutilsParse2DSprite(src, r, 4);
    for (i = 0; i < 2; i++) {
        for (j = 0; j < 2; j++) {
            setSprt(&p->unk1DEC[0].sprt[j][i]);
            p->unk1DEC[0].sprt[j][i].clut = r[0].clut;
            setUV0(&p->unk1DEC[0].sprt[j][i], r[0].u, r[0].v);
            setWH(&p->unk1DEC[0].sprt[j][i], r[0].w, r[0].h);
            setXY0(&p->unk1DEC[0].sprt[j][i], 112, -8);
            setRGB0(&p->unk1DEC[0].sprt[j][i], r[0].r, r[0].g, r[0].b);
            SetDrawMode(&p->unk1DEC[0].mode[j][i], 0, 0, r[0].tpage, 0);
            setSprt(&p->unk1DEC[1].sprt[j][i]);
            p->unk1DEC[1].sprt[j][i].clut = r[1].clut;
            setUV0(&p->unk1DEC[1].sprt[j][i], r[1].u, r[1].v);
            setWH(&p->unk1DEC[1].sprt[j][i], r[1].w, r[1].h);
            setXY0(&p->unk1DEC[1].sprt[j][i], 103, 14);
            setRGB0(&p->unk1DEC[1].sprt[j][i], r[1].r, r[1].g, r[1].b);
            SetDrawMode(&p->unk1DEC[1].mode[j][i], 0, 0, r[1].tpage, 0);
            setSprt(&p->unk1DEC[2].sprt[j][i]);
            p->unk1DEC[2].sprt[j][i].clut = r[2].clut;
            setUV0(&p->unk1DEC[2].sprt[j][i], r[2].u, r[2].v);
            setWH(&p->unk1DEC[2].sprt[j][i], r[2].w, r[2].h);
            setXY0(&p->unk1DEC[2].sprt[j][i], 231, 14);
            setRGB0(&p->unk1DEC[2].sprt[j][i], r[2].r, r[2].g, r[2].b);
            SetDrawMode(&p->unk1DEC[2].mode[j][i], 0, 0, r[2].tpage, 0);
            setSprt(&p->unk1DEC[3].sprt[j][i]);
            p->unk1DEC[3].sprt[j][i].clut = r[3].clut;
            setUV0(&p->unk1DEC[3].sprt[j][i], r[3].u, r[3].v);
            setWH(&p->unk1DEC[3].sprt[j][i], r[3].w, r[3].h);
            setXY0(&p->unk1DEC[3].sprt[j][i], 285, 14);
            setRGB0(&p->unk1DEC[3].sprt[j][i], r[3].r, r[3].g, r[3].b);
            SetDrawMode(&p->unk1DEC[3].mode[j][i], 0, 0, r[3].tpage, 0);
        }
    }
}

void func_80109F94(UIcons *const p, SpriteSource *src) {
    SpriteRect r[2];
    s32 dy = 0;
    s32 i, j;

    grutilsParse2DSprite(src, r, 2);
    for (i = 0; i < 2; i++) {
        if (i == 1) {
            dy = -12;
        }
        for (j = 0; j < 2; j++) {
            setSprt(&p->unk204C[0].sprt[j][i]);
            p->unk204C[0].sprt[j][i].clut = r[0].clut;
            setUV0(&p->unk204C[0].sprt[j][i], r[0].u, r[0].v);
            setWH(&p->unk204C[0].sprt[j][i], r[0].w, r[0].h);
            setRGB0(&p->unk204C[0].sprt[j][i], r[0].r, r[0].g, r[0].b);
            if (func_80133040() != 0) {
                setXY0(&p->unk204C[0].sprt[j][i], 278, dy + 44);
            } else {
                setXY0(&p->unk204C[0].sprt[j][i], 278, 149);
            }
            SetDrawMode(&p->unk204C[0].mode[j][i], 0, 0, r[0].tpage, 0);
            setSprt(&p->unk204C[1].sprt[j][i]);
            p->unk204C[1].sprt[j][i].clut = r[1].clut;
            setUV0(&p->unk204C[1].sprt[j][i], r[1].u, r[1].v);
            setWH(&p->unk204C[1].sprt[j][i], r[1].w, r[1].h);
            setRGB0(&p->unk204C[1].sprt[j][i], r[1].r, r[1].g, r[1].b);
            if (func_80133040() != 0) {
                setXY0(&p->unk204C[1].sprt[j][i], 318, dy + 70);
            } else {
                setXY0(&p->unk204C[1].sprt[j][i], 318, 200);
            }
            SetDrawMode(&p->unk204C[1].mode[j][i], 0, 0, r[1].tpage, 0);
        }
    }
}

void func_8010A208(UIcons *const p, SpriteSource *src) {
    SpriteRect r[9];
    s32 i, j, k;

    grutilsParse2DSprite(src, r, 9);
    for (i = 0; i < 2; i++) {
        for (j = 0; j < 2; j++) {
            for (k = 0; k < 9; k++) {
                setSprt(&p->unk214C[k][j][i]);
                p->unk214C[k][j][i].clut = r[k].clut;
                setUV0(&p->unk214C[k][j][i], r[k].u, r[k].v);
                setWH(&p->unk214C[k][j][i], r[k].w, r[k].h);
                setRGB0(&p->unk214C[k][j][i], r[k].r, r[k].g, r[k].b);
                SetDrawMode(&p->unk278C[k][j][i], 0, 0, r[k].tpage, 0);
            }
        }
    }
}

void func_8010A3B0(UIcons *const p, SpriteSource *src) {
    SpriteRect r;
    s32 dy = 0;
    s32 i, j;

    grutilsParse2DSprite(src, &r, 2);
    for (i = 0; i < 2; i++) {
        if (i == 1) {
            dy = -12;
        }
        for (j = 0; j < 2; j++) {
            setSprt(&p->unk2B4C.sprt[j][i]);
            p->unk2B4C.sprt[j][i].clut = r.clut;
            setUV0(&p->unk2B4C.sprt[j][i], r.u, r.v);
            setWH(&p->unk2B4C.sprt[j][i], r.w, r.h);
            setRGB0(&p->unk2B4C.sprt[j][i], r.r, r.g, r.b);
            if (func_80133040() != 0) {
                setXY0(&p->unk2B4C.sprt[j][i], 240, dy + 102);
            } else {
                setXY0(&p->unk2B4C.sprt[j][i], 240, 207);
            }
            SetDrawMode(&p->unk2B4C.mode[j][i], 0, 0, r.tpage, 0);
        }
    }
}

void func_8010A558(UIcons *const p, SpriteSource *src) {
    SpriteRect r[9];
    s32 i, j, k;

    grutilsParse2DSprite(src, r, 9);
    for (i = 0; i < 2; i++) {
        for (j = 0; j < 2; j++) {
            for (k = 0; k < 9; k++) {
                setSprt(&p->unk2BCC[k][j][i]);
                p->unk2BCC[k][j][i].clut = r[k].clut;
                setUV0(&p->unk2BCC[k][j][i], r[k].u, r[k].v);
                setWH(&p->unk2BCC[k][j][i], r[k].w, r[k].h);
                setRGB0(&p->unk2BCC[k][j][i], 35, 255, 35);
                SetDrawMode(&p->unk320C[k][j][i], 0, 0, r[k].tpage, 0);
            }
        }
    }
}

void func_8010A704(UIcons *const p, SpriteSource *src) {
    s32 i, j, k, n;

    grutilsParse2DSprite(src, p->unk3D1C, 10);
    for (i = 0; i < 2; i++) {
        for (j = 0; j < 2; j++) {
            for (k = 0; k < 9; k++) {
                for (n = 0; n < 2; n++) {
                    setSprt(&p->unk35CC[k][j][i][n]);
                    p->unk35CC[k][j][i][n].clut = p->unk3D1C[0].clut;
                    setRGB0(&p->unk35CC[k][j][i][n], 36, 150, 36);
                }
                SetDrawMode(&p->unk3B6C[k][j][i], 0, 0, p->unk3D1C[0].tpage, 0);
            }
        }
    }
}

void func_8010A888(UIcons *const p, SpriteSource *src) {
    SpriteRect r;
    s32 i, j, k;
    s32 dy = 0;

    grutilsParse2DSprite(src, &r, 1);
    for (i = 0; i < 2; i++) {
        if (i == 1) {
            dy = -12;
        }
        for (j = 0; j < 2; j++) {
            for (k = 0; k < 2; k++) {
                setSprt(&p->unk4BBC[k][j][i]);
                p->unk4BBC[k][j][i].clut = r.clut;
                setUV0(&p->unk4BBC[k][j][i], r.u, r.v);
                setWH(&p->unk4BBC[k][j][i], r.w, r.h);
                setRGB0(&p->unk4BBC[k][j][i], r.r, r.g, r.b);
                if (func_80133040() != 0) {
                    setXY0(&p->unk4BBC[k][j][i], k * 5 + 299, dy + 96);
                } else {
                    setXY0(&p->unk4BBC[k][j][i], k * 5 + 299, 201);
                }
            }
            SetDrawMode(&p->unk4C5C[j][i], 0, 0, r.tpage, 0);
        }
    }
}

void func_8010AA84(UIcons *const p, SpriteSource *src) {
    SpriteRect r[2];
    s32 dy = 0;
    s32 i, j;

    grutilsParse2DSprite(src, r, 2);
    for (i = 0; i < 2; i++) {
        if (i == 1) {
            dy = -12;
        }
        for (j = 0; j < 2; j++) {
            setSprt(&p->unk5274[0].sprt[j][i]);
            p->unk5274[0].sprt[j][i].clut = r[0].clut;
            setUV0(&p->unk5274[0].sprt[j][i], r[0].u, r[0].v);
            setWH(&p->unk5274[0].sprt[j][i], r[0].w, r[0].h);
            setRGB0(&p->unk5274[0].sprt[j][i], r[0].r, r[0].g, r[0].b);
            if (func_80133040() != 0) {
                setXY0(&p->unk5274[0].sprt[j][i], -4, dy + 101);
            } else {
                setXY0(&p->unk5274[0].sprt[j][i], -4, 202);
            }
            SetDrawMode(&p->unk5274[0].mode[j][i], 0, 0, r[0].tpage, 0);
            setSprt(&p->unk5274[1].sprt[j][i]);
            p->unk5274[1].sprt[j][i].clut = r[1].clut;
            setUV0(&p->unk5274[1].sprt[j][i], r[1].u, r[1].v);
            setWH(&p->unk5274[1].sprt[j][i], r[1].w, r[1].h);
            setRGB0(&p->unk5274[1].sprt[j][i], r[1].r, r[1].g, r[1].b);
            if (func_80133040() != 0) {
                setXY0(&p->unk5274[1].sprt[j][i], 51, dy + 99);
            } else {
                setXY0(&p->unk5274[1].sprt[j][i], 51, 199);
            }
            SetDrawMode(&p->unk5274[1].mode[j][i], 0, 0, r[1].tpage, 0);
        }
    }
}

void func_8010ACF8(UIcons *const p, SpriteSource *src) {
    SpriteRect r;
    s32 i, j;
    s32 dy = 0;

    grutilsParse2DSprite(src, &r, 1);
    for (i = 0; i < 2; i++) {
        if (i == 1) {
            dy = -12;
        }
        for (j = 0; j < 2; j++) {
            setSprt(&p->unk5374.sprt[j][i]);
            p->unk5374.sprt[j][i].clut = r.clut;
            setUV0(&p->unk5374.sprt[j][i], r.u, r.v);
            setWH(&p->unk5374.sprt[j][i], r.w, r.h);
            func_8015B7B4(&p->unk5374.sprt[j][i], 0);
            SetSemiTrans(&p->unk5374.sprt[j][i], 0);
            setRGB0(&p->unk5374.sprt[j][i], r.r, r.g, r.b);
            if (func_80133040() != 0) {
                setXY0(&p->unk5374.sprt[j][i], 54, dy + 101);
            } else {
                setXY0(&p->unk5374.sprt[j][i], 54, 203);
            }
            SetDrawMode(&p->unk5374.mode[j][i], 0, 0, r.tpage, 0);
        }
    }
}

void func_8010AED0(UIcons *const p, SpriteSource *src) {
    SpriteRect r;
    s32 dy = 0;
    s32 i, j;

    grutilsParse2DSprite(src, &r, 1);
    for (i = 0; i < 2; i++) {
        if (i == 1) {
            dy = -12;
        }
        for (j = 0; j < 2; j++) {
            setSprt(&p->unk53F4.sprt[j][i]);
            p->unk53F4.sprt[j][i].clut = r.clut;
            setUV0(&p->unk53F4.sprt[j][i], r.u, r.v);
            setWH(&p->unk53F4.sprt[j][i], r.w, r.h);
            setXY0(&p->unk53F4.sprt[j][i], 17, dy + 171);
            setRGB0(&p->unk53F4.sprt[j][i], r.r, r.g, r.b);
            SetDrawMode(&p->unk53F4.mode[j][i], 0, 0, r.tpage, 0);
        }
    }
}

void func_8010B048(UIcons *const p, SpriteSource *src) {
    s32 i, j, k, n;

    grutilsParse2DSprite(src, p->unk44E4, 10);
    for (i = 0; i < 2; i++) {
        for (j = 0; j < 2; j++) {
            for (k = 0; k < 9; k++) {
                for (n = 0; n < 2; n++) {
                    setSprt(&p->unk3D94[k][j][i][n]);
                    p->unk3D94[k][j][i][n].clut = p->unk44E4[0].clut;
                    setRGB0(&p->unk3D94[k][j][i][n], 36, 150, 36);
                }
                SetDrawMode(&p->unk4334[k][j][i], 0, 0, p->unk44E4[0].tpage, 0);
            }
        }
    }
}

void func_8010B1CC(UIcons *const p, SpriteSource *src) {
    SpriteRect r;
    s32 dy = 0;
    s32 i, j;

    grutilsParse2DSprite(src, &r, 1);
    for (i = 0; i < 2; i++) {
        if (i == 1) {
            dy = -12;
        }
        for (j = 0; j < 2; j++) {
            setSprt(&p->unk4CEC.sprt[j][i]);
            p->unk4CEC.sprt[j][i].clut = r.clut;
            setUV0(&p->unk4CEC.sprt[j][i], r.u, r.v);
            setWH(&p->unk4CEC.sprt[j][i], r.w, r.h);
            setXY0(&p->unk4CEC.sprt[j][i], 17, dy + 171);
            setRGB0(&p->unk4CEC.sprt[j][i], r.r, r.g, r.b);
            SetDrawMode(&p->unk4CEC.mode[j][i], 0, 0, r.tpage, 0);
        }
    }
}

void func_8010B344(UIcons *const p, SpriteSource *src) {
    SpriteRect r[10];
    s32 i, j, k;

    grutilsParse2DSprite(src, r, 10);
    for (i = 0; i < 2; i++) {
        for (j = 0; j < 2; j++) {
            for (k = 0; k < 10; k++) {
                setSprt(&p->unk4D74[k][j][i]);
                p->unk4D74[k][j][i].clut = r[k].clut;
                setUV0(&p->unk4D74[k][j][i], r[k].u, r[k].v);
                setWH(&p->unk4D74[k][j][i], r[k].w, r[k].h);
                setRGB0(&p->unk4D74[k][j][i], r[k].r, r[k].g, r[k].b);
                SetDrawMode(&p->unk5094[k][j][i], 0, 0, r[k].tpage, 0);
            }
        }
    }
}

//t typedef struct UIcons { u8 pad0[0x10D8]; Icon unk10D8; Icon unk1158[6]; u8 pad1458[0x1464 - 0x1458]; Icon unk1464; u8 pad14E4[0x1AE8 - 0x14E4]; SPRT unk1AE8[12][2]; DR_MODE unk1CC8[12][2]; u8 pad1DE8[4]; Icon unk1DEC[4]; u8 pad1FEC[0x204C - 0x1FEC]; Icon unk204C[2]; SPRT unk214C[20][2][2]; DR_MODE unk278C[20][2][2]; Icon unk2B4C; SPRT unk2BCC[20][2][2]; DR_MODE unk320C[20][2][2]; SPRT unk35CC[9][2][2][2]; DR_MODE unk3B6C[9][2][2]; SpriteRect unk3D1C[10]; SPRT unk3D94[9][2][2][2]; DR_MODE unk4334[9][2][2]; SpriteRect unk44E4[10]; u8 pad455C[0x4BBC - 0x455C]; SPRT unk4BBC[2][2][2]; DR_MODE unk4C5C[2][2]; u8 pad4C8C[0x4CEC - 0x4C8C]; Icon unk4CEC; u8 pad4D6C[8]; SPRT unk4D74[10][2][2]; DR_MODE unk5094[10][2][2]; Icon unk5274[2]; Icon unk5374; Icon unk53F4; } UIcons;

Player *func_8010B4EC(U3F4 *v, s32 i) {
    s32 range[2] = { 0 };
    s32 dist, who;
    Player *p = 0;

    range[0] = 3000;
    range[1] = 8000;
    if (func_80124A30(D_801C34EC, func_80123A68(D_801C34EC, v->players[i], &v->players[i]->unk738->pos, &v->players[i]->unk738->rot, range, &dist), &who)) {
        p = func_801244FC(D_801C34EC, who);
    }
    return p;
}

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

void func_8010D7D0(Player *p) {
    SVECTOR v;
    s32 i, n;
    Player *o;

    if (p->unk508 < 1200) {
        p->unk508 += p->unk7D4;
    }
    if (p->unk53B != 0) {
        func_8010EB6C(p);
    }
    if (p->unk500 != 0) {
        HitRec *h = func_80124CBC(D_801C34EC);
        Vec3 *at = &p->unk1E4;
        s32 amount;

        h->unk18 = p->unk7C4;
        h->unk14 = 1;
        h->pos = at;
        amount = ABS(p->unk23C) * 10 / p->unkD0;
        func_801253F4(&v, (VECTOR *)&p->unk244);
        func_8012A154(D_801C34F0, (Vec3 *)&v, amount, 1, p->unk500, (s32)at);
        if (h->unk22 != 0) {
            func_8010FDC4(p, (VECTOR *)h, 32);
        }
        p->unk500 = 0;
    }
    if (p->unk542 != 0) {
        n = D_801C34EC->unk1270C;
        for (i = 0; i < n; i++) {
            if (i != p->unk7C8) {
                o = func_801244FC(D_801C34EC, i);

                if (o->unk542 != 0) {
                    func_8010ED2C(p, o);
                }
            }
        }
    }
    func_8010D9B0(p);
}

void func_8010D9B0(Player *p) {
    s32 n, m;

    if (p->unk537 != 0) {
        p->unk537 = func_8010F3CC(p, &p->unk450, &p->unk1F8);
    }
    if (p->unk504 != 0) {
        n = p->unk504 >> 2;
        if (n > 80) {
            n = 80;
        }
        p->unk1E4.vx += p->unk454.vx * n >> 12;
        p->unk1E4.vy += p->unk454.vy * n >> 12;
        m = p->unk504 >> 2;
        if (m != 0) {
            p->unk504 -= m;
        } else {
            p->unk504 = 0;
        }
    }
    if (p->unkA4 != 0) {
        p->unk53E = 1;
        if (p->unk508 < 180) {
            p->unk536 = 0;
            p->unk541 = 1;
            func_80147764(p, 180);
        } else {
            p->unkA4 = 0;
            p->unk738->unkD = 1;
            p->unk541 = 0;
            p->unk536 = 128;
            func_80147778(p);
        }
    }
    if (p->unk53C != 0) {
        p->unk53C = func_8010F52C(p, &p->unk534, &p->unk738->unk8, &p->unk53F);
    }
    if (p->unk53D != 0) {
        p->unk53D = func_8010F52C(p, &p->unk535, &p->unk738->unk9, &p->unk540);
    }
    if (p->unk53E != 0) {
        p->unk53E = func_8010F52C(p, &p->unk536, &p->unk738->unkA, &p->unk541);
    }
    if (p->unk80 != 0) {
        if (p->unk506 >= 16) {
            p->unk538 = 0;
            p->unk537 = p->unk538;
        } else {
            p->unk214.vx = 0;
            p->unk214.vz = 0;
        }
    }
}

INCLUDE_ASM("asm/main/nonmatchings/game_a", func_8010DBC4);

void func_8010EB6C(Player *p) {
    HitRec *h;
    SVECTOR v;
    s32 i, n, from;
    Player *o;
    s32 kind, id;

    if (p->unk829 != 0) {
        from = 4;
        n = p->unk738->unk48;
    } else {
        from = 1;
        n = 2;
    }
    for (i = from; i < n; i++) {
        if (p->unk2C8[i].hit != 0 && p->unkA4 == 0) {
            kind = p->unk2C8[i].unk1E;
            id = p->unk2C8[i].unk1C;
            if (kind >= 16 && kind < 288) {
                if (p->unk829 == 0) {
                    p->unk2C8[i].hit = 0;
                } else {
                    h = func_80124CBC(D_801C34EC);
                    h->pos = &p->unk1E4;
                    h->unk18 = p->unk7C4;
                    h->unk14 = 1;
                    if (p->unk53A != 0) {
                        func_801253F4(&v, (VECTOR *)&p->unk460);
                    } else {
                        o = func_801244FC(D_801C34EC, func_801233B4(D_801C34EC, id));
                        if (func_8010ED2C(p, o) == 0) {
                            continue;
                        }
                        func_8010F6C0(p, i, o);
                    }
                    p->unk508 = 0;
                    p->unk50A = kind;
                    func_8012A154(D_801C34F0, (Vec3 *)&v, 1, 1, p->unk2C8[i].unk1C, 0);
                }
            }
        }
    }
}

INCLUDE_ASM("asm/main/nonmatchings/game_a", func_8010ED2C);

s32 func_8010F3CC(Player *p, s32 *want, s32 *cur) {
    s32 d, n, r;

    d = *want - *cur;
    mathBoundAngle(&d);
    if (p->unk6BC == 0) {
        if (ABS(d) < 22) {
            *cur = *want;
            r = 0;
        } else {
            n = func_80176C1C(*cur, *want, 5);
            if (p->unk50C != 0) {
                d = n - *cur;
                mathBoundAngle(&d);
                *want += d * 70 / 100;
                mathBoundAngle(want);
                p->unk50C -= p->unk7D4;
                if (p->unk50C < 0) {
                    p->unk50C = 0;
                }
            }
            *cur = n;
            r = 1;
        }
    } else {
        r = 0;
    }
    return r;
}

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

void func_8010F5B8(Player *p, s32 i, s32 v) {
    s32 d, t;
    HdpPoint *h = &((HdpPoints *)p->unk2C4)->pts[i];

    t = h->depth + v;
    d = -h->nx * t >> 12;
    func_8010F7A4(p, &d, &p->unk46C[0]);
    p->unk1E4.vx += d;
    d = -h->ny * t >> 12;
    func_8010F7A4(p, &d, &p->unk46C[1]);
    p->unk1E4.vy += d;
    d = -h->nz * t >> 12;
    func_8010F7A4(p, &d, &p->unk46C[2]);
    p->unk1E4.vz += d;
}

void func_8010F6C0(Player *a, s32 i, Player *b) {
    Vec3 d;
    HdpPoint *p = &((HdpPoints *)a->unk2C4)->pts[i];
    s32 n = p->depth + 2;

    d.vx = -p->nx * n >> 13;
    d.vy = -p->ny * n >> 13;
    d.vz = -p->nz * n >> 13;
    a->unk1E4.vx += d.vx;
    a->unk1E4.vy += d.vy;
    a->unk1E4.vz += d.vz;
    b->unk1E4.vx -= d.vx;
    b->unk1E4.vy -= d.vy;
    b->unk1E4.vz -= d.vz;
}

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

void func_8010FCFC(UDEC *a, Vec3 *v) {
    Vec3 d, w;
    Focus *f;

    func_80125050(&a->unk1E4, a->unk38, &d);
    func_801253C8(&w, v);
    if (d.vx * w.vx + d.vy * w.vy + d.vz * w.vz > 0) {
        f = &D_801C34EC->focus;
        if (f->unk1C >= 0) {
            a->unk914 = f->unk1C;
            func_80147A6C(a, -800);
        }
    }
}

void func_8010FDC4(Player *p, VECTOR *v, s32 speed) {
    while (v->vx > 16383 || v->vx < -16383 || v->vy > 16383 || v->vy < -16383 || v->vz > 16383 || v->vz < -16383) {
        v->vx >>= 2;
        v->vy >>= 2;
        v->vz >>= 2;
    }
    VectorNormal(v, (VECTOR *)&p->unk454);
    if (speed < 0) {
        speed = 0;
    }
    p->unk504 = speed;
}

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

void func_80112484(U25A *p, Vec3 *out) {
    SVECTOR v;
    s32 h = (u16)p->unk25A >> 1;

    if (p->unk254 & 0x10000) {
        func_801254DC(out, ((Vec3 *)p)->vx << 5, (((Vec3 *)p)->vy << 5) + h, ((Vec3 *)p)->vz << 5);
    } else {
        func_80125518(&v, p->unk24C[0] << 5, p->unk24C[1] << 5, p->unk24C[2] << 5);
        if (p->unk254 & 0x80) {
            v.vy += h;
        } else {
            v.vz += h;
        }
        mathMulTransVecShort(p->unk8, &v, (VECTOR *)out);
        out->vx += p->unk0->vx << 5;
        out->vy += p->unk0->vy << 5;
        out->vz += p->unk0->vz << 5;
    }
}

void func_801125C4(U25A *p, Spray *out, s16 i) {
    SVECTOR sv;
    VECTOR v;

    if (i != 0) {
        v.vx = (u16)p->unk25A;
    } else {
        v.vx = -(u16)p->unk25A;
    }
    func_80125518(&sv, v.vx >> 1, 0, -p->unk25A);
    if (p->unk254 & 0x80) {
        sv.vy = sv.vz;
        sv.vz = 0;
    }
    if (p->unk254 & 0x10000) {
        func_80125518(&out->unk10[i], sv.vx, sv.vy, sv.vz);
        func_801254DC((Vec3 *)&v, sv.vx, sv.vy, sv.vz);
    } else {
        mathMulTransVecShort(p->unk8, &sv, &v);
        func_80125518(&out->unk10[i], v.vx, v.vy, v.vz);
    }
    if (p->unk254 & 0x10) {
        func_80125518(&out->unk20[i], v.vx << p->unk263 >> 4, v.vy << p->unk263 >> 4, v.vz << p->unk263 >> 4);
    }
    if (p->unk254 & 4) {
        out->unk20[i].vx += 127 - (rand() & 0x7F) * 2;
        out->unk20[i].vy += 127 - (rand() & 0x7F) * 2;
        out->unk20[i].vz += 127 - (rand() & 0x7F) * 2;
    }
}

void func_801127C0(U25A *p, Spray *out) {
    SVECTOR sv;
    VECTOR v;
    s16 n;
    s32 fuzzy;

    func_80112484(p, (Vec3 *)out);
    func_801125C4(p, out, 0);
    func_801125C4(p, out, 1);
    n = 0;
    if (p->unk263 != 0) {
        n = (u16)p->unk25A << p->unk263 >> 4;
    }
    if (p->unk254 & 0x80) {
        func_80125518(&sv, 0, n, p->unk258 * 32);
    } else {
        func_80125518(&sv, 0, -p->unk258 * 32, n);
    }
    if (p->unk254 & 0x10000) {
        func_80125518(&out->unk30, sv.vx, sv.vy, sv.vz);
    } else {
        if (p->unk4 != 0) {
            sv.vx += ((Vec3 *)p->unk4)->vx << 5 >> 6;
            sv.vy += ((Vec3 *)p->unk4)->vy << 5 >> 6;
            sv.vz += ((Vec3 *)p->unk4)->vz << 5 >> 6;
        }
        mathMulTransVecShort(p->unk8, &sv, &v);
        func_80125518(&out->unk30, v.vx, v.vy, v.vz);
    }
    fuzzy = p->unk254 & 8 || p->unk254 & 4;
    if (fuzzy) {
        out->unk38.vx = 127 - (rand() & 0xFE);
        out->unk38.vy = 127 - (rand() & 0xFE);
        out->unk38.vz = ((u16)p->unk25A >> 3) + (rand() & 0x7F);
        out->unk30.vx -= out->unk38.vx;
        out->unk30.vy -= out->unk38.vy;
        out->unk30.vz -= out->unk38.vz;
    }
}

INCLUDE_ASM("asm/main/nonmatchings/game_a", func_801129F4);

INCLUDE_ASM("asm/main/nonmatchings/game_a", func_80112DE0);

static inline s32 trailWrap(Trail *t, s32 i) {
    if (t->unk268 < i) {
        s32 j = i - 1;
        return j - t->unk268;
    }
    return i;
}

s32 func_80112ECC(Trail *t, s32 back, Vec3 *out) {
    s32 odd = back & 1;
    s32 bad;
    s32 first, last;
    Vec3 *p;

    back >>= 1;
    bad = t == 0 || t->unk268 < back || t->unk254 == 0;
    if (bad) {
        return 0;
    }
    first = t->unk25E >> t->unk261;
    last = t->unk25F;
    back += first;
    if (last < first) {
        s32 k = last + 1;
        last = t->unk268 + k;
    }
    if (back < first || last < back) {
        return 0;
    }
    back = trailWrap(t, back);
    p = &t->rec[back].pos;
    out->vx = p->vx >> 5;
    out->vy = p->vy >> 5;
    out->vz = p->vz >> 5;
    if (odd) {
        back++;
        if (back < first || last < back) {
            return 0;
        }
        back = trailWrap(t, back);
        p = &t->rec[back].pos;
        out->vx = (out->vx + (p->vx >> 5)) >> 1;
        out->vy = (out->vy + (p->vy >> 5)) >> 1;
        out->vz = (out->vz + (p->vz >> 5)) >> 1;
    }
    return 1;
}

INCLUDE_ASM("asm/main/nonmatchings/game_a", func_8011305C);

INCLUDE_ASM("asm/main/nonmatchings/game_a", func_8011397C);

INCLUDE_ASM("asm/main/nonmatchings/game_a", func_80113D0C);

void func_8011425C(s32 a, s32 b) {
    s32 *p;
    s32 *q;
    s32 n, i, v;

    p = (s32 *)0x800201D0;
    v = *p;
    p = (s32 *)0x800201D4;
    v = *p;
    p = (s32 *)0x800201D8;
    if (a) {
        v = *p;
    }
    p = (s32 *)0x800201DC;
    v = *p;
    p = (s32 *)0x800201E0;
    func_8016CE78(*p);
    D_801C3780 = *p;
    p = (s32 *)0x800201E4;
    q = (s32 *)*p;
    p = (s32 *)0x800201EC;
    func_8016B1F0((s32 *)*p);
    n = *q++;
    for (i = 0; i < n; i++) {
        if (*q != 0) {
            func_801643F8((Obj *)*q, D_801C3780, b ? func_801143B0 : func_801143B8);
        }
        q++;
    }
}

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

void func_801181F0(Flyer *f) {
    VECTOR v;
    Car *cs = f->car;
    SVECTOR *rot;
    MATRIX *m;
    s32 on;

    if (f->unk2D4 < 1000) {
        f->unk2D4 += (s16)timerGetFrameTicks();
    }
    rot = &cs->rot;
    cs->rot.vx += f->unk29C >> 3;
    cs->rot.vz += f->unk298 >> 3;
    cs->rot.vy += f->unk2A0 >> 3;
    m = &cs->mat;
    mathBoundSAngle(&rot->vx);
    mathBoundSAngle(&cs->rot.vy);
    mathBoundSAngle(&cs->rot.vz);
    RotMatrixYXZ(rot, m);
    if (f->unk302 == 0) {
        func_801253C8(&f->unk23C, &cs->pos);
        func_80125490((s32 *)&f->unk98, (s32 *)m);
    }
    v.vx = 0;
    v.vy = f->unk278 >> 6;
    v.vz = 0;
    if (f->unk300 == 0) {
        func_80125464(&f->unk260, rot);
        on = f->unk2C0 == 0x140 || f->unk2C0 == 0x154 || f->unk2C0 == 0x14A || f->unk2C0 == 0x186;
        if (on) {
            f->unk260.vx = func_80176C1C(f->unk260.vx, f->unk1E, 3);
        }
        RotMatrixYXZ(&f->unk260, &f->unk78);
    } else {
        on = f->unk2C0 == 0x17C && f->unk309 != 0;
        if (on) {
            f->unk260.vx = func_80176C1C(f->unk260.vx, 0, 3);
            RotMatrixYXZ(&f->unk260, &f->unk78);
        }
    }
    mathMulTransVec(&f->unk78, &v, &f->unk248);
    cs->pos.vx += f->unk248.vx;
    cs->pos.vy += f->unk248.vy;
    cs->pos.vz += f->unk248.vz;
    if (f->unk310 != 0) {
        if (f->unk2D4 >= 180) {
            f->unk310 = 0;
            cs->unkD = 1;
        } else {
            cs->unkA = func_80176CBC(cs->unkA, 0, 5);
        }
    } else if (cs->unkA != 0x80) {
        cs->unkA = func_80176CBC(cs->unkA, 0x80, 5);
    }
}

void func_80118484(Camera *c) {
    s32 fps = func_80178A2C();
    s32 n;

    if (fps != 0) {
        c->unk274 = c->unk270 * (s16)timerGetFrameTicks();
        n = (s16)timerGetFrameTicks() * 195;
        c->unk288 = c->unk284 * n / 1000 << 6;
        n = (s16)timerGetFrameTicks() * 195;
        c->unk280 = c->unk27C * n / 1000 << 6;
        c->unk294 = c->unk28C * c->unk290 * (s16)timerGetFrameTicks();
        c->unk29C = c->unk29C * c->unk2A4 / fps;
        c->unk298 = c->unk298 * c->unk2A4 / fps;
        c->unk278 = c->unk278 * c->unk2A4 / fps;
        c->unk2F4 = c->unk2F4 * c->unk2A4 / fps;
        c->unk2F2 = c->unk2F2 * c->unk2A4 / fps;
        c->unk2A8 = c->unk2A8 * c->unk2A4 / fps;
        c->unk2A4 = fps;
    }
}

void func_801187A0(Flyer *f) {
    s32 step, off;

    if (ABS(f->unk278) < f->unk274 * 2) {
        f->unk278 = 0;
    } else {
        step = f->unk274;
        if (f->unk303 != 0) {
            step *= 2;
        }
        if (f->unk2FC != 0) {
            f->unk278 -= step;
        } else {
            step *= 2;
            f->unk278 -= step;
        }
    }
    off = f->unk298 != 0 && f->unk2C0 != 0x17C;
    if (off) {
        f->unk298 = func_80176C1C(f->unk298, 0, 5);
    }
    if (f->unk29C != 0) {
        f->unk29C = func_80176C1C(f->unk29C, 0, 5);
    }
    if (f->unk303 != 0) {
        func_80118980(f);
    } else if (f->unk305 != 0) {
        func_80118D04(f);
    } else if (f->unk278 < f->unk274 * 2) {
        f->unk300 = 0;
        f->unk278 = 0;
    }
    if (f->unk306 != 0) {
        if (f->unk5E < 0) {
            f->unk5E = func_80118174((UDEC2 *)f, f->unk5E);
            f->unk2D8 = 100;
            f->unk30 = (s32)(f->path->pts + f->unk5E);
            f->unk2DC = 0;
        }
    }
    f->car->rot.vy = f->unk2F6 + f->unk2F0;
    f->car->rot.vx = f->unk2F8 + f->unk2EE;
}

INCLUDE_ASM("asm/main/nonmatchings/game_a", func_80118980);

INCLUDE_ASM("asm/main/nonmatchings/game_a", func_80118D04);

INCLUDE_ASM("asm/main/nonmatchings/game_a", func_80118F78);

void func_801196F8(Camera *c) {
    VECTOR ang;
    s32 dist, yaw, z, on;
    Car *cs = c->unk38;
    HdpPoint *hp;
    s32 slope, old;

    if (c->unk315 != 0) {
        if (func_80122F24(D_801C34EC, &c->unk38->pos, 12000, &dist) == 0 && dist > 2400) {
            c->unk38->unkC = 1;
            c->unk315 = 0;
        }
    }
    if (c->unk315 == 0) {
        slope = 0;
        hp = &c->pts[0];
        on = c->pts[0].hit != 0 && hp->nz < -2400;
        if (on) {
            if (hp->unk1E >= 0x334 && hp->unk1E < 0x33D) {
                slope = 1;
            }
            c->unk2D0 = hp->unk1E;
            z = cs->pos.vz + c->unk2E6 + (-hp->nz * hp->depth >> 12);
            if (hp->depth > 3) {
                cs->pos.vx += -hp->nx * hp->depth >> 12;
                cs->pos.vy += -hp->ny * hp->depth >> 12;
                cs->pos.vz = z - c->unk2E6;
            }
            if (c->unk309 != 0) {
                func_80119BBC((U309 *)c);
                c->unk309 = 0;
            }
            func_80125130((VECTOR *)&c->pts[0].nx, &ang);
            ang.vx -= 1024;
            mathBoundAngle((s32 *)&ang.vx);
            yaw = cs->rot.vz - ang.vz;
            mathBoundAngle(&yaw);
            c->unk2F6 = ang.vx * rsin(yaw) >> 12;
            c->unk2F8 = ang.vx * rcos(yaw) >> 12;
        } else if (c->unk309 == 0) {
            func_80119BBC((U309 *)c);
        }
        if (c->unk309 != 0) {
            c->unk2B4 = c->unk2B8 + ((s16)timerGetFrameTicks() * -(c->unk2AC * 18) * c->unk2AC >> 12);
            if (c->unk2AC < 600) {
                c->unk2AC += (s16)timerGetFrameTicks();
            }
            old = cs->pos.vz;
        }
        cs->pos.vz += c->unk2B4;
        if (c->unk310 != 0) {
            cs->pos.vz += c->unk2E6 - c->unk2E6 * cs->unkA / 128;
        }
        if (slope) {
            func_801F80A8(c);
        }
    }
}

void func_80119A4C(Camera *c) {
    s32 i, j, bad, same;
    HdpPoint *p, *q;

    for (i = 1; i < c->unk38->unk48; i++) {
        p = &c->pts[i];
        if (p->hit != 0) {
            bad = p->nz < -2400 || (p->unk1E >= 400 && p->unk1E < 419);
            if (bad) {
                p->hit = 0;
            } else {
                for (j = 1; j < c->unk38->unk48; j++) {
                    if (i != j) {
                        q = &c->pts[j];
                        if (q->hit != 0) {
                            same = p->nx == q->nx && p->ny == q->ny && p->nz == q->nz;
                            if (same) {
                                if (ABS(p->depth) > ABS(q->depth)) {
                                    q->hit = 0;
                                } else {
                                    p->hit = 0;
                                    p = q;
                                }
                            }
                        }
                    }
                }
            }
        }
    }
}

void func_80119BBC(U309 *p) {
    p->unk309 = 1;
    p->unk2AC = 0;
    p->unk2B0 = p->unk38->unk24 + p->unk2E6;
    p->unk2B4 = 0;
    p->unk2B8 = 0;
}

void func_80119BF4(Camera *c) {
    s32 dist;

    if (c->unk38->unkC != 0) {
        if (c->unk2A4 != func_80178A2C()) {
            func_80118484(c);
        }
        if (func_80122F24(D_801C34EC, &c->unk38->pos, 4000, &dist) != 0) {
            c->unk30F = 1;
        } else {
            c->unk30F = 0;
        }
        if (c->unk310 != 0) {
            if (c->unk278 != 0) {
                c->unk278 -= c->unk274 * 4;
                if (c->unk278 < 0) {
                    c->unk278 = 0;
                }
            }
            func_801181F0((Flyer *)c);
        } else {
            s32 idle = c->unk311 != 0 && c->unk312 == 0 && c->unk314 == 0;

            if (idle) {
                s32 near;

                c->unk3C = 0;
                near = c->unk30F != 0 && c->unk14 < 1600;
                if (near) {
                    Player *p = func_80124820(D_801C34EC, &c->unk38->pos, &c->unk38->rot, 0, 1200);

                    if (p != 0) {
                        s32 zone = func_800FF594(c->unk40, &p->unk3C->pos);

                        if (zone == func_800FF594(c->unk40, &c->unk38->pos)) {
                            c->unk3C = p->unk3C;
                            c->unk312 = 1;
                            c->unk66 = 0;
                        }
                    }
                }
            }
            func_80100630((UDEC2 *)c);
        }
        func_80118F78(c);
    } else if (c->unk315 != 0) {
        if (func_80122F24(D_801C34EC, &c->unk38->pos, 12000, &dist) == 0 && dist > 2400) {
            c->unk38->unkC = 1;
            c->unk315 = 0;
        }
    }
}

void func_80119E24(void) {
    switch (D_801C34EC->unk12688) {
    case 0:
        func_801F5450();
        break;
    case 7:
        func_801F7B44();
        break;
    case 2:
        func_801F7F28();
        break;
    case 5:
        func_801F7538();
        func_801F5440();
        break;
    case 3:
        func_801F5E8C();
        func_801F8258();
        break;
    case 8:
        func_801F6420();
        break;
    case 6:
        func_801F5414();
        break;
    case 9:
        func_801F5DE0();
        break;
    }
}

INCLUDE_ASM("asm/main/nonmatchings/game_a", func_80119F04);

void func_8011A0F4(void) {
    switch (D_801C34EC->unk12688) {
    case 0:
        func_801F550C();
        break;
    case 7:
        func_801F7BF8();
        break;
    case 2:
        func_801F7FD4();
        break;
    case 5:
        func_801F763C();
        func_801F550C_g();
        break;
    case 3:
        func_801F5F14();
        func_801F82E4();
        break;
    case 8:
        func_801F6514();
        break;
    case 6:
        func_801F54A8();
        break;
    case 9:
        func_801F5E94();
        break;
    }
}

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

void func_8011A308(Rec32 *r, Obj *o, void *b) {
    switch (o->hdr.f.type) {
    case 0x1F5:
    case 0x1FE:
        r->unk1C = 1;
        r->unk1E = 30;
        break;
    case 0x1F7:
    case 0x200:
        r->unk1C = 10;
        r->unk1E = 40;
        break;
    case 0x1F8:
    case 0x201:
        r->unk1C = 20;
        r->unk1E = 80;
        break;
    case 0x1F9:
    case 0x202:
        r->unk1C = 40;
        r->unk1E = 150;
        break;
    case 0x1FA:
        r->unk1C = 5;
        r->unk1E = 15;
        break;
    case 0x1FB:
        r->unk1C = 1;
        r->unk1E = 5;
        break;
    case 0x1FC:
        r->unk1C = 1;
        r->unk1E = 15;
        break;
    case 0x1F6:
    case 0x1FD:
    case 0x1FF:
        r->unk1C = 5;
        r->unk1E = 20;
        break;
    }
    r->obj = o;
    r->unk14 = 0;
    r->unk18 = 0;
    func_801253C8(&r->pos, (Vec3 *)b);
    r->obj->hdr.f.unk2 = func_8012A0B8((U7D0 *)D_801C34F0, 27, (s32 *)r, (s32)&r->pos);
}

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

void func_8011AC14(ObjRef *a, Vec3 *pos) {
    s32 done = 0;
    s32 n = 0;
    s32 i = 0;
    Rec110 *r = D_801C7030;

    while (i < 5 && !done) {
        if (r->unk103 == 0) {
            if ((a->unk10->unk3 & 0x7F) >= 4) {
            s32 j;
            s32 *src;
            s32 *dst;
            s32 size;

            r->pos.vx = pos->vx;
            r->pos.vy = pos->vy;
            r->pos.vz = pos->vz;
            memCopyWords((s32 *)&r->head, (s32 *)a->unk14, 9);
            a->unk10->unk18 = (s32 *)&r->head;
            a->unk10->unk4 = 3;
            r->unk101 = 0;
            r->unk102 = 0;
            r->unk103 = 2;
            r->unkF4 = a->unk10;
            src = a->unk14->prims;
            r->head.prims = r->words;
            j = 0;
            do {
                if (j >= a->unk14->unk12) {
                    break;
                }
                dst = &r->words[n];
                size = ((ModelPrim *)src)->len;
                memCopyWords(dst, src, size);
                if (j == a->unk14->unk2) {
                    u16 *t = (u16 *)(dst + 3);

                    r->unkFA = t[1];
                    t[1] = r->unkF8;
                }
                n += size;
                src += ((ModelPrim *)src)->len;
                j++;
            } while (j < 4);
            done = 1;
        }
        }
        r++;
        i++;
    }
}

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

void func_8011B57C(s32 kind, SpriteObj *m) {
    u8 *prim;
    SpinUv *r;
    u16 *idx;
    s16 i, j;
    s32 fresh;

    if ((u8)m->unk2 == 0) {
        m->unk2 = 1;
        prim = m->prims;
        for (i = 0; i < m->count;) {
            r = &D_801CAE10[D_801C32CC];
            r->unk20 = kind == 0x1B7;
            r->unk14 = (s32 *)(prim + 0x18);
            r->unk1C = *r->unk14;
            idx = (u16 *)(prim + 4);
            r->unk8 = (rand() & 0xFFF) + 1;
            if (kind == 0x1B7) {
                r->unk18 = (rand() & 0x1FF) + 0x100;
            } else {
                r->unk18 = (rand() & 0x3FF) + 0x200;
            }
            for (j = 0, fresh = 1; j < D_801C32CC && fresh; j++) {
                fresh = D_801CAE10[j].unkC != &m->verts[idx[0]];
            }
            if (fresh) {
                r->unkC = &m->verts[idx[0]];
                r->unk10 = &m->verts[idx[1]];
                r->dx = r->unkC->vy >> 3;
                r->dy = -(r->unkC->vx >> 3);
                r->dz = 0;
            } else {
                r->unkC = 0;
            }
            i++;
            prim += ((ModelPrim *)prim)->len * 4;
            D_801C32CC++;
        }
    }
}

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

void func_8011B994(Particle *p) {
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

void func_8011D3A4(s32 i, s8 v) {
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

void func_8011D704(Vec3 *pos) {
    Vec3 v;
    s32 a;
    Particle *p;

    v.vx = v.vy = 0;
    v.vz = 80;
    func_8011BC6C(pos, &v, 100, 74, 0, 0);
    for (a = 0; a < 4096; a += 512) {
        v.vx = rsin(a) >> 5;
        v.vy = rcos(a) >> 5;
        v.vx >>= 1;
        v.vy >>= 1;
        v.vz = 60;
        func_8011BC6C(pos, &v, (rand() & 31) + 60, 74, 0, 0);
    }
    func_8011BC6C(pos, 0, 100, 14, 0, 0);
    func_8011BC6C(pos, 0, 75, 14, 0, 0);
    func_8011BC6C(pos, 0, 40, 7, 0, 0);
    p = func_8011D40C(pos, 120, 0, 62);
    p->unk34 = 80;
    p->unk35 = 0;
    p->unk36 = -8;
    p->unk37 = 20;
    p->unk38 = 0;
    p->vel.vx = 0;
    p->vel.vy = 0;
    p->vel.vz = 10;
    p->unk33 = 0;
    p = func_8011D40C(pos, 42, 0, 69);
    p->rot.vx = 0;
    p->rot.vy = 0;
    p->rot.vz = 400;
    p->unk3E = 0;
    p->unk34 = 90;
    p->unk35 = 0;
    p->unk36 = 20;
    p->unk37 = 20;
    p->unk38 = 0;
}

void func_8011D8AC(Vec3 *pos, MATRIX *m) {
    VECTOR v;
    VECTOR at;
    s32 size, kind;

    if (func_80178A70() & 1) {
        v.vx = 0x600 - (rand() & 0xC00);
        v.vy = 2800;
        v.vz = 0;
        mathMulTransVec(m, &v, &at);
        func_80124FC8(pos, (Vec3 *)&at, (Vec3 *)&at);
        at.vz = pos->vz + 160;
        v.vx = 64 - (rand() & 0x7F);
        v.vy = 64 - (rand() & 0x7F);
        v.vz = (rand() & 0x1F) + 80;
        size = (rand() & 15) + 65;
        switch (rand() & 7) {
        case 0:
            kind = 23;
            break;
        case 1:
            kind = 21;
            break;
        case 2:
            kind = 22;
            break;
        case 3:
            kind = 20;
            break;
        case 4:
            kind = 31;
            break;
        case 5:
            kind = 14;
            size -= 55;
            break;
        case 6:
            kind = 6;
            size -= 55;
            break;
        default:
            kind = 15;
            size -= 55;
            break;
        }
        if (rand() & 1) {
            func_8013CAE0((SoundBank *)D_801C34F4, 14, (Vec3 *)&at);
        }
        func_8013CDD4((U298 *)D_801C34F4, (Vec3 *)&at);
        func_8011D3A4(func_8011BC6C((Vec3 *)&at, (Vec3 *)&v, (u16)size, kind, 0, 0), 0);
    }
}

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

s32 func_80120170(Game *g, s32 i) {
    return (g->unk127B2[i] & 1) | (g->unk127B6[i] & 1) << 1 | (g->unk127BA[i] & 1) << 2 | (g->unk127C2[i] & 1) << 3
        | (g->unk127BE[i] & 1) << 4 | (g->unk127C6[i] & 1) << 5 | ((g->players + i)->unk19E & 1) << 6
        | ((g->players + i)->unk1A3 & 1) << 7 | ((g->players + i)->unk196 & 1) << 8 | ((g->players + i)->unk197 & 1) << 9
        | ((g->players + i)->unk198 & 1) << 10;
}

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

void func_80120B68(Game *g) {
    s32 i;
    UDEC *u;
    GamePath *a;

    g->unk127E2 = 0;
    func_8016BB9C();
    u = (UDEC *)&g->nodes;
    func_8016BB58();
    a = &g->path;
    func_80100A28();
    func_800FF868(u);
    func_800FEC24((GamePath *)g->unk3C44);
    func_800FEC24(a);
    func_80140BBC(&g->camera, a);
    func_8016F018(0, 255, 255, 255);
    viewSetBgColor(100, 125, 150);
    func_8016CE68(0x2000);
    func_801686BC();
    func_8016A630();
    func_80164D98();
    func_8013E62C();
    func_80127344();
    func_801333BC(D_801B2E1C);
    if (g->unk7D8 == 0) {
        D_801C37B0 = 0;
        D_801C37B4 = 0;
        D_801C37B8 = 0;
        D_801C37C0 = 0;
        D_801C37C4 = 1;
        D_801C37AC = 0;
    }
    func_800FF868(u);
    g->unk1267C = 16000;
    switch (g->unk12688) {
    case 0:
        for (i = 0; i < 4; i++) {
            func_801F585C(&g->lanes[i], i);
        }
        g->unk1267C = 2400;
        break;
    case 2:
        func_801F5478((u8 *)g + 0x11AC0);
        func_801F7578((u8 *)g + 0x11B1C);
        func_801F5CF0((u8 *)g + 0x11B70);
        g->unk1267C = 1520;
        break;
    case 3:
        g->unk1267C = 1000;
        break;
    case 1:
        g->unk1267C = 2720;
        break;
    case 6:
        g->unk1267C = 4000;
        break;
    case 5:
        func_801F66CC((u8 *)g + 0x11C24);
        g->unk1267C = 3600;
        break;
    case 7:
        func_801F5D68((u8 *)g + 0x11870);
        func_801F5458((u8 *)g + 0x118E4);
        g->unk1267C = 1520;
        break;
    case 4:
        g->unk12680 = 6000;
        g->unk1267C = 480;
        break;
    case 8:
        for (i = 0; i < 2; i++) {
            func_801F5420((u8 *)g + 0x11D50 + i * 0x70, i);
        }
        g->unk1267C = 2000;
        break;
    case 9:
        g->unk1267C = 3200;
        break;
    case 10:
        func_801F592C((u8 *)g + 0x11E90);
        func_801F5438((u8 *)g + 0x11EA4);
        g->unk1267C = 2400;
        break;
    case 11:
        g->unk1267C = 8000;
        func_801F54C8(g->unk10FF4);
        break;
    }
    g->unk12754 = g->unk12750;
}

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
    return (s16)func_800FED80((GamePath *)(p + 0x15CC), 1);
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

void func_801217A0(Game *g) {
    s32 i;

    g->unk127A8 = 0;
    for (i = 0; i < g->unk12750; i++) {
        if ((&g->ais[i])->p.unk8C == 0) {
            if (g->ais[i].unk945 != 0) {
                g->unk127A8++;
            }
        }
    }
    if (g->unk7D8 != 0) {
        if (g->unk127DE != 0) {
            if (g->unk12790 != 0) {
                if (g->unk127E6 == 0) {
                    func_80121938(g);
                    g->unk127E6 = 1;
                }
                g->unk12790 -= (s16)timerGetFrameTicks();
                if (g->unk12790 <= 0) {
                    g->unk12790 = 0;
                }
            } else {
                func_80121A00(g);
            }
        } else if (g->unk127DF != 0) {
            func_80121C44(g);
        } else if (g->unk127E0 != 0) {
            func_8012224C(g);
        } else if (g->unk127E1 != 0) {
            func_80122398(g);
        } else {
            func_801223FC(g);
        }
    }
}

void func_80121938(Game *g) {
    s32 i;

    for (i = 0; i < g->unk12750; i++) {
        func_800F6D3C((UDEC *)&g->ais[i], g->unk127A0);
        if (++g->unk127A0 >= 4) {
            g->unk127A0 = 0;
        }
        g->ais[i].unk947 = 0;
    }
}

INCLUDE_ASM("asm/main/nonmatchings/game_a", func_80121A00);

INCLUDE_ASM("asm/main/nonmatchings/game_a", func_80121C44);

void func_80121E70(Game *g, Player *p, s32 mode) {
    s32 first, second;
    s32 i;
    UDEC *a;

    func_8012208C(g, p, &first, &second);
    if (first >= 0) {
        a = (UDEC *)&g->ais[first];
        a->unk8 = 3;
        a->unk58 = mode;
        a->unk34 = &p->unk1E4;
        a->unk780 = 0;
        func_800F5E1C(a, (Car *)g->unk1241C[p->unk7C8]);
        if (a->unk6F != 0) {
            a->unk822 = 1;
        }
    }
    if (g->unk7D4 > 0) {
        a = (UDEC *)&g->ais[second];
        if (second >= 0) {
            a->unk8 = 3;
            a->unk58 = mode;
            a->unk34 = &p->unk1E4;
            a->unk780 = 0;
            func_800F5E1C(a, (Car *)g->unk1241C[p->unk7C8]);
        }
    }
    for (i = 0; i < g->unk12750; i++) {
        a = (UDEC *)&g->ais[i];
        if (g->unk7D8 == 0) {
            if (&a->unk1A4 != &p->unk1A4 && i != first && i != second) {
                a->unk58 = 0;
            }
        } else {
            func_800F6D3C(a, g->unk127A0);
            g->unk127A0++;
            if (g->unk127A0 >= 4) {
                g->unk127A0 = 0;
            }
            a->unk947 = 0;
        }
    }
}

void func_8012208C(Game *g, Player *p, s32 *first, s32 *second) {
    VECTOR at;
    Vec3 v;
    s32 i, d;
    s32 best, next;
    Player *a;

    v.vx = 0;
    v.vz = 0;
    if (p->unk7A4 > p->unkCC) {
        v.vy = 2400;
    } else {
        v.vy = 800;
    }
    mathMulTransVec(&p->unk738->mat, (VECTOR *)&v, &at);
    func_80124FC8(&p->unk1E4, (Vec3 *)&at, (Vec3 *)&at);
    best = 0x7FFFFFFF;
    next = 0x7FFFFFFF;
    *first = -1;
    *second = -1;
    for (i = 0; i < g->unk12750; i++) {
        a = &g->ais[i].p;
        if (a->unk7C0 >= 0xD0) {
            continue;
        }
        if (p->unk7C8 != a->unk7C8) {
            if (a->unk8C != 0) {
                continue;
            }
            if (a->unk82A != 0) {
                d = 0x7FFFFFFF;
            } else {
                d = func_80125094(&a->unk1E4, (Vec3 *)&at);
            }
            if (d < best) {
                if (*first >= 0) {
                    next = best;
                    *second = *first;
                }
                *first = i;
                best = d;
            } else if (d < next) {
                *second = i;
                next = d;
            }
        }
    }
}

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

void func_8012277C(Game *g, Player *p) {
    if (g->unk12754 == 1) {
        if (g->unk124D8 != 0 && ((UDEC *)g->unk124D8)->unk58 == 18) {
            g->unk124DC = g->unk124D8;
        } else {
            g->unk124DC = 0;
        }
    }
    if (g->unk124DC != 0) {
        g->unk124D8 = g->unk124DC;
        g->unk12798 = ((UDEC *)g->unk124D8)->unk7D0;
        ((UDEC *)g->unk124D8)->unk8 = 3;
        ((UDEC *)g->unk124D8)->unk58 = 18;
        ((UDEC *)g->unk124D8)->unk942 = 1;
        ((UDEC *)g->unk124D8)->unk34 = &p->unk1E4;
        ((UDEC *)g->unk124D8)->unk780 = 0;
        ((UDEC *)g->unk124D8)->unk8F0 = 0;
        ((UDEC *)g->unk124D8)->unk8F8 = ((UDEC *)g->unk124D8)->unk8FC + (rand() & 1);
        ((UDEC *)g->unk124D8)->unk8F4 = 0;
        func_800F5E1C((UDEC *)g->unk124D8, g->unk1240C[p->unk7D0]);
        ((UDEC *)g->unk124D8)->unk918 = 0;
        func_801253C8(&g->unk7C8, &p->unk1E4);
    }
}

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

static inline Car *ViewCar(U3F4 *v, s32 i) { return v->unk390[i]; }

s32 func_80122F24(Game *g, Vec3 *pos, s32 range, s32 *dist) {
    U3F4 *v = (U3F4 *)&g->unk6220;
    s32 found = 0;
    s32 n = v->unk3CC;
    s32 i;

    for (i = 0; i < n && !found; i++) {
        Car *cs = ViewCar(v, i);
        Vec3 d;
        s32 ang;

        func_80125050(&cs->pos, pos, &d);
        *dist = func_801250C8(&d, 0);
        if (*dist < 800) {
            found = 1;
        } else if (*dist < range) {
            ang = ratan2(d.vx, d.vy) - cs->rot.vz;
            mathBoundAngle(&ang);
            if (__builtin_abs(ang) < 568) {
                found = 1;
            }
        }
    }
    return found;
}


INCLUDE_ASM("asm/main/nonmatchings/game_a", func_80123058);

void func_8012313C(Game *g) {
    Vec3 d;
    VECTOR n;
    s32 i, j;

    for (i = 0; i < g->unk1270C; i++) {
        for (j = 0; j < g->unk1270C; j++) {
            if (i != j) {
                func_80125050(&((Car *)g->unk1241C[j])->pos, &((Car *)g->unk1241C[i])->pos, &d);
                g->unk12500[i][j] = func_80125094(&d, 0);
                while (d.vx > 0x3FFF || d.vx < -0x3FFF || d.vy > 0x3FFF || d.vy < -0x3FFF || d.vz > 0x3FFF || d.vz < -0x3FFF) {
                    d.vx >>= 2;
                    d.vy >>= 2;
                    d.vz >>= 2;
                }
                VectorNormal((VECTOR *)&d, &n);
                func_80125050(&g->unk0[i][j], (Vec3 *)&n, &g->unk300[i][j]);
                func_801253C8(&g->unk0[i][j], (Vec3 *)&n);
            }
        }
        g->unk124E0[i] = func_80125094(&g->unk600[i], &((Car *)g->unk1241C[i])->pos);
        func_801253C8(&g->unk600[i], &((Car *)g->unk1241C[i])->pos);
    }
}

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

void func_801234AC(Game *g, s32 a, s32 b) {
    s32 i;

    for (i = 0; i < g->unk1278C; i++) {
        if (b == g->unk124A8[i] || a == g->unk12764[i]) {
            return;
        }
    }
    g->unk124A8[g->unk1278C] = b;
    g->unk12764[g->unk1278C] = a;
    g->unk1278C++;
}

/* how far each of the marked things moved, and where it is now */
void func_80123568(Game *g) {
    s32 i;

    for (i = 0; i < g->unk1278C; i++) {
        g->unk12654[i] = func_80125094(&g->unk750[i], &((Car *)g->unk124A8[i])->pos);
        func_801253C8(&g->unk750[i], &((Car *)g->unk124A8[i])->pos);
    }
}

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

s32 func_80123694(Game *g, s32 id) {
    s32 found = 0;
    s32 r = 0;
    s32 i;

    for (i = 0; i < g->unk1270C && found == 0; i++) {
        if (g->unk1241C[i] == id) {
            r = g->unk124E0[i];
            found = 1;
        }
    }
    if (found == 0) {
        for (i = 0; i < g->unk12760 & found == 0; i++) {
            if ((s32)g->unk12458[i] == id) {
                r = g->unk12604[i];
                found = 1;
            }
        }
    }
    return r;
}

void func_8012376C(Game *g, Car *cs, u8 v) {
    s32 i;

    for (i = 0; i < g->unk12760; i++) {
        if (cs == g->unk12458[i]) {
            return;
        }
    }
    for (i = 0; i < g->unk1270C; i++) {
        if ((s32)cs == g->unk1241C[i]) {
            if ((cs->obj->hdr.word & 0xFFF0) != 0x2120) {
                return;
            }
        }
    }
    g->unk12458[g->unk12760] = cs;
    g->unk127CA[g->unk12760] = v;
    g->unk12760++;
}

void func_80123878(Game *g) {
    s32 i;

    for (i = 0; i < g->unk12760; i++) {
        g->unk12604[i] = func_80125094(&g->unk660[i], &g->unk12458[i]->pos);
        func_801253C8(&g->unk660[i], &g->unk12458[i]->pos);
    }
}

s32 func_80123940(Game *g, Player *p, s32 b, Vec3 *pos, SVECTOR *rot) {
    s32 range[2];
    s32 dist;
    s32 r;

    func_8014B7D8(g->unk496C, b, range);
    if (D_801C37A4 != 0) {
        dist = 0;
        r = func_80123A68(g, p, pos, rot, range, &dist);
        if (r == 0) {
            if (p->unk7B8 == 1 || p->unk82A == 0) {
                r = func_80123E88(g, pos, rot, range, dist);
            }
        }
    } else {
        r = func_80123E88(g, pos, rot, range, 0);
        if (r == 0) {
            r = func_80123A68(g, p, pos, rot, range, &dist);
        }
    }
    return r;
}

INCLUDE_ASM("asm/main/nonmatchings/game_a", func_80123A68);

s32 func_80123E88(Game *g, Vec3 *pos, SVECTOR *rot, s32 *range, s32 dist) {
    VECTOR n;
    Vec3 dir, d;
    s32 best = 0x7FFFFFFF;
    s32 i, r, m, lim, n2;
    Car *found = 0;

    for (i = 0; i < g->unk12760; i++) {
        if (g->unk12458[i]->unkC != 0) {
            func_80125050(pos, &g->unk12458[i]->pos, &d);
            r = func_80125094(&d, 0);
            if (dist != 0) {
                r *= 16;
            } else if (g->unk12458[i]->obj->hdr.f.type != 0x212) {
                if (g->unk127CA[i] != 0) {
                    r *= 2;
                } else {
                    r *= 4;
                }
            }
            if (range[1] >= r) {
                while (d.vx > 0x3FFF || d.vx < -0x3FFF || d.vy > 0x3FFF || d.vy < -0x3FFF || d.vz > 0x3FFF || d.vz < -0x3FFF) {
                    d.vx >>= 2;
                    d.vy >>= 2;
                    d.vz >>= 2;
                }
                VectorNormal((VECTOR *)&d, &n);
                func_8012538C(rot, &dir);
                func_80125050((Vec3 *)&n, &dir, &d);
                d.vx = ABS(d.vx);
                d.vy = ABS(d.vy);
                d.vz = ABS(d.vz);
                m = d.vx < d.vy ? d.vy : d.vx;
                m = m < d.vz ? d.vz : m;
                lim = range[0];
                lim = lim * 3 >> 2;
                if (m < lim) {
                    n2 = r + r * m / lim;
                    if (n2 < best) {
                        best = n2;
                        found = g->unk12458[i];
                    }
                }
            }
        }
    }
    return (s32)found;
}

void func_801241AC(Vec3 *from, s32 speed, Car *cs, Vec3 *out) {
    Vec3 v;
    VECTOR w;
    s32 dist = func_80125094(from, &cs->pos);
    s32 vel = func_80123694(D_801C34EC, (s32)cs) / (s16)timerGetFrameTicks();
    s32 t;

    if (speed != 0) {
        t = dist / speed;
    } else {
        t = dist;
    }
    if (dist < 2400) {
        vel = vel * dist / 2400;
    }
    v.vx = 0;
    v.vy = vel * t;
    v.vz = 0;
    mathMulTransVec(&cs->mat, (VECTOR *)&v, &w);
    out->vx = cs->pos.vx + w.vx;
    out->vy = cs->pos.vy + w.vy;
    out->vz = cs->pos.vz + w.vz;
}

void func_8012430C(s32 unused, Player *a, Player *b, s32 speed) {
    Vec3 pa, pb;
    s32 d;

    d = func_801250C8(&a->unk1E4, &b->unk1E4);
    if (speed != 0) {
        speed = d / speed;
    } else {
        speed = d;
    }
    speed /= (s16)timerGetFrameTicks();
    pa.vx = a->unk1E4.vx + a->unk244.vx * speed;
    pa.vy = a->unk1E4.vy + a->unk244.vy * speed;
    pa.vz = a->unk1E4.vz + a->unk244.vz * speed;
    pb.vx = b->unk1E4.vx + b->unk244.vx * speed;
    pb.vy = b->unk1E4.vy + b->unk244.vy * speed;
    pb.vz = b->unk1E4.vz + b->unk244.vz * speed;
    func_801250C8(&pa, &pb);
}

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

Player *func_80124820(Game *g, Vec3 *pos, SVECTOR *rot, Player *skip, s32 range) {
    s32 best = 0x7FFFFFFF;
    Player *found = 0;
    s32 i, ok, dist, ang;
    Player *p, *pl;
    AiPlayer *ai;
    Vec3 d;

    for (i = 0; i < g->unk1270C; i++) {
        ok = g->unk1241C[i] != 0 && ((Car *)g->unk1241C[i])->unkC != 0 && g->unk1241C[i] != (s32)skip;
        if (ok) {
            if (g->focus.unk24[i] == 1) {
                pl = g->players;
                p = &pl[g->unk126EC[i]];
            } else {
                ai = g->ais;
                p = &ai[g->unk126EC[i]].p;
            }
            if (p != 0) {
                func_80125050(pos, &p->unk1E4, &d);
                dist = func_801250C8(&d, 0);
                if (dist < best && dist < range) {
                    ang = rot->vz - ratan2(d.vx, d.vy);
                    mathBoundAngle(&ang);
                    if (ABS(ang) < 910) {
                        best = dist;
                        found = p;
                    }
                }
            }
        }
    }
    return found;
}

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

void func_80124B80(Game *g, s32 event) {
    g->unk127AE[0] = 1;
    g->unk127AE[1] = 1;
    if (func_80126E2C(g, g->unk12688)) {
        g->unk127AE[0] = 0;
        g->unk127AE[1] = 0;
        return;
    }
    switch (g->unk7D8) {
    case 1:
        if (event == 4) {
            g->unk127AE[0] = 0;
        }
        break;
    case 3:
        g->unk127AE[0] = 0;
        g->unk127AE[1] = 0;
        if (event == 1) {
            g->unk127AE[0] = 1;
        } else if (event == 2) {
            g->unk127AE[1] = 1;
        }
        break;
    }
}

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

/* a random point within dx, dy, dz of another */
void func_80124CF4(Vec3 *out, Vec3 *in, s32 dx, s32 dy, s32 dz) {
    out->vx = in->vx + (rand() & (dx * 2 + 1)) - dx;
    out->vy = in->vy + (rand() & (dy * 2 + 1)) - dy;
    out->vz = in->vz + (rand() & (dz * 2 + 1)) - dz;
}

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

/* the direction angles point in, as a unit vector */
void func_80125214(VECTOR *in, void *out) {
    VECTOR v;
    Vec3 a;

    if (__builtin_abs(in->vx) > 1024) {
        a.vx = in->vx + 2048;
        a.vy = in->vy;
        a.vz = in->vz + 2048;
        mathBoundVector((VECTOR *)&a);
        v.vx = rsin(a.vz);
        v.vy = rcos(a.vz);
        v.vz = rsin(a.vx);
    } else {
        v.vx = rsin(in->vz);
        v.vy = rcos(in->vz);
        v.vz = rsin(in->vx);
    }
    while (v.vx > 16383 || v.vx < -16383 || v.vy > 16383 || v.vy < -16383 || v.vz > 16383 || v.vz < -16383) {
        v.vx >>= 2;
        v.vy >>= 2;
        v.vz >>= 2;
    }
    VectorNormal(&v, (VECTOR *)out);
}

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

void func_8012552C(Vec3 *in, Vec3 *out, s32 i) {
    Vec3 v;
    VECTOR w;
    s32 cx, cy;
    s32 dx, dy, z;
    Vec3 *o;
    MATRIX *m;

    viewGetCentre(i, &cx, &cy);
    dx = func_801797B4(i);
    dy = func_801797B4(i);
    o = func_80179278(i);
    m = (MATRIX *)func_8017929C(i);
    v.vx = in->vx + o->vx;
    v.vy = in->vy + o->vy;
    v.vz = in->vz + o->vz;
    mathMulVec(m, (VECTOR *)&v, &w);
    z = w.vz;
    if (z == 0) {
        z = 1;
    }
    out->vx = w.vx * dx / z + cx;
    out->vy = w.vy * dy / z + cy;
    out->vz = z;
}

void func_801256B0(HdpPoints *hp, s32 i, SVECTOR *out, Vec3 *n, VECTOR *v, s32 pct) {
    VECTOR u;
    Vec3 p;
    s32 dot;

    func_801253C8(n, (Vec3 *)&hp->pts[i].nx);
    while (1) {
        s32 big = v->vx > 0x3FFF || v->vx < -0x3FFF || v->vy > 0x3FFF || v->vy < -0x3FFF || v->vz > 0x3FFF || v->vz < -0x3FFF;

        if (!big) {
            break;
        }
        v->vx >>= 2;
        v->vy >>= 2;
        v->vz >>= 2;
    }
    VectorNormal(v, &u);
    dot = (u.vx * n->vx + u.vy * n->vy + u.vz * n->vz) >> 12;
    p.vx = dot * n->vx >> 12;
    p.vy = dot * n->vy >> 12;
    p.vz = dot * n->vz >> 12;
    out->vx = u.vx - pct * p.vx / 100;
    out->vy = u.vy - pct * p.vy / 100;
    out->vz = u.vz - pct * p.vz / 100;
}

s32 func_801258F4(s32 kind) {
    s32 n;

    switch (kind) {
    case 1:
        n = 72;
        break;
    case 2:
        n = 60;
        break;
    case 4:
        n = 46;
        break;
    case 6:
        n = 16;
        break;
    case 0:
    case 7:
        n = 53;
        break;
    case 8:
    case 13:
        n = 93;
        break;
    default:
        n = 0;
        break;
    }
    if (n == 0) {
        n = 46;
    }
    return n * (s16)timerGetFrameTicks();
}

s32 func_80125990(Game *g, Player *p) {
    s32 r = 0;
    s32 i, a;
    Vec3 d;

    for (i = 0; i < g->unk12728; i++) {
        if ((g->players + i)->unk7C8 != p->unk7C8) if ((g->players + i)->unk74C != 0) {
            func_80125050(&p->unk1E4, &g->players[i].unk1E4, &d);
            if (func_801250C8(&d, 0) < 2800) {
                a = p->unk1F8 - ratan2(d.vx, d.vy);
                if (__builtin_abs(a) <= 112) {
                    r = 1;
                    break;
                }
            }
        }
    }
    return r;
}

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

void func_80125B64(Game *g) {
    s32 i;

    g->unk122C8 = 0;
    g->unk122CC = 0;
    if (g->unk7D8 == 5) {
        g->unk12318 = 1250;
        g->unk1231C = 250;
    } else {
        g->unk12318 = 2500;
        g->unk1231C = 500;
    }
    g->unk12354 = 0;
    g->unk12355 = -1;
    g->unk12357 = 0;
    g->unk12320 = 0;
    for (i = 0; i < 16; i++) {
        g->unk12344[i] = 0;
    }
    switch (g->unk12688) {
    case 0:
        g->unk12354 = 16;
        break;
    case 1:
        g->unk12354 = 13;
        break;
    case 2:
    case 8:
        g->unk12354 = 8;
        break;
    case 3:
    case 5:
        g->unk12354 = 11;
        break;
    case 6:
        g->unk12354 = 6;
        break;
    case 7:
        g->unk12354 = 9;
        break;
    case 9:
        g->unk12354 = 15;
        break;
    case 11:
        g->unk12354 = 7;
        break;
    }
}

void func_80125CD8(Game *g) {
    g->unk122C8->unkC = 1;
    func_8016D6BC((AnimSteps *)g->unk122CC, 0);
    func_801253C8(&g->unk122C8->pos, &g->unk12208[g->unk12355]);
    func_80125518(&g->unk122C8->rot, 0, 0, g->unk12324[g->unk12355]);
    RotMatrixYXZ(&g->unk122C8->rot, &g->unk122C8->mat);
}

void func_80125DA4(Game *g) {
    s32 i, k, on, near;
    Player *p;
    UDEC *a;
    Camera *cam;

    if (g->unk122C8 != 0) {
        g->unk12355 = -1;
        for (i = 0; i < 30; i++) {
            k = rand() % g->unk12354;
            on = g->unk12344[k] == 0 && g->unk122D8[k] <= g->unk12318;
            if (on) {
                near = g->unk12320 == 0 || func_801250C8(&g->unk122C8->pos, &g->unk12208[k]) > 8000;
                if (near) {
                    g->unk12355 = k;
                    break;
                }
            }
        }
        if (g->unk12355 == -1) {
            for (i = 0; i < g->unk12354; i++) {
                on = g->unk12344[i] == 0 && g->unk122D8[i] <= g->unk12318;
                if (on) {
                    g->unk12355 = i;
                    break;
                }
            }
        }
        on = g->unk12355 >= 0 && g->unk12320 < 6;
        if (on) {
            g->unk12318 += g->unk1231C;
            g->unk12320++;
            func_80125CD8(g);
            g->unk122D4 = 0;
        } else {
            g->unk12355 = -1;
            g->unk122C8->unkC = 0;
            for (i = 0; i < g->unk12750; i++) {
                if (((UDEC2 *)&((UDEC *)&g->ais[i])->unk4)->unk54 == 12) {
                    ((UDEC *)&g->ais[i])->unk824[1] = 0;
                    ((UDEC2 *)&((UDEC *)&g->ais[i])->unk4)->unk54 = 0;
                }
            }
        }
        cam = &g->camera;
        p = cam->unk330;
        a = (UDEC *)p;
        if (p != 0 && p->unk7B8 == 2) {
            if (g->unk12355 >= 0) {
                p->unk81C = g->unk122C8->rot.vz;
            } else {
                func_800F7E84(a);
            }
        }
    }
}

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
    func_80179904((AnimPlayer *)&g->unk10DE4);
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

void func_80127148(s32 i, SpriteSource *src) {
    SpriteRect r;

    grutilsParseSpriteRects(src, &r, 1);
    D_8018403C[i].u = r.u;
    D_8018403C[i].v = r.v;
    D_8018403C[i].tpage = r.tpage;
    D_8018403C[i].clut = r.clut;
    D_8018403C[i].half = r.w >> 1;
    switch (r.w) {
    case 255:
        D_8018403C[i].shift = 5;
        break;
    case 127:
        D_8018403C[i].shift = 6;
        break;
    case 63:
        D_8018403C[i].shift = 7;
        break;
    default:
        D_8018403C[i].shift = 8;
        break;
    }
    D_801C32DC++;
}

/* a number for (a, b), given out the first time it's asked for */
s32 func_80127230(s32 a, s32 b) {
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

void func_80127DC4(s32 kind, s32 a, SpriteObj *m) {
    MATRIX mat;
    s32 n, side;

    mat.m[0][0] = mat.m[1][1] = mat.m[2][2] = 0x1000;
    mat.m[0][1] = mat.m[0][2] = mat.m[1][0] = mat.m[1][2] = mat.m[2][0] = mat.m[2][1] = 0;
    n = m->unk2;
    side = kind & 1;
    if (n < 2) {
        s32 i;

        if (kind >= 0x212) {
            if (kind < 0x215) {
                kind = 15;
            } else {
                kind = 17;
            }
        } else {
            kind >>= 4;
        }
        i = func_80127230(a, kind);
        if (side) {
            D_8018444C[i].c[n].cs[1] = (Car *)m;
            D_8018444C[i].c[n].unkB = m->count;
        } else {
            D_8018444C[i].c[n].cs[0] = (Car *)m;
            D_8018444C[i].c[n].unkA = m->count;
        }
    } else {
        func_80127108((SpriteSource *)m, D_8018403C[side].tpage, D_8018403C[side].clut);
        func_801274CC(m, &mat);
        m->unk0 &= 15;
        m->unk2 = m->unk0 >> 4;
    }
}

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

/* the marker nearest to pos */
/* the marker nearest to pos */
Vec3 *func_801297D4(Game *g, Vec3 *pos, s32 unused, s32 *which) {
    s32 best = 0x7FFFFFFF;
    Vec3 *r = 0;
    s32 i, d;
    Vec3 *q;

    for (i = 0; i < g->unk123F0; i++) {
        if (g->unk12380[i].unk10 != 0) {
            q = &g->unk12380[i].pos;
            d = func_801250C8(pos, q);
            if (d < best) {
                best = d;
                r = q;
                *which = i;
            }
        }
    }
    return r;
}

void func_801298E0(Game *g, Player *p, s32 i) {
    if (g->unk12380[i].unk18 == 0) {
        p->unkA3 = 1;
        g->unk12380[i].unk18 = p;
        g->unk12380[i].unk16 = 20;
        p->unk738->light = func_8016F210(3);
        lightSetEnvDirection(3, 0, 0, 90);
        func_8016EFC0(3, 0, 25, 25, 255);
        func_8016EFC0(3, 1, 255, 25, 25);
        func_8016EFC0(3, 2, 25, 255, 25);
        func_8016F018(3, 128, 160, 255);
        if (rand() & 1) {
            g->unk12380[i].unk11 = 1;
        } else {
            g->unk12380[i].unk11 = -1;
        }
        if (rand() & 1) {
            g->unk12380[i].unk12 = 1;
        } else {
            g->unk12380[i].unk12 = -1;
        }
        if (rand() & 1) {
            g->unk12380[i].unk13 = 1;
        } else {
            g->unk12380[i].unk13 = -1;
        }
    }
}

static inline void markerPlay(s32 id, Vec3 *pos) {
    D_801C31CC.id = id;
    D_801C31CC.idx = id;
    soundSetPos(pos);
    func_8013BDCC(D_801C34F4, 0, 0);
}

static inline void markerStop(s32 id) {
    D_801C31CC.id = id;
    D_801C31CC.idx = id;
    func_8013BEA8((s32)D_801C34F4);
}

void func_80129AAC(Marker *m) {
    Car *cs = ((Player *)m->unk18)->unk738;

    m->unk16--;
    if (m->unk16 > 0) {
        if (m->unk11 < 0) {
            cs->unk8 = func_80176CBC(cs->unk8, 0, 13);
            if (cs->unk8 < 91) {
                m->unk11 = 1;
            }
        } else {
            cs->unk8 = func_80176CBC(cs->unk8, 255, 13);
            if (cs->unk8 > 163) {
                m->unk11 = -1;
            }
        }
        if (m->unk12 < 0) {
            cs->unk9 = func_80176CBC(cs->unk9, 0, 5);
            if (cs->unk9 < 91) {
                m->unk12 = 1;
            }
        } else {
            cs->unk9 = func_80176CBC(cs->unk9, 255, 5);
            if (cs->unk9 > 163) {
                m->unk12 = -1;
            }
        }
        if (m->unk13 < 0) {
            cs->unkA = func_80176CBC(cs->unkA, 0, 9);
            if (cs->unkA < 91) {
                m->unk13 = 1;
            }
        } else {
            cs->unkA = func_80176CBC(cs->unkA, 255, 9);
            if (cs->unkA > 163) {
                m->unk13 = -1;
            }
        }
        if (((Player *)m->unk18)->unk7C0 == 0x10) {
            D_801C34EC->unk610C[((Player *)m->unk18)->unk78]->unk8 = cs->unk8;
            D_801C34EC->unk610C[((Player *)m->unk18)->unk78]->unk9 = cs->unk9;
            D_801C34EC->unk610C[((Player *)m->unk18)->unk78]->unkA = cs->unkA;
        }
        if (rand() < 4000) {
            ((Player *)m->unk18)->unk208.vz = 1024;
        }
        markerPlay(32, &m->pos);
    } else {
        ((Player *)m->unk18)->unkA3 = 0;
        cs->unk8 = 127;
        cs->unk9 = 127;
        cs->unkA = 127;
        if (((Player *)m->unk18)->unk7C0 == 0x10) {
            D_801C34EC->unk610C[((Player *)m->unk18)->unk78]->unk8 = 127;
            D_801C34EC->unk610C[((Player *)m->unk18)->unk78]->unk9 = 127;
            D_801C34EC->unk610C[((Player *)m->unk18)->unk78]->unkA = 127;
        }
        m->unk18 = 0;
        m->unk16 = 0;
        markerStop(32);
    }
}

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

static inline Camera *CameraOf(void *p) { return p != 0 ? (Camera *)((u8 *)p - 0x74) : 0; }

void func_8012A154(s32 a, Vec3 *v, s32 c, s32 d, s32 e, s32 f) {
    U7D0 *tab = (U7D0 *)a;
    void *p;

    if (e >= 2 && e < tab->unk7D0) {
        p = tab->unk0[e];
        switch (tab->unk3E8[e]) {
        case 1: {
            s32 n = D_801C34EC->focus.unk24[((Player *)p)->unk7C8];
            s32 k = n;

            if (n == 1) {
                func_8014662C(p, v, c, d);
            } else if (k == 2) {
                func_800FCC68(p, v, c, d);
            }
            break;
        }
        case 25:
            func_80140D70(CameraOf(p), v, c, d);
            break;
        case 26:
            func_801F8C38(p, v, c, d);
            break;
        case 2:
            func_801168B4(CameraOf(p), v, c, d);
            break;
        case 3:
            func_801F8D40(CameraOf(p), v, c, d);
            break;
        case 4:
            func_801F76B8(p, v, c, d);
            break;
        case 5:
            func_801F8784(p, v, c, d);
            break;
        case 6:
            func_801F59A8(p, v, c, d);
            break;
        case 11:
            func_801F67BC(p, v, c, d);
            break;
        case 12:
            func_801F5DA0(p, v, c, d);
            break;
        case 7:
            func_801F7254(p, v, c, d);
            break;
        case 8:
            func_801F6B88(p, v, c, d);
            break;
        case 9:
            func_801F65C0(p, v, c, d);
            break;
        case 10:
            func_801F55B8(p, v, c, d);
            break;
        case 13:
            func_801F9D9C(p, v, c, d);
            break;
        case 14:
            func_801F55C8(p, v, c, d);
            break;
        case 15:
            func_801F7A54(p, v, c, d);
            break;
        case 16:
            func_801F6F34(p, v, c, d);
            break;
        case 17:
            func_801F67D4(p, v, c, d);
            break;
        case 18:
            func_801F556C(p, v, c, d);
            break;
        case 19:
            func_801F58D0(p, v, c, d);
            break;
        case 20:
            func_801F5DE8(p, v, c, d);
            break;
        case 21:
            func_801F5A58(p, v, c, d);
            break;
        case 22:
            func_801F5550(p, v, c, d);
            break;
        case 23:
            func_801FB668(p, v, c, d);
            break;
        case 24:
            func_801FAC24(p, v, c, d);
            break;
        case 27:
            func_8011A4AC(p, v, c, d);
            break;
        case 28:
            func_8012EA50(p, v, c, d);
            break;
        }
    }
}

void func_8012A3F0(Weapons *w, Player *p) {
    w->owner = p;
    w->unk42 = 50;
    w->unk28 = 1000;
    func_8012C290(w);
    if (w->owner->unk7B8 == 1) {
        if (func_80126E2C(D_801C34EC, D_801C34EC->unk12688) != 0) {
            func_8012BFD0(w);
            func_8012C1BC(w);
        } else {
            s16 id = w->owner->unk7D0;

            if (D_801C34EC->unk127AE[id] != 0) {
                func_8012BFD0(w);
            }
        }
    } else if (w->owner->unk7B8 == 2) {
        func_8012BFD0(w);
    }
    func_8012A578(w);
    w->unk41 = 0;
    if (w->unk43[w->unk41] == 0) {
        func_8012B094(w, 1);
    }
    w->unk35 = 0;
    w->unk36 = 0;
    w->unk37 = 0;
    w->unk33 = 0;
    w->unk34 = 0;
    w->unk3D = 0;
    w->unk3E = 0;
    w->unk3A = 0;
    w->unk3C = 0;
    if (w->owner->unk7B8 == 2) {
        w->unk4 = -120;
        w->unkC = -180;
    } else {
        w->unk4 = 0;
        w->unkC = 0;
    }
    w->unk14 = 0;
    w->unk31 = 1;
    w->unk32 = 1;
}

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

void func_8012AF9C(Weapons *w, s32 i, s16 n) {
    if (func_8012BD30(w) <= 24) {
        if (n > 0) {
            if (w->unk43[i] != -1) {
                w->unk43[i] += n;
            }
            if (i == 0 && w->unk43[0] >= 7) {
                w->unk43[0] = 6;
            }
        } else {
            w->unk43[i] = -1;
        }
        if (w->unk43[w->unk41] == 0) {
            w->unk41 = i;
        }
    }
}

void func_8012B084(Weapons *w, s32 i) {
    w->unk43[i] = 0;
}

void func_8012B094(Weapons *w, s32 v) {
    s32 old, done;

    if (func_8016BDA8(w->owner->unk7D0) != 0) {
        old = w->unk41;
        do {
            w->unk41 += v;
            if (w->unk41 < 0) {
                w->unk41 = 8;
            } else if (w->unk41 > 8) {
                w->unk41 = 0;
            }
            done = w->unk43[w->unk41] != 0 || w->unk41 == old;
        } while (!done);
    }
}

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

void func_8012BD80(Weapons *w, s32 kind, WeaponStat *o) {
    o->unk0 = 2400;
    o->unk2 = 80;
    o->unk4 = 113;
    o->unk6 = 0;
    o->unk8 = 0;
    if (w->unk4C[kind] != 0) {
        o->unk0 >>= 1;
        o->unk4 >>= 1;
    }
    switch (kind) {
    case 1:
    case 3:
        o->unk0 <<= 1;
        o->unk4 <<= 1;
        break;
    case 4:
        o->unk0 = 640;
        o->unk2 = 240;
        break;
    case 5:
        o->unk0 = 3200;
        o->unk2 = 640;
        if (w->unk4C[kind] == 0) {
            o->unk4 = 284;
        }
        break;
    case 7:
        if (w->unk4C[kind] != 0) {
            o->unk0 = 3200;
            o->unk2 = 2000;
        } else {
            o->unk0 = 5600;
            o->unk2 = 1200;
            o->unk4 = 284;
        }
        break;
    case 0:
        switch (w->owner->unk7C0) {
        case 0x20:
            o->unk0 = 3200;
            break;
        case 0x60:
            o->unk0 = 1800;
            o->unk4 = 682;
            break;
        case 0xA0:
            o->unk0 = 800;
            o->unk4 = 682;
            break;
        case 0x10:
            o->unk0 = 560;
            o->unk4 = 682;
            break;
        case 0x30:
            o->unk0 = 1400;
            break;
        case 0x50:
            o->unk0 = 1200;
            o->unk4 = 682;
            break;
        case 0x90:
            o->unk0 = 0;
            o->unk2 = 0;
            break;
        }
        break;
    case 2:
    case 6:
        break;
    }
}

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

void func_8012BFD0(Weapons *w) {
    s32 i;

    func_8012BCB0(w, 0);
    for (i = 0; i < 9; i++) {
        w->unk4C[i] = 0;
    }
    w->unk40 = 0;
    w->unk10 = 0;
    if (D_801C34EC->unk7D8 == 0) {
        func_8012AF9C(w, 0, 6);
    } else {
        func_8012AF9C(w, 0, 2);
    }
    if (w->owner->unk7B8 == 1) {
        if (D_801C34EC->unk12728 >= 2) {
            s32 rich;

            func_8012AF9C(w, 1, 2);
            func_8012AF9C(w, 3, 4);
            func_8012AF9C(w, 6, 2);
            rich = D_801C34EC->unk127E5 == 0 && func_80126E2C(D_801C34EC, D_801C34EC->unk12688) == 0;
            if (rich) {
                w->owner->score = 3000;
            }
        } else {
            s32 rich;

            func_8012AF9C(w, 1, 2);
            func_8012AF9C(w, 3, 4);
            func_8012AF9C(w, 6, 2);
            rich = D_801C34EC->unk127E5 == 0 && D_801C34EC->unk7D8 == 2;
            if (rich) {
                w->owner->score = 10000;
            }
        }
    } else {
        s32 n = D_801C34EC->unk7D4 + 1;

        func_8012C3BC(w, n);
        func_8012C3BC(w, n);
        func_8012C3BC(w, n);
    }
}

void func_8012C1BC(Weapons *w) {
    func_8012BCB0(w, 0);
    if (D_801C34EC->unk12688 == 4) {
        func_8012AF9C(w, 2, 15);
    } else if (D_801C34EC->unk12688 == 10) {
        func_8012AF9C(w, 1, 4);
        func_8012AF9C(w, 2, 4);
        func_8012AF9C(w, 3, 4);
        func_8012AF9C(w, 4, 4);
        func_8012AF9C(w, 5, 4);
        func_8012AF9C(w, 7, 4);
        func_8012AF9C(w, 8, 4);
    }
}

INCLUDE_ASM("asm/main/nonmatchings/game_a", func_8012C290);

static inline s32 weaponsOfAi(Weapons *w) {
    return w->owner != 0 && w->owner->unk7B8 == 2;
}

static inline s32 playerOwed(Player *p) {
    return p != 0 && p->unk850 != 0 && (u32)p->unk850->unk80C > 0;
}

s32 func_8012C3BC(Weapons *w, s32 n) {
    s32 hit = 0;
    s32 i, at;
    s8 sum;

    if (weaponsOfAi(w)) {
        Player *p = w->owner;

        if (playerOwed(p)) {
            if (D_801C34EC->unk12688 >= 2) {
                if (w->unk43[6] < p->unk850->unk80C >> 1) {
                    if (rand() & 1) {
                        func_8012AF9C(w, 6, 2);
                    }
                }
            }
        }
    }
    at = rand();
    sum = 0;
    for (i = 0; i < 9; i++) {
        sum += w->unk55[i];
        if ((at & 63) < sum) {
            hit = 1;
            break;
        }
    }
    if (!hit) {
        i = 1;
        if (w->unk55[3] > w->unk55[1]) {
            i = 3;
        }
    }
    func_8012AF9C(w, i, n);
    return i;
}

INCLUDE_ASM("asm/main/nonmatchings/game_a", func_8012C55C);

INCLUDE_ASM("asm/main/nonmatchings/game_a", func_8012C64C);

void func_8012CCFC(U33 *p, u8 v) {
    p->unk33 = v;
    p->unk4 = 0;
}

s32 func_8012CD0C(Weapons *w) {
    switch (w->unk41) {
    case 0:
        switch (w->owner->unk7C0) {
        case 0x10:
            return 12;
        case 0x20:
            return 13;
        case 0x30:
        case 0x40:
            return 14;
        default:
            return 27;
        }
    case 1:
        return 0;
    case 2:
        return 1;
    case 3:
        return 2;
    case 4:
        return 3;
    case 5:
        return 4;
    case 6:
        return 5;
    case 7:
        return 6;
    case 8:
        return 7;
    }
    return 1;
}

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
