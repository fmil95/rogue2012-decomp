#include "game.h"

/* DC.BIN: Washington DC level overlay */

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
    u8 pad8[0x10 - 0x8];
    s32 unk10;
    u8 pad14[0x1C - 0x14];
    s16 type;
    u8 pad1E[0x22 - 0x1E];
    s16 id;
    u8 pad24[0x188 - 0x24];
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
s32 func_8011BC6C(Vec3 *, Vec3 *, s32, s32, s32, s32);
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
void func_8012A154(s32, SVECTOR *, s32, s32, s32, s32);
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


void func_801F8050(Racer *rc, s32 idx);
void func_801F8078(Racer *rc, Obj *obj, s32 kind);
void func_801F81E8(Racer *rc);
void func_801F9924(Racer *rc, s32 mode);

extern const s32 D_801F5410 = 4; /* overlay id */

Vec3 D_801FA6B4 = { 0, -0x4290, 0x1A8 };
Vec3 D_801FA6C0 = { 0, 0, 0x28 };
SVECTOR D_801FA6CC = { 0, 0, 100 };
s32 D_801FA6D4 = 0;
Vec3 D_801FA6D8 = { 0, 0, 0 };
Vec3 D_801FA6E4 = { 0, -0x1D00, 0xC0 };
Vec3 D_801FA6F0 = { 0, -0x1D00, 0xC0 };
Vec3 D_801FA6FC = { 0, -0x1D00, 0xC0 };
Vec3 D_801FA708 = { 0, -0x1D00, 0xC0 };
Vec3 D_801FA714 = { 0, 0, 0 };
Vec3 D_801FA720 = { 0, 0, 0 };

Racer D_801FA72C[3];
s32 D_801FB1B8; /* unreferenced */
s32 D_801FB1BC[4];
u8 D_801FB1CC[0x1C];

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


/* the dropped car */

struct Drop : Listener {
    u8 unk4;
    u8 pad5[3];
    s32 vel;
    Obj *obj;
    Obj *unk10;
    Car *car;
    Player *pl;
};

typedef struct Particle {
    u8 pad0[0xC];
    s32 unkC;
    s32 unk10;
    s32 unk14;
    u8 pad18[0x33 - 0x18];
    u8 unk33;
    u8 unk34;
    u8 unk35;
    u8 unk36;
    u8 unk37;
    u8 unk38;
} Particle;

void func_8011B7D4(Vec3 *, s32, s32);
Particle *func_8011D40C(Vec3 *, s32, Car *, s32);
void func_801F55C8(Drop *d, s32 arg1, s32 arg2, s32 arg3);

static inline void SetSoundId(s32 id) {
    D_801C31CC.id = id;
}

void func_801F5460(Drop *d) {
    d->obj = 0;
    d->unk10 = 0;
    d->car = 0;
    d->pl = 0;
}

void func_801F5478(Drop *d) {
    if (d->car != 0) {
        d->unk4 = 0;
        func_8012376C(D_801C34EC, d->car, 0);
        func_801254DC(&d->car->pos, 0, -0x4290, 0x1D0);
        func_80125518(&d->car->rot, 0, 0, 0);
        func_8015A05C(&d->car->rot, &d->car->mat);
    }
}

void func_801F5500(Drop *d, Obj *obj) {
    d->obj = obj;
    func_8016D6BC(d->obj, 0);
    d->obj->hdr.f.unk2 = func_8012A0B8(D_801C34F0, 0xE, d, &D_801FA6B4);
    d->unk10 = d->obj->unk14;
}

void func_801F556C(Drop *d, Car *car) {
    d->car = car;
    d->car->unkC = 0;
    d->car->unkD = 1;
    d->car->unkC = 0;
    d->car->unk48 = 1;
    func_80125518(&d->car->unk4C, 0, 0, 0);
}

/* the focus pointer and the ofs address swap registers (s3/s4) */
#ifdef NON_MATCHING
void func_801F55C8(Drop *d, s32 arg1, s32 arg2, s32 arg3) {
    SVECTOR ofs = { 0, 0, 100 };
    Vec3 vel = { 0 };
    Focus *focus;
    s32 id;
    s32 state;

    focus = &D_801C34EC->focus;
    if (func_80124A94(D_801C34EC, focus->unk18, &id)) {
        state = D_801C34EC->focus.unk24[id];
        if (state == 1) {
            d->pl = func_801244FC(D_801C34EC, id);
            if (d->unk4 == 0) {
                d->unk4 = state;
                func_8013CAE0(D_801C34F4, 0xE, &d->car->pos);
                func_8011BC6C(&d->car->pos, &vel, 0x28, 0x49, 0, 0);
                func_80164F34(d->unk10, &d->car->pos, &ofs, -0x1E, 0x3C);
                func_8016D6BC(d->obj, 1);
                d->car->obj->hdr.f.unk2 = d->obj->hdr.f.unk2;
                d->car->unkC = state;
                if (d->pl != 0) {
                    if (d->pl->unk82A) {
                        d->pl->score += 1000;
                    } else {
                        d->pl->score += 500;
                    }
                    func_801544FC(D_801C34EC->unk496C, &d->car->pos, &d->pl->unk1E4);
                }
            } else {
                bool hit;

                d->unk4 = 0;
                func_8013CAE0(D_801C34F4, 0xF, &d->car->pos);
                func_8011BC6C(&d->car->pos, &vel, 0x14, 0x49, 0, 0);
                func_80164F34(d->car->obj, &d->car->pos, &ofs, -0x1E, 0x3C);
                d->car->unkC = 0;
                hit = focus->unk10 != 0 && d->pl != 0;
                if (hit) {
                    if (d->pl->unk82A) {
                        d->pl->score += 1000;
                    } else {
                        d->pl->score += 500;
                    }
                    func_801544FC(D_801C34EC->unk496C, &d->car->pos, &d->pl->unk1E4);
                }
            }
        }
    }
}
#else
INCLUDE_ASM("asm/dc/nonmatchings/dc", func_801F55C8);
#endif

void func_801F5868(Drop *d) {
    Contact c;
    SVECTOR ofs = { 0, 0, 10 };
    Car *to;
    Focus *f;

    d->car->rot.vx += 300;
    to = d->pl->unk738;
    d->car->rot.vz = func_80176C1C(d->car->rot.vz, func_8015A62C(to->pos.vx - d->car->pos.vx, to->pos.vy - d->car->pos.vy), 3);
    func_8015A05C(&d->car->rot, &d->car->mat);
    d->car->pos.vx = func_80176CBC(d->car->pos.vx, d->pl->unk738->pos.vx, 3);
    d->car->pos.vy = func_80176CBC(d->car->pos.vy, d->pl->unk738->pos.vy, 3);
    d->car->pos.vz += d->vel;
    d->vel -= 4;
    func_801683EC(d->car, &c, 1, &d->car->mat, &d->car->pos);
    if (c.type == 8) {
        c.hit = 0;
    }
    if (c.hit) {
        if (c.id == d->pl->unk7C0) {
            bool fresh = d->pl->unk88 == 0 && d->pl->unk8B == 0 && d->pl->unk7D == 0;

            if (fresh) {
                d->pl->unk88 = 1;
                d->pl->unk182 = 0;
                d->pl->unk740 = func_8011D40C(&d->pl->unk244, 200, d->pl->unk738, 0x44);
                d->pl->unk740->unkC = 0;
                d->pl->unk740->unk10 = 0;
                d->pl->unk740->unk14 = 4;
                d->pl->unk740->unk33 = 3;
                d->pl->unk740->unk34 = 10;
                d->pl->unk740->unk35 = 0;
                d->pl->unk740->unk36 = 0;
                d->pl->unk740->unk37 = 2;
                d->pl->unk740->unk38 = 0;
            }
            func_80148A00(d->pl, 3);
            f = func_80124CBC(D_801C34EC);
            f->unk14 = 0;
            f->pos = &d->car->pos;
            f->unk18 = 0;
            f->unk10 = 0;
            f->unk20 = 0;
            f->unk21 = 0;
            func_8012A154(D_801C34F0, &ofs, 10, 0xE, d->pl->unk7C4, 0);
        } else {
            if (c.unk10 < -0x800) {
                d->vel = 0x28;
                if (c.type == 2) {
                    SetSoundId(0xC);
                    SetSoundPos(&d->car->pos);
                    func_8013BDCC(D_801C34F4, 0, 0);
                    func_8011B7D4(&d->car->pos, 6, 0x2E);
                } else {
                    SetSoundId(0x23);
                    D_801C31CC.idx = rand();
                    SetSoundPos(&d->car->pos);
                    func_8013BDCC(D_801C34F4, 0, 0);
                }
                return;
            }
            f = func_80124CBC(D_801C34EC);
        }
        f->unk18 = d->pl->unk7C4;
        func_801F55C8(d, 0, 0, 0);
    }
}
/* the helicopter */

struct Heli : Listener {
    u8 unk4; /* shot down */
    s8 hp;
    s8 unk6; /* times shot down */
    s8 wp;
    s16 unk8; /* landing time */
    u8 padA[2];
    Vec3 wps[4];
    Vec3 vel;
    SVECTOR unk48;
    SVECTOR rot;
    MATRIX mat;
    SVECTOR unk78; /* rotors */
    SVECTOR unk80;
    SVECTOR unk88;
    SVECTOR unk90;
    Car *car;
    Car *shadow;
    Obj *unkA0;
    Model *unkA4;
    Model *unkA8;
    Model *unkAC;
    Model *unkB0;
};

#define ABS(x) ((x) < 0 ? -(x) : (x))

void func_80125504(SVECTOR *);
void func_801F66D8(Heli *h);
Vec3 *func_801F674C(Heli *h, s8 i);
void func_801F69D8(Heli *h);
void func_801F6CAC(Heli *h);

void func_801F5CD0(Heli *h) {
    h->car = 0;
    h->unkA0 = 0;
    h->unkA4 = 0;
    h->unkA8 = 0;
    h->unkAC = 0;
    h->unkB0 = 0;
}

void func_801F5CF0(Heli *h) {
    if (h->car != 0) {
        h->unk4 = 0;
        h->hp = 0x28;
        h->unk6 = 0;
        func_801254DC(&h->vel, 0, func_80178A1C() * 15600 / 1000, 0);
        func_80125504(&h->unk48);
        func_80125504(&h->rot);
        func_80125504(&h->unk78);
        func_80125504(&h->unk80);
        func_8012376C(D_801C34EC, h->car, 1);
        func_801254DC(&h->car->pos, -0x3840, 0x960, 0x420);
        func_80125518(&h->car->rot, 0, 0, -0x400);
        h->wp = 0;
        func_8015A05C(&h->car->rot, &h->car->mat);
        func_8015A05C(&h->rot, &h->mat);
        func_801254DC(&h->wps[0], -0x39D0, -0x2B20, 0x438);
        func_801254DC(&h->wps[1], -0xB68, -0x1C20, 0x438);
        func_801254DC(&h->wps[2], -0x1978, -0x1B08, 0x20);
        func_801254DC(&h->wps[3], -0x3840, -0x960, 0x438);
    }
}

void func_801F5E5C(Heli *h, Car *car) {
    h->car = car;
    h->car->unkC = 1;
    h->car->unkD = 1;
    h->car->obj->hdr.f.unk2 = func_8012A0B8(D_801C34F0, 0x11, h, &h->car->pos);
}

void func_801F5EC4(Heli *h, Obj *obj) {
    h->unkA0 = obj;
}

void func_801F5ED0(Heli *h, Obj *obj) {
    if (obj->hdr.f.unk2 == 1) {
        h->unkA4 = (Model *)obj;
    } else {
        h->unkAC = (Model *)obj;
    }
}

void func_801F5EF8(Heli *h, Obj *obj) {
    if (obj->hdr.f.unk2 == 1) {
        h->unkA8 = (Model *)obj;
    } else {
        h->unkB0 = (Model *)obj;
    }
}

void func_801F5F20(Heli *h, Car *car) {
    h->shadow = car;
    h->shadow->unkC = 1;
    h->shadow->unkD = 0;
}

/* registers for car and the waypoint direction are swapped (s0/s1) */
#ifdef NON_MATCHING
void func_801F5F44(Heli *h) {
    Car *car;
    Vec3 *dir;
    s32 t;
    s32 rx;
    bool landed;

    car = h->car;
    if (car == 0) {
        return;
    }
    if (D_801C34EC->unk12754 >= 5) {
        h->car->unkC = 0;
        h->shadow->unkC = 0;
        return;
    }
    h->car->unkC = 1;
    h->shadow->unkC = 1;
    if (h->unk4 != 0) {
        func_801F69D8(h);
        func_801F6CAC(h);
        h->shadow->unkC = 0;
        return;
    }
    func_801F66D8(h);
    func_801F6CAC(h);
    h->shadow->unkC = 1;
    dir = func_801F674C(h, h->wp);
    if (car->pos.vz > 0xA0) {
        h->rot.vx = func_80176C1C(h->rot.vx, dir->vx, 1);
        car->rot.vz = func_80176C1C(h->rot.vz, dir->vz, 1);
        h->rot.vz = car->rot.vz;
    }
    switch (h->wp) {
    case 0:
    case 1:
        if (ABS(h->rot.vz - dir->vz) < 0x200) {
            t = func_80178A1C() * 15600 / 1000;
            h->vel.vy = func_80176CBC(h->vel.vy, t, 1);
            car->rot.vy = func_80176CBC(car->rot.vy, 0, 1);
            rx = 0x2AA;
            if (h->vel.vy == t) {
                rx = 0x71;
            }
            car->rot.vx = func_80176CBC(car->rot.vx, rx, 1);
        } else {
            h->vel.vy = func_80176CBC(h->vel.vy, func_80178A1C() * 7800 / 1000, 1);
            car->rot.vx = func_80176CBC(car->rot.vx, -0x38, 1);
            car->rot.vy = func_80176CBC(car->rot.vy, 0x200, 3);
        }
        if (func_801250C8(&car->pos, &h->wps[h->wp]) < 0x140) {
            h->wp++;
        }
        break;
    case 2:
        if (car->pos.vz > 0x20) {
            t = func_80178A1C() * 4875 / 1000;
            if (ABS(h->rot.vz - dir->vz) < 0x200) {
                h->vel.vy = func_80176CBC(h->vel.vy, t, 1);
                car->rot.vy = func_80176CBC(car->rot.vy, 0, 1);
                if (h->vel.vy == t) {
                    car->rot.vx = func_80176CBC(car->rot.vx, -0x71, 1);
                }
            } else if (car->pos.vz > 0xA0) {
                h->vel.vy = func_80176CBC(h->vel.vy, func_80178A1C() * 9750 / 1000, 1);
                car->rot.vx = func_80176CBC(car->rot.vx, -0x38, 1);
                car->rot.vy = func_80176CBC(car->rot.vy, 0x200, 3);
            }
        } else {
            h->vel.vy = 0;
            car->rot.vx = func_80176CBC(car->rot.vx, 0, 3);
        }
        landed = func_801250C8(&car->pos, &h->wps[h->wp]) < 0x140 && car->pos.vz <= 0x20;
        if (landed) {
            car->pos.vz = 0x20;
            if (h->unk8++ >= 0x97) {
                h->wp++;
                h->rot.vx = -0x2AA;
                h->unk8 = 0;
            }
        }
        break;
    case 3:
        if (car->pos.vz < 400) {
            rx = 0x155;
            h->vel.vy = func_80176CBC(h->vel.vy, func_80178A1C() * 3900 / 1000, 1);
            h->rot.vx = -0x31C;
        } else {
            rx = 0x71;
            h->vel.vy = func_80176CBC(h->vel.vy, func_80178A1C() * 9750 / 1000, 1);
        }
        car->rot.vx = func_80176CBC(car->rot.vx, rx, 1);
        if (func_801250C8(&car->pos, &h->wps[h->wp]) < 0x140) {
            h->wp = 0;
        }
        break;
    }
    func_8015A05C(&car->rot, &car->mat);
    func_8015A05C(&h->rot, &h->mat);
    func_80125518(&h->shadow->rot, 0, 0, car->rot.vz);
    func_801254DC(&h->shadow->pos, car->pos.vx, car->pos.vy, 0x18);
    func_8015A05C(&h->shadow->rot, &h->shadow->mat);
    if (h->hp < 0x14 && rand() < 0x5DC) {
        func_8011BC6C(&car->pos, &D_801FA6C0, (rand() & 0x1F) + 0x14, 8, 0, 0);
    }
}
#else
INCLUDE_ASM("asm/dc/nonmatchings/dc", func_801F5F44);
#endif

void func_801F66D8(Heli *h) {
    Vec3 d;
    Car *car = h->car;

    func_8016F740(&h->mat, &h->vel, &d);
    car->pos.vx += d.vx;
    car->pos.vy += d.vy;
    car->pos.vz += d.vz;
}

Vec3 *func_801F674C(Heli *h, s8 i) {
    Vec3 d;

    d.vx = h->wps[i].vx - h->car->pos.vx;
    d.vy = h->wps[i].vy - h->car->pos.vy;
    d.vz = h->wps[i].vz - h->car->pos.vz;
    func_80125130(&d, &D_801FA714);
    return &D_801FA714;
}

void func_801F67D4(Heli *h, s32 arg1, s32 dmg) {
    Focus *focus;
    Player *pl;
    s32 id;
    s32 state;

    focus = &D_801C34EC->focus;
    if (func_80124A94(D_801C34EC, focus->unk18, &id)) {
        state = D_801C34EC->focus.unk24[id];
        if (state == 1) {
            h->hp -= dmg;
            if (h->hp <= 0) {
                h->unk4 = state;
                func_8011BC6C(&h->car->pos, &D_801FA6C0, (rand() & 0x1F) + 0x28, 0x48, 0, 0);
                func_8016D6BC(h->unkA0, 1);
                h->rot.vx = 0;
                func_8015A05C(&h->rot, &h->mat);
                if (rand() < 0x4000) {
                    func_80164F34(h->car->obj, &h->car->pos, &D_801FA6CC, -0x14, 0x64);
                    h->unk4 = 0;
                    h->hp = 0x28;
                    h->vel.vy = 0;
                    h->vel.vz = 0;
                    func_801254DC(&h->car->pos, -0x3840, 0x960, 0x420);
                    func_80125518(&h->car->rot, 0, 0, -0x400);
                    h->wp = 0;
                    func_8016D6BC(h->unkA0, 0);
                }
                if (h->unk6 < 5) {
                    pl = func_801244FC(D_801C34EC, id);
                    if (pl != 0) {
                        if (pl->unk82A) {
                            pl->score += 1000;
                        } else {
                            pl->score += 500;
                        }
                        func_801544FC(D_801C34EC->unk496C, &h->car->pos, &pl->unk1E4);
                    }
                }
            }
        }
    }
}

void func_801F69D8(Heli *h) {
    Car *car;
    s32 i;

    car = h->car;
    if (car->pos.vz > 0x18) {
        h->vel.vy = func_80176CBC(h->vel.vy, func_80178A1C() * 4875 / 1000, 1);
        h->vel.vz = func_80176CBC(h->vel.vz, -(func_80178A1C() * 6825) / 1000, 1);
        car->rot.vz += 0x71;
        func_8015A05C(&car->rot, &car->mat);
        func_801F66D8(h);
        func_801F6CAC(h);
        if (!(rand() & 3)) {
            func_8013CAE0(D_801C34F4, 0xE, &car->pos);
            func_8011BC6C(&car->pos, &D_801FA6C0, (rand() & 0x1F) + 3, 0x48, 0, 0);
        }
    } else {
        func_8013CAE0(D_801C34F4, 0x10, &car->pos);
        func_8011BC6C(&car->pos, &D_801FA6C0, (rand() & 0x1F) + 0x46, 0x49, 0, 0);
        func_80164F34(car->obj, &car->pos, &D_801FA6CC, -0x14, 0x64);
        for (i = 0; i < 5; i++) {
            func_80124CF4(&D_801FA6C0, &car->pos, 0xFF, 0xFF, 0);
            func_8011BC6C(&D_801FA6C0, 0, (rand() & 0x1F) + 0xA, 0x18, (rand() & 0x1F) + 0x64, 1);
            func_8011BC6C(&D_801FA6C0, 0, (rand() & 0x1F) + 0x14, 5, 0, 0);
        }
        h->unk4 = 0;
        h->hp = 0x28;
        h->vel.vy = 0;
        h->vel.vz = 0;
        func_801254DC(&car->pos, -0x3840, 0x960, 0x420);
        func_80125518(&car->rot, 0, 0, -0x400);
        h->wp = 0;
        func_8016D6BC(h->unkA0, 0);
        h->unk6++;
    }
}

void func_801F6CAC(Heli *h) {
    if (h->unk4 != 0) {
        h->unk88.vz += 100;
        h->unk90.vx += 100;
        func_8015A05C(&h->unk88, &h->unkAC->mat);
        func_8015A05C(&h->unk90, &h->unkB0->mat);
    } else {
        h->unk78.vz += 200;
        h->unk80.vx += 200;
        func_8015A05C(&h->unk78, &h->unkA4->mat);
        func_8015A05C(&h->unk80, &h->unkA8->mat);
    }
}
/* the statue */

struct Statue : Listener {
    s8 hp;
    u8 unk5; /* smoke started */
    s8 unk6; /* destroyed */
    u8 pad7;
    s16 unk8; /* timer */
    u8 padA[2];
    s32 unkC; /* smoke emitter */
    SVECTOR rot;
    SVECTOR spin;
    SVECTOR unk20;
    Vec3 pos;
    Obj *obj;
    Model *unk38;
    Obj *unk3C;
};

void func_8011B93C(s32);
void func_8013CDD4(s32, Vec3 *);
void func_801F7088(Statue *st);

void func_801F6D58(Statue *st) {
    st->hp = 0x29;
    st->unk6 = 0;
    st->unk8 = 0;
    st->unk5 = 0;
    func_801254DC(&st->pos, -0x1E08, -0x1C80, 0x268);
    func_80125504(&st->rot);
    func_80125504(&st->spin);
    func_80125504(&st->unk20);
    st->obj = 0;
    st->unk38 = 0;
    st->unk3C = 0;
}

void func_801F6DC4(Statue *st, Obj *obj) {
    st->obj = obj;
    obj->hdr.f.unk2 = func_8012A0B8(D_801C34F0, 0x10, st, &st->pos);
}

void func_801F6E04(Statue *st, Model *m) {
    st->unk38 = m;
}

void func_801F6E10(Statue *st, Obj *obj) {
    st->unk3C = obj;
}

void func_801F6E1C(Statue *st) {
    Vec3 at = { -0x1DE8, -0x1C90, 0x5C0 };

    if (st->unk38 != 0) {
        if (st->unk5 == 0) {
            st->unkC = func_8011BC6C(&at, 0, 0xC, 0x18, 0x7D00, 1);
            st->unk5 = 1;
        }
        if (D_801FA6D4 != 0) {
            st->unk20.vx -= 5;
            if (st->unk20.vx < -0x43) {
                D_801FA6D4 = 0;
            }
        } else {
            st->unk20.vx += 5;
            if (st->unk20.vx > 0x43) {
                D_801FA6D4 = 1;
            }
        }
        func_8015A05C(&st->unk20, &st->unk38->mat);
    }
}

void func_801F6F34(Statue *st, s32 arg1, s32 dmg) {
    Focus *focus;
    Player *pl;
    s32 id;
    s32 state;

    focus = &D_801C34EC->focus;
    if (func_80124A94(D_801C34EC, focus->unk18, &id)) {
        state = D_801C34EC->focus.unk24[id];
        if (state == 1 && focus->unk10 != 0) {
            func_8016D6BC(st->unk3C, 1);
            if (st->hp > 0) {
                st->hp -= dmg;
                if (st->hp <= 0) {
                    st->unk6 = state;
                    func_801F7088(st);
                    func_8011B93C(st->unkC);
                    pl = focus->unk10->unk1C;
                    if (pl != 0) {
                        if (pl->unk82A) {
                            pl->score += 1000;
                        } else {
                            pl->score += 500;
                        }
                        func_801544FC(D_801C34EC->unk496C, &st->pos, &pl->unk1E4);
                    }
                }
            }
        }
    }
}

void func_801F7088(Statue *st) {
    st->spin.vx = 0;
    st->spin.vy = 0x14;
    st->spin.vz = 0;
    st->unk8 = 1;
    func_8013CAE0(D_801C34F4, 0xF, &st->pos);
    func_8011BC6C(&st->pos, 0, 0x32, 0x49, 0, 0);
    st->pos.vz = 0x2B8;
}

static inline void Sparks(Statue *st) {
    Vec3 v;
    s32 i;
    Vec3 *pos = &st->pos;

    for (i = 0; i < 5; i++) {
        func_80124CF4(&v, pos, 0x1FF, 0x1FF, 0x1FF);
        func_8013CDD4(D_801C34F4, &v);
        func_8011BC6C(&v, 0, 0x1E, 0x14, 0, 0);
        func_80124CF4(&v, pos, 0x1FF, 0x1FF, 0x1FF);
        func_8013CDD4(D_801C34F4, &v);
        func_8011BC6C(&v, 0, 0x1E, 0x15, 0, 0);
        func_80124CF4(&v, pos, 0x1FF, 0x1FF, 0x1FF);
        func_8013CDD4(D_801C34F4, &v);
        func_8011BC6C(&v, 0, 0x1E, 0x16, 0, 0);
        func_80124CF4(&v, pos, 0x1FF, 0x1FF, 0x1FF);
        func_8013CDD4(D_801C34F4, &v);
        func_8011BC6C(&v, 0, 0x1E, 0x17, 0, 0);
    }
    if (!(rand() & 3)) {
        func_80124CF4(&v, &st->pos, 0xFF, 0xFF, 0xFF);
        if (rand() & 1) {
            func_8013CAE0(D_801C34F4, 0xE, &v);
            func_8011BC6C(&v, 0, 0xA, 0x49, 0, 0);
        } else {
            func_8013CAE0(D_801C34F4, 0xE, &v);
            func_8011BC6C(&v, 0, 0x14, 0x48, 0, 0);
        }
    }
}

/* the second sparks loop swaps the counter and the D_801C34F4 base registers */
#ifdef NON_MATCHING
void func_801F7104(Statue *st) {
    if (st->unk8++ < 0x96) {
        Sparks(st);
    } else {
        st->rot.vy += st->spin.vy;
        if (st->rot.vy > 0x400) {
            st->unk8 = 0;
            st->spin.vy = 0;
            st->rot.vy = 0x400;
            st->pos.vz = 0x1C8;
            func_8013CAE0(D_801C34F4, 0x10, &st->pos);
            func_8011BC6C(&st->pos, 0, 0x64, 0x48, 0, 0);
            func_8011BC6C(&st->pos, 0, (rand() & 0x1F) + 0x32, 0x18, (rand() & 0x1F) + 0x12C, 1);
        }
        func_8015A05C(&st->rot, &((Model *)st->obj)->mat);
        Sparks(st);
    }
}
#else
INCLUDE_ASM("asm/dc/nonmatchings/dc", func_801F7104);
#endif

/* the boat */

struct Boat : Listener {
    u8 unk4; /* sinking */
    u8 wp;
    u8 pad6[2];
    Vec3 wps[4];
    Vec3 vel;
    SVECTOR spin; /* vz: turn rate */
    Car *car;
    Obj *unk50;
};

Car *func_801641F8(void);
void func_80164168(Car *);
void func_80164274(Car *, Obj *);
void func_801F795C(Boat *b);
Vec3 *func_801F79CC(Boat *b, s8 i);
void func_801F7B8C(Boat *b);

void func_801F7568(Boat *b) {
    b->car = 0;
    b->unk50 = 0;
}

void func_801F7578(Boat *b) {
    if (b->car != 0) {
        b->unk4 = 0;
        func_801254DC(&b->vel, 0, func_80178A1C() * 7800 / 1000, 0);
        func_8012376C(D_801C34EC, b->car, 1);
        func_801254DC(&b->car->pos, -0x13A0, -0x4FA0, 0x640);
        func_80125504(&b->car->rot);
        b->wp = 1;
        func_8015A05C(&b->car->rot, &b->car->mat);
        func_801254DC(&b->wps[0], -0x1A90, -0x4FB0, 0x640);
        func_801254DC(&b->wps[1], 0x1320, 0x2260, 0x640);
        func_801254DC(&b->wps[2], -0x1320, 0x2260, 0x640);
        func_801254DC(&b->wps[3], 0x1A90, -0x3E80, 0x640);
    }
}

void func_801F76A0(Boat *b, Obj *obj) {
    s8 kind = OBJ_KIND(obj);

    if (kind == 1) {
        b->car = func_801641F8();
        func_80164168(b->car);
        func_80164274(b->car, obj);
        b->car->unkC = kind;
        b->car->unkD = 3;
        b->car->obj->hdr.f.unk2 = func_8012A0B8(D_801C34F0, 0xF, b, &b->car->pos);
    } else if (OBJ_KIND(obj) == 9) {
        b->unk50 = obj;
        b->unk50->hdr.f.unk2 = b->car->obj->hdr.f.unk2;
    }
}

void func_801F7788(Boat *b) {
    Car *car;
    Vec3 *dir;
    bool turn;
    s32 rate;

    car = b->car;
    if (car != 0) {
        if (D_801C34EC->unk12754 >= 6) {
            car->unkC = 0;
            return;
        }
        car->unkC = 1;
        if (b->unk4 != 0) {
            func_801F7B8C(b);
            return;
        }
        func_801F795C(b);
        dir = func_801F79CC(b, b->wp);
        turn = ABS(car->rot.vz - dir->vz) > 0x16;
        if (turn) {
            rate = -0xB;
            if (b->wp < 2) {
                rate = 0xB;
            }
            b->spin.vz = func_80176CBC(b->spin.vz, rate, 1);
            car->rot.vz += b->spin.vz;
        } else {
            b->spin.vz = 0;
            car->rot.vz = func_80176C1C(car->rot.vz, dir->vz, 1);
        }
        func_801640EC(&car->rot.vz);
        func_8015A05C(&car->rot, &car->mat);
        if (func_801250C8(&car->pos, &b->wps[(s8)b->wp]) < 400) {
            b->wp++;
            if ((s8)b->wp >= 4) {
                b->wp = 0;
            }
        }
    }
}

void func_801F795C(Boat *b) {
    Vec3 d;
    Car *car = b->car;

    func_8016F740(&car->mat, &b->vel, &d);
    car->pos.vx += d.vx;
    car->pos.vy += d.vy;
    car->pos.vz += d.vz;
}

Vec3 *func_801F79CC(Boat *b, s8 i) {
    Vec3 d;

    d.vx = b->wps[i].vx - b->car->pos.vx;
    d.vy = b->wps[i].vy - b->car->pos.vy;
    d.vz = b->wps[i].vz - b->car->pos.vz;
    func_80125130(&d, &D_801FA720);
    return &D_801FA720;
}

void func_801F7A54(Boat *b) {
    Vec3 w = { 0 };
    Focus *focus;
    Player *pl;
    s32 id;
    s32 state;

    if (b->unk4 == 0) {
        focus = &D_801C34EC->focus;
        if (func_80124A94(D_801C34EC, focus->unk18, &id)) {
            state = D_801C34EC->focus.unk24[id];
            if (state == 1) {
                func_8016D6BC(b->unk50, 1);
                b->unk4 = state;
                func_8011BC6C(&b->car->pos, &w, (rand() & 0x1F) + 0x28, 0x48, 0, 0);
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

void func_801F7B8C(Boat *b) {
    Car *car;
    s32 i;

    car = b->car;
    if (car->pos.vz > 0xF0) {
        b->vel.vy = func_80176CBC(b->vel.vy, func_80178A1C() * 5850 / 1000, 1);
        car->pos.vz -= 8;
        car->rot.vx = -car->rot.vx;
        func_8015A05C(&car->rot, &car->mat);
        func_801F795C(b);
        car->rot.vx = -car->rot.vx;
        car->rot.vx = func_80176CBC(car->rot.vx, -0x155, 1);
        func_8015A05C(&car->rot, &car->mat);
    } else {
        car->rot.vx = func_80176CBC(car->rot.vx, 0, 1);
        func_8015A05C(&car->rot, &car->mat);
        if (car->rot.vx > -0x22) {
            car->unkC = 0;
            b->car = 0;
            b->unk4 = 0;
            func_8013CAE0(D_801C34F4, 0x10, &D_801FA6D8);
            func_8011BC6C(&D_801FA6D8, 0, 200, 0x49, 0, 0);
            for (i = 0; i < 10; i++) {
                func_80124CF4(&D_801FA6D8, &car->pos, 0x1FF, 0x1FF, 0);
                D_801FA6D8.vz = 0x20;
                func_8011BC6C(&D_801FA6D8, 0, (rand() & 0x1F) + 0x32, 0x18, (rand() & 0x1F) + 0x32, 1);
                func_8013CAE0(D_801C34F4, 0xE, &D_801FA6D8);
                func_8011BC6C(&D_801FA6D8, 0, (rand() & 0x3F) + 0x14, 5, 0, 0);
            }
            func_801254DC(&b->vel, 0, func_80178A1C() * 11700 / 1000, 0);
            func_80125504(&b->spin);
            func_801254DC(&car->pos, 0x15E0, 0x3E80, 0x640);
            func_80125518(&car->rot, 0, 0, 0x800);
            b->wp = 1;
        }
    }
    if (!(rand() & 2)) {
        func_80124CF4(&D_801FA6D8, &car->pos, 0x1FF, 0x1FF, 0xFF);
        if (rand() & 1) {
            func_8013CAE0(D_801C34F4, 0xE, &D_801FA6D8);
            func_8011BC6C(&D_801FA6D8, 0, (rand() & 0x3F) + 0x19, 0x48, 0, 0);
        } else {
            func_8013CAE0(D_801C34F4, 0xF, &D_801FA6D8);
            func_8011BC6C(&D_801FA6D8, 0, (rand() & 0x3F) + 0x19, 0x49, 0, 0);
        }
    }
}

/* the racers */

void func_801F7F28(void) {
    s32 i;

    for (i = 0; i < 3; i++) {
        func_801F8050(&D_801FA72C[i], i);
    }
    func_8013CEA0(D_801FB1CC, 0x22);
}

void func_801F7F84(Obj *obj, s32 kind) {
    s32 idx = obj->hdr.f.unk2 - 1;

    func_801F8078(&D_801FA72C[idx], obj, kind);
}

void func_801F7FD4(void) {
    s32 i;
    Car *car;

    for (i = 0; i < 3; i++) {
        func_801F81E8(&D_801FA72C[i]);
    }
    car = D_801C34EC->unk11C08;
    func_8013CEBC(D_801FB1CC, &car->pos, 0);
    func_8013CF68(D_801FB1CC);
}

void func_801F8050(Racer *rc, s32 idx) {
    rc->idx = idx;
    rc->car2 = 0;
    rc->unk32C = 0;
    rc->unk330 = 0;
    rc->unk334 = 0;
    rc->unk338 = 0;
    rc->unk33C = 0;
    rc->unk37C = 0;
}

void func_801F8078(Racer *rc, Obj *obj, s32 kind) {
    bool ready;

    switch (kind) {
    case 0x140:
        rc->car2 = func_80114368(obj);
        D_801FB1BC[rc->idx] = func_8012A0B8(D_801C34F0, 2, &D_801FA72C[rc->idx], &rc->car2->pos);
        break;
    case 0x141:
        rc->unk32C = obj;
        break;
    case 0x142:
        rc->unk330 = (Model *)obj;
        break;
    case 0x144:
        rc->unk334 = (Model *)obj;
        break;
    case 0x143:
        rc->unk338 = (Model *)obj;
        break;
    case 0x145:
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

void func_801F81E8(Racer *rc) {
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

            rc->car2->unkC = 1;
            rc->unk35C = 0;
            rc->unk37C = 1;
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
                delay = 4;
                rc->unk381 = 1;
            } else if (rc->idx == 1) {
                delay = 0xE;
            } else {
                delay = 0x1C;
            }
            func_80116204(rc, rc->car2, D_801C34EC->unk3C44, 0x140, D_801FB1BC[rc->idx], delay);
            rc->car2->unk48 = 1;
            func_80125518(&rc->car2->unk4C, 0, rc->unk2EA, 0);
            pt = &rc->path->pts[rc->unk58].pos;
            rc->unk348 = pt->vz;
            func_801F9924(rc, 0);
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
        func_8013CEBC(D_801FB1CC, &rc->car2->pos, 0);
        if (rc->unk2E0 <= 0) {
            if (rc->car2->unkC != 0) {
                s16 dt;
                bool fall = rc->unk32C != 0 && rc->unk32C->state == 0;

                if (fall) {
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
                        func_801F9924(rc, 2);
                    } else {
                        rc->target = 0;
                        func_801F9924(rc, 0);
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
                                    func_801F9924(rc, 2);
                                } else {
                                    rc->target = 0;
                                    func_801F9924(rc, 0);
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
                                func_801F9924(rc, 2);
                            } else {
                                rc->target = 0;
                                func_801F9924(rc, 1);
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

void func_801F9924(Racer *rc, s32 mode) {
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

/* the monument top */

struct Monument : Listener {
    s8 hp;
    s8 unk5; /* destroyed */
    u8 unk6; /* landed flags */
    u8 unk7;
    u8 unk8;
    u8 unk9;
    s16 unkA; /* timer */
    Vec3 vel0;
    SVECTOR spin0;
    Vec3 vel1;
    Vec3 vel2;
    Vec3 vel3;
    SVECTOR spin3;
    Car *unk4C;
    Car *unk50;
    Car *unk54;
    Car *unk58;
    Obj *unk5C;
    Obj *unk60;
    Obj *unk64;
    Obj *unk68;
};

void func_801254F0(Vec3 *);
void func_801F9EE0(Monument *m);

void func_801F9A20(Monument *m) {
    m->hp = 0x28;
    m->unk5 = 0;
    m->unkA = 0;
    func_801254F0(&m->vel0);
    func_80125504(&m->spin0);
    func_801254F0(&m->vel1);
    func_801254F0(&m->vel2);
    func_801254F0(&m->vel3);
    func_80125504(&m->spin3);
    m->unk4C = 0;
    m->unk50 = 0;
    m->unk54 = 0;
    m->unk58 = 0;
    m->unk5C = 0;
    m->unk60 = 0;
    m->unk64 = 0;
    m->unk68 = 0;
}

void func_801F9AA0(Monument *m, Car *car) {
    car->unkC = 0;
    car->unkD = 3;
    func_801254DC(&car->pos, 0, -0x1D00, 0);
    func_80125504(&car->rot);
    func_8015A05C(&car->rot, &car->mat);
    m->unk4C = car;
}

void func_801F9B10(Monument *m, Car *car) {
    m->unk50 = car;
    m->unk50->unkC = 0;
    m->unk50->unkD = 3;
    func_801254DC(&m->unk50->pos, -0x68, -0x1D00, 0xFC0);
    func_80125518(&m->unk50->rot, 0, 0, 0);
    func_8015A05C(&m->unk50->rot, &m->unk50->mat);
}

void func_801F9B90(Monument *m, Car *car) {
    car->unkC = 0;
    car->unkD = 3;
    func_801254DC(&car->pos, 0x68, -0x1D00, 0xFC0);
    func_80125518(&car->rot, 0, 0, 0x800);
    func_8015A05C(&car->rot, &car->mat);
    m->unk54 = car;
}

void func_801F9C0C(Monument *m, Car *car) {
    car->unkC = 0;
    car->unkD = 3;
    func_801254DC(&car->pos, 0, -0x1D00, 0x1340);
    func_80125504(&car->rot);
    func_8015A05C(&car->rot, &car->mat);
    m->unk58 = car;
}

void func_801F9C7C(Monument *m, Obj *obj) {
    m->unk5C = obj;
    func_8016D6BC(m->unk5C, 1);
    obj->hdr.f.unk2 = func_8012A0B8(D_801C34F0, 0xD, m, &D_801FA6E4);
}

void func_801F9CD8(Monument *m, Obj *obj) {
    m->unk60 = obj;
    func_8016D6BC(m->unk60, 0);
    obj->hdr.f.unk2 = func_8012A0B8(D_801C34F0, 0xD, m, &D_801FA6F0);
}

void func_801F9D34(Monument *m, Obj *obj) {
    m->unk64 = obj;
    func_8016D6BC(m->unk64, 0);
    obj->hdr.f.unk2 = func_8012A0B8(D_801C34F0, 0xD, m, &D_801FA6FC);
}

void func_801F9D90(Monument *m, Obj *obj) {
    m->unk68 = obj;
}

void func_801F9D9C(Monument *m, s32 arg1, s32 dmg) {
    Focus *focus;
    Player *pl;
    s32 id;
    s32 state;

    focus = &D_801C34EC->focus;
    if (func_80124A94(D_801C34EC, focus->unk18, &id)) {
        state = D_801C34EC->focus.unk24[id];
        if (state == 1 && focus->unk10 != 0) {
            if (m->hp > 0) {
                m->hp -= dmg;
                if (m->hp <= 0) {
                    m->unk5 = state;
                    func_801F9EE0(m);
                    pl = func_801244FC(D_801C34EC, id);
                    if (pl != 0) {
                        if (pl->unk82A) {
                            pl->score += 1000;
                        } else {
                            pl->score += 500;
                        }
                        func_801544FC(D_801C34EC->unk496C, &D_801FA708, &pl->unk1E4);
                    }
                }
            }
        }
    }
}

void func_801F9EE0(Monument *m) {
    Vec3 at = { 0, -0x1D00, 0x640 };

    func_8016D6BC(m->unk5C, 0);
    func_8016D6BC(m->unk64, 0);
    m->unk4C->unkC = 1;
    m->unk50->unkC = 1;
    m->unk54->unkC = 1;
    m->unk58->unkC = 1;
    m->unk6 = 0;
    m->unk7 = 0;
    m->unk8 = 0;
    m->spin0.vx = 2;
    m->spin0.vy = 0;
    m->spin0.vz = 0;
    m->vel0.vz = 0x30;
    m->vel1.vx = -0x26;
    m->vel1.vy = 0x18;
    m->vel1.vz = 0x28;
    m->vel2.vx = 0x24;
    m->vel2.vy = 0xA;
    m->vel2.vz = 0x28;
    m->spin3.vx = -0x32;
    m->spin3.vy = 0x32;
    m->spin3.vz = 0;
    m->vel3.vy = -0x40;
    m->vel3.vz = 0x18;
    m->unkA = 1;
    func_8013CAE0(D_801C34F4, 0x10, 0);
    func_8011BC6C(&at, 0, 200, 5, 0, 0);
}

void func_801FA008(Monument *m) {
    Vec3 at = { 0, -0x1D00, 0x7D0 };
    Vec3 v;
    Car *top;
    Car *mid;
    bool done;

    mid = m->unk50;
    top = m->unk4C;
    if (m->unkA++ < 0x28) {
        if (!(rand() & 3)) {
            func_80124CF4(&v, &at, 0xFF, 0xFF, 0x7FF);
            if (rand() & 1) {
                func_8013CAE0(D_801C34F4, 0xE, 0);
                func_8011BC6C(&v, 0, 0x32, 5, 0, 0);
            } else {
                func_8013CAE0(D_801C34F4, 0xF, 0);
                func_8011BC6C(&v, 0, 100, 5, 0, 0);
            }
        }
        if (m->unkA == 0x27) {
            func_8011BC6C(&at, 0, 200, 5, 0, 0);
            at.vz = 0x140;
            func_8011BC6C(&at, 0, 0x1E, 7, 0, 0);
            func_8011BC6C(&at, 0, 200, 0xE, 0, 0);
            func_8011BC6C(&at, 0, 200, 5, 0, 0);
        }
    } else {
        done = m->unk9 && m->unk8 && m->unk6 && m->unk7;
        if (done) {
            mid->unkC = 0;
            m->unk54->unkC = 0;
            m->unk58->unkC = 0;
            func_8016D6BC(m->unk64, 1);
            top->unkC = 0;
            m->unkA = 0;
        }
        top->pos.vz += m->vel0.vz;
        m->vel0.vz -= 2;
        top->rot.vx += m->spin0.vx;
        if (top->rot.vx > 0x200) {
            m->spin0.vx = 0;
            top->rot.vx = 0x200;
        }
        func_8015A05C(&top->rot, &top->mat);
        if (top->pos.vz < -0xFA0) {
            m->unk9 = 1;
        }
        mid->pos.vx += m->vel1.vx;
        mid->pos.vy += m->vel1.vy;
        mid->pos.vz += m->vel1.vz;
        if (mid->pos.vz < 0xA0) {
            m->vel1.vx = 0;
            m->vel1.vy = 0;
            m->vel1.vz = 0;
            mid->pos.vz = 0xA0;
            if (m->unk6 == 0) {
                m->unk6 = 1;
                func_8013CAE0(D_801C34F4, 0x10, 0);
                func_8011BC6C(&mid->pos, 0, 300, 5, 0, 0);
            }
        } else {
            m->vel1.vz -= 3;
        }
        mid->rot.vx = 0;
        mid->rot.vy = func_80176CBC(mid->rot.vy, 0x305, 3);
        mid->rot.vz = func_80176CBC(mid->rot.vz, 0x333, 3);
        func_8015A05C(&mid->rot, &mid->mat);
        m->unk54->pos.vx += m->vel2.vx;
        m->unk54->pos.vy += m->vel2.vy;
        m->unk54->pos.vz += m->vel2.vz;
        if (m->unk54->pos.vz < 0xA0) {
            m->vel2.vx = 0;
            m->vel2.vy = 0;
            m->vel2.vz = 0;
            m->unk54->pos.vz = 0xA0;
            if (m->unk7 == 0) {
                m->unk7 = 1;
                func_8013CAE0(D_801C34F4, 0x10, 0);
                func_8011BC6C(&m->unk54->pos, 0, 300, 5, 0, 0);
            }
        } else {
            m->vel2.vz -= 3;
        }
        m->unk54->rot.vx = 0;
        m->unk54->rot.vy = func_80176CBC(m->unk54->rot.vy, 0x31C, 3);
        m->unk54->rot.vz = func_80176CBC(m->unk54->rot.vz, 0x4D8, 3);
        func_8015A05C(&m->unk54->rot, &m->unk54->mat);
        m->unk58->pos.vy += m->vel3.vy;
        m->unk58->pos.vz += m->vel3.vz;
        if (m->unk58->pos.vz < -0x78) {
            m->vel3.vy = 0;
            m->vel3.vz = 0;
            m->unk58->pos.vz = 0x78;
            m->spin3.vx = 0;
            m->spin3.vy = 0;
            if (m->unk8 == 0) {
                m->unk8 = 1;
                func_8013CAE0(D_801C34F4, 0x10, 0);
                func_8011BC6C(&m->unk58->pos, 0, 200, 5, 0, 0);
            }
        } else {
            m->vel3.vz -= 3;
        }
        m->unk58->rot.vx += m->spin3.vx;
        m->unk58->rot.vy += m->spin3.vy;
        func_8015A05C(&m->unk58->rot, &m->unk58->mat);
        if (!(rand() & 3)) {
            at.vz = 0x1E0;
            func_80124CF4(&v, &at, 0xFF, 0xFF, 0xFF);
            if (rand() & 1) {
                func_8013CAE0(D_801C34F4, 0xE, 0);
                func_8011BC6C(&v, 0, 0x32, 5, 0, 0);
            } else {
                func_8013CAE0(D_801C34F4, 0xF, 0);
                func_8011BC6C(&v, 0, 100, 5, 0, 0);
            }
        }
    }
}

}
