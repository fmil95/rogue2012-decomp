#include "main.h"

extern "C" {

void func_8012EEA0(Player *p) {
    if (func_8016BDA8(p->unk7D0)) {
        p->unk8A8 = 5;
        p->unk8A0 = 0;
        p->unk8A4 = 0;
        p->unk8AC[0] = 0;
        p->unk8AC[1] = 0;
    }
}

void func_8012EEE8(Player *p, u8 a, u8 b, s32 t) {
    s32 ok = func_8016BDA8(p->unk7D0) && p->unk8B5 != 0;

    if (ok && D_801C34EC->unk7D8 != 0) {
        if (t == 0) {
            p->unk8AC[0] = a;
            p->unk8AC[1] = b;
            p->unk8A0 = 0;
            p->unk8A4 = 0;
        } else if (p->unk82F == 0) {
            if (a) {
                p->unk8AC[0] = a;
                p->unk8A0 = t;
            }
            if (b) {
                p->unk8AC[1] = b;
                p->unk8A4 = t;
            }
        }
    }
}

void func_8012EFE4(Player *p) {
    s32 port;

    if (func_8016BDA8(p->unk7D0)) {
        if (p->unk8A8) {
            p->unk8A8--;
            port = (func_8016BE60(p->unk7D0) != 0) << 4;
            PadSetActAlign(port, D_801C3354);
            PadSetAct(port, p->unk8AC, 2);
            return;
        }
        if (p->unk8A0 > 0) {
            p->unk8A0 -= p->unk7D4;
            if (p->unk8A0 <= 0) {
                p->unk8AC[0] = 0;
            }
        }
        if (p->unk8A4 > 0) {
            p->unk8A4 -= p->unk7D4;
            if (p->unk8A4 <= 0) {
                p->unk8AC[1] = 0;
            }
        }
    }
}

void func_8012F0EC(UDEC *p, s32 node) {
    s32 i;
    GamePathPt *pt;
    Vec3 d;

    if (node != -1) {
        p->unk62 = node;
    } else {
        p->unk62 = func_80120FE0((u8 *)D_801C34EC);
        if (D_801C34EC->unk12688 == 3) {
            i = 0;
            while (1) {
                if (!(i < 100)) {
                    break;
                }
                pt = p->unk44->pts + p->unk62;
                if (pt->pos.vz < 8000) {
                    break;
                }
                i++;
                p->unk62 = func_80120FE0((u8 *)D_801C34EC);
            }
        }
    }
    if (p->unk62 >= 0) {
        pt = p->unk44->pts + p->unk62;
        func_801253C8(&p->unk1E4, &pt->pos);
        p->unk1E4.vz -= p->unk16C;
        func_80125050(&p->unk1E4, &(p->unk44->pts + pt->link[rand() % pt->unk1E])->pos, &d);
        if (d.vy == 0) {
            d.vy = 1;
        }
        p->unk1F0 = 0;
        p->unk1F4 = 0;
        p->unk1F8 = ratan2(d.vx, d.vy);
    } else {
        func_801254DC(&p->unk1E4, 1600, 1600, -1120);
        p->unk1F0 = 0;
        p->unk1F4 = 0;
        p->unk1F8 = 0;
    }
    func_801253F4(&p->unk738->rot, (VECTOR *)&p->unk1F0);
    func_801253C8(&p->unk738->pos, &p->unk1E4);
    func_800FF8B8(p != 0 ? (UDEC2 *)&p->unk4 : 0, p->unk62);
    func_80147DD0(p);
    p->unk77C = 420;
}

INCLUDE_ASM("asm/main/nonmatchings/game_b", func_8012F320);

static inline s32 playerHasSticks(Player *p) {
    return p->unk7B4 == 5 || p->unk7B4 == 7;
}

static inline s32 playerSlowed(Weapons *w, Player *p) {
    return w->unk28 < 5 && p->unk199 == 0;
}

void func_8012FF6C(Player *p) {
    s8 on;

    if (playerHasSticks(p)) {
        s32 y = 127 - func_8016BE78(1, p->unk750);

        on = 1;
        if (y >= -120) {
            on = 0;
            p->unkA6 = 0;
        }
    } else {
        on = func_8016B6DC(0x20, p->unk750);
        p->unkA6 = 0;
    }
    if (on) {
        func_80130198(p, &p->unk884, &p->unk888, &p->unk8B1, &p->unk8B2);
    } else {
        if (p->unk8B3 != 0) {
            p->unk8B2 = 0;
            p->unk8B3 = 0;
            p->unkA6 = 0;
        }
        func_80130218(p, &p->unk884, &p->unk888, &p->unk8B1, &p->unk8B2);
    }
    if (p->unk8B2 != 0) {
        s32 start = p->unk7F == 0 && on && p->unk7A4 > p->unkC8;

        if (start) {
            p->unk7F = 1;
        }
        if (playerSlowed(&p->weapons, p)) {
            p->unkA6 = 0;
            if (p->unk208.vy < 0) {
                p->unk8B1 = 0;
                p->unk8B2 = 0;
            }
        } else if (on) {
            p->unkA6 = 1;
        }
        if (p->unk7F != 0) {
            p->unk8B3 = 1;
            if (playerHasSticks(p)) {
                if (p->unk208.vy < 0) {
                    p->unk7F = 0;
                }
            }
        }
    } else {
        p->unk7F = 0;
    }
    if (p->unk7F != 0 && p->unk7A4 < p->unkC4) {
        p->unk7F = 0;
    }
}

void func_80130198(Player *p, s32 *a, s32 *b, u8 *c, u8 *d) {
    *b = 0;
    *a = *a + p->unk7D4;
    if (*a < 20) {
        s32 r = 0;

        if (!*c) {
            r = *d == 0;
        }
        if (r) {
            *c = 1;
        }
    } else if (!*d) {
        *c = 0;
        *d = 0;
    }
}

void func_80130218(Player *p, s32 *a, s32 *b, u8 *c, u8 *d) {
    *a = 0;
    *b = *b + p->unk7D4;
    if (*b > 20) {
        s32 r = 0;

        if (*c) {
            r = 1;
        } else if (*d) {
            r = 1;
        }
        if (r) {
            *c = 0;
            *d = 0;
        }
    } else if (*c) {
        *c = 0;
        *d = 1;
    }
}

static inline void playSound(s32 id) {
    D_801C31CC.id = id;
    func_8013BDCC(D_801C34F4, 0, 0);
}

s32 func_801302A4(Player *p) {
    s8 on;
    s32 r;

    if (playerHasSticks(p)) {
        on = 127 - func_8016BE78(1, p->unk750) >= 101;
        if (p->unkA6 != 0) {
            on = 1;
            p->unk8AF = on;
        }
    } else {
        on = func_8016B6DC(0x80, p->unk750);
    }
    if (on) {
        func_80130198(p, &p->unk87C, &p->unk880, &p->unk8AE, &p->unk8AF);
    } else {
        if (p->unk8B0 != 0) {
            p->unk8AF = 0;
            p->unk8B0 = 0;
        }
        func_80130218(p, &p->unk87C, &p->unk880, &p->unk8AE, &p->unk8AF);
    }
    if (p->unk8AF != 0) {
        r = on;
        if (r) {
            p->unk8B0 = 1;
            if (playerSlowed(&p->weapons, p)) {
                playSound(7);
                p->unk8AE = 0;
                p->unk8AF = 0;
            }
        }
    } else {
        r = 0;
    }
    return r;
}

INCLUDE_ASM("asm/main/nonmatchings/game_b", func_80130430);

static inline s32 StatsVal(Stats *s, s32 i) { return s->vals[i]; }

void func_80130984(Player *p, s32 *t) {
    p->unk82F = 1;
    func_8012EEE8(p, 0, 0, 0);
    func_80147764(p, 1800);
    if (p->unk7B8 == 1 && func_8016BDA8(p->unk7D0) != 0) {
        p->unk894 = StatsVal(&D_801C34EC->unk6220, func_8016BE60(p->unk750));
        func_801011E4(D_801C34EC->unk6220.vals, func_8016BE60(p->unk750), 5, t[5]);
    }
    p->unk890 = t;
}

void func_80130A58(Player *p) {
    Weapons *w;

    if (p->unk82F != 0) {
        p->unk82F = 0;
        func_800FE250(p, 0);
        p->unk154 = 0;
        func_801476C0(p);
        p->weapons.unk33 = 0;
        p->weapons.unk4 = 0;
        p->unkB8 = func_8016B6DC(1, p->unk750);
        if (p->unk7B8 == 1 && func_8016BDA8(p->unk7D0) != 0) {
            s32 k = 15;

            ((U3F4 *)&D_801C34EC->unk6220)->unk3D0[func_8016BE60(p->unk750)] = k;
            func_801011E4((s32 *)&D_801C34EC->unk6220, func_8016BE60(p->unk750), p->unk894, 0);
        }
        w = &p->weapons;
        w->unk3A = 0;
        func_8012CCFC((U33 *)w, 0);
        p->weapons.unk3C = 0;
        p->unk890 = 0;
    }
}

void func_80130B54(Player *p) {
    s32 a = p->unk73C;

    if (p->unk73C != 0) {
        if (func_80144EE8(p, p->unk73C, (s16)timerGetFrameTicks() * 17550 / 1000, 1024) == 0) {
            p->unk73C = 0;
        }
    }
    p->unkF0 -= p->unk7D4;
    if (p->unkF0 < 0) {
        p->unk8E = 0;
    }
}

void func_80130C14(Player *p) {
    s32 id = 30;
    Vec3 *pos;

    D_801C31CC.id = id;
    D_801C31CC.idx = id;
    pos = &p->unk1E4;
    D_801C3100.vx = pos->vx;
    D_801C3100.vy = pos->vy;
    D_801C3100.vz = pos->vz;
    D_801C31CC.pos = &D_801C3100;
    func_8013BDCC(D_801C34F4, 0, 0);
}

void func_80130C7C(char *name) {
    sprintf(D_801CBA80, D_801C3360, name);
    sprintf(D_801CBAF0, D_801C3368, name);
}

} /* extern "C" */
