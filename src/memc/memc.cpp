#include "game.h"

/* MEMC.BIN: memory card screens (save, load, delete, format) */

extern "C" {

/* game setup shared with the main executable */
typedef struct Setup {
    u8 mode;
    u8 unk1;
    u8 unk2[2];
    u8 level;
    u8 unk5;
    u8 unk6;
    u8 link; /* link cable game */
    u8 unk8[2];
    u8 boss[2]; /* boss variant of the level */
    u8 car[3];
    u8 unkF;
    s32 unk10;
    u16 unk14;
    u16 unk16;
    u8 pad18[0x3C - 0x18];
} Setup;

/* more of the game setup, saved with it */
typedef struct Extra {
    u8 unk0[0x11];
} Extra;

/* the icon frames and clut of a save, copied out of the TIM images */
typedef struct Clut {
    u8 unk0[0x20];
} Clut;

typedef struct Icon {
    u8 unk0[0x80];
} Icon;

/* libgs image info */
typedef struct GsIMAGE {
    u32 pmode;
    s16 px, py, pw, ph;
    u32 *pixel;
    s16 cx, cy, cw, ch;
    u32 *clut;
} GsIMAGE;

/* libapi directory entry of a memory card file */
typedef struct DIRENTRY {
    char name[20];
    s32 attr;
    s32 size;
    struct DIRENTRY *next;
    s32 head;
    char system[4];
} DIRENTRY;

/* libgpu primitives */
/* libgpu primitive header */
typedef struct P_TAG {
    u32 addr : 24;
    u32 len : 8;
    u8 r0, g0, b0, code;
} P_TAG;

/* libgpu.h primitive macros */
#define setlen(p, _len) (((P_TAG *)(p))->len = (u8)(_len))
#define setcode(p, _code) (((P_TAG *)(p))->code = (u8)(_code))
#define setTile(p) setlen(p, 3), setcode(p, 0x60)
#define setSprt16(p) setlen(p, 3), setcode(p, 0x7C)
#define setUV0(p, _u0, _v0) (p)->u0 = (_u0), (p)->v0 = (_v0)
#define _get_mode(dfe, dtd, tpage) \
    ((0xE1000000) | ((dtd) ? 0x0200 : 0) | ((dfe) ? 0x0400 : 0) | ((tpage) & 0x9FF))
#define setDrawTPage(p, dfe, dtd, tpage) \
    setlen(p, 1), ((u32 *)(p))[1] = _get_mode(dfe, dtd, tpage)
#define setXY0(p, _x0, _y0) (p)->x0 = (_x0), (p)->y0 = (_y0)
#define setWH(p, _w, _h) (p)->w = _w, (p)->h = _h
#define setRGB0(p, _r0, _g0, _b0) (p)->r0 = _r0, (p)->g0 = _g0, (p)->b0 = _b0

/* libgpu TILE: a flat rectangle */
typedef struct TILE {
    u32 addr : 24;
    u32 len : 8;
    u8 r0, g0, b0, code;
    s16 x0, y0;
    s16 w, h;
} TILE;

typedef struct SPRT_16 {
    u32 addr : 24;
    u32 len : 8;
    u8 r0, g0, b0, code;
    s16 x0, y0;
    u8 u0, v0;
    u16 clut;
} SPRT_16;

typedef struct DR_MODE {
    u32 addr : 24;
    u32 len : 8;
    u32 code[2];
} DR_MODE;

typedef struct RECT {
    s16 x, y, w, h;
} RECT;

/* the header block of a memory card save */
/* the memory card file header the BIOS reads */
typedef struct SaveHeader {
    char magic[2]; /* "SC" */
    u8 type;       /* low nibble: icon frames */
    u8 blocks;
    char title[64];
    u8 pad44[0x60 - 0x44];
    u16 clut[16];
    u8 icon[3][0x80];
} SaveHeader;

typedef struct SaveFile {
    SaveHeader hdr;
    Setup setup;
    Extra extra;
    u8 pad24D[0x250 - 0x24D];
    s32 pads[2];      /* a controller layout was saved for the pad */
    u8 pad258[0x260 - 0x258];
    s32 buttons[2][9];
    u8 pad2A8[0x2F0 - 0x2A8];
    s32 unk2F0;
    s32 unk2F4;
    u8 pad2F8[0x300 - 0x2F8];
    u8 mode;
    u8 unk301;
    u8 pad302[0x304 - 0x302];
    s32 size;
    u8 pad308[0x30D - 0x308];
    s8 ammo[2][9];
    s8 unk31F[2][9];
    u8 pad331[0x334 - 0x331];
    s32 score[2];
} SaveFile;

/* one block of a card, as shown on screen */
typedef struct Slot {
    DIRENTRY *file; /* the save this block belongs to */
    SaveFile *save;
    SPRT_16 icon;
    DR_MODE tpage;
    s32 timer;
    s32 x, y;
    s32 tx, ty;    /* icon frames in vram */
    s32 cx, cy;    /* icon clut in vram */
    u32 frame;
    u16 marked;
} Slot;

/* a text label drawn on the screen */
typedef struct Label {
    s32 x, y;
    void **image;
} Label;

extern s32 D_801B38E4[2];
extern s32 D_801B38F4[];
extern s32 D_801B393C[4];
extern Setup D_801B3960;
extern Extra D_801B399C;

void func_8013AF34(s32);
void func_80167088(s32, s32, s32, s32);
void func_8016740C(s32, s32, s32, s32);
s32 func_80120170(Game *, s32);
void func_80120064(Game *, s32, s32);
void func_8012BD20(void *, s32, s32);
void func_80136840(void);
void func_8013B7F8(char *, const char *);
s32 sprintf(char *, const char *, ...);
void *memcpy(void *, const void *, u32);
void *memset(void *, s32, u32);
void func_801593DC(u32 *, GsIMAGE *); /* GsGetTimInfo */
void func_8016C070(s32, s32);
s32 func_8016C0A4(s32, s32);
void func_8016C0CC(s32, s32, s32);
s32 func_8016C0F0(s32);
void func_80138370(s32, void *, s32, s32);
s32 func_80154A7C(DIRENTRY *, const char *);
s32 rand(void);
void func_8015A9D8(u16 *, s32, s32); /* LoadClut */
s32 func_8015B5AC(s32, s32, s32, s32); /* GetTPage */
u16 func_8015B5E8(s32, s32);         /* GetClut */
void func_8015B7B4(void *, s32);      /* SetShadeTex */
void func_8015C008(s32);             /* DrawSync */
void func_8015C2B4(RECT *, void *);   /* LoadImage */
void func_8015C5A0(void *);           /* DrawPrim */
void func_8015F9BC(void *);           /* operator delete */
u8 func_8016B6DC(s32, s32);
void func_8017DF34(s32);
void func_8017DF60(void);
void func_8017DF80(void);
void func_8017DFD0(void);
s32 func_8017F07C(s32, s32 *, s32 *);

void func_801F57E4(void *self);
void func_801F5804(void *self);
/* the slots of both memory cards' screens */
typedef struct Cards {
    Slot slot[2][15];
} Cards;

void func_801F9518(Cards *cards, s32 card);
const char *func_801F9894(void *self);
void func_801F9958(void *self, SaveHeader *save);

static inline s32 WeaponAmmo(Weapons *w, s32 j) {
    return w->unk43[j];
}

static inline s32 WeaponUnk4C(Weapons *w, s32 j) {
    return w->unk4C[j];
}

static inline s32 GameUnk127E5(Game *game) {
    return game->unk127E5;
}

static inline void WeaponSetUnk4C(Weapons *w, s32 j, s32 v) {
    w->unk4C[j] = v;
}

static inline Player *PlayerOf(Game *game, s32 i) {
    return &game->players[i];
}

extern const s32 D_801F5410 = 0x10; /* overlay id */

const char *D_801FA438 = "NIGHTSHADE"; /* save names of the boss variants */
const char *D_801FA43C = "BIGDADDY";
const char *D_801FA440[] = {
    "XLAX",   "DADDYWOOD",  "THE MAUL",     "AREA 51",   "FUNTOPIA",  "NEON NIGHTMARE", "ETERNAL ACRES",
    "SO CAL", "HELLOSTONE", "QUAKE A RONI", "THE GULCH", "NUKE YORK", 0,
}; /* save names of the levels */
s32 D_801FA474 = 0;
s32 D_801FA478 = 0;
s32 D_801FA47C = 0;
s32 D_801FA480 = 0;
s32 D_801FA484 = 0;
Label D_801FA488[6];
s32 D_801FA4D0; /* unreferenced */
s32 D_801FA4D4; /* unreferenced */
void *D_801FA4D8[31]; /* images of MEMCARD.TMS (the screens read two more, past the overlay) */

void *func_801F5794(void *self) {
    func_801F57E4(self);
    return self;
}

void func_801F57BC(void *self, s32 flags) {
    if (flags & 1) {
        func_8015F9BC(self);
    }
}

void func_801F57E4(void *self) {
    func_801F5804(self);
}

void func_801F5804(void *self) {
    func_8017DF34(0);
    func_8017DF80();
}

void func_801F582C(void *self) {
    func_8017DFD0();
    func_8017DF60();
    func_8017F07C(0, 0, 0);
}

INCLUDE_RODATA("asm/memc/nonmatchings/memc", D_801F54BC);

INCLUDE_RODATA("asm/memc/nonmatchings/memc", D_801F54D0);

INCLUDE_RODATA("asm/memc/nonmatchings/memc", D_801F54D8);

typedef struct DRAWENV {
    u8 pad[0x5C];
} DRAWENV;

typedef struct DISPENV {
    u8 pad[0x14];
} DISPENV;

extern DRAWENV D_801B2E3C[2];
extern DISPENV D_801B2EF4[2];

#define LOAD_BUF ((SaveFile *)0x8006D1B0)
#define ICON_BUF ((u8 (*)[0x200])0x800695B0) /* icon blocks of both cards' files, 15 per card */

void func_80133658(void);
void func_8016BB58(void);
void func_8016BB9C(void);
void func_8013841C(void *, const char *, void **);
void func_8015C66C(DRAWENV *); /* PutDrawEnv */
void func_8015C838(DISPENV *); /* PutDispEnv */
void func_80139FC4(s32);
void func_8013B8AC(char *, const char *);
char *func_80154A9C(const char *, const char *); /* strstr */
char *strcpy(char *, const char *);
void func_8017E018(s32);
void func_8017E234(s32);
void func_8017E5EC(void);
void func_8017DE0C(void);
void func_8017EA0C(s32, DIRENTRY *, void *, s32, s32);
void func_8017EE5C(s32, const char *, DIRENTRY *, s32 *, s32, s32);
s32 func_8017F414(s32);
void func_8017EC34(s32, const char *, void *, s32, s32);
s32 func_8017F18C(s32, const char *, s32);
s32 func_8017F2F8(s32, const char *);
char *func_80154A8C(char *, const char *); /* strcpy */
s32 func_801F8874(void *self, u8 *name, s32 pad);
void func_801F8BF8(void *self, Game *game, SaveFile *save, char *buf, const char *name);
void func_80167208(s32, s32);
void func_80167228(s32, s32, s32, const char *);
s32 func_801F8708(void *self, s32 pad, s32 *sel);
void func_801F8F18(void *self, Game *game, SaveFile *save);
void func_801F9250(void *self, Slot *slots, DIRENTRY *dir, s32 n);
void func_801F9364(void *self, SaveFile *save, Slot *s);
void func_801F9438(void *self, SaveFile *save, Slot *s);
void func_801F94E4(Cards *cards);
void func_801F96E8(void *self, s32 db, u8 *show);
bool func_801F976C(Cards *cards, s32 card, s32 i);
void func_801F9810(void *self);
bool func_801F991C(void *self, SaveFile *save);
s32 func_801F9E8C(Cards *cards, s32 *card, s32 i);
s32 func_801F9FC8(Cards *cards, s32 *card, s32 i);
s32 func_801FA108(Cards *cards, s32 *card, s32 i);
s32 func_801FA244(Cards *cards, s32 *card, s32 i);
bool func_801FA38C(Cards *cards, s32 card, s32 i);
void func_801FA3C4(Cards *cards, s32 card, s32 i, s32 mark);

/* whether a card file is one of this game's saves */
#define IS_GAME_FILE(f) ((f) != 0 && func_80154A9C((f)->name, "BASLUS-00643") != 0)

/* how many cards have their directory read */
static inline s32 CardsOpen(s32 *open) {
    s32 n = 0;

    if (open[0]) {
        n++;
    }
    if (open[1]) {
        n++;
    }
    return n;
}

/* NON_MATCHING: register allocation differs in several states (the flags and constants kept
 * in s0, the name copy in state 18); the logic is complete */
#ifdef NON_MATCHING
/* the save screen */
s32 func_801F5864(Cards *cards, Game *game, s32 buttons) {
    s32 open[2];          /* the card's directory has been read */
    s32 blank[2];         /* the card's picture is hidden */
    s32 fresh[2];         /* the card's directory must be read again */
    DIRENTRY dir[2][15];
    s32 count[2];         /* files in the directory */
    s32 next[2];          /* next file to read the icon of */
    s32 used[2];          /* slots filled with icons */
    char msg[40];
    char text[40];
    char name[8];         /* the save's name */
    char file[32];        /* the save's file name */
    u8 show[6];
    s32 busy[2];          /* the card still has icons to read */
    s32 card;
    s32 ev;
    s32 err;
    s32 sel;
    s32 state;
    s32 done;
    s32 db;
    s32 pad;
    s32 port;
    s32 slot;
    u8 reading;
    s32 result;
    s32 label;
    s32 first;
    s32 prompt;
    s32 timer;

    func_8017DF80();
    state = 0;
    done = 0;
    db = 0;
    port = 0x10;
    slot = 0;
    reading = 0;
    result = 0;
    label = 0x17;
    first = 1;
    prompt = 0;
    ev = 0;
    err = 0;
    card = 0;
    pad = buttons;
    func_801F9810(cards);
    func_80133658();
    func_8016BB58();
    func_8013841C((void *)0x800201D0, "SHELL\\MEMCARD.TMS", D_801FA4D8);
    memset(dir, 0, sizeof(dir));
    func_801F94E4(cards);
    timer = 0;
    open[0] = 0;
    open[1] = 0;
    fresh[0] = 0;
    fresh[1] = 0;
    count[0] = 0;
    count[1] = 0;
    next[0] = 0;
    next[1] = 0;
    used[0] = 0;
    used[1] = 0;
    msg[0] = 0;
    text[0] = 0;
    blank[0] = 1;
    blank[1] = 1;
    func_80138370(0, D_801FA4D8[6], 0, 0);
    func_80138370(1, D_801FA4D8[6], 0, 0);
    while (!done) {
        s32 c, i, k, ok, load;

        func_8015C008(0);
        if (timer != 0) {
            timer--;
        }
        show[0] = 0;
        show[1] = 0;
        show[2] = 0;
        show[3] = 0;
        show[4] = 0;
        show[5] = 0;
        func_8016BB9C();
        func_8015C66C(&D_801B2E3C[db]);
        db ^= 1;
        func_8015C838(&D_801B2EF4[db]);
        func_80138370(db, D_801FA4D8[6], 0, 0);
        func_80138370(db, D_801FA4D8[15], 0x70, 0x10);
        if (!open[0]) {
            func_80138370(db, D_801FA4D8[16], 0x25, 0x20);
        }
        if (!blank[0]) {
            func_80138370(db, D_801FA4D8[31], 0x25, 0x20);
        }
        if (!open[1]) {
            func_80138370(db, D_801FA4D8[17], 0xB6, 0x1F);
        }
        if (!blank[1]) {
            func_80138370(db, D_801FA4D8[32], 0xB6, 0x1F);
        }
        func_80139FC4(db);
        busy[0] = 0;
        busy[1] = 0;
        if (open[0] && next[0] < count[0]) {
            busy[0] = 1;
        }
        if (open[1] && next[1] < count[1]) {
            busy[1] = 1;
        }
        if (!open[0] && !busy[0] && !open[1] && !busy[1] && !first) {
            label = 0x16;
            if (timer == 0) {
                msg[0] = 0;
            }
        }
        if (state == 0 && timer == 0) {
            if (func_8016B6DC(0x10, pad)) {
                func_8013AF34(0x2D);
                break;
            }
            func_801FA3C4(cards, card, slot, 0);
            if (open[card] && !busy[card]) {
                if (func_8016B6DC(0x2000, pad)) {
                    slot = func_801FA244(cards, &card, slot);
                } else if (func_8016B6DC(0x8000, pad)) {
                    slot = func_801F9FC8(cards, &card, slot);
                } else if (func_8016B6DC(0x1000, pad)) {
                    slot = func_801F9E8C(cards, &card, slot);
                } else if (func_8016B6DC(0x4000, pad)) {
                    slot = func_801FA108(cards, &card, slot);
                }
                if (slot >= 15) {
                    slot = 0;
                }
                if (slot < 0) {
                    slot = 14;
                }
                if (!open[card] || busy[card]) {
                    card ^= 1;
                }
                func_801FA3C4(cards, card, slot, 1);
                if (cards->slot[card][slot].save != 0) {
                    func_8013B8AC(msg, cards->slot[card][slot].save->hdr.title);
                } else if (!fresh[card]) {
                    if (state == 0) {
                        strcpy(msg, "Empty");
                    }
                }
                if (state == 0) {
                    ok = 0;
                    if (func_8016B6DC(0x40, pad) && open[card]) {
                        ok = cards->slot[card][slot].file == 0 || IS_GAME_FILE(cards->slot[card][slot].file);
                    }
                    if (ok) {
                        func_8013AF34(0x2D);
                        strcpy(name, "    ");
                        state = 10;
                    } else {
                        load = 0;
                        if (func_8016B6DC(0x20, pad) && count[card]) {
                            load = cards->slot[card][slot].save != 0;
                        }
                        if (load) {
                            func_8013AF34(0x2D);
                            state = 20;
                        }
                    }
                }
            } else if (state == 0 && !busy[card] && !fresh[card]) {
                card ^= 1;
            }
            if ((open[0] && !busy[0]) || (open[1] && !busy[1])) {
                if (cards->slot[card][slot].file == 0 || IS_GAME_FILE(cards->slot[card][slot].file)) {
                    show[4] = 1;
                }
                if (cards->slot[card][slot].save != 0) {
                    show[0] = 1;
                }
                if (state == 0) {
                    label = 10;
                }
            }
            show[2] = 1;
        } else {
            show[5] = 1;
            if (prompt) {
                label = -2;
            }
        }
        if (prompt) {
            show[4] = 0;
            show[5] = 0;
        }
        if ((busy[0] || busy[1]) && state == 0) {
            label = 0x17;
        }
        switch (func_8017F07C(1, &ev, &err)) {
        case 0:
            break;
        case -1: {
                s32 c;

                c = port >> 4;
                if (open[c] && !reading && next[c] < count[c] && cards->slot[c][next[c]].file != 0 && !prompt &&
                    !(state >= 20 && state < 30) && !(state >= 10 && state < 20) && timer == 0) {
                    func_8017EA0C(port, &dir[c][next[c]], ICON_BUF[c * 15 + next[c]], 0, 0x200);
                    reading = 1;
                    break;
                }
                switch (state) {
                default:
                    if (timer == 0) {
                        port ^= 0x10;
                        func_8017E018(port);
                    }
                    break;
                case 10:
                    if (cards->slot[card][slot].save == 0) {
                        label = -2;
                        show[1] = 1;
                        func_80138370(db, D_801FA4D8[14], 0x8B, 0x24);
                        k = func_801F8874(cards, (u8 *)name, pad);
                        if (k == 0) {
                            const char *players;

                            if (game->unk7D8 == 3) {
                                players = "2P";
                            } else {
                                players = "1P";
                            }
                            sprintf(msg, "RT %s %s %s", players, func_801F9894(cards), name);
                            break;
                        }
                        if (k == 2) {
                            state = 0;
                            break;
                        }
                        sprintf(file, "%s%s", "BASLUS-00643", name);
                    } else {
                        func_80154A8C(file, cards->slot[card][slot].file->name);
                    }
                    state = 11;
                    port = card << 4;
                    break;
                case 11:
                case 13:
                case 15:
                case 17:
                case 21:
                case 31:
                case 33:
                    func_8017E018(port);
                    state++;
                    break;
                case 12:
                    k = func_8017F18C(port, file, 1);
                    if (k != 0) {
                        if (k != 6) {
                            state = 0;
                            timer = 60;
                            prompt = 0;
                        } else {
                            label = 0xD;
                            state++;
                        }
                    } else {
                        state += 3;
                    }
                    break;
                case 14:
                    if (!func_801F8708(cards, pad, &sel)) {
                        if (sel == 0) {
                            label = 0xD;
                        }
                        if (sel == 1) {
                            label = 0xC;
                        }
                    } else if (sel == 1) {
                        state++;
                        label = 0xC;
                        name[0] = file[12]; /* the name follows the game code in the file name */
                        name[1] = file[13];
                        name[2] = file[14];
                        name[3] = file[15];
                        name[4] = 0;
                    } else {
                        label = 0xD;
                        state = 0;
                    }
                    break;
                case 16:
                    prompt = 1;
                    strcpy(msg, "Saving. Do not remove memory card.");
                    memset(LOAD_BUF, 0, 0x33C);
                    func_8017EC34(port, file, LOAD_BUF, 0, 0x380);
                    break;
                case 18: {
                    const char *players;

                    func_801F8BF8(cards, game, LOAD_BUF, msg, name);
                    func_8017EC34(port, file, LOAD_BUF, 0, 0x380);
                    if (game->unk7D8 == 3) {
                        players = "2P";
                    } else {
                        players = "1P";
                    }
                    sprintf(msg, "RT %s %s %s", players, func_801F9894(cards), name);
                    timer = 60;
                    break;
                }
                case 19:
                    sprintf(msg, "Save completed successfully.");
                    if (timer == 0) {
                        func_8013AF34(0x2D);
                        result = 1;
                        done = 1;
                    }
                    break;
                case 20:
                    sprintf(file, "%s", cards->slot[card][slot].file->name);
                    state = 21;
                    port = card << 4;
                    break;
                case 22:
                    label = 9;
                    if (!func_801F8708(cards, pad, &sel)) {
                        if (sel == 1) {
                            label = 8;
                        }
                    } else if (sel == 1) {
                        label = 8;
                        state++;
                    } else {
                        state = 0;
                    }
                    break;
                case 23:
                    sprintf(msg, "Deleting... Do not remove card");
                    timer = 15;
                    func_8017E018(port);
                    state++;
                    break;
                case 24:
                    if (func_8017F2F8(card << 4, file)) {
                        strcpy(msg, "Delete failed.");
                        timer = 60;
                        func_8013AF34(0x30);
                    }
                    reading = 0;
                    fresh[card] = 1;
                    state = 0;
                    next[card] = 0;
                    count[card] = 0;
                    used[card] = 0;
                    func_801F9518(cards, card);
                    break;
                case 30:
                    state = 31;
                    break;
                case 32: {
                        s32 c;

                        first = 0;
                        c = port >> 4;
                        if (!prompt) {
                            blank[c] = 0;
                            func_8013AF34(0x30);
                        }
                        prompt = 1;
                        sprintf(msg, "Card %d is unformatted", c + 1);
                        label = 0x19;
                        if (c) {
                            label = 0x1B;
                        }
                        show[5] = 1;
                        if (!func_801F8708(cards, pad, &sel)) {
                            if (c) {
                                if (sel == 0) {
                                    label = 0x1B;
                                }
                                if (sel == 1) {
                                    label = 0x1A;
                                }
                            } else {
                                if (sel == 0) {
                                    label = 0x19;
                                }
                                if (sel == 1) {
                                    label = 0x18;
                                }
                            }
                        } else if (sel == 1) {
                            label = 0x18;
                            if (c) {
                                label = 0x1A;
                            }
                            state++;
                        } else {
                            label = 0x19;
                            if (c) {
                                label = 0x1B;
                            }
                            state = 0;
                            prompt = 0;
                        }
                        break;
                }
                case 34:
                    sprintf(msg, "Formatting card %d...", (port >> 4) + 1);
                    state++;
                    break;
                case 35: {
                        s32 c;

                        c = port >> 4;
                        if (func_8017F414(port)) {
                            sprintf(msg, "Error formatting card %d", c + 1);
                            func_8013AF34(0x30);
                            timer = 60;
                        }
                        reading = 0;
                        open[c] = 0;
                        fresh[c] = 1;
                        state = 0;
                        next[c] = 0;
                        count[c] = 0;
                        used[c] = 0;
                        func_801F9518(cards, c);
                        prompt = 0;
                        break;
                }
                }
                break;
        }
        case 1:
            switch (ev) {
            case 1:
                switch (err) {
                case 0: {
                        s32 c;

                        c = port >> 4;
                        if (!open[c] || fresh[c]) {
                            func_8017E234(port);
                        }
                        break;
                }
                case 3:
                    state = 0;
                    func_8017E234(port);
                    break;
                default: {
                        s32 c;

                        c = port >> 4;
                        if (open[c]) {
                            func_8013AF34(0x2D);
                        }
                        if (card == c && open[c]) {
                            card = c ^ 1;
                            slot = slot / 3 * 3;
                            if (card == 0) {
                                slot += 2;
                            }
                        }
                        reading = 0;
                        first = 0;
                        open[c] = 0;
                        blank[c] = 1;
                        count[c] = 0;
                        next[c] = 0;
                        used[c] = 0;
                        break;
                }
                }
                break;
            case 2:
                switch (err) {
                case 0:
                case 3: {
                        s32 c;

                        c = port >> 4;
                        if (fresh[c] || !open[c]) {
                            func_8013AF34(0x2C);
                            func_8017EE5C(port, "*", dir[c], &count[c], 0, 15);
                            func_801F9250(cards, cards->slot[c], dir[c], count[c]);
                            open[c] = 1;
                            blank[c] = 1;
                            fresh[c] = 0;
                        }
                        break;
                }
                case 4:
                    if (blank[port >> 4] && !(state >= 30 && state < 40)) {
                        state = 30;
                    }
                    break;
                default: {
                        s32 c;

                        c = port >> 4;
                        if (open[c]) {
                            func_8013AF34(0x2D);
                        }
                        reading = 0;
                        open[c] = 0;
                        blank[c] = 1;
                        count[c] = 0;
                        next[c] = 0;
                        used[c] = 0;
                        break;
                }
                }
                break;
            case 4:
                first = 0;
                if (err) {
                    func_8013AF34(0x30);
                    if (err == 1) {
                        sprintf(msg, "Save failed.  Card removed.");
                        state = 0;
                    } else if (err == 3) {
                        sprintf(msg, "Save failed.  New card.");
                        state = 0;
                    } else {
                        sprintf(msg, "Save failed.  Invalid file.");
                        func_8017F2F8(card << 4, file);
                        state = 0;
                    }
                    reading = 0;
                    prompt = 0;
                    timer = 60;
                } else {
                    state++;
                }
                break;
            case 3:
                first = 0;
                switch (err) {
                case 0:
                    if (reading) {
                        s32 c = port >> 4;
                        u8 *buf = ICON_BUF[c * 15 + next[c]];
                        s32 k;

                        for (k = 0; k < dir[c][next[c]].size / 8192; k++) {
                            func_801F9364(cards, (SaveFile *)buf, &cards->slot[c][used[c]]);
                            cards->slot[c][used[c]].save = (SaveFile *)buf;
                            used[c]++;
                        }
                        reading = 0;
                        next[c]++;
                    } else {
                        state = 0;
                    }
                    break;
                case 1:
                case 2: {
                        s32 c;

                        reading = 0;
                        c = port >> 4;
                        open[c] = 0;
                        fresh[c] = 1;
                        blank[c] = 1;
                        count[c] = 0;
                        next[c] = 0;
                        state = 0;
                        used[c] = 0;
                        break;
                }
                case 3:
                    state = 0;
                    func_8017E234(port);
                    reading = 0;
                    break;
                default:
                    sprintf(msg, "Read failed.");
                    func_8013AF34(0x30);
                    state = 0;
                    timer = 60;
                    reading = 0;
                    break;
                }
                break;
            }
            break;
        }
        if (CardsOpen(open) == 0) {
            card = 0;
            slot = 0;
        }
        for (c = 0; c < 2; c++) {
            if (open[c]) {
                for (i = 0; i < 15; i++) {
                    s32 x, y, t;

                    if (func_801FA38C(cards, c, i) && !busy[c] && !fresh[c]) {
                        t = i % 3 * 28;
                        if (c) {
                            x = t + 0xBD;
                        } else {
                            x = t + 0x32;
                        }
                        y = i / 3 * 27 + 0x30;
                        if (func_801F976C(cards, c, i) && c == card && i == slot) {
                            func_80138370(db, D_801FA4D8[28], x, y);
                        } else {
                            func_80138370(db, D_801FA4D8[2], x, y);
                        }
                    }
                    if (cards->slot[c][i].save != 0) {
                        func_801F9438(cards, cards->slot[c][i].save, &cards->slot[c][i]);
                    }
                }
            }
        }
        func_80167208(1, 2);
        func_80167228(1, 0x31, 0xC8, msg);
        if (label > -1) {
            func_80138370(db, D_801FA4D8[label], 0x8B, 0x24);
        }
        func_801F96E8(cards, db, show);
        func_8017DE0C();
    }
    func_8017F07C(0, 0, 0);
    func_8017E5EC();
    func_8017DFD0();
    return result;
}
#else
INCLUDE_ASM("asm/memc/nonmatchings/memc", func_801F5864);
#endif

INCLUDE_RODATA("asm/memc/nonmatchings/memc", D_801F54F0);

INCLUDE_RODATA("asm/memc/nonmatchings/memc", D_801F54F4);

INCLUDE_RODATA("asm/memc/nonmatchings/memc", D_801F54F8);

INCLUDE_RODATA("asm/memc/nonmatchings/memc", D_801F5504);

INCLUDE_RODATA("asm/memc/nonmatchings/memc", D_801F550C);

INCLUDE_RODATA("asm/memc/nonmatchings/memc", D_801F5530);

INCLUDE_RODATA("asm/memc/nonmatchings/memc", D_801F5550);

INCLUDE_RODATA("asm/memc/nonmatchings/memc", D_801F5554);

INCLUDE_RODATA("asm/memc/nonmatchings/memc", D_801F5574);

INCLUDE_RODATA("asm/memc/nonmatchings/memc", D_801F5584);

INCLUDE_RODATA("asm/memc/nonmatchings/memc", D_801F559C);

INCLUDE_RODATA("asm/memc/nonmatchings/memc", D_801F55B4);

INCLUDE_RODATA("asm/memc/nonmatchings/memc", D_801F55D0);

INCLUDE_RODATA("asm/memc/nonmatchings/memc", D_801F55D4);

INCLUDE_RODATA("asm/memc/nonmatchings/memc", D_801F55F0);

INCLUDE_RODATA("asm/memc/nonmatchings/memc", D_801F5608);

INCLUDE_RODATA("asm/memc/nonmatchings/memc", D_801F5624);

INCLUDE_RODATA("asm/memc/nonmatchings/memc", jtbl_801F5634);

/* NON_MATCHING: one load (cards, for func_801F9518 after formatting) is scheduled two slots
 * earlier than in the original; everything else matches */
#ifdef NON_MATCHING
/* the load screen */
s32 func_801F725C(Cards *cards, Game *game, s32 buttons) {
    s32 open[2];          /* the card's directory has been read */
    s32 blank[2];         /* the card's picture is hidden */
    DIRENTRY dir[2][15];
    s32 count[2];         /* files in the directory */
    s32 next[2];          /* next file to read the icon of */
    s32 used[2];          /* slots filled with icons */
    char msg[40];
    u8 show[6];
    s32 busy[2];          /* the card still has icons to read */
    s32 card;
    s32 ev;
    s32 err;
    s32 sel;
    s32 done;
    s32 db;
    s32 pad;
    s32 state;
    s32 port;
    s32 slot;
    u8 reading;
    s32 result;
    s32 loading;
    s32 label;
    s32 prompt;
    s32 first;
    s32 timer;

    func_8017DF80();
    done = 0;
    db = 0;
    state = 0;
    port = 0x10;
    slot = 0;
    reading = 0;
    result = 0;
    loading = 0;
    label = 0x17;
    prompt = 0;
    first = 1;
    ev = 0;
    err = 0;
    card = 0;
    pad = buttons;
    func_801F9810(cards);
    func_80133658();
    func_8016BB58();
    func_8013841C((void *)0x800201D0, "SHELL\\MEMCARD.TMS", D_801FA4D8);
    memset(dir, 0, sizeof(dir));
    func_801F94E4(cards);
    timer = 0;
    open[0] = 0;
    open[1] = 0;
    count[0] = 0;
    count[1] = 0;
    next[0] = 0;
    next[1] = 0;
    used[0] = 0;
    used[1] = 0;
    msg[0] = 0;
    blank[0] = 1;
    blank[1] = 1;
    func_80138370(0, D_801FA4D8[6], 0, 0);
    func_80138370(1, D_801FA4D8[6], 0, 0);
    while (!done) {
        s32 c, i, n, k, ok, load;

        func_8015C008(0);
        if (timer != 0) {
            timer--;
        }
        show[0] = 0;
        show[1] = 0;
        show[2] = 0;
        show[3] = 0;
        show[4] = 0;
        show[5] = 0;
        func_8016BB9C();
        func_8015C66C(&D_801B2E3C[db]);
        db ^= 1;
        func_8015C838(&D_801B2EF4[db]);
        func_80138370(db, D_801FA4D8[6], 0, 0);
        if (!open[0]) {
            func_80138370(db, D_801FA4D8[16], 0x25, 0x20);
        }
        if (!blank[0]) {
            func_80138370(db, D_801FA4D8[31], 0x25, 0x20);
        }
        if (!open[1]) {
            func_80138370(db, D_801FA4D8[17], 0xB6, 0x1F);
        }
        if (!blank[1]) {
            func_80138370(db, D_801FA4D8[32], 0xB6, 0x1F);
        }
        func_80139FC4(db);
        busy[0] = 0;
        busy[1] = 0;
        if (open[0] && next[0] < count[0]) {
            busy[0] = 1;
        }
        if (open[1] && next[1] < count[1]) {
            busy[1] = 1;
        }
        if (!open[0] && !busy[0] && !open[1] && !busy[1] && !first) {
            label = 0x16;
            if (timer == 0) {
                msg[0] = 0;
            }
        }
        if (!prompt && !loading && timer == 0) {
            if (func_8016B6DC(0x10, pad)) {
                func_8013AF34(0x2D);
                break;
            }
            func_801FA3C4(cards, card, slot, 0);
            if (open[card] && !busy[card]) {
                if (state == 0) {
                    if (func_8016B6DC(0x2000, pad)) {
                        slot = func_801FA244(cards, &card, slot);
                    } else if (func_8016B6DC(0x8000, pad)) {
                        slot = func_801F9FC8(cards, &card, slot);
                    } else if (func_8016B6DC(0x1000, pad)) {
                        slot = func_801F9E8C(cards, &card, slot);
                    } else if (func_8016B6DC(0x4000, pad)) {
                        slot = func_801FA108(cards, &card, slot);
                    }
                }
                if (!open[card] || busy[card]) {
                    card ^= 1;
                }
                if (slot >= 15) {
                    slot = 0;
                }
                if (slot < 0) {
                    slot = 14;
                }
                func_801FA3C4(cards, card, slot, 1);
                if (cards->slot[card][slot].save != 0) {
                    func_8013B8AC(msg, cards->slot[card][slot].save->hdr.title);
                } else if (state == 0) {
                    strcpy(msg, "Empty");
                }
                if (state == 0) {
                    load = 0;
                    if (func_8016B6DC(0x40, pad) && count[card]) {
                        if (cards->slot[card][slot].file != 0) {
                            load = func_80154A9C(cards->slot[card][slot].file->name, "BASLUS-00643") != 0;
                        }
                    }
                    if (load) {
                        func_8013AF34(0x2D);
                        state = 10;
                        result = 0;
                    }
                }
            } else {
                card ^= 1;
            }
            if ((open[0] && !busy[0]) || (open[1] && !busy[1])) {
                ok = 0;
                if (cards->slot[card][slot].file != 0) {
                    ok = func_80154A9C(cards->slot[card][slot].file->name, "BASLUS-00643") != 0;
                }
                if (ok) {
                    show[5] = 1;
                }
                if (state == 0) {
                    label = 10;
                }
            }
            show[2] = 1;
        }
        if (busy[0] || busy[1]) {
            label = 0x17;
        }
        switch (func_8017F07C(1, &ev, &err)) {
        case 0:
            break;
        case -1: {
                s32 c;

                c = port >> 4;
                if (open[c] && !reading && next[c] < count[c] && cards->slot[c][next[c]].file != 0 && !loading &&
                    !(state >= 10 && state < 20) && timer == 0) {
                    func_8017EA0C(port, &dir[c][next[c]], ICON_BUF[c * 15 + next[c]], 0, 0x200);
                    reading = 1;
                    break;
                }
                switch (state) {
                default:
                    if (timer == 0) {
                        port ^= 0x10;
                        func_8017E018(port);
                    }
                    break;
                case 10:
                    loading = 1;
                    strcpy(msg, "Loading... Do not remove card.");
                    state = 11;
                    port = card << 4;
                    func_8017E018(port);
                    LOAD_BUF->size = 0;
                    break;
                case 11:
                    if (cards->slot[card][slot].file != 0) {
                        func_8017EA0C(port, cards->slot[card][slot].file, LOAD_BUF, 0,
                                      cards->slot[card][slot].file->size);
                    } else {
                        loading = 0;
                        state = 0;
                    }
                    break;
                case 30:
                    state = 31;
                    break;
                case 31:
                case 33:
                    func_8017E018(port);
                    state++;
                    break;
                case 32: {
                        s32 c;

                        first = 0;
                        c = port >> 4;
                        if (!prompt) {
                            func_8013AF34(0x30);
                            blank[c] = 0;
                        }
                        sprintf(msg, "Card %d is unformatted", c + 1);
                        label = 0x19;
                        if (c) {
                            label = 0x1B;
                        }
                        prompt = 1;
                        show[5] = 1;
                        if (!func_801F8708(cards, pad, &sel)) {
                            if (c) {
                                if (sel == 0) {
                                    label = 0x1B;
                                }
                                if (sel == 1) {
                                    label = 0x1A;
                                }
                            } else {
                                if (sel == 0) {
                                    label = 0x19;
                                }
                                if (sel == 1) {
                                    label = 0x18;
                                }
                            }
                        } else {
                            if (sel == 1) {
                                label = 0x18;
                                if (c) {
                                    label = 0x1A;
                                }
                                state++;
                            } else {
                                label = 0x19;
                                if (c) {
                                    label = 0x1B;
                                }
                                state = 0;
                            }
                            prompt = 0;
                        }
                        break;
                }
                case 34:
                    sprintf(msg, "Formatting card %d...", (port >> 4) + 1);
                    state++;
                    break;
                case 35: {
                        s32 c;

                        c = port >> 4;
                        if (func_8017F414(port)) {
                            sprintf(msg, "Error formatting card %d", c + 1);
                            func_8013AF34(0x30);
                            timer = 60;
                        }
                        state = 0;
                        reading = 0;
                        open[c] = 0;
                        next[c] = 0;
                        count[c] = 0;
                        used[c] = 0;
                        func_801F9518(cards, c);
                        break;
                }
                }
                break;
        }
        case 1:
            switch (ev) {
            case 1:
                switch (err) {
                case 0:
                    if (!open[port >> 4]) {
                        func_8017E234(port);
                    }
                    break;
                case 3:
                    func_8017E234(port);
                    state = 0;
                    break;
                default: {
                        s32 c;

                        c = port >> 4;
                        if (open[c]) {
                            func_8013AF34(0x2D);
                        }
                        if (card == c && open[c]) {
                            card = c ^ 1;
                            slot = slot / 3 * 3;
                            if (card == 0) {
                                slot += 2;
                            }
                        }
                        reading = 0;
                        loading = 0;
                        first = 0;
                        open[c] = 0;
                        blank[c] = 1;
                        count[c] = 0;
                        next[c] = 0;
                        used[c] = 0;
                        break;
                }
                }
                break;
            case 2:
                switch (err) {
                case 0:
                case 3: {
                        s32 c;

                        c = port >> 4;
                        if (!open[c]) {
                            func_8013AF34(0x2C);
                            func_8017EE5C(port, "*", dir[c], &count[c], 0, 15);
                            func_801F9250(cards, cards->slot[c], dir[c], count[c]);
                            open[c] = 1;
                            blank[c] = 1;
                        }
                        break;
                }
                case 4:
                    if (blank[port >> 4] && !(state >= 30 && state < 40)) {
                        state = 30;
                    }
                    break;
                default: {
                        s32 c;

                        c = port >> 4;
                        if (open[c]) {
                            func_8013AF34(0x2D);
                        }
                        reading = 0;
                        loading = 0;
                        open[c] = 0;
                        blank[c] = 1;
                        count[c] = 0;
                        next[c] = 0;
                        used[c] = 0;
                        break;
                }
                }
                break;
            case 3:
                first = 0;
                switch (err) {
                case 0:
                    if (reading) {
                        s32 c = port >> 4;
                        u8 *buf = ICON_BUF[c * 15 + next[c]];
                        s32 k;

                        for (k = 0; k < dir[c][next[c]].size / 8192; k++) {
                            func_801F9364(cards, (SaveFile *)buf, &cards->slot[c][used[c]]);
                            cards->slot[c][used[c]].save = (SaveFile *)buf;
                            used[c]++;
                        }
                        reading = 0;
                        next[c]++;
                    } else {
                        if (func_801F991C(cards, LOAD_BUF)) {
                            func_801F8F18(cards, game, LOAD_BUF);
                            result = 1;
                            done = 1;
                            show[1] = 0;
                        } else {
                            sprintf(msg, "Load failed.  Not a RT file.");
                            func_8013AF34(0x30);
                            timer = 60;
                        }
                        loading = 0;
                        state = 0;
                    }
                    break;
                case 3:
                    func_8017E234(port);
                    reading = 0;
                    loading = 0;
                    state = 0;
                    break;
                case 1:
                case 2: {
                        s32 c;

                        c = port >> 4;
                        if (state >= 10 && state < 20) {
                            if (err == 1) {
                                sprintf(msg, "Load failed.  Card %d removed.", c + 1);
                            } else {
                                sprintf(msg, "Load failed.  Card %d invalid.", c + 1);
                            }
                            timer = 60;
                        }
                        reading = 0;
                        loading = 0;
                        state = 0;
                        open[c] = 0;
                        blank[c] = 1;
                        count[c] = 0;
                        next[c] = 0;
                        used[c] = 0;
                        break;
                }
                default:
                    if (state >= 10 && state < 20) {
                        sprintf(msg, "Load failed.");
                    } else {
                        sprintf(msg, "Read failed.");
                    }
                    func_8013AF34(0x30);
                    timer = 60;
                    loading = 0;
                    state = 0;
                    reading = 0;
                    break;
                }
                break;
            }
            break;
        }
        n = 0;
        if (open[0]) {
            n++;
        }
        if (open[1]) {
            n++;
        }
        if (n == 0) {
            card = 0;
            slot = 0;
        }
        for (c = 0; c < 2; c++) {
            if (open[c]) {
                for (i = 0; i < 15; i++) {
                    s32 x, y, t;

                    if (func_801FA38C(cards, c, i) && !busy[c]) {
                        t = i % 3 * 28;
                        if (c) {
                            x = t + 0xBD;
                        } else {
                            x = t + 0x32;
                        }
                        y = i / 3 * 27 + 0x30;
                        if (func_801F976C(cards, c, i) && c == card && i == slot) {
                            func_80138370(db, D_801FA4D8[29], x, y);
                        } else {
                            func_80138370(db, D_801FA4D8[30], x, y);
                        }
                    }
                    if (cards->slot[c][i].save != 0) {
                        func_801F9438(cards, cards->slot[c][i].save, &cards->slot[c][i]);
                    }
                }
            }
        }
        func_80167208(1, 2);
        func_80167228(1, 0x31, 0xC8, msg);
        if (label > -1) {
            func_80138370(db, D_801FA4D8[label], 0x8B, 0x24);
        }
        func_801F96E8(cards, db, show);
        func_8017DE0C();
    }
    func_8017F07C(0, 0, 0);
    func_8017E5EC();
    func_8017DFD0();
    return result;
}
#else
INCLUDE_ASM("asm/memc/nonmatchings/memc", func_801F725C);
#endif

s32 func_801F8708(void *self, s32 pad, s32 *sel) {
    bool moved;

    if (D_801FA474 == 0) {
        D_801FA474 = 1;
        *sel = 0;
    }
    if (func_8016B6DC(0x40, pad)) {
        func_8013AF34(0x2D);
        D_801FA474 = 0;
        return 1;
    }
    moved = func_8016B6DC(0x8000, pad) || func_8016B6DC(0x1000, pad) || func_8016B6DC(0x4000, pad) || func_8016B6DC(0x2000, pad);
    if (moved) {
        *sel ^= 1;
        func_8013AF34(0x2E);
    }
    return 0;
}

s32 func_801F87FC(void *self, s32 n, DIRENTRY *dir, const char *name) {
    s32 i;

    for (i = 0; i < n; i++) {
        if (func_80154A7C(&dir[i], name) == 0) {
            return 1;
        }
    }
    return 0;
}

/* edits the 4-letter name of a save: 1 when done, 2 when cancelled */
s32 func_801F8874(void *self, u8 *name, s32 pad) {
    u8 old;
    s32 i;

    if (D_801FA478 == 0) {
        D_801FA478 = 1;
        D_801FA47C = 0;
    }
    if (func_8016B6DC(0x40, pad)) {
        func_8013AF34(0x2D);
        D_801FA478 = 0;
        return 1;
    }
    if (func_8016B6DC(0x80, pad)) {
        func_8013AF34(0x2D);
        D_801FA478 = 0;
        return 2;
    }
    old = name[D_801FA47C];
    if (func_8016B6DC(0x8000, pad)) {
        func_8013AF34(0x2F);
        D_801FA480 = 0;
        D_801FA484 = 0x1F;
        D_801FA47C--;
    } else if (func_8016B6DC(0x2000, pad)) {
        func_8013AF34(0x2F);
        D_801FA480 = 0;
        D_801FA484 = 0x1F;
        D_801FA47C++;
    }
    if (D_801FA47C < 0) {
        D_801FA47C = 3;
    }
    if (D_801FA47C >= 4) {
        D_801FA47C = 0;
    }
    if (func_8016B6DC(0x1000, pad)) {
        func_8013AF34(0x2C);
        name[D_801FA47C]++;
    }
    if (func_8016B6DC(0x4000, pad)) {
        func_8013AF34(0x2C);
        name[D_801FA47C]--;
    }
    if (old != name[D_801FA47C]) {
        u8 *c = &name[D_801FA47C];

        if (*c > 'Z') {
            *c = '0';
        } else if (*c < ' ') {
            *c = '9';
        } else if (*c >= '!' && *c <= '/') {
            if (old == '0') {
                *c = 'Z';
            } else {
                *c = 'A';
            }
        } else if (*c >= ':' && *c <= '@') {
            *c = ' ';
        }
    }
    if (!(D_801FA484 & 0x1F)) {
        D_801FA480 ^= 1;
    }
    for (i = 0; i < 4; i++) {
        func_80167088(1, 0x15, 0x32, 0xF);
        if (i == D_801FA47C && D_801FA480 != 0) {
            TILE t;

            setTile(&t);
            setXY0(&t, i * 7 + 0x90, 0x4C);
            setWH(&t, 7, 0xB);
            setRGB0(&t, 0x15, 0x32, 0xF);
            func_80167088(1, 0x40, 0x80, 0x40);
            func_8015C5A0(&t);
            func_8015C008(0);
        }
        func_8016740C(1, i * 7 + 0x91, 0x4D, name[i]);
    }
    D_801FA484++;
    return 0;
}

/* 5864's literals, which the compiler shares with this function */
extern const char D_801F54F0[]; /* "2P" */
extern const char D_801F54F4[]; /* "1P" */
extern const char D_801F54F8[]; /* "RT %s %s %s" */

void func_801F8BF8(void *self, Game *game, SaveFile *save, char *buf, const char *name) {
    Player *pl;
    s32 i;
    s32 j;
    s32 k;

    memset(save, 0, sizeof(SaveFile));
    save->hdr.magic[0] = 'S';
    save->hdr.magic[1] = 'C';
    save->hdr.blocks = 1;
    func_801F9958(self, &save->hdr);
    if (name != 0) {
        const char *players;

        if (game->unk7D8 == 3) {
            players = D_801F54F0;
        } else {
            players = D_801F54F4;
        }
        sprintf(buf, D_801F54F8, players, func_801F9894(self), name);
    }
    func_8013B7F8(save->hdr.title, buf);
    D_801B3960.unk14 = D_801B38E4[0];
    D_801B3960.unk16 = D_801B38E4[1];
    save->mode = game->unk7D8;
    save->unk301 = GameUnk127E5(game);
    memcpy(&save->setup, &D_801B3960, sizeof(Setup));
    memcpy(&save->extra, &D_801B399C, sizeof(Extra));
    save->unk2F0 = func_80120170(game, 0);
    save->unk2F4 = func_80120170(game, 1);
    if (PlayerOf(game, 0) != 0) {
        save->score[0] = PlayerOf(game, 0)->score;
    }
    if (PlayerOf(game, 1) != 0) {
        save->score[1] = PlayerOf(game, 1)->score;
    }
    for (i = 0; i < 2; i++) {
        save->pads[i] = func_8016C0F0(i);
        if (save->pads[i] != 0) {
            for (j = 0; j < 9; j++) {
                save->buttons[i][j] = func_8016C0A4(i, j);
            }
        }
        for (k = 0; k < 9; k++) {
            save->ammo[i][k] = WeaponAmmo(&game->players[i].weapons, k);
            save->unk31F[i][k] = WeaponUnk4C(&game->players[i].weapons, k);
        }
    }
    save->size = sizeof(SaveFile);
}

void func_801F8F18(void *self, Game *game, SaveFile *save) {
    s32 i;
    s32 j;
    s32 k;
    s32 level;

    game->unk7D8 = save->mode;
    memcpy(&D_801B3960, &save->setup, sizeof(Setup));
    memcpy(&D_801B399C, &save->extra, sizeof(Extra));
    if (save->unk301) {
        game->unk127E5 = 1;
    } else {
        game->unk127E5 = 0;
    }
    level = save->setup.level;
    game->unk12688 = level;
    D_801B3960.unk8[0] = 0;
    func_80136840();
    D_801B393C[3] = 0;
    D_801B393C[2] = 0;
    D_801B393C[1] = 0;
    D_801B393C[0] = 0;
    D_801B38E4[0] = D_801B3960.unk14;
    D_801B38E4[1] = D_801B3960.unk16;
    if (D_801B38E4[0] == D_801B38E4[1]) {
        D_801B38F4[D_801B38E4[0]] = 1;
        D_801B393C[1] = 1;
    }
    func_80120064(game, 0, save->unk2F0);
    func_80120064(game, 1, save->unk2F4);
    if (PlayerOf(game, 0) != 0) {
        PlayerOf(game, 0)->score = save->score[0];
    }
    if (PlayerOf(game, 1) != 0) {
        PlayerOf(game, 1)->score = save->score[1];
    }
    for (i = 0; i < 2; i++) {
        if (save->pads[i] != 0) {
            func_8016C070(1, i);
            for (j = 0; j < 9; j++) {
                func_8016C0CC(i, j, save->buttons[i][j]);
            }
        } else {
            func_8016C070(0, i);
        }
        game->unk127AE[i] = 0;
        for (k = 0; k < 9; k++) {
            func_8012BD20(&game->players[i].weapons, k, save->ammo[i][k]);
            WeaponSetUnk4C(&game->players[i].weapons, k, save->unk31F[i][k]);
        }
    }
}

void func_801F9250(void *self, Slot *slots, DIRENTRY *dir, s32 n) {
    s32 i;
    s32 f;
    s32 k;
    s32 j;

    for (i = 0; i < 15; i++) {
        slots[i].file = 0;
        slots[i].save = 0;
        slots[i].marked = 0;
        slots[i].timer = rand() % 3;
    }
    for (f = 0, k = 0; f < n; f++) {
        s32 blocks = dir[f].size / 0x2000;

        for (j = 0; j < blocks; j++) {
            slots[k + j].file = &dir[f];
        }
        k += blocks;
    }
}

void func_801F9364(void *self, SaveFile *save, Slot *s) {
    s32 i;

    if (save != 0) {
        for (i = 0; i < (save->hdr.type & 0xF); i++) {
            RECT r;

            r.x = s->tx + i * 4;
            r.y = s->ty;
            r.w = 4;
            r.h = 16;
            func_8015C2B4(&r, save->hdr.icon[i]);
            func_8015C008(0);
        }
        func_8015A9D8(save->hdr.clut, s->cx, s->cy);
        func_8015C008(0);
        s->frame = 0;
    }
}

void func_801F9438(void *self, SaveFile *save, Slot *s) {
    u32 f;

    if (save != 0 && save->hdr.magic[0] == 'S') {
        f = s->frame;
        if (!(s->timer & 7)) {
            f = (f + 1) % (save->hdr.type & 0xF);
        }
        s->icon.u0 = f * 16;
        s->frame = f;
        func_8015C008(0);
        func_8015C5A0(&s->tpage);
        func_8015C008(0);
        func_8015C5A0(&s->icon);
    }
    s->timer++;
}

void func_801F94E4(Cards *cards) {
    func_801F9518(cards, 0);
    func_801F9518(cards, 1);
}

#ifdef NON_MATCHING
/* score 12: card and card << 6 get each other's saved registers */
void func_801F9518(Cards *cards, s32 card) {
    s32 i;

    for (i = 0; i < 15; i++) {
        Slot *s = &cards->slot[card][i];
        s32 r;
        u16 tp;

        s->file = 0;
        s->save = 0;
        s->marked = 0;
        r = rand();
        s->timer = r % 3;
        setSprt16(&s->icon);
        setRGB0(&s->icon, 0x80, 0x80, 0x80);
        setUV0(&s->icon, 0, i * 16);
        s->tx = card << 6;
        s->ty = i * 16 + 0x100;
        func_8015B7B4(&s->icon, 0);
        tp = func_8015B5AC(0, 0, s->tx, 0x100);
        setDrawTPage(&s->tpage, 0, 0, tp);
        s->cx = (card << 6) + 0x80;
        s->cy = i + 0x100;
        s->icon.clut = func_8015B5E8(s->cx, s->cy);
        s->x = i % 3 * 28 + (card != 0 ? 0xC0 : 0x35);
        s->y = i / 3 * 27 + 0x34;
        setXY0(&s->icon, s->x, s->y);
    }
}
#else
INCLUDE_ASM("asm/memc/nonmatchings/memc", func_801F9518);
#endif

void func_801F96E8(void *self, s32 db, u8 *show) {
    s32 i;

    for (i = 0; i < 6; i++) {
        if (show[i]) {
            func_80138370(db, *D_801FA488[i].image, D_801FA488[i].x, D_801FA488[i].y);
        }
    }
}

bool func_801F976C(Cards *cards, s32 card, s32 i) {
    s32 next;
    s32 prev;

    next = 0;
    if (i + 1 < 15) {
        next = i + 1;
    }
    prev = i - 1;
    if (prev < 0) {
        prev = 14;
    }
    return cards->slot[card][i].file == cards->slot[card][next].file || cards->slot[card][i].file == cards->slot[card][prev].file;
}

void func_801F9810(void *self) {
    D_801FA488[0].x = 0x2E;
    D_801FA488[0].y = 0xD6;
    D_801FA488[0].image = &D_801FA4D8[0];
    D_801FA488[1].x = 0x65;
    D_801FA488[1].y = 0xD6;
    D_801FA488[1].image = &D_801FA4D8[1];
    D_801FA488[2].x = 0x9B;
    D_801FA488[2].y = 0xD6;
    D_801FA488[2].image = &D_801FA4D8[18];
    D_801FA488[3].x = 0x9B;
    D_801FA488[3].y = 0xD6;
    D_801FA488[3].image = &D_801FA4D8[19];
    D_801FA488[4].x = 0xD3;
    D_801FA488[4].y = 0xD6;
    D_801FA488[4].image = &D_801FA4D8[20];
    D_801FA488[5].x = 0xD3;
    D_801FA488[5].y = 0xD6;
    D_801FA488[5].image = &D_801FA4D8[21];
}

const char *func_801F9894(void *self) {
    switch (D_801B3960.level) {
    case 5:
        if (D_801B3960.boss[0]) {
            return D_801FA438;
        }
        break;
    case 11:
        if (D_801B3960.boss[1]) {
            return D_801FA43C;
        }
        break;
    }
    return D_801FA440[D_801B3960.level];
}

bool func_801F991C(void *self, SaveFile *save) {
    bool ok = 0;

    if (save->size == 0x33C) {
        if (save->hdr.magic[0] == 'S') {
            ok = save->hdr.magic[1] == 'C';
        }
    }
    return ok;
}

#ifdef NON_MATCHING
/* score 53: same code, other temporaries (the block copies use t5-t8, not t4-t7) */
void func_801F9958(void *self, SaveHeader *save) {
    GsIMAGE im;
    s16 map[16];
    s32 i;
    s32 j;

    save->type = 0x13;
    func_8015C008(0);
    func_801593DC((u32 *)D_801FA4D8[3] + 1, &im);
    memcpy(save->clut, im.clut, sizeof(Clut));
    memcpy(save->icon[0], im.pixel, sizeof(Icon));
    func_8015C008(0);
    func_801593DC((u32 *)D_801FA4D8[4] + 1, &im);
    memcpy(save->icon[1], im.pixel, sizeof(Icon));
    for (i = 0; i < 16; i++) {
        s32 k;

        map[i] = -1;
        if (((u16 *)im.clut)[i] != save->clut[i]) {
            for (k = 0; k < 16; k++) {
                if (i != k && ((u16 *)im.clut)[i] == save->clut[k]) {
                    map[i] = k;
                }
            }
        }
    }
    for (i = 0; i < 16; i++) {
        for (j = 0; j < 16; j++) {
            s32 c = (save->icon[1][i * 8 + j / 2] >> ((j & 1) * 4)) & 0xF;

            if (map[c] != -1) {
                save->icon[1][i * 8 + j / 2] ^= c << ((j & 1) * 4);
                save->icon[1][i * 8 + j / 2] |= map[c] << ((j & 1) * 4);
            }
        }
    }
    func_8015C008(0);
    func_801593DC((u32 *)D_801FA4D8[5] + 1, &im);
    memcpy(save->icon[2], im.pixel, sizeof(Icon));
    for (i = 0; i < 16; i++) {
        s32 k;

        map[i] = -1;
        if (((u16 *)im.clut)[i] != save->clut[i]) {
            for (k = 0; k < 16; k++) {
                if (i != k && ((u16 *)im.clut)[i] == save->clut[k]) {
                    map[i] = k;
                }
            }
        }
    }
    for (i = 0; i < 16; i++) {
        for (j = 0; j < 16; j++) {
            s32 c = (save->icon[2][i * 8 + j / 2] >> ((j & 1) * 4)) & 0xF;

            if (map[c] != -1) {
                save->icon[2][i * 8 + j / 2] ^= c << ((j & 1) * 4);
                save->icon[2][i * 8 + j / 2] |= map[c] << ((j & 1) * 4);
            }
        }
    }
}
#else
INCLUDE_ASM("asm/memc/nonmatchings/memc", func_801F9958);
#endif

/* the slot above i, wrapping to the bottom row */
static inline s32 UpSlot(s32 i) {
    s32 up = i - 3;

    if (up < 0) {
        up = i % 3 + 12;
    }
    return up;
}

s32 func_801F9E8C(Cards *cards, s32 *card, s32 i) {
    s32 prev;

    if (cards->slot[*card][i].file == 0) {
        i = UpSlot(i);
    } else {
        do {
            prev = i;
            i = UpSlot(prev);
        } while (cards->slot[*card][prev].file == cards->slot[*card][i].file);
    }
    func_8013AF34(0x2E);
    return i;
}

/* the slot before i, wrapping to the last */
static inline s32 PrevSlot(s32 i) {
    s32 prev = i - 1;

    if (prev < 0) {
        prev = 14;
    }
    return prev;
}

s32 func_801F9FC8(Cards *cards, s32 *card, s32 i) {
    s32 row = i / 3;
    s32 prev;

    if (cards->slot[*card][i].file == 0) {
        i = PrevSlot(i);
    } else {
        do {
            prev = i;
            i = PrevSlot(prev);
        } while (cards->slot[*card][prev].file == cards->slot[*card][i].file);
    }
    if (i / 3 != row) {
        i = row * 3 + 2;
        *card ^= 1;
    }
    func_8013AF34(0x2E);
    return i;
}

/* the slot below i, wrapping to the top row */
static inline s32 DownSlot(s32 i) {
    s32 down = i + 3;

    if (down >= 16) {
        down = i % 3;
    }
    return down;
}

s32 func_801FA108(Cards *cards, s32 *card, s32 i) {
    s32 prev;

    if (cards->slot[*card][i].file == 0) {
        i = DownSlot(i);
    } else {
        do {
            prev = i;
            i = DownSlot(prev);
        } while (cards->slot[*card][prev].file == cards->slot[*card][i].file);
    }
    func_8013AF34(0x2E);
    return i;
}

/* the slot after i, wrapping to the first */
static inline s32 NextSlot(s32 i) {
    s32 next = 0;

    if (i + 1 < 16) {
        next = i + 1;
    }
    return next;
}

s32 func_801FA244(Cards *cards, s32 *card, s32 i) {
    s32 row = i / 3;
    s32 prev;

    if (cards->slot[*card][i].file == 0) {
        i = NextSlot(i);
    } else {
        do {
            prev = i;
            i = NextSlot(prev);
        } while (cards->slot[*card][prev].file == cards->slot[*card][i].file);
    }
    if (i / 3 != row) {
        i = row * 3;
        *card ^= 1;
    }
    func_8013AF34(0x2E);
    return i;
}

bool func_801FA38C(Cards *cards, s32 card, s32 i) {
    return cards->slot[card][i].marked == 1;
}

void func_801FA3C4(Cards *cards, s32 card, s32 i, s32 mark) {
    Slot *s = &cards->slot[card][i];
    s32 j;

    s->marked = mark;
    if (s->file != 0) {
        for (j = 14; j != -1; j--) {
            if (cards->slot[card][j].file == s->file) {
                cards->slot[card][j].marked = mark;
            }
        }
    }
}

}
