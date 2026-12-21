#include "game.h"

/* SHELL.BIN: front end (title menus, options, passwords, level select) */

extern "C" {

/* options edited in the options menu */
typedef struct Options {
    u8 difficulty;
    u8 music;
    u8 sfx;
    u8 unk3;
    u8 cheat[4];   /* infinite jump, infinite turbo, double pickups, increased armor */
    u8 ctrl[2];    /* controller layout of each pad */
    u8 bonus[2];   /* bonus levels unlocked */
    u8 cars[5];    /* bonus cars unlocked */
} Options;

/* game setup shared with the main executable */
typedef struct Setup {
    u8 mode;
    u8 unk1;
    u8 unk2[2];
    u8 level;
    u8 unk5;
    u8 unk6;
    u8 link; /* link cable game */
    u8 unk8[4];
    u8 car[3];
    u8 boss;
} Setup;

/* packet sent to the other console in a link game */
typedef struct LinkMsg {
    u32 unk0 : 8;
    u32 type : 8;
    u32 level : 8;
    u32 unk3 : 8;
} LinkMsg;

extern s32 D_8013B1FC;
extern s32 D_801B394C[5]; /* menu stack */
extern Setup D_801B3960;
extern void *D_801B39B0[];
extern s32 D_801C3470;
extern s32 D_801C34FC; /* menu stack depth */
extern s32 D_801C3504;
extern s32 D_801C3508;
extern s32 D_801C36C0; /* music volume */
extern s32 D_801C36CC; /* sfx volume */
extern s32 D_801C36D8; /* volume range */
extern s32 D_801C36DC;

void func_8012D1AC(LinkMsg *, s32);
void *func_80132F8C(void);
void func_80133658(void);
void func_80133808(s32);
s32 func_80133934(s32);
s32 func_80133958(s32);
void func_801351F4(s32);
void func_80136840(void);
void func_80138370(s32, void *, s32, s32);
void func_8013841C(void *, const char *, void **);
void func_80139FC4(s32);
void func_8013AF34(s32);
void func_8013B28C(const char *, s32, s32, s32 *);
u8 func_8013B584(void);
u8 func_8013B594(void);
void func_8013BDCC(s32, s32, s32);
void func_8013BED8(s32, s32);
void func_8013C120(s32, s32, const char *);
s32 sprintf(char *, const char *, ...);
void func_8015BF70(s32);
void func_8015C008(s32);
void func_8015C66C(s32);
void func_8015C838(s32);
void func_8015EBDC(s32);
void func_8015FB80(s32, s16, s16);
s32 func_80166D2C(void *, const char *);
void func_80167020(s32, s32, s32, const char *);
void func_80167088(s32, s32, s32, s32);
void func_80167104(s32);
void func_80167228(s32, s32, s32, const char *);
u8 func_8016B6DC(s32, s32);
void func_8016BB58(void);
void func_8016BB9C(void);
void func_8016BD94(s32, s32);
s32 func_8016BDC0(s32);
u8 func_8016BF3C(s32);
void func_8016C070(s32, s32);
s32 *func_8016C088(s32);
s32 func_8016C10C(s32);
void func_8017DE0C(void);

s32 func_801F5A0C(void *buf, Options *opt);
void func_801F6BCC(s32 db, s32 *ys, s32 pad, void *buf);
s32 func_801F7004(s32 *idx, char *pw, s32 *codes);
void func_801F7190(Options *opt);
void func_801F74E4(void *buf, s32 db, s32 pad);
void func_801F7994(s32 db, void *buf, s32 pad);
void func_801F7B34(s32 db, void *buf, s32 pad);
s32 func_801F804C(s32 pad);
s32 func_801F8420(s32 pad, s32 *py, s32 *ys, const char **items);
void func_801F8858(void);
void func_801F8988(void);
s32 func_801F8C50(s32 n, s32 pad);

extern const s32 D_801F5410 = 0xF; /* overlay id */

const char *D_801F9200[] = { "1 PLAYER", "2-4 PLAYER", "LOAD GAME", "OPTIONS", 0 };
const char *D_801F9214[] = { "VACATION", "GETAWAY", "CHALLENGE", 0 };
const char *D_801F9224[] = { "CO-OP VACATION", "2P GETAWAY", "2P CHALLENGE", "LINK GAME", 0 };
const char *D_801F9238[] = { "DIFFICULTY", "CONTROLLER", "PASSWORD", "VOLUME", "DUAL SHOCK", 0 };
const char *D_801F9250[] = { "CREDITS", "INTRO", "BRIEF", "MEET TOURISTS", 0 };
const char *D_801F9264[] = {
    "FIRE WEAPON", "FIRE GUN", "TOGGLE DOWN", "TOGGLE UP", "REAR FIRE", "BRAKE", "TIGHT TURN", "GAS/TURBO", 0,
};
const char *D_801F9288[] = {
    "TRY AGAIN",     "INFINITE JUMP", "INFINITE TURBO", "DOUBLE PICKUPS", "INCREASED ARMOR",
    "GOLIATH",       "NIGHTSHADE",    "BIG DADDY",      "ALIEN SAUCER",   "HELICOPTER",
    "FUNTOPIA",      "THE GULCH",     "BATTLE BOSS 1",  "BATTLE BOSS 2",  "BATTLE BIG DADDY",
    "DUKE DEMO",     "BILLY RAY DUROC", "MISS. VAN KRANK", "LOCHNAR",     "CAPTAIN PROTON",
    0,
};

void *D_801F92DC[24]; /* images of the loaded TMS */
s32 D_801F933C;       /* passwords entered */
s32 D_801F9340;       /* passwords confirmed */

static inline void SetMusicVolume(s32 v) {
    D_801C36C0 = v < D_801C36D8 ? v : D_801C36D8;
    D_801C36C0 = v < D_801C36DC ? D_801C36DC : v;
    func_8015FB80(0, D_801C36C0, D_801C36C0);
}

static inline void SetSfxVolume(s32 v) {
    D_801C36CC = v < D_801C36D8 ? v : D_801C36D8;
    D_801C36CC = v < D_801C36DC ? D_801C36DC : v;
}

static inline void SetSound(s32 id, s32 idx) {
    D_801C31CC.id = id;
    D_801C31CC.idx = idx;
}

static inline void PlaySound(s32 id) {
    D_801C31CC.id = id;
    func_8013BDCC(D_801C34F4, 0, 0);
}

void func_801F59F8(void) {
    D_801F9340 = 0;
    D_801F933C = 0;
}

/* options menu
 * NON_MATCHING: same instruction count and layout as the target; what is left is loop-invariant
 * motion (the target never hoists D_801F92DC / D_801C36C0 out of the main loop, yet keeps &pw in a
 * stack slot) and the register choices that follow from it. */
#ifdef NON_MATCHING
s32 func_801F5A0C(void *buf, Options *opt) {
    s32 done = 0;
    s32 music;
    s32 diff;
    s32 player;
    s32 pad;
    s32 ys[6] = { 0x1E, 0x3E, 0x5D, 0x7E, 0xA1, 0xC2 };
    s32 subs[6] = { 2, 2, 2, 3, 2, 2 };
    s32 imgs[6] = { 5, 0x11, 0, 8, 0, 0x14 };
    s32 dy[3] = { 0x2D, 0x41, 0x55 };
    s32 ctrl[2];
    s32 idx = -1;
    s32 sel = 0;
    s32 sub = 0;
    s32 db = 1;
    player = 0;
    pad = 0;
    s32 sfx = (opt->sfx + 8) * 10 / 83;
    diff = opt->difficulty;
    music = (opt->music + 9) * 10 / 127;
    char pw[9] = "        ";
    s32 codes[20] = {
        0x0000, 0x642D, 0x28E3, 0x0B8F, 0x2BA3, 0x2CE2, 0x1964, 0x63E3, 0x10DC, 0x54E6,
        0x165F, 0x06B2, 0x4991, 0x129C, 0x2D7B, 0x031C, 0x07A6, 0x097B, 0x086F, 0x07E9,
    };
    s32 n;
    s32 i;
    s32 y;
    s32 r;
    s32 c;

    s32 *py = dy;
    ctrl[0] = opt->ctrl[0];
    ctrl[1] = opt->ctrl[1];
    func_8013841C(buf, "SHELL\\OPT.TMS", D_801F92DC);
    func_80133658();
    func_8016BB58();
    func_80138370(0, D_801F92DC[0], 0, 0);
    func_80138370(1, D_801F92DC[0], 0, 0);
    while (done == 0) {
        func_8016BB9C();
        func_80139FC4(db);
        db = db == 0;
        func_8015C66C(func_80133934(db));
        func_8015C838(func_80133958(db));
        n = 0;
    item:
        if (D_801F9238[n] != 0) {
            if (n == sel) {
                if (sub != 0) {
                    func_80167088(0, 0x64, 0x64, 0x14);
                    func_80167228(0, 0x39, ys[n], D_801F9238[n]);
                } else {
                    func_80167104(0);
                    func_80167228(0, 0x39, ys[n], D_801F9238[n]);
                }
            } else {
                func_80167228(0, 0x39, ys[n], D_801F9238[n]);
            }
            if (sel != 4) {
                func_80138370(db, D_801F92DC[sel + 1], 0xB7, 0x19);
            } else {
                func_80138370(db, D_801F92DC[ctrl[player] + 0x15], 0xB7, 0x19);
                func_80167088(1, 0x15, 0x17, 0x19);
                func_80167228(1, 0xFB, 0x58, player == 0 ? "1" : "2");
            }
            switch (sel) {
            case 0:
                func_80138370(db, D_801F92DC[imgs[0] + diff], 0xC8, py[diff]);
                break;
            case 1:
                if (sub != 0) {
                    func_80138370(db, D_801F92DC[imgs[1] + pad], 0xC4, py[pad] - 6);
                }
                break;
            case 2:
                func_80167228(2, 0xC9, 0x3E, pw + 1);
                if (sub == 7) {
                    r = func_801F7004(&idx, pw, codes);
                    func_8013AF34(r == 0 ? 0x30 : 0x2D);
                    if (idx == 15) {
                        func_801F8988();
                        func_8013841C(buf, "SHELL\\OPT.TMS", D_801F92DC);
                        func_80133658();
                        func_80138370(0, D_801F92DC[0], 0, 0);
                        func_80138370(1, D_801F92DC[0], 0, 0);
                    } else {
                        for (i = 0; i < 120; i++) {
                            func_80167020(1, 0xE7, 0x54, D_801F9288[idx]);
                            if (r == 2) {
                                func_80167020(1, 0xE7, 0x5E, "ENABLED");
                                if (idx == 12 || idx == 10 || idx == 11 || idx == 13 || idx == 14) {
                                    func_80167020(1, 0xE7, 0x68, "CHALLENGE ONLY");
                                }
                            } else if (r == 1) {
                                func_80167020(1, 0xE7, 0x5E, "CLEARED");
                            }
                            func_8015EBDC(0);
                            func_8017DE0C();
                        }
                    }
                    pw[0] = ' ';
                    for (i = 1; i < 7; i++) {
                        pw[i] = ' ';
                    }
                    pw[i] = 0;
                    sub = 0;
                } else if (sub != 0) {
                    func_80167020(1, 0xE7, 0x54, "PRESS START");
                    func_80167020(1, 0xE7, 0x5E, "TO ABORT");
                }
                break;
            case 3:
                if (sub == 1) {
                    func_80138370(db, D_801F92DC[imgs[3] + 1], 0xC8, 0x5D);
                } else if (sub == 2) {
                    func_80138370(db, D_801F92DC[imgs[3] + 2], 0xF0, 0x5D);
                }
                for (i = 0, y = 0x52; i < music; i++, y -= 5) {
                    func_80138370(db, D_801F92DC[imgs[3]], 0xCD, y);
                }
                for (i = 0, y = 0x52; i < sfx; i++, y -= 5) {
                    func_80138370(db, D_801F92DC[imgs[3]], 0xF0, y);
                }
                break;
            case 4:
                break;
            }
            n++;
            goto item;
        }
        if (sel == 2 && sub != 0) {
            c = func_801F6F20(0);
            if (c != 0) {
                if (sub != 7) {
                    func_8013AF34(0x2F);
                    pw[sub++] = c + 0x21;
                    if (sub >= 8) {
                        sub--;
                    } else if (sub != 7) {
                        pw[sub] = '!';
                    }
                }
            } else if (func_8016B6DC(0x8000, 0)) {
                func_8013AF34(0x2F);
                pw[sub--] = ' ';
                if (sub < 0) {
                    sub = 0;
                }
                pw[sub] = '!';
            } else if (func_8016B6DC(0x800, 0)) {
                pw[0] = ' ';
                for (i = 1; i < 7; i++) {
                    pw[i] = ' ';
                }
                pw[i] = 0;
                sub = 0;
                func_8013AF34(0x2D);
            }
            if (sub == 1) {
                pw[1] = '!';
            }
        } else if (sel == 1 && sub != 0) {
            if (func_8016B6DC(0x40, 0)) {
                func_8013AF34(0x2D);
                func_801F74E4((u8 *)buf + 0x61A80, db, pad);
                sub = 0;
                func_80138370(0, D_801F92DC[0], 0, 0);
                func_80138370(1, D_801F92DC[0], 0, 0);
            }
            if (func_8016B6DC(0x4000, 0)) {
                pad++;
                if (pad >= 2) {
                    pad = 0;
                }
                func_8013AF34(0x2F);
            } else if (func_8016B6DC(0x1000, 0)) {
                pad--;
                if (pad < 0) {
                    pad = 1;
                }
                func_8013AF34(0x2F);
            }
            if (pad == 1 && func_8016C10C(1) == 0) {
                pad = 0;
            }
            if (func_8016B6DC(0x10, 0)) {
                sub = 0;
                func_8013AF34(0x2D);
            }
        } else if (sel == 0 && sub != 0) {
            if (func_8016B6DC(0x4000, 0)) {
                diff++;
                if (diff >= 3) {
                    diff = 0;
                }
                func_8013AF34(0x2F);
            } else if (func_8016B6DC(0x1000, 0)) {
                diff--;
                if (diff < 0) {
                    diff = 2;
                }
                func_8013AF34(0x2F);
            }
            if (func_8016B6DC(0x10, 0)) {
                sub = 0;
                func_8013AF34(0x2D);
            }
        } else if (sel == 4 && sub != 0) {
            if (func_8016B6DC(0x2000, 0)) {
                ctrl[player]++;
                if (ctrl[player] >= 2) {
                    ctrl[player] = 0;
                }
                func_8013AF34(0x2F);
            } else if (func_8016B6DC(0x8000, 0)) {
                ctrl[player]--;
                if (ctrl[player] < 0) {
                    ctrl[player] = 1;
                }
                func_8013AF34(0x2F);
            }
            if (func_8016B6DC(0x4000, 0)) {
                player++;
                if (player >= 2) {
                    player = 0;
                }
                func_8013AF34(0x2F);
            } else if (func_8016B6DC(0x1000, 0)) {
                player--;
                if (player < 0) {
                    player = 1;
                }
                func_8013AF34(0x2F);
            }
            if (player == 1 && func_8016C10C(1) == 0) {
                player = 0;
            }
            if (func_8016B6DC(0x10, 0)) {
                sub = 0;
                func_8013AF34(0x2D);
            }
        } else if (sel == 3 && sub != 0) {
            if (func_8016B6DC(0x4000, 0)) {
                if (sub == 1) {
                    music--;
                    if (music < 0) {
                        music = 0;
                    }
                    SetMusicVolume(music * 127 / 10);
                    SetSfxVolume(D_801C36C0);
                    SetSound(0x31, 0x31);
                    func_8013BDCC(D_801C34F4, 1, 0);
                    func_8017DE0C();
                    SetSfxVolume(sfx * 83 / 10);
                    opt->music = music * 127 / 10;
                    func_8013AF34(0x2F);
                } else if (sub == 2) {
                    sfx--;
                    if (sfx < 0) {
                        sfx = 0;
                    }
                    SetSfxVolume(sfx * 83 / 10);
                    opt->sfx = sfx * 83 / 10;
                    func_8013AF34(0x2F);
                }
            } else if (func_8016B6DC(0x1000, 0)) {
                if (sub == 1) {
                    music++;
                    if (music >= 11) {
                        music = 10;
                    }
                    SetMusicVolume(music * 127 / 10);
                    SetSfxVolume(D_801C36C0);
                    SetSound(0x31, 0x31);
                    func_8013BDCC(D_801C34F4, 1, 0);
                    func_8017DE0C();
                    SetSfxVolume(sfx * 83 / 10);
                    opt->music = music * 127 / 10;
                    func_8013AF34(0x2F);
                } else if (sub == 2) {
                    sfx++;
                    if (sfx >= 11) {
                        sfx = 10;
                    }
                    SetSfxVolume(sfx * 83 / 10);
                    opt->sfx = sfx * 83 / 10;
                    func_8013AF34(0x2F);
                }
            }
            if (func_8016B6DC(0x10, 0)) {
                sub = 0;
                func_8013AF34(0x2D);
            }
        } else {
            if (func_8016B6DC(0x4000, 0)) {
                sel++;
                if (sel == n) {
                    sel = 0;
                }
                func_8013AF34(0x2C);
                sub = 0;
            } else if (func_8016B6DC(0x1000, 0)) {
                sel--;
                if (sel < 0) {
                    sel = n - 1;
                }
                func_8013AF34(0x2C);
                sub = 0;
            }
        }
        if (sel != 2 || sub == 0) {
            if (func_8016B6DC(0x40, 0)) {
                sub++;
                if (sub >= subs[sel]) {
                    sub = 0;
                }
                func_8013AF34(0x2D);
            }
        }
        if (func_8016B6DC(0x10, 0)) {
            done = 1;
        }
        if (func_8016B6DC(0x20, 0)) {
            func_8013AF34(0x2D);
            func_801F6BCC(db, ys, 0, buf);
            func_80138370(0, D_801F92DC[0], 0, 0);
            func_80138370(1, D_801F92DC[0], 0, 0);
        }
        if (done == 1) {
            func_8013AF34(0x2D);
        }
        func_8017DE0C();
    }
    func_801F7190(opt);
    opt->music = music * 127 / 10;
    opt->sfx = sfx * 83 / 10;
    opt->difficulty = diff;
    opt->ctrl[0] = ctrl[0];
    opt->ctrl[1] = ctrl[1];
    return 1;
}
#else
INCLUDE_ASM("asm/shell/nonmatchings/shell", func_801F5A0C);

/* the rest of func_801F5A0C's rodata; "SHELL\\OPT.TMS" is shared with func_801F6BCC */
INCLUDE_RODATA("asm/shell/nonmatchings/shell", D_801F571C);

INCLUDE_RODATA("asm/shell/nonmatchings/shell", D_801F572C);

INCLUDE_RODATA("asm/shell/nonmatchings/shell", D_801F5730);

INCLUDE_RODATA("asm/shell/nonmatchings/shell", D_801F5734);

INCLUDE_RODATA("asm/shell/nonmatchings/shell", D_801F573C);

INCLUDE_RODATA("asm/shell/nonmatchings/shell", D_801F574C);

INCLUDE_RODATA("asm/shell/nonmatchings/shell", D_801F5754);

INCLUDE_RODATA("asm/shell/nonmatchings/shell", D_801F5760);

INCLUDE_RODATA("asm/shell/nonmatchings/shell", jtbl_801F576C);
#endif

extern const char D_801F571C[];

/* extras menu */
void func_801F6BCC(s32 db, s32 *ys, s32 pad, void *buf) {
    s32 sel;
    s32 n;
    s32 done;

    sel = 0;
    done = 0;
    func_80138370(0, D_801F92DC[0], 0, 0);
    func_80138370(1, D_801F92DC[0], 0, 0);
    do {
        n = 0;
        func_8016BB9C();
        func_80139FC4(db);
        db = db == 0;
        func_8015C66C(func_80133934(db));
        func_8015C838(func_80133958(db));
        for (n = 0; D_801F9250[n] != 0; n++) {
            if (n == sel) {
                func_80167104(0);
                func_80167228(0, 0x39, ys[sel], D_801F9250[sel]);
            } else {
                func_80167228(0, 0x39, ys[n], D_801F9250[n]);
            }
        }
        func_80138370(db, D_801F92DC[sel + 12], 0xB7, 0x19);
        if (func_8016B6DC(0x40, pad)) {
            func_8013AF34(0x2D);
            switch (sel) {
            case 0:
                func_801F7B34(db, buf, pad);
                break;
            case 1:
                func_8013BED8(D_801C34F4, 0);
                D_801C3508 = 1;
                func_8013B28C("\\\\MOVIES\\OPENMOV.STR;1", 0x7D9, 1, &D_8013B1FC);
                func_801F8858();
                break;
            case 2:
                func_8013BED8(D_801C34F4, 0);
                D_801C3508 = 1;
                func_8013B28C("\\\\MOVIES\\TUTOR15.STR;1", 0x285, 1, &D_8013B1FC);
                func_801F8858();
                break;
            case 3:
                func_801F7994(db, buf, pad);
                break;
            }
            func_8013841C(buf, D_801F571C, D_801F92DC);
            func_80133658();
            func_80138370(0, D_801F92DC[0], 0, 0);
            func_80138370(1, D_801F92DC[0], 0, 0);
        }
        if (func_8016B6DC(0x10, pad) || func_8016B6DC(0x20, pad)) {
            done = 1;
            func_8013AF34(0x2D);
        }
        if (func_8016B6DC(0x4000, pad)) {
            sel++;
            if (sel == n) {
                sel = 0;
            }
            func_8013AF34(0x2C);
        } else if (func_8016B6DC(0x1000, pad)) {
            sel--;
            if (sel < 0) {
                sel = n - 1;
            }
            func_8013AF34(0x2C);
        }
        func_8017DE0C();
    } while (done == 0);
}

/* button pressed on pad, as a password character */
s32 func_801F6F20(s32 pad) {
    if (func_8016B6DC(0x80, pad)) {
        return 1;
    }
    if (func_8016B6DC(0x10, pad)) {
        return 2;
    }
    if (func_8016B6DC(0x20, pad)) {
        return 3;
    }
    if (func_8016B6DC(0x40, pad)) {
        return 4;
    }
    if (func_8016B6DC(4, pad)) {
        return 5;
    }
    if (func_8016B6DC(1, pad)) {
        return 6;
    }
    if (func_8016B6DC(8, pad)) {
        return 7;
    }
    if (func_8016B6DC(2, pad)) {
        return 8;
    }
    return 0;
}

/* checks a password: 0 unknown, 1 entered twice (turned off), 2 accepted */
s32 func_801F7004(s32 *idx, char *pw, s32 *codes) {
    s32 sum = 0;
    u8 w[7] = { 0x00, 0x25, 0x0B, 0x83, 0x0D, 0x13, 0x43 };
    s32 i;

    for (i = 1; i < 7; i++) {
        sum += w[i] << (pw[i] - 0x22);
    }
    *idx = 0;
    for (i = 1; codes[i] != 0; i++) {
        if (sum == codes[i]) {
            D_801F933C |= 1 << i;
            *idx = i;
        }
    }
    if (*idx == 0) {
        return 0;
    }
    if (((D_801F933C >> *idx) & 1) && ((D_801F9340 >> *idx) & 1)) {
        D_801F933C &= ~(1 << *idx);
        D_801F9340 &= ~(1 << *idx);
        return 1;
    }
    if ((D_801F933C >> *idx) & 1) {
        D_801F9340 |= 1 << *idx;
    }
    return 2;
}

/* applies the passwords */
void func_801F7190(Options *opt) {
    s32 i;

    for (i = 0; i < 2; i++) {
        if (((D_801F933C >> (i + 10)) & 1) && ((D_801F9340 >> (i + 10)) & 1)) {
            opt->bonus[i] = 1;
        } else {
            opt->bonus[i] = 0;
        }
    }
    for (i = 0; i < 5; i++) {
        if (((D_801F933C >> (i + 5)) & 1) && ((D_801F9340 >> (i + 5)) & 1)) {
            opt->cars[i] = 1;
        } else {
            opt->cars[i] = 0;
        }
    }
    if ((D_801F933C & 2) && (D_801F9340 & 2)) {
        opt->cheat[0] = 1;
    } else {
        opt->cheat[0] = 0;
    }
    if ((D_801F933C & 4) && (D_801F9340 & 4)) {
        opt->cheat[1] = 1;
    } else {
        opt->cheat[1] = 0;
    }
    if ((D_801F933C & 8) && (D_801F9340 & 8)) {
        opt->cheat[2] = 1;
    } else {
        opt->cheat[2] = 0;
    }
    if ((D_801F933C & 0x10) && (D_801F9340 & 0x10)) {
        opt->cheat[3] = 1;
    } else {
        opt->cheat[3] = 0;
    }
    if ((D_801F933C & 0x4000) && (D_801F9340 & 0x4000)) {
        D_801B3960.car[0] = 1;
        D_801B3960.car[1] = 0;
        D_801B3960.car[2] = 0;
    }
    if ((D_801F933C & 0x1000) && (D_801F9340 & 0x1000)) {
        D_801B3960.car[1] = 1;
        D_801B3960.car[0] = 0;
        D_801B3960.car[2] = 0;
    }
    if ((D_801F933C & 0x2000) && (D_801F9340 & 0x2000)) {
        D_801B3960.car[2] = 1;
        D_801B3960.car[0] = 0;
        D_801B3960.car[1] = 0;
    }
    if ((D_801F933C & 0x10000) && (D_801F9340 & 0x10000)) {
        D_801B3960.boss = 1;
    }
    if ((D_801F933C & 0x20000) && (D_801F9340 & 0x20000)) {
        D_801B3960.boss = 2;
    }
    if ((D_801F933C & 0x40000) && (D_801F9340 & 0x40000)) {
        D_801B3960.boss = 3;
    }
    if ((D_801F933C & 0x80000) && (D_801F9340 & 0x80000)) {
        D_801B3960.boss = 4;
    }
}

/* controller configuration */
void func_801F74E4(void *buf, s32 db, s32 pad) {
    s32 xs[8] = { 0x87, 0xCB, 0x87, 0xCB, 0xCB, 0xCB, 0xCB, 0xCB };
    s32 ys[8] = { 0x14, 0x22, 0x54, 0x3D, 0x65, 0x73, 0x83, 0x91 };
    s32 sel;
    s32 pick;
    s32 done;
    s32 *map;
    s32 i;
    s32 t;

    sel = 0;
    pick = 0;
    done = 0;
    if (func_8016BDC0(pad) == 5 || func_8016BDC0(pad) == 7) {
        func_80166D2C(buf, "SHELL\\CONALOG.TIM");
    } else {
        func_80166D2C(buf, "SHELL\\CONTROL.TIM");
    }
    func_8016BB58();
    map = func_8016C088(pad);
    while (done == 0) {
        s32 n;
        func_8016BB9C();
        func_80139FC4(db);
        func_8015C008(0);
        func_8015EBDC(0);
        func_8015C66C(func_80133934(db));
        db = db == 0;
        func_8015C838(func_80133958(db));
        func_80138370(db, buf, 0, 0);
        func_80138370(db, D_801F92DC[pad + 19], 0x2F, 0x12);
        for (n = 0; D_801F9264[n] != 0; n++) {
            if (n == sel) {
                func_80167088(1, 0x8C, 0x8C, 0xB4);
                func_80167228(1, xs[sel], ys[sel], D_801F9264[map[pick]]);
            } else {
                func_80167088(1, 0x15, 0x12, 4);
                func_80167228(1, xs[n], ys[n], D_801F9264[map[n]]);
            }
        }
        if (func_8016B6DC(0x4000, pad)) {
            sel++;
            if (sel == n) {
                sel = 0;
            }
            pick = sel;
            func_8013AF34(0x2C);
        } else if (func_8016B6DC(0x1000, pad)) {
            sel--;
            if (sel < 0) {
                sel = n - 1;
            }
            pick = sel;
            func_8013AF34(0x2C);
        } else if (func_8016B6DC(0x8000, pad)) {
            pick--;
            if (pick < 0) {
                pick = n - 1;
            }
            func_8013AF34(0x2C);
        } else if (func_8016B6DC(0x2000, pad)) {
            pick++;
            if (pick == n) {
                pick = 0;
            }
            func_8013AF34(0x2C);
        } else if (func_8016B6DC(0x40, pad)) {
            t = map[pick];
            map[pick] = map[sel];
            map[sel] = t;
            pick = sel;
            func_8016C070(1, pad);
            func_8013AF34(0x2D);
        } else if (func_8016B6DC(0x20, pad)) {
            for (i = 0; D_801F9264[i] != 0; i++) {
                map[i] = i;
            }
            func_8016C070(0, pad);
            func_8013AF34(0x2D);
        }
        if (func_8016B6DC(0x10, pad)) {
            done = 1;
            func_8013AF34(0x2D);
        }
        func_8017DE0C();
    }
}

/* meet the tourists */
void func_801F7994(s32 db, void *buf, s32 pad) {
    s32 page;
    s32 done;
    s32 left;
    s32 right;

    done = 0;
    page = 0;
    right = 0;
    left = 0;
    func_8013841C(buf, "SHELL\\MT.TMS", D_801F92DC);
    do {
        func_8016BB9C();
        func_80139FC4(db);
        if (left > 0) {
            func_80138370(db, D_801F92DC[4], 0x2C, 0xD8);
            left--;
        }
        if (right > 0) {
            func_80138370(db, D_801F92DC[5], 0x107, 0xD6);
            right--;
        }
        db = db == 0;
        func_8015C66C(func_80133934(db));
        func_8015C838(func_80133958(db));
        func_8015C008(0);
        func_80138370(db, D_801F92DC[page], 0, 0);
        if (func_8016B6DC(0x10, pad)) {
            done = 1;
            func_8013AF34(0x2D);
        }
        if (func_8016B6DC(0x2000, pad)) {
            page++;
            right = 6;
            if (page == 4) {
                page = 0;
            }
            func_8013AF34(0x2C);
        } else if (func_8016B6DC(0x8000, pad)) {
            page--;
            left = 6;
            if (page < 0) {
                page = 3;
            }
            func_8013AF34(0x2C);
        }
        func_8017DE0C();
    } while (done == 0);
}

/* credits */
void func_801F7B34(s32 db, void *buf, s32 pad) {
    char name[40];
    s32 *larrow;
    s32 *rarrow;
    s32 page;
    s32 done;
    s32 left;
    s32 right;
    s32 load;
    s32 size;

    done = 0;
    page = 0;
    left = 0;
    right = 0;
    load = 0;
    size = func_80166D2C(buf, "SHELL\\CR\\CROPT1.TIM");
    func_80138370(db, buf, 0, 0);
    size += 0x800;
    larrow = (s32 *)buf + (size / 4 + 3);
    size = func_80166D2C(larrow, "SHELL\\CR\\CREDLLT.TIM");
    rarrow = larrow + (size / 4 + 3);
    size = func_80166D2C(rarrow, "SHELL\\CR\\CREDRLT.TIM");
    do {
        db = db == 0;
        func_8016BB9C();
        func_8015C66C(func_80133934(db));
        func_8015C838(func_80133958(db));
        func_8015C008(0);
        func_80138370(db, buf, 0, 0);
        if (load && left <= 0 && right <= 0) {
            sprintf(name, "SHELL\\CR\\CROPT%d.TIM", page + 1);
            func_80166D2C(buf, name);
            load = 0;
        }
        if (left > 0) {
            func_80138370(db, larrow, 0x2C, 0xD8);
            left--;
        }
        if (right > 0) {
            func_80138370(db, rarrow, 0x107, 0xD6);
            right--;
        }
        if (func_8016B6DC(0x10, pad)) {
            done = 1;
            func_8013AF34(0x2D);
        }
        if (func_8016B6DC(0x2000, pad)) {
            page++;
            right = 4;
            if (page == 8) {
                page = 0;
            }
            func_8013AF34(0x2C);
            load = 1;
        } else if (func_8016B6DC(0x8000, pad)) {
            page--;
            left = 4;
            if (page < 0) {
                page = 7;
            }
            func_8013AF34(0x2C);
            load = 1;
        }
        func_8017DE0C();
    } while (done == 0);
}

/* title menu */
s32 func_801F7D80(s32 pad) {
    s32 py[4] = { 0x10, 0x33, 0x94, 0xB8 };
    s32 ys[4] = { 0x1C, 0x3E, 0x9E, 0xC3 };
    s32 sel;
    s32 done;
    s32 idle;
    s32 x;
    s32 i;

    sel = 0;
    done = 0;
    idle = 1800;
    func_80133658();
    func_8016BB58();
    func_80138370(0, D_801B39B0[0], 0x20, 0);
    func_80138370(1, D_801B39B0[0], 0x20, 0);
    do {
        idle--;
        func_8016BB9C();
        func_80139FC4(1);
        for (i = 0; D_801F9200[i] != 0; i++) {
            if (i == 1) {
                x = 0x64;
            } else {
                x = 0x70;
            }
            if (i == sel) {
                func_80167104(0);
                func_80167228(0, x, ys[sel], D_801F9200[sel]);
            } else {
                func_80167228(0, x, ys[i], D_801F9200[i]);
            }
        }
        if (func_8016B6DC(0x4000, pad)) {
            sel++;
            if (sel == i) {
                sel = 0;
            }
            func_8013AF34(0x2C);
        }
        if (func_8016B6DC(0x1000, pad)) {
            sel--;
            if (sel < 0) {
                sel = i - 1;
            }
            func_8013AF34(0x2C);
        }
        if (func_8016B6DC(0x40, pad)) {
            done = 1;
        }
        if (func_8016B6DC(0x800, pad)) {
            done = 1;
        }
        if (func_8016BF3C(0)) {
            idle = 1800;
        }
        if (done == 1) {
            func_8013AF34(0x2D);
            for (i = 0; i < 30; i++) {
                func_8015EBDC(0);
                func_80138370(1, D_801B39B0[1], 0x84, py[sel]);
            }
        } else if (idle <= -1) {
            done = 1;
            sel = 15;
        }
        func_8017DE0C();
    } while (done == 0);
    return sel;
}

/* one player game type */
s32 func_801F804C(s32 pad) {
    s32 py[3] = { 0x67, 0x90, 0xB5 };
    s32 ys[3] = { 0x71, 0x9A, 0xBF };
    s32 sel;
    s32 done;
    s32 i;

    sel = 0;
    done = 0;
    func_80133658();
    func_8016BB58();
    func_80138370(1, D_801B39B0[0], 0x20, 0);
    do {
        i = 0;
        func_8016BB9C();
        func_80139FC4(1);
        for (i = 0; D_801F9214[i] != 0; i++) {
            if (i == sel) {
                func_80167104(0);
                func_80167228(0, 0x70, ys[sel], D_801F9214[sel]);
            } else {
                func_80167228(0, 0x70, ys[i], D_801F9214[i]);
            }
        }
        if (func_8016B6DC(0x4000, pad)) {
            sel++;
            if (sel == i) {
                sel = 0;
            }
            func_8013AF34(0x2C);
        }
        if (func_8016B6DC(0x1000, pad)) {
            sel--;
            if (sel < 0) {
                sel = i - 1;
            }
            func_8013AF34(0x2C);
        }
        if (func_8016B6DC(0x40, pad)) {
            done = 1;
        }
        if (func_8016B6DC(0x800, pad)) {
            done = 1;
        }
        if (done == 1) {
            func_8013AF34(0x2D);
            for (i = 0; i < 30; i++) {
                func_8015EBDC(0);
                func_80138370(1, D_801B39B0[1], 0x84, py[sel]);
            }
        }
        if (func_8016B6DC(0x10, pad)) {
            done = 1;
            sel = 0x10;
            func_8013AF34(0x2D);
        }
        func_8017DE0C();
    } while (done == 0);
    return sel;
}

s32 func_801F82C0(u32 *sel, void *buf, Options *opt) {
    func_8013841C(buf, "SHELL\\ONEP.TMS", D_801B39B0);
    func_8016BD94(0, 0);
    func_8016BD94(1, 1);
    *sel = func_801F804C(0);
    D_801B3960.unk6 = 1;
    D_801B3960.unk5 = 1;
    func_80136840();
    switch (*sel) {
    case 0:
        D_801C34EC->unk7D8 = 1;
        opt->unk3 = 1;
        D_801B3960.mode = 3;
        D_801B3960.unk5 = 1;
        break;
    case 1:
        D_801C34EC->unk7D8 = 2;
        opt->unk3 = 1;
        D_801B3960.mode = 1;
        break;
    case 2:
        D_801C34EC->unk7D8 = 2;
        opt->unk3 = 0;
        D_801B3960.mode = 1;
        break;
    case 16:
    case 17:
        D_801C34FC = 0;
        return 1;
    }
    D_801B394C[D_801C34FC] = 2;
    D_801C34FC++;
    return 7;
}

/* generic menu */
s32 func_801F8420(s32 pad, s32 *py, s32 *ys, const char **items) {
    s32 sel;
    s32 done;
    s32 i;

    sel = 0;
    done = 0;
    func_80133658();
    func_8016BB58();
    func_80138370(1, D_801B39B0[0], 0x20, 0);
    do {
        func_8016BB9C();
        func_80139FC4(1);
        for (i = 0; items[i] != 0; i++) {
            if (i == sel) {
                func_80167104(0);
                func_80167228(0, 0x54, ys[sel], items[sel]);
            } else {
                func_80167228(0, 0x54, ys[i], items[i]);
            }
        }
        if (func_8016B6DC(0x4000, pad)) {
            sel++;
            if (sel == i) {
                sel = 0;
            }
            func_8013AF34(0x2C);
        }
        if (func_8016B6DC(0x1000, pad)) {
            sel--;
            if (sel < 0) {
                sel = i - 1;
            }
            func_8013AF34(0x2C);
        }
        if (func_8016B6DC(0x40, pad)) {
            done = 1;
        }
        if (func_8016B6DC(0x800, pad)) {
            done = 1;
        }
        if (done == 1) {
            func_8013AF34(0x2D);
            for (i = 0; i < 30; i++) {
                func_8015EBDC(0);
                func_80138370(1, D_801B39B0[1], 0x86, py[sel]);
            }
        }
        if (func_8016B6DC(0x10, pad)) {
            done = 1;
            sel = 0x10;
            func_8013AF34(0x2D);
        }
        func_8017DE0C();
    } while (done == 0);
    return sel;
}

/* multiplayer game type */
s32 func_801F8658(u32 *sel, void *buf, Options *opt) {
    s32 py[4] = { 0x3D, 0x5E, 0x7F, 0xA0 };
    s32 ys[4] = { 0x4A, 0x69, 0x8A, 0xAA };
    s32 next = 7;

    func_8013841C(buf, "SHELL\\MP.TMS", D_801B39B0);
    opt->unk3 = 0;
    D_801B3960.unk5 = 0;
    func_80136840();
    *sel = func_801F8420(0, py, ys, D_801F9224);
    D_801B3960.mode = 1;
    D_801B3960.unk1 = 1;
    D_801B3960.unk6 = 2;
    func_8016BD94(0, 0);
    func_8016BD94(1, 1);
    switch (*sel) {
    case 0:
        D_801C34EC->unk7D8 = 3;
        opt->unk3 = 1;
        D_801B3960.unk5 = 1;
        D_801B3960.mode = 3;
        D_801B3960.unk1 = 3;
        break;
    case 1:
        D_801C34EC->unk7D8 = 5;
        opt->unk3 = 1;
        break;
    case 2:
        D_801C34EC->unk7D8 = 5;
        break;
    case 3:
        next = 4;
        break;
    case 16:
    case 17:
        D_801C34FC = 0;
        return 1;
    }
    D_801B3960.unk6 = 2;
    *sel += 3;
    D_801B394C[D_801C34FC] = 3;
    D_801C34FC++;
    return next;
}

/* restores the volumes after a movie */
void func_801F8858(void) {
    SetMusicVolume(func_8013B594());
    SetSfxVolume(D_801C36C0);
    SetSound(0x31, 0x31);
    func_8013BDCC(D_801C34F4, 0, 0);
    func_8017DE0C();
    SetSfxVolume(func_8013B584());
}

/* Duke Nukem demo screen */
void func_801F8988(void) {
    s32 skip;
    s32 t;

    skip = 0;
    t = 0;
    func_80133658();
    func_80166D2C((void *)0x800201D0, "SHELL\\DUKE.TIM");
    func_80138370(1, (void *)0x800201D0, 0, 0);
    do {
        func_8016BB9C();
        if (func_8016B6DC(0x40, 0)) {
            func_8013AF34(0x2D);
            skip = 1;
        } else {
            t++;
        }
        func_8017DE0C();
    } while (t < 240 && skip == 0);
    if (skip == 0) {
        func_8013BED8(D_801C34F4, 0);
        D_801C3508 = 1;
        func_8013B28C("\\\\MOVIES\\DUKE.STR;1", 0x8C6, 1, &D_8013B1FC);
        func_801F8858();
    }
}

/* copyright screen */
void func_801F8A78(void *buf) {
    s32 db;
    s32 i;
    s32 fade;

    db = 0;
    func_8015BF70(0);
    i = 0;
    func_80133658();
    func_8013C120(D_801C34F4, 0x1D, "");
    func_80166D2C(buf, "SHELL\\COPYRT.TIM");
    PlaySound(0x6C);
    for (; i < 80; i++) {
        func_8015C008(0);
        func_8015EBDC(0);
        func_8015C66C(func_80133934(db));
        db = db == 0;
        func_8015C838(func_80133958(db));
        func_80138370(db, buf, 0, 0);
        func_80133808(240 - i * 3);
        if (i == 2) {
            func_8015BF70(1);
        }
    }
    func_8015C008(0);
    func_8015EBDC(0);
    func_80138370(0, buf, 0, 0);
    func_80138370(1, buf, 0, 0);
    for (i = 0; i < 150; i++) {
        func_8015EBDC(0);
    }
    for (i = 0; i < 80; i++) {
        func_8015C008(0);
        func_8015EBDC(0);
        func_8015C66C(func_80133934(db));
        db = db == 0;
        func_8015C838(func_80133958(db));
        func_80138370(db, buf, 0, 0);
        func_80133808(i * 3);
    }
    func_8015BF70(0);
}

/* level select */
s32 func_801F8C50(s32 n, s32 pad) {
    s32 sel;
    s32 done;
    s32 db;
    s32 left;
    s32 right;

    sel = 0;
    done = 0;
    db = 1;
    left = 0;
    func_8016BB58();
    right = 0;
    do {
        func_8015C008(0);
        db = db == 0;
        func_8016BB9C();
        func_8015C66C(func_80133934(db));
        func_8015C838(func_80133958(db));
        func_80138370(db, D_801F92DC[0], 0, 0);
        func_80138370(db, D_801F92DC[sel + 4], 0x45, 0x1F);
        func_80139FC4(db);
        if (left > 0) {
            func_80138370(db, D_801F92DC[3], 0x2C, 0xD8);
            left--;
        }
        if (right > 0) {
            func_80138370(db, D_801F92DC[2], 0x107, 0xD6);
            right--;
        }
        if (func_8016B6DC(0x2000, pad)) {
            func_8013AF34(0x2E);
            right = 6;
            sel++;
            if (sel == n) {
                sel = 0;
            } else if (D_801F92DC[sel + 4] == 0) {
                sel++;
            }
        }
        if (func_8016B6DC(0x8000, pad)) {
            func_8013AF34(0x2E);
            sel--;
            left = 6;
            if (sel < 0) {
                sel = n - 1;
            } else if (D_801F92DC[sel + 4] == 0) {
                sel--;
            }
        }
        if (func_8016B6DC(0x1000, pad) || func_8016B6DC(0x4000, pad)) {
            func_8013AF34(0x2C);
            do {
                sel = rand() % (n - 1);
            } while (D_801F92DC[sel + 4] == 0);
        }
        if (func_8016B6DC(0x40, pad) || func_8016B6DC(0x800, pad)) {
            done = 1;
            func_8013AF34(0x2D);
        }
        if (func_8016B6DC(0x10, pad)) {
            done = 1;
            sel = 0x10;
            func_8013AF34(0x2D);
        }
        if (func_8016B6DC(0x80, pad)) {
            done = 1;
            sel = 0x11;
            func_8013AF34(0x2D);
        }
        func_8017DE0C();
    } while (done == 0);
    return sel;
}

s32 func_801F8F70(s32 first, void *buf, Options *opt) {
    void *bonus[4];
    LinkMsg msg;
    void *buf2;

    buf2 = func_80132F8C();
    func_80133658();
    if (first) {
        func_8013841C(buf, "SHELL\\LVLSEL.TMS", D_801F92DC);
        D_801F92DC[8] = 0;
        D_801F92DC[14] = 0;
        if (opt->unk3 == 0) {
            if (opt->bonus[0] || opt->bonus[1]) {
                func_8013841C(buf2, "SHELL\\BLVLSEL.TMS", bonus);
                if (opt->bonus[0]) {
                    D_801F92DC[8] = bonus[0];
                }
                if (opt->bonus[1]) {
                    D_801F92DC[14] = bonus[1];
                }
            }
        }
        if (D_801C34EC->unk7D8 >= 3) {
            D_801C3470 = func_801F8C50(D_801C3504, 5);
        } else {
            D_801C3470 = func_801F8C50(D_801C3504, 0);
        }
    }
    switch (D_801C3470) {
    case 0 ... 11:
        D_801C34EC->unk12688 = D_801C3470;
        break;
    case 0x10:
        if (D_801B3960.link == 1) {
            func_801351F4(0);
        }
        D_801C34FC--;
        return D_801B394C[D_801C34FC];
    case 0x11:
        if (D_801B3960.link == 1) {
            func_801351F4(1);
        }
        D_801C34FC = 0;
        return 1;
    }
    D_801B3960.level = D_801C3470;
    if (D_801B3960.link == 1) {
        msg.type = 2;
        msg.level = D_801C3470;
        func_8012D1AC(&msg, 4);
    }
    if (first) {
        D_801B394C[D_801C34FC++] = 7;
    }
    return 8;
}


/* two stray bytes ("c ") that pad .rodata out to .text in the original */
extern const u16 D_801F59F6 = 0x2063; /* "c " */

}
