#include "game.h"

/* VEGAS.BIN: las vegas level overlay */

extern "C" {

/* path-following state at the start of a driven object */
struct PathPt {
    Vec3 pos;
    u8 padC[0x20 - 0xC];
};

struct Path {
    PathPt *pts;
};

struct Driver {
    s32 active;
    s32 unk4;
    u8 unk8[8];
    s32 unk10;
    s32 unk14;
    u8 pad18[0x1C - 0x18];
    s16 unk1C;
    s16 unk1E;
    s16 unk20;
    u8 pad22[0x30 - 0x22];
    Vec3 *dest;
    u8 pad34[0x38 - 0x34];
    Car *car;
    Car *target;
    Path *path;
    u8 pad44[0x54 - 0x44];
    s32 unk54;
    s16 unk58;
    s16 unk5A;
    u8 pad5C[0x66 - 0x5C];
    u8 unk66;
    u8 unk67;
    u8 pad68[0x74 - 0x68];
};

/* contact result of func_801683EC */
typedef struct Contact {
    s32 unk0;
    s32 hit;
    u8 pad8[0x188 - 0x8];
} Contact;

/* something with a matrix at 4 */
typedef struct Model {
    u8 pad0[4];
    MATRIX mat;
} Model;

/* a driven object riding a path */
struct Rider : Driver, Listener {
    MATRIX mat;
    u8 pad98[0xB8 - 0x98];
    Contact contact;
    u8 pad240[0x248 - 0x240];
    Vec3 unk248;
    u8 pad254[0x260 - 0x254];
    SVECTOR rot;
    u8 pad268[0x274 - 0x268];
    s32 unk274;
    s32 unk278;
    s32 unk27C;
    s32 unk280;
    u8 pad284[0x294 - 0x284];
    s32 unk294;
    s32 unk298;
    s32 unk29C;
    s32 unk2A0;
    u8 pad2A4[0x2AC - 0x2A4];
    s32 unk2AC;
    u8 pad2B0[0x2B4 - 0x2B0];
    s32 unk2B4;
    s32 unk2B8;
    u8 pad2BC[0x2C0 - 0x2BC];
    s32 unk2C0;
    s32 unk2C4;
    u8 pad2C8[0x2E0 - 0x2C8];
    s16 unk2E0;
    u8 pad2E2[0x2E6 - 0x2E2];
    s16 unk2E6;
    u8 pad2E8[0x2EA - 0x2E8];
    s16 unk2EA;
    s16 unk2EC;
    u8 pad2EE[0x2FE - 0x2EE];
    s16 unk2FE;
    u8 unk300;
    u8 pad301[0x318 - 0x301];
};

/* the tram */
struct Tram : Rider {
    SVECTOR unk318;
    s32 unk320;
    s16 unk324;
    s16 unk326;
};

/* the racers */
struct Racer : Rider {
    SVECTOR unk318; /* rotors */
    SVECTOR unk320;
    Car *car2;
    Obj *unk32C;
    Model *unk330;
    Model *unk334;
    Model *unk338;
    Model *unk33C;
    s32 unk340;
    s32 unk344;
    s32 unk348;
    s32 unk34C;
    s32 unk350;
    s32 mode;
    u8 pad358[0x35C - 0x358];
    s32 unk35C;
    s32 unk360;
    s32 timer;
    s32 idx;
    s32 unk36C;
    s32 unk370;
    s16 unk374;
    s16 unk376;
    s16 unk378;
    s16 unk37A;
    u8 unk37C;
    u8 pad37D;
    u8 unk37E;
    u8 unk37F;
    u8 unk380;
    u8 unk381;
    u8 pad382[0x384 - 0x382];
};

/* a shootable target */
struct Target : Listener {
    s8 hp;
    s8 state;
    s16 unk6;
    Vec3 vel;
    Car *car;
};

/* the slot machine */
struct Slot : Listener {
    u8 unk4;
    u8 unk5;
    u8 stop[3];
    u8 unk9;
    s16 unkA;
    s16 time[3];
    u8 unk12;
    u8 unk13;
    SVECTOR reel[3];
    Car *car;
    Model *model[3];
    Obj *unk3C;
    Obj *unk40;
    Player *pl;
};

void func_800FECB4(Path *, Vec3 *, s16, void *);
void func_800FF890(Driver *, Car *, void *);
void func_800FF8B8(Driver *, s16);
void func_800FF9C8(Driver *);
void func_800FFB58(Driver *, s32);
void func_80100630(Rider *);
void func_8010FCF0(Player *, s32);
void func_80116204(Rider *, Car *, void *, s32, s32, s32);
void func_801174C8(Rider *, SVECTOR *);
void func_80117F80(Rider *);
void func_80119BF4(Rider *);
void func_8011D704(Vec3 *);
void func_801181F0(Rider *);
s32 func_80122F24(Game *, Vec3 *, s32, s32 *);
s32 func_80123694(Game *, Car *);
void func_801241AC(Vec3 *, s32, Car *, Vec3 *);
Driver *func_8012468C(Game *, Vec3 *, Car *);
void func_80125464(SVECTOR *, SVECTOR *);
void func_80125490(MATRIX *, MATRIX *);
void func_8013CEBC(void *, Vec3 *, s32);
s32 func_8015A62C(s32, s32); /* ratan2 */
void func_8011BC6C(Vec3 *, Vec3 *, s32, s32, s32, s32);
void func_8011FE34(Game *, s32, s32);
Car *func_80114368(Obj *);
s32 func_8012A0B8(s32, s32, Listener *, Vec3 *);
void func_8012376C(Game *, Car *, s32);
Player *func_801244FC(Game *, s32);
s32 func_80124A94(Game *, s32, s32 *);
void func_80124CF4(Vec3 *, Vec3 *, s32, s32, s32);
void func_80124FC8(Vec3 *, Vec3 *, Vec3 *);
void func_8010B62C(void *, s32, s32);
void func_80125050(Vec3 *, Vec3 *, void *);
Focus *func_80124CBC(Game *);
void func_8012A154(s32, s32, s32, s32, s32, s32);
void func_801253F4(SVECTOR *, Vec3 *);
void func_80144150(Player *);
void func_80148A00(Player *, s32);
void func_801640EC(s16 *);
s32 func_801250C8(Vec3 *, Vec3 *);
void func_80125130(Vec3 *, Vec3 *);
void func_801253C8(Vec3 *, Vec3 *);
void func_801254DC(Vec3 *, s32, s32, s32);
void func_80125518(SVECTOR *, s32, s32, s32);
void func_8013BDCC(s32, s32, s32);
void func_8013BEA8(s32);
s32 func_8013C568(s32, Vec3 *);
void func_8013CAE0(s32, s32, Vec3 *);
void func_8013CEA0(void *, s32);
void func_8013CF68(void *);
void func_801544FC(void *, Vec3 *, void *);
void func_8014A344(void *, s32, Vec3 *, SVECTOR *, s32, s32, s32, s32);
void func_8015A05C(SVECTOR *, MATRIX *); /* RotMatrixYXZ */
void func_8016408C(s32 *);
void func_80164F34(Obj *, Vec3 *, SVECTOR *, s32, s32);
void func_8016D6BC(Obj *, s32);
void func_8016F740(MATRIX *, Vec3 *, Vec3 *);
s16 func_80176C1C(s16, s32, s32);
s32 func_80176CBC(s32, s32, s32);
void func_801683EC(Car *, Contact *, s32, MATRIX *, Vec3 *);
s16 func_80178A1C(void);
s32 func_80178A70(void);


void func_801F5468(Obj *obj, s32 kind);
void func_801F553C(Tram *r);
void func_801F564C(Tram *r);
s16 func_801F7358(Slot *s, s16 ang);
void func_801F7778(Racer *rc, s32 idx);
void func_801F6D08(Slot *s);
void func_801F6DA0(Slot *s);
void func_801F740C(Slot *s);
void func_801F77A0(Racer *rc, Obj *obj, s32 kind);
void func_801F7910(Racer *rc);
void func_801F903C(Racer *rc, s32 mode);

extern const s32 D_801F5410 = 7; /* overlay id */

Vec3 D_801F9138 = { 0x650, -0xD80, 0x850 };
Vec3 D_801F9144 = { 0x650, -0x11A8, 0xA50 };
Tram D_801F9150;
Car *D_801F9478;
s32 D_801F947C;
s32 D_801F9480;
s32 D_801F9484;
s32 D_801F9488;
s32 D_801F948C;
s32 D_801F9490;
s32 D_801F9494;
s32 D_801F9498;
Vec3 D_801F949C;
s32 D_801F94A8;
Vec3 D_801F94AC;
Racer D_801F94B8[2];
s32 D_801F9BC0[2];
u8 D_801F9BC8[0x20];
Vec3 D_801F9BE8[4];

static inline void SetSound(s32 id, s32 idx) {
    D_801C31CC.id = id;
    D_801C31CC.idx = idx;
}

static inline void SetSoundPos(Vec3 *pos) {
    D_801C3100.vx = pos->vx;
    D_801C3100.vy = pos->vy;
    D_801C3100.vz = pos->vz;
    D_801C31CC.pos = &D_801C3100;
}

/* the tram */

void func_801F5440(void) {
    D_801F9490 = 0;
    D_801F948C = 0;
    D_801F9494 = 0;
    D_801F9480 = 0x1E;
}

void func_801F5468(Obj *obj, s32 kind) {
    if (kind == 0x150) {
        D_801F9478 = func_80114368(obj);
        D_801F9478->unkC = 0;
        D_801F947C = func_8012A0B8(D_801C34F0, 2, &D_801F9150, &D_801F9478->pos);
    }
    if (D_801F9478 != 0) {
        D_801F948C = 1;
        func_801F553C(&D_801F9150);
        D_801F9484 = 300;
        D_801F9488 = 300;
    }
}

void func_801F550C(void) {
    if (D_801F9478 != 0) {
        func_801F564C(&D_801F9150);
    }
}

void func_801F553C(Tram *r) {
    func_80116204(r, D_801F9478, D_801C34EC->unk3C44, 0x150, D_801F947C, D_801F9480);
    func_80125464(&r->rot, &r->car->rot);
    func_80125490(&r->mat, &r->car->mat);
    func_80125464(&r->unk318, &r->car->rot);
    r->unk320 = 1;
    r->car->unk48 = 3;
    func_80125518(&r->car->unk4C, 0, 0, r->unk2E6);
    func_80125518(&r->car->unk54, 0, r->unk2EA, (s16)(r->unk2E6 + 0x20));
    func_80125518(&r->car->unk5C, 0, r->unk2EC, (s16)(r->unk2E6 + 0x20));
}

static inline void SetSpeed(Rider *r, s32 speed) {
    if (r->unk27C != speed) {
        r->unk27C = speed;
        func_80117F80(r);
    }
}

static inline void SetSoundId(s32 id) {
    D_801C31CC.id = id;
}

static inline bool IsFast(Driver *d) {
    return (d->unk58 >= 0x10 && d->unk58 <= 0x11) || (d->unk58 >= 0x1E && d->unk58 <= 0x1F) || (d->unk58 >= 0x2C && d->unk58 <= 0x2D);
}

static inline bool IsTilt(Driver *d) {
    return (d->unk58 >= 0x21 && d->unk58 <= 0x22) || (d->unk58 >= 0x19 && d->unk58 <= 0x1B);
}

void func_801F564C(Tram *r) {
    s32 d;
    s32 a;
    s32 b;

    if (D_801F948C != 0) {
        SetSoundId(0x63);
        func_8013BEA8(D_801C34F4);
        D_801F9478->unkC = 0;
        D_801F9490 = 0;
        if (rand() & 1) {
            D_801F9480 = 0x1F;
        } else {
            D_801F9480 = 0x1E;
        }
        if (!func_80122F24(D_801C34EC, &r->path->pts[D_801F9480].pos, 0x1900, &d)) {
            if (D_801F9484 != 0) {
                D_801F9484 -= func_80178A1C();
                if (D_801F9484 < 0) {
                    D_801F9484 = 0;
                }
            } else {
                D_801F9490 = 1;
            }
        }
        if (D_801F9490 != 0) {
            func_801F553C(r);
            D_801F948C = 0;
            D_801F9498 = 0;
            r->unk324 = 0;
            D_801F9488 = D_801F9484 = D_801F9488 * 2;
        }
    } else if (D_801F9490 != 0) {
        bool slow;

        if (r->unk2E0 <= 0) {
            D_801F948C = 1;
        }
        SetSound(0x63, 0x63);
        SetSoundPos(&D_801F9478->pos);
        D_801C31CC.unk14 = r->unk278 * 127 / 9984;
        D_801C31CC.unk10 = -1;
        func_8013BDCC(D_801C34F4, 0, 0);
        D_801F9494 = 0;
        if (D_801F9498 == 0) {
            if (IsFast(r)) {
                SetSpeed(r, 0xA0);
            } else if (r->unk27C != 0x3C) {
                SetSpeed(r, 0x3C);
            }
            if (IsTilt(r)) {
                D_801F9494 = 1;
            }
        }
        func_80125464(&r->car->rot, &r->unk318);
        func_80119BF4(r);
        func_80125464(&r->unk318, &r->car->rot);
        if (r->unk300 != 0) {
            a = r->rot.vz - r->car->rot.vz;
            func_8016408C(&a);
            if (a > 0) {
                b = 0x400;
            } else {
                b = -0x400;
            }
            b -= r->car->rot.vy;
            func_8016408C(&b);
            r->unk326 = 0;
        } else {
            s32 tgt;

            a = r->car->rot.vz - r->unk1C;
            func_8016408C(&a);
            b = a * 0x2AA / 1024;
            if (b > 0x2AA) {
                b = 0x2AA;
            } else if (b < -0x2AA) {
                b = -0x2AA;
            }
            slow = r->unk280 != 0 && r->unk278 < r->unk280;
            if (slow) {
                b = b * r->unk278 / r->unk280;
            }
            b -= r->car->rot.vy;
            func_8016408C(&b);
            if (D_801F9494 != 0) {
                if (r->unk320 != 0) {
                    tgt = -0x31C;
                    if (r->unk326 < -0x2AA) {
                        r->unk320 = 0;
                    }
                } else {
                    tgt = -0x155;
                    if (r->unk326 >= -0x1C6) {
                        r->unk320 = 1;
                    }
                }
                r->unk326 = func_80176C1C(r->unk326, tgt, 5);
            } else if (r->unk326 != 0) {
                r->unk326 = func_80176C1C(r->unk326, 0, 5);
                r->unk320 = 0;
            }
            func_801640EC(&r->unk326);
        }
        r->unk324 = func_80176C1C(r->unk324, b, 5);
        r->car->rot.vy += r->unk324;
        r->car->rot.vx += r->unk326;
        func_8015A05C(&r->car->rot, &r->car->mat);
    }
}

/* the target */

void func_801F5C30(Target *t) {
    t->hp = 0x28;
    t->state = 0;
    t->unk6 = 0;
    func_801254DC(&t->vel, 0, 0, 0);
    t->car = 0;
}

void func_801F5C78(Target *t, Car *car) {
    Obj *obj;

    t->car = car;
    t->car->unkC = 1;
    t->car->unkD = 3;
    obj = car->obj;
    if (obj->hdr.f.unk2 == 0) {
        func_801254DC(&t->car->pos, -0x6D8, 0xCB0, 0xB20);
        func_80125518(&t->car->rot, 0, 0, 0);
    } else if (obj->hdr.f.unk2 == 1) {
        func_801254DC(&t->car->pos, -0xC08, 0xD58, 0xB20);
        func_80125518(&t->car->rot, 0, 0, 0);
    } else if (obj->hdr.f.unk2 == 2) {
        func_801254DC(&t->car->pos, -0x1A0, 0xD58, 0xB20);
        func_80125518(&t->car->rot, 0, 0, 0);
    } else if (obj->hdr.f.unk2 == 3) {
        func_801254DC(&t->car->pos, -0xC08, 0x1B50, 0xB20);
        func_80125518(&t->car->rot, 0, 0, 0);
    } else if (obj->hdr.f.unk2 == 4) {
        func_801254DC(&t->car->pos, -0x1A0, 0x1B50, 0xB20);
        func_80125518(&t->car->rot, 0, 0, 0);
    }
    func_8015A05C(&t->car->rot, &t->car->mat);
    t->car->obj->hdr.f.unk2 = func_8012A0B8(D_801C34F0, 0xC, t, &t->car->pos);
}

void func_801F5DA0(Target *t, s32 arg1, s32 dmg) {
    Focus *focus;
    Player *pl;
    s32 id;
    s32 state;

    focus = &D_801C34EC->focus;
    if (func_80124A94(D_801C34EC, focus->unk18, &id)) {
        state = D_801C34EC->focus.unk24[id];
        if (state == 1) {
            if (focus->unk10 != 0) {
                if (t->hp > 0) {
                    t->hp -= dmg;
                    if (focus->unk10->unk20 == 6 || focus->unk10->unk20 == 7) {
                        t->hp = 0;
                    }
                    if (t->hp <= 0) {
                        t->state = state;
                        func_8013CAE0(D_801C34F4, 0x10, &t->car->pos);
                        func_8011BC6C((Vec3 *)&t->car, 0, 200, 5, 0, 0);
                        pl = func_801244FC(D_801C34EC, id);
                        if (pl != 0) {
                            if (pl->unk82A) {
                                pl->score += 1000;
                            } else {
                                pl->score += 500;
                            }
                            func_801544FC(D_801C34EC->unk496C, &t->car->pos, &pl->unk1E4);
                        }
                    }
                }
            }
        }
    }
}

void func_801F5F2C(Target *t) {
    Vec3 jet = { 0, 0, 0x50 };
    Vec3 v;
    Vec3 d;
    Vec3 w = { 0 };
    SVECTOR r;

    t->unk6++;
    if (t->unk6 < 0x4B) {
        t->car->rot.vx += 0xB;
        t->car->rot.vz = func_80176C1C(t->car->rot.vz, -0x727, 1);
        func_8015A05C(&t->car->rot, &t->car->mat);
        if (rand() & 1) {
            func_80124CF4(&v, &t->car->pos, 0x1FF, 0x1FF, 0xFF);
            func_8013CAE0(D_801C34F4, 0xE, &v);
            func_8011BC6C(&v, 0, (rand() & 0x1F) + 0x1E, 5, 0, 0);
        }
        if (rand() & 1) {
            func_8016F740(&t->car->mat, &jet, &d);
            func_80124FC8(&t->car->pos, &d, &v);
            func_80124CF4(&v, &v, 0x7F, 0x7F, 0);
            w.vx = (rand() & 0x1F) - 0xF;
            w.vy = (rand() & 0x1F) - 0xF;
            w.vz = 0;
            func_8013CAE0(D_801C34F4, 0xE, &v);
            func_8011BC6C(&v, &w, (rand() & 0x1F) + 0x1E, 0x49, 0, 0);
        }
    } else if (t->unk6 < 400) {
        if (t->unk6 < 0x5F) {
            t->car->rot.vx += 0xB;
        } else {
            t->car->rot.vx = func_80176CBC(t->car->rot.vx, 0x377, 1);
        }
        t->car->rot.vz = func_80176C1C(t->car->rot.vz, -0x727, 1);
        func_8015A05C(&t->car->rot, &t->car->mat);
        t->vel.vz += 2;
        if (t->vel.vz > 200) {
            t->vel.vz = 200;
        }
        func_8016F740(&t->car->mat, &t->vel, &d);
        func_80124FC8(&t->car->pos, &d, &t->car->pos);
        if (rand() & 1) {
            func_8016F740(&t->car->mat, &jet, &d);
            func_80124FC8(&t->car->pos, &d, &v);
            func_8013CAE0(D_801C34F4, 0xF, &v);
            func_8011BC6C(&v, 0, (rand() & 0x3F) + 0x32, 0x49, 0, 0);
        }
        if (t->car->pos.vz > 0x12C0) {
            SetSound(0x11, 0x11);
            SetSoundPos(&t->car->pos);
            func_8013BDCC(D_801C34F4, 0, 0);
            func_8011BC6C(&t->car->pos, 0, 200, 0x48, 0, 0);
            func_8011BC6C(&t->car->pos, 0, 100, 7, 0, 0);
            func_8011BC6C(&t->car->pos, 0, 100, 0xE, 0, 0);
            func_80125518(&r, 0, 0, 100);
            func_80164F34(t->car->obj, &t->car->pos, &r, 0x1E, 100);
            func_80125518(&r, 0, -100, 0);
            func_80164F34(t->car->obj, &t->car->pos, &r, 0x1E, 100);
            t->unk6 = 400;
        }
    } else if (t->unk6 < 0x1A4) {
        if (t->unk6 >= 0x19B) {
            if (rand() & 1) {
                w.vx = (rand() & 0x1F) - 0xF;
                w.vy = (rand() & 0x1F) - 0xF;
                w.vz = (rand() & 0x1F) - 0xF;
                func_80124CF4(&v, &t->car->pos, 0x7FF, 0x7FF, 0x7FF);
                func_8011BC6C(&v, &w, (rand() & 0x7F) + 0x32, 0x14, 0, 0);
            }
            if (rand() & 1) {
                w.vx = (rand() & 0x1F) - 0xF;
                w.vy = (rand() & 0x1F) - 0xF;
                w.vz = (rand() & 0x1F) - 0xF;
                func_80124CF4(&v, &t->car->pos, 0x7FF, 0x7FF, 0x7FF);
                func_8011BC6C(&v, &w, (rand() & 0x7F) + 0x32, 0x15, 0, 0);
            }
            if (rand() & 1) {
                w.vx = (rand() & 0x1F) - 0xF;
                w.vy = (rand() & 0x1F) - 0xF;
                w.vz = (rand() & 0x1F) - 0xF;
                func_80124CF4(&v, &t->car->pos, 0x7FF, 0x7FF, 0x7FF);
                func_8011BC6C(&v, &w, (rand() & 0x7F) + 0x32, 0x16, 0, 0);
            }
            if (rand() & 1) {
                w.vx = (rand() & 0x1F) - 0xF;
                w.vy = (rand() & 0x1F) - 0xF;
                w.vz = (rand() & 0x1F) - 0xF;
                func_80124CF4(&v, &t->car->pos, 0x7FF, 0x7FF, 0x7FF);
                func_8011BC6C(&v, &w, (rand() & 0x7F) + 0x32, 0x17, 0, 0);
            }
        }
    } else {
        t->state = 0;
        t->car->unkC = 0;
    }
}

/* the slot machine */

void func_801F66AC(Slot *s) {
    s->car = 0;
    s->model[0] = 0;
    s->model[1] = 0;
    s->model[2] = 0;
    s->unk3C = 0;
    s->unk40 = 0;
}

void func_801F66CC(Slot *s) {
    s32 i;

    if (s->car != 0) {
        s->unk5 = 0;
        s->unk4 = 0;
        s->unkA = 0;
        s->unk12 = 0;
        s->unk13 = 0;
        for (i = 0; i < 3; i++) {
            s->time[i] = 0;
            s->stop[i] = 1;
        }
        func_80125518(&s->reel[0], 0x200, 0, 0);
        func_80125518(&s->reel[1], 0, 0, 0);
        func_80125518(&s->reel[2], 0x400, 0, 0);
        func_8015A05C(&s->reel[0], &s->model[0]->mat);
        func_8015A05C(&s->reel[1], &s->model[1]->mat);
        func_8015A05C(&s->reel[2], &s->model[2]->mat);
        func_801254DC(&s->car->pos, 0x650, -0x11A8, 0xF00);
        func_80125518(&s->car->rot, 0, 0, 0);
        func_8015A05C(&s->car->rot, &s->car->mat);
    }
}

void func_801F6804(Slot *s, Model *m, s32 i) {
    s->model[i] = m;
}

void func_801F6818(Slot *s, Obj *x) {
    s->unk3C = x;
}

void func_801F6824(Slot *s, Car *car) {
    s->car = car;
    s->car->unkC = 1;
    s->car->unkD = 0;
}

void func_801F6848(Slot *s, Obj *x) {
    s->unk40 = x;
}

void func_801F6854(Slot *s) {
    s32 i;
    bool done;

    if (s->car != 0) {
        if (s->unk5 != 0) {
            func_801F6DA0(s);
            return;
        }
        s->car->rot.vz += 0x2D;
        func_8015A05C(&s->car->rot, &s->car->mat);
        if (s->unk4 != 0) {
            s->unkA++;
            for (i = 0; i < 3; i++) {
                if (s->unkA < s->time[i]) {
                    s->reel[i].vx += 0xA0 + i * 0x14;
                    func_8015A05C(&s->reel[i], &s->model[i]->mat);
                    SetSound(0x60, 0x60);
                    SetSoundPos(&D_801F9144);
                    D_801C31CC.unk4 |= 8;
                    func_8013BDCC(D_801C34F4, 0, 0);
                } else {
                    s->reel[i].vx = func_801F7358(s, s->reel[i].vx);
                    if (s->unk9 == 3) {
                        s->reel[i].vx = 0;
                    }
                    if (s->unk9 == 7) {
                        s->reel[i].vx = 0x400;
                    }
                    if (s->stop[i] != 1) {
                        SetSound(0x61, 0x61);
                        SetSoundPos(&D_801F9144);
                        func_8013BDCC(D_801C34F4, 0, 0);
                    }
                    func_8015A05C(&s->reel[i], &s->model[i]->mat);
                    s->stop[i] = 1;
                }
            }
            done = s->stop[0] != 0 && s->stop[1] != 0 && s->stop[2] != 0;
            if (done) {
                s->unk4 = 0;
                s->unkA = 0;
                func_801F740C(s);
                switch (s->unk9) {
                case 2:
                    s->pl->score += 2000;
                    break;
                case 3:
                    s->pl->score += 11000;
                    break;
                case 7:
                    s->pl->score = 0;
                    func_801F6D08(s);
                    func_8010B62C(D_801C34EC->unk6220.vals, 0x61, 0);
                    break;
                }
                if (s->unk9 >= 2 && s->unk9 <= 3) {
                    s->unk12 = 1;
                    func_801254DC(&D_801F949C, 0x650, -0x11A8, 0x898);
                    func_801544FC(D_801C34EC->unk496C, &D_801F949C, &s->pl->unk1E4);
                }
            }
        }
        if (s->unk12 != 0) {
            s->unk13++;
            SetSound(0x61, 0x61);
            D_801C31CC.pos = &D_801C3100;
            D_801C31CC.unk14 = 0x3A;
            D_801C3100.vx = D_801F9144.vx;
            D_801C3100.vy = D_801F9144.vy;
            D_801C3100.vz = D_801F9144.vz;
            D_801C31CC.unk10 = -1;
            D_801C31CC.unk4 |= 8;
            func_8013BDCC(D_801C34F4, 0, 0);
            if (s->unk13 >= 0x2D) {
                s->unk12 = 0;
                s->unk13 = 0;
                SetSound(0x1E, 0x1E);
                SetSoundPos(&s->pl->unk1E4);
                func_8013BDCC(D_801C34F4, 0, 0);
            }
        }
    }
}

void func_801F6D08(Slot *s) {
    s->unk5 = 1;
    s->unkA = 0;
    func_8013CAE0(D_801C34F4, 0xF, &D_801F9138);
    func_8011BC6C(&D_801F9138, 0, 100, 0x49, 0, 0);
    func_8011BC6C(&s->pl->unk1E4, 0, 0x1E, 0x49, 0, 0);
    func_80148A00(s->pl, 4);
}

void func_801F6DA0(Slot *s) {
    Vec3 v;
    SVECTOR r = { 0, 0, 100 };

    if (s->unkA++ < 0x96) {
        s->car->rot.vz += 0x2D;
        func_8015A05C(&s->car->rot, &s->car->mat);
        if (!(rand() & 3)) {
            func_80124CF4(&v, &D_801F9144, 0xFF, 0xFF, 0x1FF);
            if (rand() & 1) {
                func_8013CAE0(D_801C34F4, 0xE, &v);
                func_8011BC6C(&v, 0, 0x32, 0x48, 0, 0);
            } else {
                func_8013CAE0(D_801C34F4, 0xF, &v);
                func_8011BC6C(&v, 0, 0x64, 0x48, 0, 0);
            }
        }
        if (!(rand() & 3)) {
            func_80124CF4(&v, &D_801F9138, 0x1FF, 0xFF, 0x7F);
            if (rand() & 1) {
                func_8013CAE0(D_801C34F4, 0xE, &v);
                func_8011BC6C(&v, 0, 0x1E, 0x48, 0, 0);
            } else {
                func_8013CAE0(D_801C34F4, 0xF, &v);
                func_8011BC6C(&v, 0, 0x3C, 0x48, 0, 0);
            }
        }
    } else {
        if (s->unkA == 0xFA) {
            s32 i;

            s->unkA = 0;
            SetSoundId(0x11);
            SetSoundPos(&s->car->pos);
            func_8013BDCC(D_801C34F4, 0, 0);
            for (i = 0; i < 10; i++) {
                func_80124CF4(&v, &s->car->pos, 0x400, 0x400, 0x1FF);
                func_8011BC6C(&v, 0, (rand() & 0x7F) + 0x12C, 4, 0, 0);
            }
            func_8011BC6C(&s->car->pos, 0, 100, 7, 0, 0);
            func_8011BC6C(&s->car->pos, 0, 100, 0xE, 0, 0);
            func_80164F34(s->car->obj, &s->car->pos, &r, 100, 200);
            s->car->unkC = 0;
            s->car = 0;
        }
        if (s->unkA == 0x97) {
            func_8016D6BC(s->unk40, 1);
            SetSoundId(0x11);
            SetSoundPos(&s->car->pos);
            func_8013BDCC(D_801C34F4, 0, 0);
            func_8011D704(&s->car->pos);
            func_80164F34(s->unk3C, &D_801F9138, &r, 0x14, 100);
            func_8011BC6C(&D_801F9138, 0, 0x32, 0x18, 200, 1);
        }
        s->car->pos.vx += 0x100;
        s->car->pos.vy += 0x60;
        s->car->pos.vz += 0x30;
        s->car->rot.vz += 0xE3;
        func_8015A05C(&s->car->rot, &s->car->mat);
    }
}

static inline s32 Gap(void) {
    return (rand() & 0x1F) + 0x14;
}

void func_801F71E8(Slot *s, Player *pl) {
    bool go = s->unk4 == 0 && pl->score > 1000;

    if (go) {
        s->unk4 = 1;
        s->pl = pl;
        s->pl->score -= 1000;
        s->time[0] = (rand() + 0x3C) & 0x3F;
        s->time[1] = s->time[0] + Gap();
        s->time[2] = s->time[1] + Gap();
        s->stop[0] = 0;
        s->stop[1] = 0;
        s->stop[2] = 0;
        s->unk9 = rand() & 7;
        func_801254DC(&D_801F94AC, 0x650, -0x11A8, 0x898);
        func_801544FC(D_801C34EC->unk496C, &pl->unk1E4, &D_801F94AC);
    } else if (pl->score <= 1000) {
        func_8010B62C(D_801C34EC->unk6220.vals, 0x60, 0);
        SetSound(0x1D, 0x1D);
        func_8013BDCC(D_801C34F4, 0, 0);
    }
}

s16 func_801F7358(Slot *s, s16 ang) {
    func_801640EC(&ang);
    if (ang > 0) {
        if (ang < 0xFA) {
            ang = 0;
        } else if (ang < 0x2FA) {
            ang = 0x200;
        } else if (ang < 0x4FA) {
            ang = 0x400;
        } else if (ang < 0x6FA) {
            ang = 0x600;
        } else {
            ang = 0x800;
        }
    } else if (ang > -0xFA) {
        ang = 0;
    } else if (ang > -0x2FA) {
        ang = -0x200;
    } else if (ang > -0x4FA) {
        ang = -0x400;
    } else if (ang > -0x6FA) {
        ang = -0x600;
    } else {
        ang = 0x800;
    }
    return ang;
}

#ifdef NON_MATCHING
/* score 29: the target walks the reels with an end pointer, and tests a == 3, 2, 1 one at a time */
static inline bool IsEven(SVECTOR *r) {
    return r->vx == 0 || r->vx == 0x600 || r->vx == -0x400;
}

static inline bool IsOdd(SVECTOR *r) {
    return r->vx == 0x400 || r->vx == -0x600 || r->vx == -0x200;
}

void func_801F740C(Slot *s) {
    s32 a = 0;
    s32 b = 0;
    SVECTOR *r;

    for (r = s->reel; r < &s->reel[3]; r++) {
        if (IsEven(r)) {
            a++;
        }
        if (IsOdd(r)) {
            b++;
        }
    }
    if (a == 3 || a == 2 || a == 1) {
        s->unk9 = a;
    } else {
        s->unk9 = 0;
    }
    if (b == 3) {
        s->unk9 = 7;
    }
}
#else
INCLUDE_ASM("asm/vegas/nonmatchings/vegas", func_801F740C);
#endif

/* the racers */

void func_801F7538(void) {
    s32 i;

    for (i = 0; i < 2; i++) {
        func_801F7778(&D_801F94B8[i], i);
    }
    func_8013CEA0(D_801F9BC8, 0x22);
    D_801F9BE8[0].vx = 0xFD0;
    D_801F9BE8[0].vy = 0x160;
    D_801F9BE8[0].vz = 0x4A8;
    D_801F9BE8[1].vx = 0x1368;
    D_801F9BE8[1].vy = 0x148;
    D_801F9BE8[1].vz = 0x4A8;
    D_801F9BE8[2].vx = 0x1758;
    D_801F9BE8[2].vy = 0x160;
    D_801F9BE8[2].vz = 0x4A8;
    D_801F9BE8[3].vx = 0x1BA0;
    D_801F9BE8[3].vy = 0x168;
    D_801F9BE8[3].vz = 0x4A8;
}

void func_801F75EC(Obj *obj, s32 kind) {
    s32 idx = obj->hdr.f.unk2 - 1;

    func_801F77A0(&D_801F94B8[idx], obj, kind);
}

void func_801F763C(void) {
    s32 i;
    s32 best;
    s32 min;
    s32 d;

    for (i = 0; i < 2; i++) {
        func_801F7910(&D_801F94B8[i]);
    }
    func_8013CF68(D_801F9BC8);
    best = 0;
    min = -1;
    for (i = 0; i < 4; i++) {
        d = func_8013C568(D_801C34F4, &D_801F9BE8[i]);
        if (d < min || min == -1) {
            min = d;
            best = i;
        }
    }
    SetSound(0x27, 0x2A);
    D_801C31CC.unk18 = 0x23;
    SetSoundPos(&D_801F9BE8[best]);
    func_8013BDCC(D_801C34F4, 0, 0);
}

void func_801F7778(Racer *rc, s32 idx) {
    rc->idx = idx;
    rc->car2 = 0;
    rc->unk32C = 0;
    rc->unk330 = 0;
    rc->unk334 = 0;
    rc->unk338 = 0;
    rc->unk33C = 0;
    rc->unk37C = 0;
}

void func_801F77A0(Racer *rc, Obj *obj, s32 kind) {
    bool ready;

    switch (kind) {
    case 0x14A:
        rc->car2 = func_80114368(obj);
        D_801F9BC0[rc->idx] = func_8012A0B8(D_801C34F0, 2, &D_801F94B8[rc->idx], &rc->car2->pos);
        break;
    case 0x14B:
        rc->unk32C = obj;
        break;
    case 0x14C:
        rc->unk330 = (Model *)obj;
        break;
    case 0x14E:
        rc->unk334 = (Model *)obj;
        break;
    case 0x14D:
        rc->unk338 = (Model *)obj;
        break;
    case 0x14F:
        rc->unk33C = (Model *)obj;
        break;
    }
    ready = rc->car2 != 0 && rc->unk32C != 0 && rc->unk330 != 0 && rc->unk334 != 0 && rc->unk338 != 0 && rc->unk33C != 0;
    if (ready) {
        rc->car2->unkC = 0;
        rc->unk35C = 300;
    }
}

static inline void Shoot(Game *g, s32 type, Vec3 *pos, SVECTOR *rot, s32 kind, s32 owner) {
    func_8014A344(g->unk496C, type, pos, rot, 0, kind, owner, 0);
}

static inline s32 Frames(void) {
    return func_80178A1C() * 195;
}

void func_801F7910(Racer *rc) {
    Vec3 a;
    Vec3 b;
    SVECTOR r;
    s32 id;
    s32 d;
    s32 t;
    s32 u;
    s32 moving;
    s32 dz;
    Vec3 *pt;
    Driver *dr;

    if (rc->unk35C != 0) {
        rc->unk35C -= func_80178A1C();
        if (rc->unk35C <= 0) {
            s32 delay;

            rc->unk35C = 0;
            rc->unk37C = 1;
            rc->car2->unkC = 1;
            rc->unk37F = 0;
            rc->unk381 = 0;
            rc->unk374 = 0;
            rc->unk376 = 0;
            rc->unk378 = 0;
            rc->unk36C = 0;
            rc->unk34C = 0;
            rc->unk350 = rc->car2->rot.vz;
            func_80125518(&rc->unk318, 0, 0, 0);
            func_80125518(&rc->unk320, 0, 0, 0);
            if (rc->unk32C != 0) {
                rc->unk32C->state = 0;
            }
            if (rc->idx == 0) {
                delay = 0x1D;
            } else {
                delay = 0x1C;
            }
            func_80116204(rc, rc->car2, D_801C34EC->unk3C44, 0x14A, D_801F9BC0[rc->idx], delay);
            rc->car2->unk48 = 1;
            func_80125518(&rc->car2->unk4C, 0, rc->unk2EA, 0);
            pt = &rc->path->pts[rc->unk58].pos;
            rc->unk348 = pt->vz;
            func_801F903C(rc, 0);
            rc->unk340 = 0xEE;
            rc->unk344 = 0x9F;
        }
    } else if (rc->unk37C != 0) {
        if (rc->car2->unkC != 0) {
            dz = rc->car->pos.vz - rc->unk348;
            if (dz < -40) {
                func_801683EC(rc->car2, &rc->contact, 1, &rc->car2->mat, &rc->car2->pos);
                if (rc->contact.hit) {
                    Focus *f = &D_801C34EC->focus;
                    bool hit = rc->unk2FE == 0 && func_80124A94(D_801C34EC, f->unk18, &id) != 0;

                    if (hit) {
                        rc->unk2FE += 2;
                        func_8010FCF0(func_801244FC(D_801C34EC, id), rc->unk2C4);
                    } else if (rc->unk2E0 <= 0) {
                        func_801174C8(rc, 0);
                        rc->unk37C = 0;
                        rc->unk35C = 600;
                    }
                }
            }
        }
        func_8013CEBC(D_801F9BC8, &rc->car2->pos, 0);
        if (rc->unk2E0 <= 0) {
            if (rc->car2->unkC != 0) {
                s16 dt;
                bool fall = rc->unk32C != 0 && rc->unk32C->state == 0;

                if (fall) {
                    rc->car2->unkC = 1;
                    rc->unk2AC = 0;
                    rc->unk32C->state = 1;
                    rc->unk300 = 1;
                    rc->unk340 *= 2;
                    rc->unk344 *= 2;
                    rc->unk294 = 0x400 - (rand() & 0x7FF);
                    rc->unk2B8 = 3;
                }
                dt = func_80178A1C();
                rc->unk2B4 = rc->unk2B8 * dt + ((func_80178A1C() * -(rc->unk2AC * 18) * rc->unk2AC) >> 12);
                rc->car2->pos.vz += rc->unk2B4;
                if (rc->unk280 >> 2 < rc->unk278) {
                    rc->unk278 -= rc->unk274 >> 2;
                    if (rc->unk278 < 0) {
                        rc->unk278 = 0;
                    }
                }
                rc->unk2AC++;
                if ((rc->unk294 < 0 ? -rc->unk294 : rc->unk294) < 500) {
                    if (rc->unk294 > 0) {
                        t = 3000;
                    } else {
                        t = -3000;
                    }
                    rc->unk2A0 = func_80176CBC(rc->unk2A0, t, 1);
                    rc->car2->rot.vx = func_80176CBC(rc->car2->rot.vx, 0x2AA, 1);
                    rc->unk300 = 0;
                } else {
                    rc->unk298 = func_80176CBC(rc->unk298, rc->unk294, 1);
                    if (rc->unk2AC < 50) {
                        rc->car2->rot.vx = func_80176CBC(rc->car2->rot.vx, -0xAA, 3);
                        if (rc->unk298 > 0) {
                            rc->rot.vz += 0x16;
                        } else {
                            rc->rot.vz -= 0x16;
                        }
                        func_8015A05C(&rc->rot, &rc->mat);
                    } else {
                        rc->car2->rot.vx = func_80176CBC(rc->car2->rot.vx, 0x200, 1);
                    }
                }
                func_801181F0(rc);
                if (rc->unk340 != 0) {
                    rc->unk340 -= 3;
                    if (rc->unk340 < 0) {
                        rc->unk340 = 0;
                    }
                }
                if (rc->unk344 != 0) {
                    rc->unk344 -= 2;
                    if (rc->unk344 < 0) {
                        rc->unk344 = 0;
                    }
                }
            } else {
                rc->unk37C = 0;
                rc->unk35C = 600;
            }
        } else {
            if (rc->unk2E0 < 5) {
                rc->unk2E0 = 5;
            }
            rc->unk360 += func_80178A1C();
            moving = rc->unk66;
            if (rc->mode == 1) {
                if (rc->timer >> 2 < rc->unk360) {
                    if (func_80122F24(D_801C34EC, &rc->car2->pos, 0x960, &d)) {
                        rc->unk360 = rc->timer + 1;
                    }
                }
                if (rc->unk360 > rc->timer) {
                    dr = func_8012468C(D_801C34EC, &rc->car2->pos, rc->target);

                    if (dr != 0) {
                        rc->target = dr->target;
                        func_801F903C(rc, 2);
                    } else {
                        rc->target = 0;
                        func_801F903C(rc, 0);
                    }
                }
                func_800FECB4(rc->path, &rc->car2->pos, rc->unk58, rc->unk8);
                rc->car2->rot.vz = func_80176C1C(rc->car2->rot.vz, rc->unk1C, 1);
                if (rc->car2->rot.vx != 0) {
                    rc->car2->rot.vx = func_80176C1C(rc->car2->rot.vx, 0, 1);
                }
                if (rc->car2->rot.vy != 0) {
                    rc->car2->rot.vy = func_80176C1C(rc->car2->rot.vy, 0, 1);
                }
                if (rc->unk298 != 0) {
                    rc->unk298 = func_80176CBC(rc->unk298, 0, 5);
                }
                if (rc->unk29C != 0) {
                    rc->unk29C = func_80176CBC(rc->unk29C, 0, 5);
                }
                rc->unk376 = 0;
                rc->unk378 = 0;
                rc->unk374 = 0;
                if (rc->unk278 != 0) {
                    rc->unk278 -= rc->unk274;
                    if (rc->unk278 < 0) {
                        rc->unk278 = 0;
                    }
                } else if (rc->car2->pos.vz < 1000) {
                    rc->car2->pos.vz += 4;
                }
                func_801181F0(rc);
            } else {
                func_80125464(&rc->car2->rot, &rc->rot);
                func_80125490(&rc->car2->mat, &rc->mat);
                if (rc->mode == 2) {
                    d = 0x7FFF;
                    u = 0x800;
                    if (rc->unk360 < rc->timer) {
                        t = func_8015A62C(rc->target->pos.vx - rc->car2->pos.vx, rc->target->pos.vy - rc->car2->pos.vy);
                        t = rc->car2->rot.vz - t;
                        func_8016408C(&t);
                        if ((t < 0 ? -t : t) < 0x200) {
                            func_801241AC(&rc->car2->pos, rc->unk278 >> 6, rc->target, &a);
                            func_80125050(&rc->car2->pos, &a, &b);
                            u = func_8015A62C(a.vx - rc->car2->pos.vx, a.vy - rc->car2->pos.vy);
                            u = rc->rot.vz - u;
                            func_8016408C(&u);
                            if (rc->unk37F != 0) {
                                u >>= 2;
                            }
                            if ((u < 0 ? -u : u) < 0x155 || (t < 0 ? -t : t) < 0x155) {
                                s32 d2;

                                d = func_801250C8(&rc->car2->pos, &a);
                                d2 = func_801250C8(&rc->car2->pos, &rc->target->pos);
                                if (d2 < d) {
                                    d = d2;
                                }
                            }
                            if (rc->unk37F != 0) {
                                if (rc->unk37E == 0) {
                                    if (rc->unk370 != 0) {
                                        rc->unk1C = func_8015A62C(rc->target->pos.vx - rc->car2->pos.vx, rc->target->pos.vy - rc->car2->pos.vy);
                                        t = rc->unk1C - rc->car2->rot.vz;
                                        if ((t < 0 ? -t : t) < 0x22) {
                                            rc->car2->rot.vz = rc->car2->rot.vz + t;
                                        } else if (t > 0) {
                                            rc->car2->rot.vz += 0x22;
                                        } else {
                                            rc->car2->rot.vz -= 0x22;
                                        }
                                        rc->unk370--;
                                        if (rc->unk370 <= 0) {
                                            func_80125130(&b, &a);
                                            t = rc->car2->rot.vx - a.vx;
                                            func_8016408C(&t);
                                            if ((t < 0 ? -t : t) < 0x71) {
                                                b.vx = 0;
                                                b.vy = 0x50;
                                                b.vz = 0;
                                                func_8016F740(&rc->car2->mat, &b, &a);
                                                func_80124FC8(&a, &rc->car2->pos, &a);
                                                func_80124FC8(&a, &rc->unk248, &a);
                                                Shoot(D_801C34EC, 7, &a, &rc->car2->rot, rc->unk2C0, rc->unk2C4);
                                                rc->unk37E = 1;
                                                rc->unk360 *= 2;
                                            }
                                        }
                                    } else if ((u < 0 ? -u : u) < 0xE3) {
                                        rc->unk370 = 5;
                                    }
                                }
                            }
                        }
                    }
                    dz = rc->car->pos.vz - rc->unk348;
                    if (d < 0xAF0) {
                        if (dz > 40) {
                            rc->unk1E = ((dz / 8) << 12) / 360;
                            if (rc->unk1E > 0x155) {
                                rc->unk1E = 0x155;
                            }
                        } else {
                            rc->unk1E = 0;
                            if (dz < 0) {
                                rc->car2->pos.vz = rc->unk348;
                            }
                        }
                        if (d < 0x640) {
                            rc->unk37F = 1;
                        }
                    } else if (dz < 0) {
                        rc->car2->pos.vz = rc->unk348;
                    }
                    if (rc->unk37F != 0) {
                        if (d > 0x960) {
                            rc->unk37F = 0;
                            rc->unk27C = 0x3C;
                            func_80117F80(rc);
                            if (rc->unk360 < rc->timer - 180) {
                                rc->unk360 = rc->timer - 180;
                            }
                            pt = &rc->path->pts[rc->unk58].pos;
                            if (rc->unk360 < rc->timer - 180) {
                                rc->unk360 = rc->timer - 180;
                            }
                        } else {
                            if (rc->unk36C != 0) {
                                rc->unk36C -= func_80178A1C();
                                if (rc->unk36C < 0) {
                                    rc->unk36C = 0;
                                }
                            } else {
                                func_80125050(&rc->car2->pos, &rc->target->pos, &b);
                                func_80125130(&b, &a);
                                r.vx = rc->unk37A = func_80176C1C(rc->unk37A, a.vx, 3);
                                r.vy = 0;
                                r.vz = rc->car2->rot.vz + rc->unk374;
                                func_801640EC(&r.vz);
                                if (rc->unk380 != 0) {
                                    b.vx = -0x18;
                                } else {
                                    b.vx = 0x18;
                                }
                                rc->unk380 = rc->unk380 == 0;
                                b.vy = 0;
                                b.vz = 0;
                                func_8016F740(&rc->car2->mat, &b, &a);
                                func_80124FC8(&a, &rc->car2->pos, &a);
                                Shoot(D_801C34EC, 8, &a, &r, rc->unk2C0, rc->unk2C4);
                                rc->unk36C = 7;
                            }
                            rc->unk280 = func_80123694(D_801C34EC, rc->target) << 6;
                            if (rc->unk27C * Frames() / 1000 << 6 < rc->unk280) {
                                rc->unk280 = rc->unk27C * Frames() / 1000 << 6;
                            } else if (rc->unk280 < func_80178A1C() * 5850 / 1000 << 6) {
                                rc->unk280 = func_80178A1C() * 5850 / 1000 << 6;
                            }
                            if (rc->unk278 > rc->unk280) {
                                rc->unk278 -= rc->unk274;
                            } else if (rc->unk278 < rc->unk280) {
                                rc->unk278 += rc->unk274;
                            }
                        }
                    }
                    rc->car2->rot.vx = func_80176C1C(rc->car2->rot.vx, rc->unk1E, 3);
                    func_80100630(rc);
                    if (rc->unk37F == 0) {
                        if (rc->unk360 > rc->timer && moving) {
                            if (rc->unk66 == 0) {
                                if (rc->unk381 != 0) {
                                    dr = func_8012468C(D_801C34EC, &rc->car2->pos, 0);
                                } else {
                                    dr = 0;
                                }
                                if (dr != 0) {
                                    if (rc->unk37E == 0) {
                                        u = func_8015A62C(rc->target->pos.vx - rc->car2->pos.vx, rc->target->pos.vy - rc->car2->pos.vy);
                                        u = rc->car2->rot.vz - u;
                                        func_8016408C(&u);
                                        if ((u < 0 ? -u : u) > 0x400) {
                                            func_800FFB58(rc, rc->unk5A);
                                            rc->unk66 = 1;
                                            func_800FF9C8(rc);
                                        }
                                    }
                                    rc->target = dr->target;
                                    func_801F903C(rc, 2);
                                } else {
                                    rc->target = 0;
                                    func_801F903C(rc, 0);
                                }
                            }
                        }
                    }
                } else {
                    func_80100630(rc);
                    if (rc->unk360 > rc->timer && moving) {
                        if (rc->unk66 == 0) {
                            dr = func_8012468C(D_801C34EC, &rc->car2->pos, rc->target);

                            if (dr != 0) {
                                rc->target = dr->target;
                                func_801F903C(rc, 2);
                            } else {
                                rc->target = 0;
                                func_801F903C(rc, 1);
                            }
                        }
                    }
                }
                {
                    bool swerve = rc->unk66 != 0 && rc->unk67 != 0;
                    bool slow;

                    if (swerve) {
                        t = -0x71;
                    } else if (rc->unk37F != 0) {
                        func_80125050(&rc->car2->pos, &rc->target->pos, &b);
                        func_80125130(&b, &a);
                        t = a.vx;
                    } else if (rc->unk278 > rc->unk280) {
                        t = 0x71;
                    } else {
                        t = 0x1C7 - rc->unk278 * 0x155 / rc->unk280;
                    }
                    rc->unk376 = func_80176C1C(rc->unk376, t, 3);
                    u = rc->car2->rot.vz - rc->unk1C;
                    func_8016408C(&u);
                    t = u * 0x2AA / 1024;
                    if (t > 0x2AA) {
                        t = 0x2AA;
                    } else if (t < -0x2AA) {
                        t = -0x2AA;
                    }
                    slow = rc->unk67 != 0 && rc->unk280 != 0 && rc->unk278 < rc->unk280;
                    if (slow) {
                        t = t * rc->unk278 / rc->unk280;
                    }
                    rc->unk378 = func_80176C1C(rc->unk378, t, 3);
                    if (rc->unk37F != 0) {
                        t = func_8015A62C(rc->target->pos.vx - rc->car2->pos.vx, rc->target->pos.vy - rc->car2->pos.vy) - rc->car2->rot.vz;
                        func_8016408C(&t);
                    } else {
                        t = 0;
                    }
                    rc->unk374 = func_80176C1C(rc->unk374, t, 3);
                    rc->car2->rot.vx += rc->unk376;
                    rc->car2->rot.vy += rc->unk378;
                    rc->car2->rot.vz += rc->unk374;
                }
            }
            func_8015A05C(&rc->car2->rot, &rc->car2->mat);
            if (moving && rc->unk66 == 0) {
                pt = &rc->path->pts[rc->unk58].pos;
                rc->unk348 = pt->vz - 400;
                rc->unk34C = 0;
            }
        }
        rc->unk350 = rc->car2->rot.vz;
        rc->unk318.vz += rc->unk340;
        func_801640EC(&rc->unk318.vz);
        if (rc->unk32C != 0) {
            if (rc->unk32C->state) {
                func_8015A05C(&rc->unk318, &rc->unk334->mat);
            } else {
                func_8015A05C(&rc->unk318, &rc->unk330->mat);
            }
            rc->unk320.vx += rc->unk344;
            func_801640EC(&rc->unk320.vx);
            if (rc->unk32C->state) {
                func_8015A05C(&rc->unk320, &rc->unk33C->mat);
            } else {
                func_8015A05C(&rc->unk320, &rc->unk338->mat);
            }
        }
    }
}

void func_801F903C(Racer *rc, s32 mode) {
    rc->mode = mode;
    if (rc->mode == 2) {
        rc->unk54 = 0x12;
        rc->timer = 600;
        rc->unk27C = 0x52;
        func_80117F80(rc);
        rc->unk37E = 0;
        rc->unk370 = 0;
        rc->unk37F = 0;
        rc->dest = &rc->target->pos;
        rc->unk37A = 0xE3;
    } else {
        if (rc->mode == 1) {
            rc->timer = 0x4B0;
        } else {
            rc->timer = 0xE10;
        }
        if (rc->unk381 != 0) {
            rc->timer = 0xA8C;
        }
        rc->unk27C = (rand() & 0x1F) + 0x32;
        func_80117F80(rc);
        rc->unk54 = 0xF;
    }
    rc->unk360 = 0;
    if (rc->unk381 == 0) {
        rc->timer += rand() & 0x3FF;
    }
}
}
