#include "game.h"

/* AIRPORT.BIN: airport level overlay (four racers, a taxiing plane, a breakable tower) */

extern "C" {

/* path-following state at the start of a driven object */
struct Driver {
    u8 pad0[0x38];
    Car *car;
    u8 pad3C[0x74 - 0x3C];
};

/* racer driving the airport circuit */
struct Racer : Driver, Listener {
    u8 pad78[0x268 - 0x78];
    s32 unk268;
    u8 pad26C[0x278 - 0x26C];
    s32 unk278;
    s32 pad27C;
    s32 unk280;
    u8 pad284[0x2C0 - 0x284];
    s32 unk2C0;
    u8 pad2C4[0x2E0 - 0x2C4];
    s16 unk2E0;
    u8 pad2E2[0x318 - 0x2E2];
    s32 idx;
    s32 unk31C;
    s32 timer;
};

/* the plane that taxis a loop of twelve waypoints */
struct Plane : Listener {
    s8 route;
    s8 hp;
    s8 state;
    s8 unk7;
    u8 shot[2]; /* doors shot off */
    s8 unkA;
    s8 unkB;
    s8 wp;   /* waypoint being driven to */
    s8 next; /* route to take next */
    s16 unkE;
    s16 unk10;
    Vec3 wps[12];
    Vec3 vel;
    SVECTOR spin;
    SVECTOR rot;
    MATRIX mat;
    Car *car;
    Car *unkE4;
    Car *door[2];
    Vec3 doorVel[2];
    SVECTOR doorRot[2];
    Obj *unk118;
};

/* the tower that topples when shot */
struct Tower : Listener {
    s8 hp;
    s8 state;
    s16 timer;
    Vec3 vel;
    SVECTOR spin;
    MATRIX unk1C;
    Vec3 vel2;
    MATRIX mat2;
    u8 pad68[0x88 - 0x68];
    Car *car;
    Car *car2;
    Obj *obj;
};

/* engine sound shared by the planes: the nearest one wins */
typedef struct Engine {
    s32 unk0;
    Vec3 pos;
    s32 dist;
    s32 on;
    s16 unk18;
    s32 vol;
    s32 pitch;
    s32 horn;
} Engine;

/* particle returned by func_8011D40C */
typedef struct Particle {
    u8 pad0[0xC];
    Vec3 vel;
    u8 pad18[0x20 - 0x18];
    SVECTOR rot;
    u8 pad28[0x2C - 0x28];
    s8 unk2C;
    s8 unk2D;
    s8 unk2E;
    u8 pad2F[0x32 - 0x2F];
    u8 unk32;
    u8 unk33;
    u8 unk34;
    u8 unk35;
    s8 unk36;
    u8 unk37;
    u8 unk38;
    u8 pad39[0x3B - 0x39];
    u8 unk3B;
    u8 unk3C;
    u8 pad3D;
    u8 unk3E;
} Particle;

Car *func_80114368(Obj *);
void func_80116204(Racer *, Car *, void *, s32, s32, s32);
void func_80119BF4(Racer *);
void func_8011BC6C(Vec3 *, Vec3 *, s32, s32, s32, s32);
Particle *func_8011D40C(Vec3 *, s32, Car *, s32);
void func_8011D5A0(Vec3 *, s32, s32, s32, s32, s32, s32, s32, s32, s32);
void func_8012376C(Game *, Car *, s32);
Player *func_801244FC(Game *, s32);
s32 func_80124A94(Game *, s32, s32 *);
void func_80124CF4(Vec3 *, Vec3 *, s32, s32, s32);
s32 func_801250C8(Vec3 *, Vec3 *);
void func_80125130(Vec3 *, Vec3 *);
void func_801251C0(Vec3 *, SVECTOR *);
void func_801253C8(Vec3 *, Vec3 *);
void func_801254DC(Vec3 *, s32, s32, s32);
void func_80125518(SVECTOR *, s32, s32, s32);
s32 func_8012A0B8(s32, s32, Listener *, Vec3 *);
s32 func_80133040(void);
void func_8013BDCC(s32, s32, s32);
void func_8013BEA8(s32);
s32 func_8013C568(s32, Vec3 *);
void func_8013C9C0(s32, s32, Vec3 *, s32);
void func_8013CAE0(s32, s32, Vec3 *);
void func_801544FC(void *, Vec3 *, void *);
void func_8015367C(void *, Vec3 *);
void func_8015A05C(SVECTOR *, MATRIX *); /* RotMatrixYXZ */
void func_80159CCC(MATRIX *, MATRIX *);
void func_80164F34(Obj *, Vec3 *, SVECTOR *, s32, s32);
void func_8016D6BC(Obj *, s32);
void func_8016F740(MATRIX *, Vec3 *, Vec3 *);
s16 func_80176C1C(s16, s32, s32);
s32 func_80176CBC(s32, s32, s32);
s16 func_80178A1C(void);
u32 func_80178A70(void);
void func_8016408C(s32 *);

void func_801F5570(Racer *rc, s32 idx);
void func_801F5580(Racer *rc, Obj *obj, s32 arg2);
void func_801F56A0(Racer *rc);
void func_801F75B8(Plane *p);
Vec3 *func_801F7630(Plane *p, s8 i);
void func_801F7858(Plane *p, s16 side);
void func_801F7984(Plane *p);
void func_801F7FF0(Plane *p);
void func_801F82CC(Engine *e, Vec3 *pos, s32 speed, s32 horn);
void func_801F88C4(Tower *t);

extern const s32 D_801F5410 = 5; /* overlay id */

s32 D_801F9018 = 0; /* doors shot off */
Engine D_801F901C = { 0 };
Vec3 D_801F9044 = { 0x26E0, 0x480, 0x1B0 };
Vec3 D_801F9050 = { 0x26E0, 0x480, 0xD40 };
Vec3 D_801F905C[4] = { { 0x29C0, 0x320, 0x10 }, { 0x29C0, 0x780, 0x10 }, { 0x29C0, 0xBE0, 0x10 }, { 0, 0x78, 0 } };
Vec3 D_801F908C = { 0x23C8, 0x678, 0x10 };
Racer D_801F9098[4];
s32 D_801F9D28[4];
s32 D_801F9D38; /* racers in use */
Vec3 D_801F9D3C; /* direction to the next waypoint */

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

/* the racers */

/* each racer has its own engine sound */
static inline void EngineSound(Racer *rc, s32 id) {
    D_801C31CC.id = id;
    D_801C31CC.idx = rc->idx + 360;
}

void func_801F5450(void) {
    s32 i;

    D_801F9D38 = 0;
    for (i = 0; i < 4; i++) {
        func_801F5570(&D_801F9098[i], i);
    }
}

void func_801F54A4(Obj *obj, s32 arg1) {
    s32 idx = obj->hdr.f.unk2 - 1;

    D_801F9D38++;
    func_801F5580(&D_801F9098[idx], obj, arg1);
}

void func_801F550C(void) {
    s32 i;

    for (i = 0; i < D_801F9D38; i++) {
        func_801F56A0(&D_801F9098[i]);
    }
}

void func_801F5570(Racer *rc, s32 idx) {
    rc->idx = idx;
    rc->car = 0;
}

void func_801F5580(Racer *rc, Obj *obj, s32 arg2) {
    Racer *self;

    rc->car = func_80114368(obj);
    self = &D_801F9098[rc->idx];
    D_801F9D28[rc->idx] = func_8012A0B8(D_801C34F0, 2, self, &rc->car->pos);
    switch (rc->idx) {
    case 0:
        rc->unk31C = 0x15;
        break;
    case 1:
        rc->unk31C = 0xF;
        break;
    case 2:
        rc->unk31C = 0xB;
        break;
    default:
        rc->unk31C = 0;
        break;
    }
    rc->unk2C0 = arg2;
    rc->timer = 1;
    rc->car->unkC = 0;
}

void func_801F56A0(Racer *rc) {
    if (rc->timer != 0) {
        rc->timer -= func_80178A1C();
        if (rc->timer <= 0) {
            rc->timer = 0;
            func_80116204(rc, rc->car, D_801C34EC->unk3C44, rc->unk2C0, D_801F9D28[rc->idx], rc->unk31C);
        }
        return;
    }
    if (rc->unk2E0 <= 0) {
        EngineSound(rc, 1);
        func_8013BEA8(D_801C34F4);
        return;
    }
    EngineSound(rc, 1);
    SetSoundPos(&rc->car->pos);
    D_801C31CC.unk14 = rc->unk278 * 20 / rc->unk280 + 70;
    D_801C31CC.unk10 = -1;
    func_8013BDCC(D_801C34F4, 0, 0);
    func_80119BF4(rc);
}

/* the plane */

static inline Lane *LaneOf(s32 i) {
    return &D_801C34EC->lanes[i];
}


void func_801F5840(Plane *p) {
    p->car = 0;
    p->unkE4 = 0;
    p->door[1] = 0;
    p->doorVel[0].vx = 0;
    p->unk118 = 0;
}

void func_801F585C(Plane *p, s16 route) {
    if (p->car != 0) {
        p->route = route;
        p->hp = 0xA;
        p->state = 0;
        p->unk7 = 0;
        p->unkA = 0;
        p->unkB = 0;
        p->unk10 = 0;
        p->unkE = 0;
        func_801254DC(&p->vel, 0, 0, 0);
        func_80125518(&p->spin, 0, 0, 0);
        func_8012376C(D_801C34EC, p->car, 1);
        switch (route) {
        case 0:
            func_801254DC(&p->car->pos, 0x3C18, -0x2F8, 0xA8);
            func_80125518(&p->car->rot, 0, 0, -0x400);
            func_80125518(&p->rot, 0, 0, -0x400);
            func_8015A05C(&p->car->rot, &p->car->mat);
            func_8015A05C(&p->rot, &p->mat);
            p->unkB = 1;
            p->wp = 1;
            func_801254DC(&p->wps[0], 0x3A70, -0x280, 0xA8);
            func_801254DC(&p->wps[1], -0x26F8, -0x2F8, 0xA8);
            func_801254DC(&p->wps[2], -0x5DC0, -0x2F8, 0x12C0);
            func_801254DC(&p->wps[3], 0x11940, -0x2F8, 0x15E0);
            func_801254DC(&p->wps[4], 0x2CB0, -0x2F8, 0xA8);
            func_801254DC(&p->wps[5], -0x3570, -0x2F8, 0xA8);
            func_801254DC(&p->wps[6], -0x3638, -0xA00, 0xA8);
            func_801254DC(&p->wps[7], 0x1310, -0xC80, 0xA8);
            func_801254DC(&p->wps[8], 0x1590, -0x1E78, 0xA8);
            func_801254DC(&p->wps[9], 0x1590, -0xE10, 0xA8);
            func_801254DC(&p->wps[10], 0x2B68, -0xD98, 0xA8);
            func_801254DC(&p->wps[11], 0x3980, -0xB20, 0xA8);
            p->next = 2;
            break;
        case 1:
            func_801254DC(&p->car->pos, -0x5DC0, 0xC08, 0x12C0);
            func_80125518(&p->car->rot, 0, 0, -0x400);
            func_80125518(&p->rot, 0, 0, -0x400);
            func_8015A05C(&p->car->rot, &p->car->mat);
            func_8015A05C(&p->rot, &p->mat);
            p->unkB = 1;
            p->wp = 3;
            func_801254DC(&p->wps[0], 0x3A70, 0xB90, 0x58);
            func_801254DC(&p->wps[1], -0x26F8, 0xC08, 0x58);
            func_801254DC(&p->wps[2], -0x5DC0, 0xC08, 0x12C0);
            func_801254DC(&p->wps[3], 0x11940, 0xC08, 0x15E0);
            func_801254DC(&p->wps[4], 0x2CB0, 0xC08, 0x58);
            func_801254DC(&p->wps[5], -0x3598, 0xC08, 0x58);
            func_801254DC(&p->wps[6], -0x3700, 0x1310, 0x58);
            func_801254DC(&p->wps[7], -0xDF0, 0x1680, 0x58);
            func_801254DC(&p->wps[8], -0xD78, 0x1CA0, 0x58);
            func_801254DC(&p->wps[9], -0xD78, 0x15E0, 0x58);
            func_801254DC(&p->wps[10], 0x2B68, 0x1518, 0x58);
            func_801254DC(&p->wps[11], 0x3980, 0x1518, 0x58);
            p->next = 3;
            break;
        case 2:
            func_801254DC(&p->car->pos, 0x11940, -0x2F8, 0x15E0);
            func_80125518(&p->car->rot, 0, 0, -0x400);
            func_80125518(&p->rot, 0, 0, -0x400);
            func_8015A05C(&p->car->rot, &p->car->mat);
            func_8015A05C(&p->rot, &p->mat);
            p->wp = 4;
            func_801254DC(&p->wps[0], 0x3A70, -0x280, 0xA8);
            func_801254DC(&p->wps[1], -0x26F8, -0x2F8, 0xA8);
            func_801254DC(&p->wps[2], -0x5DC0, -0x2F8, 0x12C0);
            func_801254DC(&p->wps[3], 0x11940, -0x2F8, 0x15E0);
            func_801254DC(&p->wps[4], 0x2CB0, -0x2F8, 0xA8);
            func_801254DC(&p->wps[5], -0x3570, -0x2F8, 0xA8);
            func_801254DC(&p->wps[6], -0x3638, -0xA00, 0xA8);
            func_801254DC(&p->wps[7], -0x1410, -0xC80, 0xA8);
            func_801254DC(&p->wps[8], -0x12C0, -0x1E78, 0xA8);
            func_801254DC(&p->wps[9], -0x12C0, -0xE10, 0xA8);
            func_801254DC(&p->wps[10], 0x2B68, -0xD98, 0xA8);
            func_801254DC(&p->wps[11], 0x3980, -0xB20, 0xA8);
            p->next = 0;
            break;
        case 3:
            func_801254DC(&p->car->pos, -0x3520, 0xC08, 0xA8);
            func_80125518(&p->car->rot, 0, 0, -0x400);
            func_80125518(&p->rot, 0, 0, -0x400);
            func_8015A05C(&p->car->rot, &p->car->mat);
            func_8015A05C(&p->rot, &p->mat);
            p->wp = 6;
            func_801254DC(&p->wps[0], 0x3A70, 0xB90, 0xA8);
            func_801254DC(&p->wps[1], -0x26F8, 0xC08, 0xA8);
            func_801254DC(&p->wps[2], -0x5DC0, 0xC08, 0x12C0);
            func_801254DC(&p->wps[3], 0x11940, 0xC08, 0x15E0);
            func_801254DC(&p->wps[4], 0x2CB0, 0xC08, 0xA8);
            func_801254DC(&p->wps[5], -0x3598, 0xC08, 0xA8);
            func_801254DC(&p->wps[6], -0x3700, 0x1310, 0xA8);
            func_801254DC(&p->wps[7], 0xF0, 0x1680, 0xA8);
            func_801254DC(&p->wps[8], 0x190, 0x21F8, 0xA8);
            func_801254DC(&p->wps[9], 0x190, 0x15E0, 0xA8);
            func_801254DC(&p->wps[10], 0x2B68, 0x1518, 0xA8);
            func_801254DC(&p->wps[11], 0x3980, 0x1518, 0xA8);
            p->next = 1;
            break;
        }
    }
}

void func_801F5F18(Plane *p, Car *car) {
    p->car = car;
    p->car->unkC = 1;
    p->car->unkD = 3;
    p->car->obj->hdr.f.unk2 = func_8012A0B8(D_801C34F0, 4, p, &p->car->pos);
    func_8016D6BC(p->car->obj, 0);
}

void func_801F5F9C(Plane *p, Car *car) {
    p->unkE4 = car;
    p->unkE4->unkC = 1;
    p->unkE4->unkD = 0;
}

void func_801F5FC0(Plane *p, Car *car) {
    p->door[0] = car;
    p->door[0]->unkC = 0;
}

void func_801F5FD8(Plane *p, Car *car) {
    p->door[1] = car;
    p->door[1]->unkC = 0;
}

void func_801F5FF0(Plane *p, Obj *x) {
    p->unk118 = x;
}

#define ABS(x) ((x) < 0 ? -(x) : (x))

/* heading within a few degrees of the waypoint's (either side of the wrap) */
static inline bool Aimed(Vec3 *dir, Car *car) {
    return ABS(dir->vz - car->rot.vz) < 0x38 || ABS(dir->vz - car->rot.vz) >= 0xFC8;
}

void func_801F5FFC(Plane *p) {
    Car *car;
    Vec3 *dir;
    s32 turn;
    bool go;
    bool shadow;

    car = p->car;
    if (car != 0 && p->unk10 <= 0x78) {
        if (p->state != 0) {
            func_801F7984(p);
        } else {
            switch (p->wp) {
            case 0:
                if (LaneOf(p->next)->unkA == 0) {
                    func_801F82CC(&D_801F901C, &car->pos, p->vel.vy, 1);
                    p->unkB = 1;
                    p->vel.vy = func_80176CBC(p->vel.vy, func_80178A1C() * 2340 / 1000, 1);
                    func_801F75B8(p);
                    dir = func_801F7630(p, 0);
                    car->rot.vz += p->spin.vz;
                    p->rot.vz = car->rot.vz;
                    if (Aimed(dir, car)) {
                        car->rot.vz = func_80176C1C(car->rot.vz, dir->vz, 1);
                        p->spin.vz = 0;
                    } else {
                        turn = -0xB;
                        if (p->route & 1) {
                            turn = 0xB;
                        }
                        p->spin.vz = func_80176CBC(p->spin.vz, turn, 1);
                    }
                    if (func_801250C8(&car->pos, &p->wps[0]) < 200) {
                        p->wp = 1;
                        p->vel.vy = 0;
                    }
                }
                break;
            case 1:
                func_801F82CC(&D_801F901C, &car->pos, p->vel.vy, 1);
                car->pos.vz = func_80176CBC(car->pos.vz, p->wps[1].vz, 3);
                func_801F75B8(p);
                dir = func_801F7630(p, 1);
                car->rot.vz += p->spin.vz;
                p->rot.vz = car->rot.vz;
                if (Aimed(dir, car)) {
                    p->vel.vy = func_80176CBC(p->vel.vy, func_80178A1C() * 29250 / 1000, 1);
                    car->rot.vz = func_80176C1C(car->rot.vz, dir->vz, 1);
                    p->spin.vz = 0;
                } else {
                    turn = -0x16;
                    if (p->route & 1) {
                        turn = 0x16;
                    }
                    p->spin.vz = func_80176CBC(p->spin.vz, turn, 1);
                }
                car->rot.vx = func_80176CBC(car->rot.vx, 0, 1);
                func_80125518(&p->rot, 0, 0, car->rot.vz);
                if (func_801250C8(&car->pos, &p->wps[1]) < 200) {
                    p->wp = 2;
                }
                break;
            case 2:
                func_801F82CC(&D_801F901C, &car->pos, p->vel.vy, 1);
                p->vel.vy = func_80176CBC(p->vel.vy, func_80178A1C() * 48750 / 1000, 1);
                func_801F75B8(p);
                dir = func_801F7630(p, 2);
                car->rot.vx = func_80176CBC(car->rot.vx, dir->vx, 1);
                p->rot.vx = car->rot.vx;
                car->rot.vz = func_80176CBC(car->rot.vz, dir->vz, 1);
                p->rot.vz = car->rot.vz;
                if (func_801250C8(&car->pos, &p->wps[2]) < 200) {
                    p->wp = 3;
                }
                break;
            case 3:
                func_801F82CC(&D_801F901C, &car->pos, p->vel.vy, 1);
                p->unkB = 0;
                p->vel.vy = func_80176CBC(p->vel.vy, func_80178A1C() * 48750 / 1000, 1);
                func_801F75B8(p);
                dir = func_801F7630(p, 3);
                car->rot.vx = func_80176CBC(car->rot.vx, dir->vx, 1);
                p->rot.vx = car->rot.vx;
                car->rot.vz += p->spin.vz;
                p->rot.vz = car->rot.vz;
                if (Aimed(dir, car)) {
                    car->rot.vy = func_80176CBC(car->rot.vy, 0, 1);
                    car->rot.vz = func_80176C1C(car->rot.vz, dir->vz, 1);
                    p->spin.vz = 0;
                } else if (p->route & 1) {
                    car->rot.vy = func_80176CBC(car->rot.vy, -0x2AA, 1);
                    p->spin.vz = func_80176CBC(p->spin.vz, 0xB, 1);
                } else {
                    car->rot.vy = func_80176CBC(car->rot.vy, 0x2AA, 1);
                    p->spin.vz = func_80176CBC(p->spin.vz, -0xB, 1);
                }
                if (func_801250C8(&car->pos, &p->wps[3]) < 200) {
                    p->wp = 4;
                    func_801253C8(&car->pos, &p->wps[3]);
                    func_80125518(&car->rot, 0, 0, -0x400);
                    func_80125518(&p->rot, 0, 0, -0x400);
                    p->spin.vz = 0;
                }
                break;
            case 4:
                go = LaneOf(p->next)->unkB == 0 && LaneOf(p->next)->unkA == 0;
                if (go) {
                    func_801F82CC(&D_801F901C, &car->pos, p->vel.vy, 1);
                    p->unkA = 1;
                    p->vel.vy = func_80176CBC(p->vel.vy, func_80178A1C() * 29250 / 1000, 1);
                    func_801F75B8(p);
                    dir = func_801F7630(p, 4);
                    p->rot.vx = func_80176CBC(p->rot.vx, dir->vx, 1);
                    car->rot.vx = func_80176CBC(car->rot.vx, -0x71, 1);
                    p->spin.vz = 0;
                    if (func_801250C8(&car->pos, &p->wps[4]) < 200) {
                        p->wp = 5;
                        p->rot.vx = 0;
                    }
                }
                break;
            case 5:
                func_801F82CC(&D_801F901C, &car->pos, p->vel.vy, 0);
                if (func_80178A70() % 5 == 0) {
                    p->vel.vy--;
                }
                if (p->vel.vy < func_80178A1C() * 5850 / 1000) {
                    p->vel.vy = func_80178A1C() * 5850 / 1000;
                }
                func_801F75B8(p);
                car->rot.vx = func_80176CBC(car->rot.vx, 0, 1);
                p->rot.vx = 0;
                if (func_801250C8(&car->pos, &p->wps[5]) < 200) {
                    p->wp = 6;
                }
                break;
            case 6:
                func_801F82CC(&D_801F901C, &car->pos, p->vel.vy, 0);
                p->vel.vy = func_80176CBC(p->vel.vy, func_80178A1C() * 5850 / 1000, 1);
                func_801F75B8(p);
                dir = func_801F7630(p, 6);
                car->rot.vz += p->spin.vz;
                p->rot.vz = car->rot.vz;
                if (Aimed(dir, car)) {
                    car->rot.vz = func_80176C1C(car->rot.vz, dir->vz, 1);
                    p->spin.vz = 0;
                } else {
                    turn = -0x16;
                    if (p->route & 1) {
                        turn = 0x16;
                    }
                    p->spin.vz = func_80176CBC(p->spin.vz, turn, 1);
                }
                if (func_801250C8(&car->pos, &p->wps[6]) < 200) {
                    p->wp = 7;
                }
                break;
            case 7:
                func_801F82CC(&D_801F901C, &car->pos, p->vel.vy, 0);
                p->unkA = 0;
                func_801F75B8(p);
                dir = func_801F7630(p, 7);
                car->rot.vz += p->spin.vz;
                p->rot.vz = car->rot.vz;
                if (Aimed(dir, car)) {
                    car->rot.vz = func_80176C1C(car->rot.vz, dir->vz, 1);
                    p->spin.vz = 0;
                } else {
                    turn = -0x16;
                    if (p->route & 1) {
                        turn = 0x16;
                    }
                    p->spin.vz = func_80176CBC(p->spin.vz, turn, 1);
                }
                if (func_801250C8(&car->pos, &p->wps[7]) < 200) {
                    p->wp = 8;
                }
                break;
            case 8:
                func_801F82CC(&D_801F901C, &car->pos, p->vel.vy, 0);
                p->vel.vy = func_80176CBC(p->vel.vy, func_80178A1C() * 2925 / 1000, 1);
                func_801F75B8(p);
                dir = func_801F7630(p, 8);
                car->rot.vz += p->spin.vz;
                p->rot.vz = car->rot.vz;
                if (Aimed(dir, car)) {
                    car->rot.vz = func_80176C1C(car->rot.vz, dir->vz, 1);
                    p->spin.vz = 0;
                } else {
                    turn = 0x16;
                    if (p->route & 1) {
                        turn = -0x16;
                    }
                    p->spin.vz = func_80176CBC(p->spin.vz, turn, 1);
                }
                if (func_801250C8(&car->pos, &p->wps[8]) < 200) {
                    p->wp = 9;
                    p->unkE = 0;
                }
                break;
            case 9:
                func_801F82CC(&D_801F901C, &car->pos, p->vel.vy, 0);
                if (p->unkE > 300) {
                    p->vel.vy = func_80176CBC(p->vel.vy, -(func_80178A1C() * 2925) / 1000, 1);
                    func_801F75B8(p);
                    dir = func_801F7630(p, 9);
                    dir->vz += 0x800;
                    func_8016408C(&dir->vz);
                    car->rot.vz = func_80176C1C(car->rot.vz, dir->vz, 1);
                    p->rot.vz = car->rot.vz;
                    if (func_801250C8(&car->pos, &p->wps[9]) < 200) {
                        p->wp = 10;
                        p->vel.vy = 0;
                    }
                } else {
                    p->unkE += func_80178A1C();
                }
                break;
            case 10:
                func_801F82CC(&D_801F901C, &car->pos, p->vel.vy, 0);
                func_801F75B8(p);
                dir = func_801F7630(p, 10);
                car->rot.vz += p->spin.vz;
                p->rot.vz = car->rot.vz;
                if (Aimed(dir, car)) {
                    p->vel.vy = func_80176CBC(p->vel.vy, func_80178A1C() * 5850 / 1000, 1);
                    car->rot.vz = func_80176C1C(car->rot.vz, dir->vz, 1);
                    p->spin.vz = 0;
                } else {
                    turn = -0xB;
                    if (p->route & 1) {
                        turn = 0xB;
                    }
                    p->spin.vz = func_80176CBC(p->spin.vz, turn, 1);
                }
                if (func_801250C8(&car->pos, &p->wps[10]) < 200) {
                    p->wp = 11;
                }
                break;
            case 11:
                func_801F82CC(&D_801F901C, &car->pos, p->vel.vy, 0);
                func_801F75B8(p);
                dir = func_801F7630(p, 11);
                car->rot.vz = func_80176C1C(car->rot.vz, dir->vz, 1);
                p->spin.vz = 0;
                p->rot.vz = car->rot.vz;
                if (func_801250C8(&car->pos, &p->wps[11]) < 200) {
                    p->wp = 0;
                }
                break;
            }
            func_8015A05C(&car->rot, &car->mat);
            func_8015A05C(&p->rot, &p->mat);
        }
        shadow = car->pos.vz < 0x640 && p->state == 0;
        if (shadow) {
            p->unkE4->pos.vx = car->pos.vx;
            p->unkE4->pos.vy = car->pos.vy;
            p->unkE4->pos.vz = 0x18;
            p->unkE4->rot.vx = 0;
            p->unkE4->rot.vy = 0;
            p->unkE4->rot.vz = car->rot.vz;
            func_8015A05C(&car->rot, &p->unkE4->mat);
            p->unkE4->unkC = 1;
        } else {
            p->unkE4->unkC = 0;
        }
    }
}

void func_801F75B8(Plane *p) {
    Vec3 d;

    func_8016F740(&p->mat, &p->vel, &d);
    p->car->pos.vx += d.vx;
    p->car->pos.vy += d.vy;
    p->car->pos.vz += d.vz;
}

Vec3 *func_801F7630(Plane *p, s8 i) {
    Vec3 d;

    d.vx = p->wps[i].vx - p->car->pos.vx;
    d.vy = p->wps[i].vy - p->car->pos.vy;
    d.vz = p->wps[i].vz - p->car->pos.vz;
    func_80125130(&d, &D_801F9D3C);
    return &D_801F9D3C;
}

void func_801F76B8(Plane *p, Vec3 *pos, s32 dmg) {
    SVECTOR ang;
    Focus *focus;
    Player *pl;
    s32 id;
    s32 state;

    focus = &D_801C34EC->focus;
    if (func_80124A94(D_801C34EC, focus->unk18, &id)) {
        state = D_801C34EC->focus.unk24[id];
        if (state == 1 && p->hp > 0) {
            p->hp -= dmg;
            func_801251C0(pos, &ang);
            if (p->hp > 0) {
                func_8016D6BC(p->car->obj, 1);
                return;
            }
            p->state = state;
            D_801F9018++;
            pl = func_801244FC(D_801C34EC, id);
            if (pl != 0) {
                if (pl->unk82A) {
                    pl->score += 2000;
                } else {
                    pl->score += 1000;
                }
                func_801544FC(D_801C34EC->unk496C, &p->car->pos, &pl->unk1E4);
            }
            if (ang.vz > 0) {
                p->shot[0] = 1;
                p->door[0]->unkC = 1;
                func_801F7858(p, 0);
            } else {
                p->shot[1] = 1;
                p->door[1]->unkC = 1;
                func_801F7858(p, 1);
            }
        }
    }
}

void func_801F7858(Plane *p, s16 side) {
    if (side == 0) {
        p->doorRot[side].vx = -100;
        p->doorRot[side].vy = -10;
        p->doorRot[side].vz = 0;
        p->vel.vx = -0x38;
        func_8016D6BC(p->car->obj, 3);
    } else {
        p->doorRot[side].vx = 100;
        p->doorRot[side].vy = 10;
        p->doorRot[side].vz = 0;
        p->vel.vx = 0x38;
        func_8016D6BC(p->car->obj, 2);
    }
    p->door[side]->pos.vx = p->car->pos.vx;
    p->door[side]->pos.vy = p->car->pos.vy;
    p->door[side]->pos.vz = p->car->pos.vz;
    func_8016F740(&p->mat, &p->vel, &p->doorVel[side]);
    p->vel.vx = 0;
    p->doorVel[side].vz = 0x38;
    p->rot.vx = 0;
    p->rot.vy = 0;
    func_8015A05C(&p->rot, &p->mat);
}

void func_801F7984(Plane *p) {
    Vec3 up = { 0, 0, 0x20 };
    Vec3 v;
    Car *car;
    s32 i;
    bool gone;
    bool left;

    car = p->car;
    gone = p->unk7 != 0 || p->car == 0;
    if (!gone) {
        if (car->pos.vz > 0xA8) {
            p->vel.vy = func_80176CBC(p->vel.vy, func_80178A1C() * 48750 / 1000, 1);
            func_801F75B8(p);
            car->rot.vx = func_80176CBC(car->rot.vx, 0x200, 1);
            p->rot.vx = car->rot.vx;
            car->rot.vy += 0x1E;
            func_8015A05C(&car->rot, &car->mat);
            func_8015A05C(&p->rot, &p->mat);
            if (!(rand() & 3)) {
                func_80124CF4(&v, &p->vel, 0x1F, 0x1F, 0x1F);
                func_8011BC6C(&car->pos, &v, (rand() & 0x1F) + 0x3C, 0x49, 0, 0);
                func_8013CAE0(D_801C34F4, 0xF, &car->pos);
            }
        } else if (p->unk10++ < 0x78) {
            car->pos.vz = func_80176CBC(car->pos.vz, 0x30, 3);
            if (car->pos.vz < 0x30) {
                car->pos.vz = 0x30;
            }
            if (p->vel.vy > 0) {
                p->vel.vy = func_80176CBC(p->vel.vy, 0, 1);
                car->rot.vx = func_80176CBC(car->rot.vx, 0, 5);
                car->rot.vy = func_80176CBC(car->rot.vy, 0, 5);
                car->rot.vz -= 0xA;
                func_8015A05C(&car->rot, &car->mat);
                func_801F75B8(p);
            }
            if (!(rand() & 3)) {
                func_80124CF4(&v, &car->pos, 0x1FF, 0x1FF, 0x1F);
                func_8011BC6C(&v, &up, (rand() & 0x1F) + 0x1E, 0x49, 0, 0);
                func_8013CAE0(D_801C34F4, 0xE, &car->pos);
            }
            func_801F82CC(&D_801F901C, &car->pos, p->vel.vy, 0);
        } else {
            func_8013CAE0(D_801C34F4, 0x10, &v);
            func_8011BC6C(&car->pos, &up, 200, 0x47, 0, 0);
            func_8015367C(D_801C34EC->unk496C, &car->pos);
            for (i = 0; i < 6; i++) {
                func_80124CF4(&v, &car->pos, 0x1FF, 0x1FF, 0);
                v.vz = 0x20;
                func_8011BC6C(&v, 0, (rand() & 0x1F) + 0xA, 0x18, (rand() & 0x7F) + 0x1E, 1);
                func_8011BC6C(&v, 0, (rand() & 0x1F) + 0x14, 0x49, 0, 0);
            }
            if (!func_80133040()) {
                func_80164F34(p->unk118, &car->pos, &car->rot, 0x32, 0x28);
            }
            car->unkC = 0;
            p->door[0]->unkC = 0;
            p->door[1]->unkC = 0;
            p->unkA = 0;
            p->unkB = 0;
            p->unk7 = 1;
            if (p->shot[0] != 0) {
                func_8013CAE0(D_801C34F4, 0xF, &p->door[0]->pos);
                func_8011BC6C(&p->door[0]->pos, 0, 0x32, 0x49, 0, 0);
                p->door[0]->unkC = 0;
                p->door[0]->unkD = 0;
            }
            if (p->shot[1] != 0) {
                func_8013CAE0(D_801C34F4, 0xF, &p->door[1]->pos);
                func_8011BC6C(&p->door[1]->pos, 0, 0x32, 0x49, 0, 0);
                p->door[1]->unkC = 0;
                p->door[1]->unkD = 0;
            }
            if (LaneOf(p->next)->unk6 != 0 && D_801F9018 < 11) {
                left = p->route == 0 || p->route == 2;
                if (left) {
                    func_801254DC(&car->pos, 0xBB80, -0x2F8, 0x12C0);
                } else {
                    func_801254DC(&car->pos, 0xBB80, 0xC08, 0x12C0);
                }
                func_80125518(&car->rot, 0, 0, -0x400);
                func_80125518(&p->rot, 0, 0, -0x400);
                func_8015A05C(&car->rot, &car->mat);
                func_8015A05C(&p->rot, &p->mat);
                p->state = 0;
                p->hp = 0xA;
                p->unk7 = 0;
                p->unkB = 1;
                p->wp = 4;
                p->unk10 = 0;
                car->unkC = 1;
                func_8016D6BC(car->obj, 0);
            }
        }
        if (p->shot[0] != 0 || p->shot[1] != 0) {
            func_801F7FF0(p);
        }
    }
}

void func_801F7FF0(Plane *p) {
    Car *door;
    s32 i;

    for (i = 0; i < 2; i++) {
        if (p->shot[i] != 0) {
            door = p->door[i];
            door->pos.vx += p->doorVel[i].vx;
            door->pos.vy += p->doorVel[i].vy;
            door->pos.vz += p->doorVel[i].vz;
            if (door->pos.vz > 0x20) {
                door->rot.vx += p->doorRot[i].vx;
                door->rot.vy += p->doorRot[i].vy;
                door->rot.vz = 0;
                p->doorVel[i].vz -= 3;
                p->doorRot[i].vy = func_80176CBC(p->doorRot[i].vy, 0, 1);
                if (!(rand() & 3)) {
                    func_8013CAE0(D_801C34F4, 0xE, &door->pos);
                    func_8011BC6C(&door->pos, &p->doorVel[i], 0x32, 0x49, 0, 0);
                }
            } else {
                if (door->pos.vz != 0x20) {
                    func_8013CAE0(D_801C34F4, 0xE, &door->pos);
                    func_8011BC6C(&door->pos, 0, 100, 0x49, 0, 0);
                    p->doorVel[i].vz = 0;
                }
                door->pos.vz = 0x20;
                if ((door->rot.vx < 0 ? -door->rot.vx : door->rot.vx) > 0x400) {
                    door->rot.vx = func_80176C1C(door->rot.vx, 0x800, 3);
                } else {
                    door->rot.vx = func_80176CBC(door->rot.vx, 0, 3);
                }
                if ((door->rot.vx < 0 ? -door->rot.vx : door->rot.vx) > 0x400) {
                    door->rot.vy = func_80176C1C(door->rot.vy, 0x800, 3);
                } else {
                    door->rot.vy = func_80176CBC(door->rot.vy, 0, 3);
                }
            }
            p->doorVel[i].vx = func_80176CBC(p->doorVel[i].vx, 0, 1);
            p->doorVel[i].vy = func_80176CBC(p->doorVel[i].vy, 0, 1);
            func_8015A05C(&door->rot, &door->mat);
        }
    }
}

void func_801F82CC(Engine *e, Vec3 *pos, s32 speed, s32 horn) {
    s32 dist = func_8013C568(D_801C34F4, pos);
    bool nearer = dist < e->dist || e->dist == -1;

    if (nearer) {
        e->dist = dist;
        e->pos.vx = pos->vx;
        e->pos.vy = pos->vy;
        e->pos.vz = pos->vz;
        e->vol = speed * 127 / (func_80178A1C() * 48750 / 1000);
        e->pitch = speed * 67 / (func_80178A1C() * 11700 / 1000) + 60;
        e->horn = horn;
    }
    e->on = 1;
}

void func_801F8498(Engine *e) {
    if (e->on != 0) {
        SetSound(0x59, 0x59);
        SetSoundPos(&e->pos);
        D_801C31CC.unk14 = e->vol;
        D_801C31CC.unk10 = -1;
        D_801C31CC.unk18 = e->pitch;
        func_8013BDCC(D_801C34F4, 0, 0);
        if (e->horn != 0) {
            SetSound(0x58, 0x58);
            SetSoundPos(&e->pos);
            func_8013BDCC(D_801C34F4, 0, 0);
        }
    } else {
        SetSound(0x59, 0x59);
        func_8013BEA8(D_801C34F4);
        SetSound(0x58, 0x58);
        func_8013BEA8(D_801C34F4);
    }
    e->dist = -1;
    e->on = 0;
    e->unk18 = 0;
}

/* the tower */

void func_801F85EC(Tower *t) {
    t->hp = 0x28;
    t->state = 0;
    t->timer = 0;
    t->car = 0;
    t->car2 = 0;
    t->obj = 0;
}

void func_801F8610(Tower *t, Car *car) {
    t->car = car;
    t->car->unkC = 1;
    t->car->unkD = 3;
    t->car->pos.vx = D_801F9044.vx;
    t->car->pos.vy = D_801F9044.vy;
    t->car->pos.vz = D_801F9044.vz;
    func_8015A05C(&t->car->rot, &t->car->mat);
    t->car->obj->hdr.f.unk2 = func_8012A0B8(D_801C34F0, 5, t, &t->car->pos);
}

void func_801F86C4(Tower *t, Car *car) {
    t->car2 = car;
    t->car2->unkC = 1;
    t->car2->unkD = 1;
    t->car2->pos.vx = D_801F9050.vx;
    t->car2->pos.vy = D_801F9050.vy;
    t->car2->pos.vz = D_801F9050.vz;
    func_8015A05C(&t->car2->rot, &t->car2->mat);
    t->car2->obj->hdr.f.unk2 = func_8012A0B8(D_801C34F0, 5, t, &t->car2->pos);
}

void func_801F8778(Tower *t, Obj *obj) {
    t->obj = obj;
}

void func_801F8784(Tower *t, Vec3 *pos, s32 dmg) {
    Focus *focus;
    Player *pl;
    s32 id;
    s32 state;

    focus = &D_801C34EC->focus;
    if (func_80124A94(D_801C34EC, focus->unk18, &id)) {
        state = D_801C34EC->focus.unk24[id];
        if (state == 1 && focus->unk10 != 0) {
            if (t->hp > 0) {
                t->hp -= dmg;
                if (t->hp <= 0) {
                    t->state = state;
                    func_801F88C4(t);
                    pl = func_801244FC(D_801C34EC, id);
                    if (pl != 0) {
                        if (pl->unk82A) {
                            pl->score += 1000;
                        } else {
                            pl->score += 500;
                        }
                        func_801544FC(D_801C34EC->unk496C, &t->car2->pos, &pl->unk1E4);
                    }
                }
            }
        }
    }
}

void func_801F88C4(Tower *t) {
    SVECTOR r;
    Particle *pt;

    t->spin.vx = 2;
    t->spin.vy = 0;
    t->spin.vz = 0;
    t->vel.vx = 0xE;
    t->vel.vy = -0xA;
    t->vel.vz = 0x28;
    r.vx = -9;
    r.vy = -5;
    r.vz = 0x10;
    func_8015A05C(&r, &t->mat2);
    t->vel2.vx = -9;
    t->vel2.vy = 6;
    t->vel2.vz = 0x28;
    t->timer = 1;
    func_8013CAE0(D_801C34F4, 0x10, 0);
    func_8011D5A0(&t->car->pos, 0, 0x1F, 7, 0x14, 0xF, 0x49, 0x48, 0x80, 8);
    pt = func_8011D40C(0, 0x4B, t->car2, 0x48);
    pt->vel.vx = 0;
    pt->vel.vy = -0x32;
    pt->vel.vz = 0;
    pt->unk33 = 0x1F;
    pt->unk34 = 0x28;
    pt->unk35 = 0x1F;
    pt->unk36 = 0;
    pt->unk37 = 3;
    pt->unk38 = 0;
    pt->unk2C = 0x7F;
    pt->unk2D = -0x7F;
    pt->unk2E = 0;
    pt->unk32 = 0;
    pt->unk3B = 0x49;
    pt->unk3C = 0x80;
}

void func_801F8A28(Tower *t) {
    Particle *pt;

    t->timer++;
    switch (t->timer) {
    case 2:
        pt = func_8011D40C(&D_801F9050, 0x28, 0, 0x48);
        pt->rot.vx = 100;
        pt->rot.vy = -0xAC;
        pt->rot.vz = 100;
        pt->unk3E = 9;
        pt->vel.vx = 0x32;
        pt->vel.vy = -0x56;
        pt->vel.vz = 0x3C;
        pt->unk33 = 0x1F;
        pt->unk34 = 100;
        pt->unk35 = 0;
        pt->unk36 = -3;
        pt->unk37 = 3;
        pt->unk38 = 0;
        pt->unk3B = 0xE;
        pt->unk3C = 0x60;
        break;
    case 3:
        pt = func_8011D40C(&D_801F9050, 0x3C, 0, 0x48);
        pt->rot.vx = 100;
        pt->rot.vy = 0xAC;
        pt->rot.vz = 0x14;
        pt->unk3E = 9;
        pt->vel.vx = 0x32;
        pt->vel.vy = 0x56;
        pt->vel.vz = -0x14;
        pt->unk33 = 0x1F;
        pt->unk34 = 100;
        pt->unk35 = 0;
        pt->unk36 = -2;
        pt->unk37 = 3;
        pt->unk38 = 0;
        pt->unk3B = 0x14;
        pt->unk3C = 0x80;
        break;
    case 4:
        pt = func_8011D40C(&D_801F9050, 0x50, 0, 0x48);
        pt->rot.vx = -300;
        pt->rot.vy = 0;
        pt->rot.vz = 0x14;
        pt->unk3E = 9;
        pt->vel.vx = -0x96;
        pt->vel.vy = 0;
        pt->vel.vz = -0x14;
        pt->unk33 = 0x1F;
        pt->unk34 = 100;
        pt->unk35 = 0;
        pt->unk36 = -1;
        pt->unk37 = 3;
        pt->unk38 = 0;
        break;
    case 0x46:
        pt = func_8011D40C(D_801F905C, 0x19, 0, 0xD);
        pt->vel.vx = 0;
        pt->vel.vy = 0x50;
        pt->vel.vz = 0;
        pt->unk33 = 0x1F;
        pt->rot.vx = 0;
        pt->rot.vy = 0x5F;
        pt->rot.vz = 0;
        pt->unk3E = 0;
        pt->unk34 = 0x32;
        pt->unk35 = 0x1F;
        pt->unk36 = 0;
        pt->unk37 = 1;
        pt->unk38 = 0;
        pt->unk3B = 0xA;
        pt->unk3C = 0x80;
        break;
    }
    if (t->car->pos.vz >= -0x2F) {
        t->car->pos.vx += t->vel.vx;
        t->car->pos.vy += t->vel.vy;
        t->car->pos.vz += t->vel.vz;
        t->vel.vz -= 2;
        t->car->rot.vx += t->spin.vx;
        if (t->car->pos.vz < -0x2F) {
            t->car->pos.vz = -0x30;
            func_8013CAE0(D_801C34F4, 0xF, 0);
            func_8011D5A0(&t->car->pos, 0, 0x3F, 7, 0x28, 0x1F, 0xA, 0xD, 0x80, 0xC);
        }
        func_8015A05C(&t->car->rot, &t->car->mat);
    } else if (t->car->rot.vx < 0x3CA) {
        t->spin.vx++;
        t->car->rot.vx += t->spin.vx;
        if (t->car->rot.vx >= 0x3CA) {
            t->car->unkC = 0;
            t->car2->unkC = 0;
            func_8016D6BC(t->obj, 1);
            func_8013CAE0(D_801C34F4, 0x10, 0);
            func_8011BC6C(&D_801F908C, 0, 0x32, 7, 0, 0);
            func_8011BC6C(&D_801F908C, 0, 100, 0xE, 0, 0);
            func_8011BC6C(&D_801F908C, 0, 200, 0xE, 0, 0);
            func_8011D5A0(&D_801F908C, 0, 0x3F, 0xF, 0x1E, 0x3F, 0x49, 0x49, 0x100, 0xC);
        }
        func_8015A05C(&t->car->rot, &t->car->mat);
    }
    if (t->car2->pos.vz >= 0x83) {
        t->car2->pos.vx += t->vel2.vx;
        t->car2->pos.vy += t->vel2.vy;
        t->car2->pos.vz += t->vel2.vz;
        t->vel2.vz -= 2;
        if (t->car2->pos.vz < 0x83) {
            t->car2->pos.vz = 0x82;
            func_8013C9C0(D_801C34F4, 0xB, 0, -1);
            func_8011D5A0(&D_801F908C, 0, 0x3F, 0xF, 0x1E, 0x1F, 0x48, 0x48, 0x100, 0xC);
        }
        func_80159CCC(&t->car2->mat, &t->mat2);
    }
}

}
