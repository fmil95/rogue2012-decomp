#include "game.h"

/* SOCAL.BIN: southern california level overlay (a blimp, a speedboat, a pier building,
 * three signs, two racers and the rising tide) */

extern "C" {

/* path-following state at the start of a driven object */
struct Driver {
    u8 pad0[0x38];
    Car *car;
    u8 pad3C[0x74 - 0x3C];
};

/* racer driving the beach circuit */
struct Racer : Driver, Listener {
    u8 pad78[0x2C0 - 0x78];
    s32 unk2C0;
    u8 pad2C4[0x318 - 0x2C4];
    s32 idx;
    s32 unk31C;
    s32 timer;
};

/* the blimp, flying between two waypoints */
struct Blimp : Listener {
    s8 state; /* shot down, falling */
    s8 hits;
    s8 wp;
    u8 pad7;
    Vec3 wps[2];
    Vec3 vel;
    SVECTOR spin;
    Car *car;
};

/* the speedboat, circling four waypoints and leaping at players */
struct Boat : Listener {
    s8 active;
    s8 state; /* blown up, sinking */
    s8 jump;
    u8 chase;
    u8 splash;
    u8 target; /* player being chased */
    s8 wp;
    u8 padB;
    Vec3 wps[4];
    Vec3 vel;
    SVECTOR rot;
    MATRIX mat;
    Car *car;
};

/* the pier building */
struct Pier : Listener {
    s8 hp;
    s8 state;
    s16 timer;
    Obj *obj;
};

/* a sign that falls off its pole when shot */
struct Sign : Listener {
    s8 hp;
    s8 state;
    s8 swing;
    u8 pad7;
    s16 type;
    s16 unkA;
    s16 timer;
    s16 yaw;
    Vec3 vel;
    Vec3 pos;
    Vec3 tip;
    SVECTOR rot;
    MATRIX mat;
    Obj *obj;
    Car *car;
};

/* a vertex colour, copied as a word */
typedef union Color {
    u32 word;
    CVECTOR c;
} Color;

/* the water mesh: its vertex colours mark which tide band they belong to */
struct Mesh {
    u8 pad0[2];
    u8 dirty;
    u8 pad3[0xC - 0x3];
    u8 *prims;
    u8 pad10[0x12 - 0x10];
    u8 count;
};

/* a map object the tide moves: its position follows the header */
typedef struct Prop {
    union {
        u32 word;
        struct {
            u16 kind : 4;
            u16 type : 12;
            u8 unk2;
            u8 level : 7;
            u8 unk3_7 : 1;
        } f;
    } hdr;
    Vec3 pos;
} Prop;

void func_8010FDC4(Player *, Vec3 *, s32);
Car *func_80114368(Obj *);
void func_80116204(Racer *, Car *, void *, s32, s32, s32);
void func_80119BF4(Racer *);
void func_8011B7D4(Vec3 *, s32, s32);
void func_8011BC6C(Vec3 *, Vec3 *, s32, s32, s32, s32);
void func_8012376C(Game *, Car *, s32);
Player *func_801244FC(Game *, s32);
s32 func_80124A94(Game *, s32, s32 *);
void func_80124CF4(Vec3 *, Vec3 *, s32, s32, s32);
void func_80124FC8(Vec3 *, Vec3 *, Vec3 *);
s32 func_80125094(Vec3 *, Vec3 *);
s32 func_801250C8(Vec3 *, Vec3 *);
void func_801250FC(Vec3 *, Vec3 *, Vec3 *);
void func_80125130(Vec3 *, Vec3 *);
void func_801253C8(Vec3 *, Vec3 *);
void func_80125420(Vec3 *, SVECTOR *);
void func_801254DC(Vec3 *, s32, s32, s32);
void func_80125504(SVECTOR *);
void func_80125518(SVECTOR *, s32, s32, s32);
s32 func_8012A0B8(s32, s32, Listener *, Vec3 *);
void func_8013BDCC(s32, s32, s32);
void func_8013CAE0(s32, s32, Vec3 *);
void func_8013CD5C(s32, s32, Vec3 *, s32);
void func_80148A00(Player *, s32);
void func_801544FC(void *, Vec3 *, void *);
void func_80159C1C(CVECTOR *, CVECTOR *, s32, s32, CVECTOR *);
void func_8015A05C(SVECTOR *, MATRIX *); /* RotMatrixYXZ */
void func_8016408C(s32 *);
void func_80164F34(Obj *, Vec3 *, SVECTOR *, s32, s32);
void func_8016D6BC(Obj *, s32);
void func_8016F740(MATRIX *, Vec3 *, Vec3 *);
s32 func_80176C1C(s32, s32, s32);
s32 func_80176CBC(s32, s32, s32);
s16 func_80178A1C(void);

void func_801F581C(Blimp *b);
Vec3 *func_801F5918(Blimp *b, s8 i);
void func_801F5AF8(Blimp *b);
void func_801F6630(Boat *bt);
Vec3 *func_801F6734(Boat *bt, s8 i);
void func_801F68C8(Boat *bt);
void func_801F69B4(Boat *bt);
void func_801F7C5C(Racer *rc, s32 idx);
void func_801F7C6C(Racer *rc, Obj *obj, s32 arg2);
void func_801F7D30(Racer *rc);

extern const s32 D_801F5410 = 8; /* overlay id */

Vec3 D_801F892C = { 0x19E8, 0x368, 0x280 }; /* the pier building */
s32 D_801F8938 = 0;                          /* sign swing speed */
Color D_801F893C[8] = {
    { 0x3C5F5F1F }, { 0x3C514C21 }, { 0x3C4A4323 }, { 0x3C433924 },
    { 0x3C453623 }, { 0x3C473321 }, { 0x3C492F20 }, { 0x3C4B2C1F },
}; /* water colours through the tide */
Color D_801F895C = { 0x3C000000 };
Color D_801F8960 = { 0x3D808080 };
Color D_801F8964 = { 0x3DA0A0A0 };
s16 D_801F8968 = 0x78; /* tide speed */
s16 D_801F896A = 0x6962; /* unreferenced */
Vec3 D_801F896C; /* direction to the blimp's next waypoint */
Vec3 D_801F8978; /* direction to the boat's next waypoint */
Racer D_801F8984[2];
s32 D_801F8FCC[2];
s32 D_801F8FD4; /* racers in use */
s16 D_801F8FD8; /* blend between the two tide colours */
s16 D_801F8FDA;    /* unreferenced */
s32 D_801F8FDC[3]; /* unreferenced */
Color *D_801F8FE8[0x238];
Color *D_801F98C8[0x238];
s16 D_801FA1A8[8];
s16 D_801FA1B8[8];
s16 D_801FA1C8[8];
Vec3 *D_801FA1D8;
Car *D_801FA1DC;
Vec3 *D_801FA1E0;
Vec3 *D_801FA1E4;
Vec3 *D_801FA1E8;
Prop *D_801FA1EC;
u8 D_801FA1F0;
s16 D_801FA1F2; /* tide time */
s16 D_801FA1F4;

static inline void SetSound(s32 id, s32 idx) {
    D_801C31CC.id = id;
    D_801C31CC.idx = idx;
}

static inline void SetSoundId(s32 id) {
    D_801C31CC.id = id;
}

static inline void SetSoundPos(Vec3 *pos) {
    D_801C3100.vx = pos->vx;
    D_801C3100.vy = pos->vy;
    D_801C3100.vz = pos->vz;
    D_801C31CC.pos = &D_801C3100;
}

#define ABS(x) ((x) < 0 ? -(x) : (x))

/* the blimp */

void func_801F544C(Blimp *b) {
    b->car = 0;
}

void func_801F5458(Blimp *b) {
    if (b->car != 0) {
        b->state = 0;
        b->hits = 0;
        func_801254DC(&b->vel, 0, func_80178A1C() * 11700 / 1000, 0);
        func_80125504(&b->spin);
        func_8012376C(D_801C34EC, b->car, 1);
        func_801254DC(&b->car->pos, -0x2580, 0x1900, 0x468);
        func_80125518(&b->car->rot, 0, 0, -0x400);
        b->wp = 1;
        func_8015A05C(&b->car->rot, &b->car->mat);
        func_801254DC(&b->wps[0], -0x2580, 0x1900, 0x468);
        func_801254DC(&b->wps[1], 0x2260, 0x1220, 0x468);
    }
}

void func_801F5578(Blimp *b, Car *car) {
    b->car = car;
    b->car->unkC = 1;
    b->car->unkD = 3;
    b->car->obj->hdr.f.unk2 = func_8012A0B8(D_801C34F0, 6, b, &b->car->pos);
}

void func_801F55E4(Blimp *b) {
    Car *car;
    Vec3 *dir;
    s32 turn;
    bool high;

    car = b->car;
    if (car != 0) {
        if (b->state != 0) {
            func_801F5AF8(b);
            return;
        }
        b->vel.vy = func_80176CBC(b->vel.vy, func_80178A1C() * 11700 / 1000, 1);
        high = 0;
        if (b->wp == 1) {
            high = !(car->pos.vx <= 0xC80);
        }
        if (high) {
            b->wps[1].vz = 0x960;
        } else {
            b->wps[1].vz = 0x468;
        }
        func_801F581C(b);
        dir = func_801F5918(b, b->wp);
        if (dir->vx > 0) {
            car->rot.vx = func_80176CBC(car->rot.vx, 0x200, 1);
        } else {
            car->rot.vx = func_80176CBC(car->rot.vx, dir->vx, 1);
        }
        car->rot.vz = func_80176C1C(car->rot.vz, dir->vz, 1);
        if (ABS(car->rot.vz - dir->vz) < 0x71) {
            car->rot.vy = func_80176CBC(car->rot.vy, 0, 5);
        } else {
            car->rot.vy = func_80176CBC(car->rot.vy, 0x2AA, 5);
        }
        func_8015A05C(&car->rot, &car->mat);
        if (func_801250C8(&car->pos, &b->wps[b->wp]) < 400) {
            b->wp ^= 1;
            car->rot.vz -= 0x38;
        }
    }
}

void func_801F581C(Blimp *b) {
    Car *car;
    Vec3 d;
    bool low;

    car = b->car;
    func_8016F740(&car->mat, &b->vel, &d);
    car->pos.vx += d.vx;
    car->pos.vy += d.vy;
    car->pos.vz += d.vz;
    low = b->state == 0 && b->wp == 0 && car->pos.vz < b->wps[b->wp].vz;
    if (low) {
        car->pos.vz = b->wps[b->wp].vz;
    }
}

Vec3 *func_801F5918(Blimp *b, s8 i) {
    Vec3 d;

    d.vx = b->wps[i].vx - b->car->pos.vx;
    d.vy = b->wps[i].vy - b->car->pos.vy;
    d.vz = b->wps[i].vz - b->car->pos.vz;
    func_80125130(&d, &D_801F896C);
    func_8016408C(&D_801F896C.vz);
    return &D_801F896C;
}

void func_801F59A8(Blimp *b) {
    Vec3 w = { 0 };
    Focus *focus;
    Player *pl;
    s32 id;
    s32 state;

    focus = &D_801C34EC->focus;
    if (func_80124A94(D_801C34EC, focus->unk18, &id)) {
        state = D_801C34EC->focus.unk24[id];
        if (state == 1) {
            b->spin.vy = 100;
            b->state = state;
            func_8013CAE0(D_801C34F4, 0xF, &b->car->pos);
            func_8011BC6C(&b->car->pos, &w, (rand() & 0x1F) + 0x28, 0x48, 0, 0);
            if (b->hits < 5) {
                pl = func_801244FC(D_801C34EC, id);
                if (pl != 0) {
                    if (pl->unk82A) {
                        pl->score += 1000;
                    } else {
                        pl->score += 500;
                    }
                    func_801544FC(D_801C34EC->unk496C, &b->car->pos, &pl->unk1E4);
                }
            }
        }
    }
}

void func_801F5AF8(Blimp *b) {
    Vec3 w = { 0 };
    Car *car;

    car = b->car;
    if (car->pos.vz > 0x18) {
        b->vel.vy = func_80176CBC(b->vel.vy, func_80178A1C() * 24375 / 1000, 1);
        func_801F581C(b);
        car->rot.vx = func_80176CBC(car->rot.vx, 0x200, 1);
        car->rot.vy += b->spin.vy;
        func_8015A05C(&car->rot, &car->mat);
        if ((rand() & 3) == 3) {
            func_8013CAE0(D_801C34F4, 0xE, &car->pos);
            func_8011BC6C(&car->pos, &w, (rand() & 0x1F) + 3, 0x48, 0, 0);
        }
    } else {
        SetSoundId(0xC);
        SetSoundPos(&car->pos);
        func_8013BDCC(D_801C34F4, 0, 0);
        func_8011B7D4(&car->pos, 0xC, 0x2E);
        b->state = 0;
        b->hits++;
        func_801254DC(&b->vel, 0, func_80178A1C() * 11700 / 1000, 0);
        func_80125518(&b->spin, 0, 0, 0);
        func_801254DC(&car->pos, -0x3520, 0x1270, 0x468);
        func_80125518(&car->rot, 0, 0, -0x400);
        b->wp = 1;
    }
}

/* the speedboat */

void func_801F5D5C(Boat *bt) {
    bt->car = 0;
}

void func_801F5D68(Boat *bt) {
    if (bt->car != 0) {
        bt->active = 1;
        bt->state = 0;
        bt->jump = 0;
        bt->splash = 1;
        func_801254DC(&bt->vel, 0, func_80178A1C() * 3900 / 1000, 0);
        func_80125504(&bt->rot);
        func_801254DC(&bt->car->pos, -0x1388, -0x488, 0x228);
        func_80125518(&bt->car->rot, 0, 0, 0x200);
        func_80125518(&bt->rot, 0, 0, 0x200);
        func_8015A05C(&bt->car->rot, &bt->car->mat);
        func_8015A05C(&bt->rot, &bt->mat);
        bt->wp = 1;
        func_801254DC(&bt->wps[0], -0x1450, -0x488, 0x228);
        func_801254DC(&bt->wps[1], -0x11B8, -0x1B8, 0x228);
        func_801254DC(&bt->wps[2], -0xED8, -0x488, 0x228);
        func_801254DC(&bt->wps[3], -0x11B8, -0x758, 0x228);
    }
}

void func_801F5ECC(Boat *bt, Car *car) {
    bt->car = car;
    bt->car->unkC = 1;
    bt->car->unkD = 0;
    bt->car->obj->hdr.f.unk2 = func_8012A0B8(D_801C34F0, 0xB, bt, &bt->car->pos);
}

void func_801F5F34(Boat *bt) {
    Vec3 dir;
    Car *car;
    Player *pl;
    s32 dist;
    s8 i;
    s32 n;
    bool free;
    bool splash;

    car = bt->car;
    dist = 0;
    if (car != 0 && bt->active) {
        if (bt->state) {
            func_801F69B4(bt);
            return;
        }
        n = (s8)D_801C34EC->unk12728;
        i = 0;
    next:
        if (i < n) {
            pl = &D_801C34EC->players[i];
            dist = func_80125094(&pl->unk1E4, &car->pos);
            free = 0;
            if (pl->unk8A) {
                free = !bt->chase;
            }
            if (free && dist < 800) {
                bt->chase = 1;
                bt->target = i;
            } else if (!pl->unk8A || dist > 960) {
                bt->chase = 0;
            }
            i++;
            goto next;
        }
        if (bt->chase) {
            bt->vel.vy = func_80176CBC(bt->vel.vy, func_80178A1C() * 11700 / 1000, 5);
            bt->vel.vz = 0;
            func_801250FC(&car->pos, &D_801C34EC->players[bt->target].unk1E4, &dir);
            bt->rot.vx = func_80176CBC(bt->rot.vx, dir.vx, 5);
            car->rot.vx = bt->rot.vx;
            bt->rot.vy = func_80176C1C(bt->rot.vy, 0, 5);
            car->rot.vy = bt->rot.vy;
            bt->rot.vz = func_80176C1C(bt->rot.vz, dir.vz, 9);
            car->rot.vz = bt->rot.vz;
            func_801F6630(bt);
            if (dist < 0x78) {
                pl = &D_801C34EC->players[bt->target];
                func_80125420(&pl->unk1FC, &bt->rot);
                pl->unk1FC.vx = -0x2AA;
                pl->unk208.vy = pl->unkCC;
                pl->unk508 = 0;
                pl->unk50A = 0x247;
                pl->unk4FC = car;
                pl->unk86 = 1;
                pl->unk450 = 0x200 - (rand() & 0x3FF);
                func_8016408C(&pl->unk450);
                pl->unk537 = 1;
                pl->unk50C = 0x3C;
                func_80148A00(pl, 4);
                SetSoundId(0x23);
                D_801C31CC.idx = rand();
                SetSoundPos(&pl->unk1E4);
                func_8013BDCC(D_801C34F4, 0, 0);
            }
        } else {
            if (bt->jump) {
                bt->vel.vy = func_80176CBC(bt->vel.vy, func_80178A1C() * 7800 / 1000, 5);
                bt->splash = 0;
            } else if (car->pos.vz > 0x228) {
                bt->vel.vy = func_80176CBC(bt->vel.vy, func_80178A1C() * 3900 / 1000, 9);
                bt->vel.vz -= 4;
                bt->rot.vx = func_80176CBC(bt->rot.vx, 0, 9);
                splash = 0;
                if (car->pos.vz < 0x268) {
                    splash = !bt->splash;
                }
                if (splash) {
                    SetSoundId(0xC);
                    SetSoundPos(&car->pos);
                    func_8013BDCC(D_801C34F4, 0, 0);
                    func_8013CD5C(D_801C34F4, 0x7F, &car->pos, 3);
                    func_8011B7D4(&car->pos, 6, 0x2E);
                    bt->splash = 1;
                }
            } else {
                bt->vel.vy = func_80176CBC(bt->vel.vy, func_80178A1C() * 3900 / 1000, 9);
                bt->vel.vz = func_80176CBC(bt->vel.vz, 0, 0xD);
                car->pos.vz = func_80176CBC(car->pos.vz, 0x228, 3);
                bt->rot.vx = 0;
            }
            bt->rot.vz = func_80176C1C(bt->rot.vz, func_801F6734(bt, bt->wp)->vz, 1);
            car->rot.vz = bt->rot.vz;
            if (bt->jump) {
                bt->rot.vx = func_80176C1C(car->rot.vx, -0x2AA, 5);
                car->rot.vx = bt->rot.vx;
                car->rot.vy = func_80176C1C(car->rot.vy, -0x400, 5);
                if (car->pos.vz > 0x320) {
                    bt->jump = 0;
                }
            } else {
                car->rot.vx = func_80176C1C(car->rot.vx, 0, 3);
                car->rot.vy = func_80176C1C(car->rot.vy, 0, 1);
            }
            func_801F6630(bt);
            if (func_801250C8(&car->pos, &bt->wps[bt->wp]) < 0xA0) {
                bt->wp++;
                if (bt->wp >= 4) {
                    bt->wp = 0;
                }
                if (rand() & 1) {
                    bt->jump = 1;
                }
            }
        }
        func_8015A05C(&car->rot, &car->mat);
        func_8015A05C(&bt->rot, &bt->mat);
    }
}

void func_801F6630(Boat *bt) {
    Car *car;
    Vec3 d;

    car = bt->car;
    func_8016F740(&bt->mat, &bt->vel, &d);
    car->pos.vx += d.vx;
    car->pos.vy += d.vy;
    car->pos.vz += d.vz;
    if (bt->state == 0) {
        if (car->pos.vx < -0x14D8) {
            car->pos.vx = -0x14D8;
        }
        if (car->pos.vx > -0xE28) {
            car->pos.vx = -0xE28;
        }
        if (car->pos.vy < -0x7D8) {
            car->pos.vy = -0x7D8;
        }
        if (car->pos.vy > -0x128) {
            car->pos.vy = -0x128;
        }
        if (car->pos.vz < 0x1B8) {
            car->pos.vz = 0x1B8;
        }
    }
}

Vec3 *func_801F6734(Boat *bt, s8 i) {
    Vec3 d;

    d.vx = bt->wps[i].vx - bt->car->pos.vx;
    d.vy = bt->wps[i].vy - bt->car->pos.vy;
    d.vz = bt->wps[i].vz - bt->car->pos.vz;
    func_80125130(&d, &D_801F8978);
    return &D_801F8978;
}

void func_801F67BC(Boat *bt) {
    Focus *focus;
    Player *pl;
    s32 id;
    s32 state;

    focus = &D_801C34EC->focus;
    if (func_80124A94(D_801C34EC, focus->unk18, &id)) {
        state = D_801C34EC->focus.unk24[id];
        if (state == 1 && focus->unk10 != 0) {
            if (focus->unk10->unk20 == 6) {
                bt->state = state;
                func_801F68C8(bt);
                pl = func_801244FC(D_801C34EC, id);
                if (pl != 0) {
                    if (pl->unk82A) {
                        pl->score += 2000;
                    } else {
                        pl->score += 1000;
                    }
                    func_801544FC(D_801C34EC->unk496C, &bt->car->pos, &pl->unk1E4);
                }
            }
        }
    }
}

void func_801F68C8(Boat *bt) {
    bt->rot.vx = -0x2E3;
    bt->rot.vy = 0;
    bt->rot.vz = 0;
    func_8015A05C(&bt->rot, &bt->mat);
    func_801254DC(&bt->vel, 0, func_80178A1C() * 35100 / 1000, 0);
    SetSound(0x13, 0x3D);
    SetSoundPos(&bt->car->pos);
    func_8013BDCC(D_801C34F4, 0, 0);
}

void func_801F69B4(Boat *bt) {
    Car *car;

    car = bt->car;
    bt->rot.vx += func_80178A1C() * 11 >> 1;
    bt->rot.vx = bt->rot.vx < 0x239 ? bt->rot.vx : 0x238;
    func_8015A05C(&bt->rot, &bt->mat);
    car->rot.vx += 0x155;
    car->rot.vy += 0x71;
    car->rot.vz += 0x38;
    func_8015A05C(&car->rot, &car->mat);
    func_801F6630(bt);
    if (car->pos.vz < 0x19) {
        SetSoundId(0xC);
        SetSoundPos(&car->pos);
        func_8013BDCC(D_801C34F4, 0, 0);
        func_8013CD5C(D_801C34F4, 0x7F, &car->pos, 3);
        bt->active = 0;
        func_8011B7D4(&car->pos, 0xC, 0x2E);
        car->unkC = 0;
    }
}

/* the pier building */

void func_801F6B20(Pier *pr) {
    pr->hp = 0x28;
    pr->state = 0;
    pr->timer = 0;
    pr->obj = 0;
}

void func_801F6B3C(Pier *pr, Obj *obj) {
    pr->obj = obj;
    pr->obj->hdr.f.unk2 = func_8012A0B8(D_801C34F0, 8, pr, &D_801F892C);
}

void func_801F6B88(Pier *pr, s32 arg1, s32 dmg) {
    Focus *focus;
    Player *pl;
    s32 id;
    s32 state;

    focus = &D_801C34EC->focus;
    if (func_80124A94(D_801C34EC, focus->unk18, &id)) {
        state = D_801C34EC->focus.unk24[id];
        if (state == 1 && focus->unk10 != 0) {
            if (pr->hp > 0) {
                pr->hp -= dmg;
                if (focus->unk10->unk20 == 6 || focus->unk10->unk20 == 7) {
                    pr->hp = 0;
                }
                if (pr->hp <= 0) {
                    pr->state = state;
                    pl = func_801244FC(D_801C34EC, id);
                    if (pl != 0) {
                        if (pl->unk82A) {
                            pl->score += 1000;
                        } else {
                            pl->score += 500;
                        }
                        func_801544FC(D_801C34EC->unk496C, &focus->unk10->unk14->pos, &pl->unk1E4);
                    }
                }
            }
        }
    }
}

void func_801F6CE8(Pier *pr) {
    Vec3 a = { 0x19E8, 0x368, 0x460 };
    Vec3 b = { 0x14E0, 0x260, 0x3C0 };
    Vec3 c = { 0x1B20, 0x888, 0x3C0 };
    Vec3 v;
    bool boom;

    pr->timer++;
    if (pr->timer < 200) {
        boom = pr->timer == 0x1E || pr->timer == 0x3C || pr->timer == 0x5A || pr->timer == 0x78 ||
               pr->timer == 0x96 || pr->timer == 0x118;
        if (boom) {
            switch (rand() & 3) {
            case 0:
            case 1:
                func_80124CF4(&v, &a, 0x1FF, 0x1FF, 0xFF);
                func_80164F34(pr->obj->unk18, &v, 0, (rand() & 0x1F) + 0x50, 0x3C);
                break;
            case 2:
                func_80124CF4(&v, &b, 0x1FF, 0x1FF, 0xFF);
                func_80164F34(pr->obj->unk18, &v, 0, (rand() & 0x1F) + 0x50, 0x3C);
                break;
            case 3:
                func_80124CF4(&v, &c, 0x1FF, 0x1FF, 0xFF);
                func_80164F34(pr->obj->unk18, &v, 0, (rand() & 0x1F) + 0x50, 0x3C);
                break;
            }
        }
        if (rand() & 1) {
            func_80124CF4(&v, &a, 0x1FF, 0x1FF, 0xFF);
            func_8013CAE0(D_801C34F4, 0xE, &v);
            func_8011BC6C(&v, 0, (rand() & 0x1F) + 0x1E, 0x49, 0, 0);
        }
        if (rand() & 1) {
            func_80124CF4(&v, &b, 0x1FF, 0x1FF, 0xFF);
            func_8013CAE0(D_801C34F4, 0xE, &v);
            func_8011BC6C(&v, 0, (rand() & 0x1F) + 0x1E, 0x49, 0, 0);
        }
        if (rand() & 1) {
            func_80124CF4(&v, &c, 0x1FF, 0x1FF, 0xFF);
            func_8013CAE0(D_801C34F4, 0xE, &v);
            func_8011BC6C(&v, 0, (rand() & 0x1F) + 0x1E, 5, 0, 0);
        }
    } else {
        func_8016D6BC(pr->obj, 1);
        func_8013CAE0(D_801C34F4, 0x10, &a);
        func_8011BC6C(&a, 0, 200, 5, 0, 0);
        func_80164F34(pr->obj->unk14, &a, 0, 0x14, 100);
        pr->state = 0;
    }
}

/* the signs */

void func_801F7080(Sign *sg, s32 which) {
    sg->hp = 0x28;
    sg->state = 0;
    sg->timer = 0;
    if (which == 0) {
        sg->yaw = 0;
        func_801254DC(&sg->pos, -0x3F2, -0x384, 0x6F5);
        func_801254DC(&sg->tip, 0, -0x220, 0);
    } else {
        if (which == 1) {
            sg->yaw = -0x155;
            func_801254DC(&sg->pos, -0x5E1, -0x5A7, 0x5EB);
        } else {
            sg->yaw = 0x155;
            func_801254DC(&sg->pos, -0x21D, -0x5A7, 0x5EB);
        }
        func_801254DC(&sg->tip, 0, -0x130, 0);
    }
    func_801254DC(&sg->vel, 0, 0, 0);
    sg->obj = 0;
    sg->car = 0;
}

void func_801F7144(Sign *sg, Obj *obj) {
    sg->obj = obj;
    obj->hdr.f.unk2 = func_8012A0B8(D_801C34F0, 7, sg, &sg->pos);
    sg->type = obj->hdr.f.type;
    sg->unkA = obj->hdr.f.unk2;
}

void func_801F71B0(Sign *sg, Car *car) {
    sg->car = car;
    sg->car->unkC = 0;
    sg->car->unkD = 0;
    func_801253C8(&sg->car->pos, &sg->pos);
    func_80125518(&sg->car->rot, -0x400, 0, 0);
    func_80125518(&sg->rot, -0x400, 0, 0);
    func_8015A05C(&sg->car->rot, &sg->car->mat);
    func_8015A05C(&sg->rot, &sg->mat);
}

void func_801F7254(Sign *sg, s32 arg1, s32 dmg) {
    Focus *focus;
    Player *pl;
    s32 id;
    s32 state;

    focus = &D_801C34EC->focus;
    if (func_80124A94(D_801C34EC, focus->unk18, &id)) {
        state = D_801C34EC->focus.unk24[id];
        if (state == 1 && focus->unk10 != 0) {
            if (sg->hp > 0) {
                sg->hp -= dmg;
                if (sg->hp <= 0) {
                    sg->state = state;
                    sg->car->unkC = state;
                    func_8016D6BC(sg->obj, 1);
                    func_8013CAE0(D_801C34F4, 0x10, &sg->pos);
                    func_8011BC6C(&sg->pos, 0, 100, 5, 0, 0);
                    sg->swing = state;
                    sg->vel.vy = 0;
                    sg->vel.vz = 0x20;
                    pl = func_801244FC(D_801C34EC, id);
                    if (pl != 0) {
                        if (pl->unk82A) {
                            pl->score += 1000;
                        } else {
                            pl->score += 500;
                        }
                        func_801544FC(D_801C34EC->unk496C, &sg->car->pos, &pl->unk1E4);
                    }
                }
            }
        }
    }
}

void func_801F73F0(Sign *sg) {
    Vec3 v;
    Vec3 d;
    s32 rate;

    sg->timer++;
    if (sg->timer < 50) {
        if (sg->swing) {
            D_801F8938 = func_80176CBC(D_801F8938, 0x22, 1);
            sg->car->rot.vx += D_801F8938;
            if (sg->car->rot.vx >= -0x355) {
                sg->swing = 0;
            }
        } else {
            D_801F8938 = func_80176CBC(D_801F8938, -0x22, 1);
            sg->car->rot.vx += D_801F8938;
            if (sg->car->rot.vx < -0x3FF) {
                sg->swing = 1;
            }
        }
        sg->car->rot.vz = func_80176CBC(sg->car->rot.vz, sg->yaw, 1);
        func_8015A05C(&sg->car->rot, &sg->car->mat);
        sg->vel.vz--;
        sg->car->pos.vy += 8;
        sg->car->pos.vz += sg->vel.vz;
        if (rand() & 1) {
            func_8016F740(&sg->car->mat, &sg->tip, &d);
            func_80124FC8(&sg->car->pos, &d, &v);
            func_8013CAE0(D_801C34F4, 0xE, &v);
            func_8011BC6C(&v, 0, (rand() & 0x1F) + 0x1E, 0x49, 0, 0);
        }
    } else if (sg->timer < 170) {
        sg->rot.vx += 0x16;
        if (sg->rot.vx >= 0x45) {
            sg->rot.vx = 0x44;
        }
        sg->rot.vz = func_80176C1C(sg->rot.vz, sg->yaw, 1);
        func_8015A05C(&sg->rot, &sg->mat);
        if (sg->timer < 100) {
            if (sg->swing) {
                D_801F8938 = func_80176CBC(D_801F8938, 0x22, 1);
                sg->car->rot.vx += D_801F8938;
                if (sg->car->rot.vx >= -0x271) {
                    sg->swing = 0;
                }
            } else {
                D_801F8938 = func_80176CBC(D_801F8938, -0x22, 1);
                sg->car->rot.vx += D_801F8938;
                if (sg->car->rot.vx < -0x2E2) {
                    sg->swing = 1;
                }
            }
            sg->car->rot.vz = func_80176CBC(sg->car->rot.vz, sg->rot.vz, 5);
        } else {
            sg->car->rot.vx = func_80176CBC(sg->car->rot.vx, sg->rot.vx, 3);
            sg->car->rot.vz = func_80176CBC(sg->car->rot.vz, sg->rot.vz, 3);
        }
        func_8015A05C(&sg->car->rot, &sg->car->mat);
        if (sg->car->pos.vz - sg->pos.vz < 400) {
            sg->vel.vy = func_80176CBC(sg->vel.vy, 0x20, 1);
        } else {
            sg->vel.vy += 4;
            if (sg->vel.vy > 200) {
                sg->vel.vy = 200;
            }
        }
        sg->vel.vz = func_80176CBC(sg->vel.vz, 0, 1);
        func_8016F740(&sg->mat, &sg->vel, &d);
        func_80124FC8(&sg->car->pos, &d, &sg->car->pos);
        func_8016F740(&sg->car->mat, &sg->tip, &d);
        func_80124FC8(&sg->car->pos, &d, &v);
        func_8013CAE0(D_801C34F4, 0xE, &v);
        func_8011BC6C(&v, 0, (rand() & 0x1F) + 0x1E, 0x49, 0, 0);
    } else if (sg->timer == 170) {
        func_8013CAE0(D_801C34F4, 0x10, &v);
        func_8011BC6C(&sg->car->pos, 0, 200, 0x48, 0, 0);
        func_80164F34(sg->car->obj, &sg->car->pos, 0, 0x32, 0xFA);
        sg->car->unkC = 0;
    } else if (sg->timer < 190) {
        if (sg->timer >= 181) {
            func_80124CF4(&v, &sg->car->pos, 0x7FF, 0x7FF, 0x7FF);
            func_8011BC6C(&v, 0, (rand() & 0x7F) + 100, 0x14, 0, 0);
            func_80124CF4(&v, &sg->car->pos, 0x7FF, 0x7FF, 0x7FF);
            func_8011BC6C(&v, 0, (rand() & 0x7F) + 100, 0x15, 0, 0);
            func_80124CF4(&v, &sg->car->pos, 0x7FF, 0x7FF, 0x7FF);
            func_8011BC6C(&v, 0, (rand() & 0x7F) + 100, 0x16, 0, 0);
            func_80124CF4(&v, &sg->car->pos, 0x7FF, 0x7FF, 0x7FF);
            func_8011BC6C(&v, 0, (rand() & 0x7F) + 100, 0x17, 0, 0);
        }
    } else if (sg->timer < 230) {
        if (sg->timer >= 211) {
            if (!(rand() & 3)) {
                sg->car->pos.vz = 0x20;
                func_80124CF4(&v, &sg->car->pos, 0x1FF, 0x1FF, 0);
                func_8011B7D4(&v, 0xC, 0x2E);
            }
        }
    } else {
        sg->state = 0;
    }
}

/* the racers */

void func_801F7B44(void) {
    s32 i;

    D_801F8FD4 = 0;
    for (i = 0; i < 2; i++) {
        func_801F7C5C(&D_801F8984[i], i);
    }
}

void func_801F7B98(Obj *obj, s32 arg1) {
    s32 idx = D_801F8FD4;

    D_801F8FD4++;
    func_801F7C6C(&D_801F8984[idx], obj, arg1);
}

void func_801F7BF8(void) {
    s32 i;

    for (i = 0; i < D_801F8FD4; i++) {
        func_801F7D30(&D_801F8984[i]);
    }
}

void func_801F7C5C(Racer *rc, s32 idx) {
    rc->idx = idx;
    rc->car = 0;
}

void func_801F7C6C(Racer *rc, Obj *obj, s32 arg2) {
    Racer *self;

    rc->car = func_80114368(obj);
    self = &D_801F8984[rc->idx];
    D_801F8FCC[rc->idx] = func_8012A0B8(D_801C34F0, 2, self, &rc->car->pos);
    rc->unk31C = 3;
    rc->unk2C0 = arg2;
    rc->timer = 1;
    rc->car->unkC = 0;
}

void func_801F7D30(Racer *rc) {
    s32 hi;
    s32 vol;
    s32 i;

    if (rc->timer != 0) {
        rc->timer -= func_80178A1C();
        if (rc->timer <= 0) {
            rc->timer = 0;
            func_80116204(rc, rc->car, D_801C34EC->unk3C44, rc->unk2C0, D_801F8FCC[rc->idx], rc->unk31C);
        }
    } else {
        func_80119BF4(rc);
    }
    hi = -1;
    for (i = 0; i < D_801C34EC->unk12728; i++) {
        Vec3 *pos = &D_801C34EC->players[i].unk1E4;

        if (hi < pos->vy) {
            hi = pos->vy;
        }
    }
    SetSound(0x64, 0x64);
    vol = hi * 127 / 2564;
    D_801C31CC.unk18 = vol;
    func_8013BDCC(D_801C34F4, 0, 0);
    if (rand() % 150 == 0) {
        SetSound(0x65, 0x65);
        D_801C31CC.unk18 = vol;
        D_801C31CC.unk4 |= 4;
        func_8013BDCC(D_801C34F4, 0, 0);
    }
}

/* players caught by the waves */

void func_801F7F00(Player *pl) {
    Vec3 up;
    s32 rate;
    s32 drag;

    if (pl->unk1E4.vy < 0xE10) {
        pl->unk9F = 0;
        return;
    }
    pl->unk7F = 0;
    pl->unk96 = 0;
    pl->unk98 = 0;
    if (pl->unk1E4.vy > 0x1770) {
        rate = 3;
        if (pl->unk1E4.vz > 0xA0) {
            rate = 5;
        }
    } else {
        rate = pl->unk1E4.vy > 0x12C0;
    }
    if (rate != 0) {
        pl->unk1F8 = func_80176C1C(pl->unk1F8, 0x800, rate);
    }
    up.vx = 0;
    up.vy = -0x800;
    up.vz = 0;
    if (pl->unk1E4.vy > 0x1DB0) {
        pl->unk95 = 0;
        rate = 0x50;
        drag = pl->unk208.vy >> 1;
    } else {
        rate = 4;
        if (pl->unk1E4.vy > 0x15E0) {
            rate = (0x1C20 - pl->unk1E4.vy) / 70;
            drag = (pl->unk208.vy >> 1) * (0x1C20 - pl->unk1E4.vy) / 5600;
        } else {
            drag = 0;
        }
    }
    if (pl->unk9A != 0) {
        rate = 0x50;
    }
    if (pl->unk2D0 < 0) {
        rate = 0;
    }
    if (rate != 0) {
        func_8010FDC4(pl, &up, rate);
    }
    pl->unk208.vy -= drag;
}

void func_801F80A8(void) {
}

/* the tide */

void func_801F80B0(void) {
    s32 i;

    for (i = 0; i < 7; i++) {
        D_801FA1B8[i] = 0;
        D_801FA1A8[i] = 0;
    }
    D_801FA1C8[0] = 0;
    D_801FA1C8[1] = 0x4E;
    D_801FA1C8[2] = 0x8A;
    D_801FA1C8[3] = 0xCE;
    D_801FA1C8[4] = 0x12A;
    D_801FA1C8[5] = 0x176;
    D_801FA1C8[6] = 0x1C2;
    D_801FA1C8[7] = 0x236;
    D_801FA1F2 = 0;
    D_801FA1F4 = 0;
}

void func_801F8138(Prop *pr, s32 type) {
    switch (type) {
    case 0xFDC:
        D_801FA1D8 = &pr->pos;
        func_801254DC(&pr->pos, -0x1000, 0x2420, 0);
        break;
    case 0xFDD:
        D_801FA1DC = func_80114368((Obj *)pr);
        D_801FA1DC->unkD = 3;
        func_801254DC(&D_801FA1DC->pos, -0x1000, 0x18E0, 0);
        break;
    case 0xFDE:
        D_801FA1E0 = &pr->pos;
        func_801254DC(&pr->pos, 0, 0x18E0, 0);
        break;
    case 0xFDF:
        D_801FA1E4 = &pr->pos;
        D_801FA1EC = pr;
        D_801FA1F0 = pr->hdr.f.level;
        func_801254DC(&pr->pos, -0x1000, 0x11D8, 0);
        break;
    case 0xFE0:
        D_801FA1E8 = &pr->pos;
        func_801254DC(&pr->pos, -0x940, 0xB30, 0);
        break;
    }
}

#ifdef NON_MATCHING
/* score 7: the target works out both band offsets before the first test */
void func_801F8234(Mesh *m) {
    u8 *prim;
    Color *c;
    s16 i;
    s16 j;
    u8 band;
    u8 k;

    if (m->dirty) {
        prim = m->prims;
        for (i = 0; i < m->count; i++) {
            c = (Color *)(prim + 0x18);
            for (j = 0; j < 4; j++, c++) {
                band = c->c.r;
                if ((u8)(band - 8) < 7) {
                    k = band - 8;
                    D_801F8FE8[D_801FA1C8[k] + D_801FA1A8[k]] = c;
                    D_801FA1A8[k]++;
                } else if ((u8)(band - 1) < 7) {
                    k = band - 1;
                    D_801F98C8[D_801FA1C8[k] + D_801FA1B8[k]] = c;
                    D_801FA1B8[k]++;
                }
            }
            prim += (prim[1] >> 4) * 4;
        }
        m->dirty = 0;
    }
}
#else
INCLUDE_ASM("asm/socal/nonmatchings/socal", func_801F8234);
#endif

void func_801F8374(s32 dt) {
    Color col;
    Color **p;
    Color **end;
    s32 i;
    s32 k;
    s16 r;
    bool over;
    s32 fall;

    D_801FA1F2 += dt;
    if (D_801FA1F2 > 0x140) {
        D_801FA1D8->vy += 0x780;
        D_801FA1E0->vy = D_801FA1D8->vy - 0xB40;
        D_801FA1F2 -= 0x140;
        D_801FA1DC->pos.vy = D_801FA1E0->vy;
        D_801FA1DC->unkC = 1;
        D_801FA1DC->unkA = 0x80;
        D_801FA1F4 = 0;
    }
    fall = dt * 6;
    D_801FA1D8->vy -= fall;
    D_801FA1E0->vy = D_801FA1D8->vy - 0xB40;
    D_801FA1DC->pos.vy = D_801FA1E0->vy;
    D_801FA1E0->vz = -(D_801FA1F2 * 240) / 320;
    for (i = dt; i != 0; i--) {
        if (D_801F8968 >= -0x3B) {
            D_801F8968--;
        }
        D_801FA1E4->vy -= (s16)(D_801F8968 / 20);
    }
    if (D_801FA1E8->vy > D_801FA1E4->vy - 0x800 && D_801F8968 < 0) {
        D_801FA1E8->vy -= dt * 8;
    } else if (D_801FA1E8->vy < 0xB30) {
        D_801FA1E8->vy += dt * 2;
    }
    if (D_801FA1F2 < 0x103) {
        k = D_801FA1F2 / 37;
        r = D_801FA1F2 % 37;
        D_801F8FD8 = (r << 12) / 37;
        D_801FA1DC->unkA = ((0x103 - D_801FA1F2) << 7) / 259;
        func_80159C1C(&D_801F893C[k].c, &D_801F895C.c, 0x1000 - D_801F8FD8, D_801F8FD8, &col.c);
        col.c.cd = 0x3C;
        end = &D_801F8FE8[D_801FA1C8[k + 1]];
        for (p = &D_801F8FE8[D_801FA1C8[k]]; p < end; p++) {
            (*p)->word = col.word;
        }
        func_80159C1C(&D_801F895C.c, k ? &D_801F8960.c : &D_801F8964.c, 0x1000 - D_801F8FD8, D_801F8FD8, &col.c);
        col.c.cd = 0x3E;
        end = &D_801F98C8[D_801FA1C8[k + 1]];
        for (p = &D_801F98C8[D_801FA1C8[k]]; p < end; p++) {
            (*p)->word = col.word;
        }
        over = D_801FA1E4->vy >= D_801FA1DC->pos.vy;
        if (over) {
            D_801FA1EC->hdr.f.level = 0;
        }
    } else {
        if (D_801FA1F4 == 0) {
            D_801FA1E4->vy = D_801FA1DC->pos.vy;
            D_801FA1E4->vz = 0;
            D_801FA1EC->hdr.f.level = D_801FA1F0;
            D_801F8968 = 0x78;
            D_801FA1DC->unkC = 0;
        }
        if (D_801FA1F4 < 7) {
            end = &D_801F8FE8[D_801FA1C8[D_801FA1F4 + 1]];
            col = D_801F893C[D_801FA1F4];
            for (p = &D_801F8FE8[D_801FA1C8[D_801FA1F4]]; p < end; p++) {
                (*p)->word = col.word;
            }
            end = &D_801F98C8[D_801FA1C8[D_801FA1F4 + 1]];
            for (p = &D_801F98C8[D_801FA1C8[D_801FA1F4]]; p < end; p++) {
                (*p)->word = 0x3E000000;
            }
            D_801FA1F4++;
        }
    }
}

}
