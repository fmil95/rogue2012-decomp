#include "game.h"

/* PARK.BIN: park level overlay (a car on a waypoint loop, three gates, four racers) */

extern "C" {

/* car that drives a loop of four waypoints and can be knocked off */
struct Ride : Listener {
    s8 unk4;
    u8 unk5; /* knocked off, falling */
    s8 wp;   /* waypoint being driven to */
    s8 unk7; /* times knocked off */
    SVECTOR rot;
    MATRIX mat;
    Vec3 wps[4];
    Vec3 vel;
    Car *car;
};

/* what a gate rides up and down on */
typedef struct Lift {
    u8 pad0[4];
    Vec3 pos;
} Lift;

/* gate opened by driving through it */
struct Gate : Listener {
    s8 state;
    u8 pad5;
    s16 timer;
    s32 speed;
    Obj *obj;
    Lift *lift;
    Vec3 pos;
};

/* path-following state at the start of a driven object */
struct Driver {
    u8 pad0[0x38];
    Car *car;
    u8 pad3C[0x74 - 0x3C];
};

/* racer driving the park circuit */
struct Racer : Driver, Listener {
    u8 pad78[0x268 - 0x78];
    s32 unk268;
    u8 pad26C[0x278 - 0x26C];
    s32 unk278;
    s32 pad27C;
    s32 unk280;
    u8 pad284[0x2C0 - 0x284];
    s32 unk2C0;
    u8 pad2C4[0x2D4 - 0x2C4];
    s32 unk2D4;
    u8 pad2D8[0x2E0 - 0x2D8];
    s16 unk2E0;
    u8 pad2E2[0x318 - 0x2E2];
    s32 idx;
    s32 unk31C;
    s32 timer;
};

/* contact result of func_801683EC */
typedef struct Contact {
    s32 unk0;
    s32 hit;
    u8 pad8[0x188 - 0x8];
} Contact;

/* objects near a point, from func_801787D8 */
typedef struct NearList {
    s32 count;
    struct {
        s16 type;
        s16 pad;
        s32 unk4;
    } e[10];
} NearList;

void func_80116204(Racer *, Car *, void *, s32, s32, s32);
void func_801174C8(Racer *, SVECTOR *);
void func_80119BF4(Racer *);
void func_8011BC6C(Vec3 *, Vec3 *, s32, s32, s32, s32);
Car *func_80114368(Obj *);
s32 func_8012A0B8(s32, s32, Listener *, Vec3 *);
void func_8012376C(Game *, Car *, s32);
Player *func_801244FC(Game *, s32);
u8 func_80124A30(Game *, s32, s32 *);
s32 func_80124A94(Game *, s32, s32 *);
void func_80124CF4(Vec3 *, Vec3 *, s32, s32, s32);
s32 func_801250C8(Vec3 *, Vec3 *);
void func_80125130(Vec3 *, Vec3 *);
void func_801254DC(Vec3 *, s32, s32, s32);
void func_80125518(SVECTOR *, s32, s32, s32);
s32 func_80133040(void);
void func_8013BDCC(s32, s32, s32);
void func_8013BEA8(s32);
s32 func_8013C568(s32, Vec3 *);
void func_8013CAE0(s32, s32, Vec3 *);
void func_801544FC(void *, Vec3 *, void *);
void func_8015A05C(SVECTOR *, MATRIX *); /* RotMatrixYXZ */
void func_801683EC(Car *, Contact *, s32, MATRIX *, Vec3 *);
void func_8016D6BC(Obj *, s32);
void func_8016F740(MATRIX *, Vec3 *, Vec3 *);
s16 func_80176C1C(s16, s32, s32);
s32 func_80176CBC(s32, s32, s32);
void func_801787D8(Vec3 *, NearList *);
s16 func_80178A1C(void);

void func_801F57D0(Ride *r);
Vec3 *func_801F5848(Ride *r, s8 i);
void func_801F5A68(Ride *r);
void func_801F6628(Racer *rc, s32 idx);
void func_801F6638(Racer *rc, Obj *obj, s32 arg2);
void func_801F66F4(Racer *rc);

extern const s32 D_801F5410 = 9; /* overlay id */

Vec3 D_801F69F8;      /* direction to the next waypoint */
Racer D_801F6A04[4];
s32 D_801F7694[4];
s32 D_801F76A4;       /* racers in use */
Vec3 D_801F76A8;      /* unreferenced */
Vec3 D_801F76B4;      /* ambient sound sources */
s32 D_801F76C0;       /* unreferenced */
Vec3 D_801F76C4;

/* the ride */

void func_801F5414(Ride *r) {
    r->car = 0;
}

void func_801F5420(Ride *r, s16 arg1) {
    if (r->car != 0) {
        r->unk4 = arg1;
        r->unk5 = 0;
        r->unk7 = 0;
        func_801254DC(&r->vel, 0, 0, 0);
        func_8012376C(D_801C34EC, r->car, 1);
        if (arg1 == 0) {
            func_801254DC(&r->car->pos, 0x1D28, -0x1AD0, 0x8C0);
            r->wp = 1;
        } else {
            func_801254DC(&r->car->pos, 0x1E38, 0x1CB8, 0xA00);
            r->wp = 3;
        }
        func_80125518(&r->car->rot, 0, 0, 0);
        func_8015A05C(&r->car->rot, &r->car->mat);
        func_80125518(&r->rot, 0, 0, 0);
        func_8015A05C(&r->rot, &r->mat);
        func_801254DC(&r->wps[0], 0x1D28, -0x1AD0, 0x8C0);
        func_801254DC(&r->wps[1], -0xB40, 0x560, 0x8C0);
        func_801254DC(&r->wps[2], 0x1E38, 0x1CB8, 0xA00);
        func_801254DC(&r->wps[3], -0x160, 0x1E38, 0xA00);
    }
}

void func_801F557C(Ride *r, Car *car) {
    r->car = car;
    r->car->unkC = 1;
    r->car->unkD = 3;
    r->car->obj->hdr.f.unk2 = func_8012A0B8(D_801C34F0, 0x13, r, &r->car->pos);
    r->car->unk48 = 1;
    func_80125518(&r->car->unk4C, 0, 0, 0);
}

void func_801F5608(Ride *r) {
    Vec3 *dir;

    if (r->car != 0) {
        if (func_80133040()) {
            r->car->unkC = 0;
            return;
        }
        if (D_801C34EC->unk12754 >= 5) {
            r->car->unkC = 0;
            return;
        }
        r->car->unkC = 1;
        if (r->unk5) {
            func_801F5A68(r);
            return;
        }
        r->vel.vy = func_80176CBC(r->vel.vy, func_80178A1C() * 3900 / 1000, 1);
        func_801F57D0(r);
        dir = func_801F5848(r, r->wp);
        r->rot.vx = func_80176C1C(r->rot.vx, dir->vx, 1);
        r->rot.vz = func_80176C1C(r->rot.vz, dir->vz, 1);
        if (func_801250C8(&r->car->pos, &r->wps[r->wp]) < 200) {
            r->wp++;
            if (r->wp >= 4) {
                r->wp = 0;
            }
        }
        func_8015A05C(&r->rot, &r->mat);
    }
}

void func_801F57D0(Ride *r) {
    Vec3 d;

    func_8016F740(&r->mat, &r->vel, &d);
    r->car->pos.vx += d.vx;
    r->car->pos.vy += d.vy;
    r->car->pos.vz += d.vz;
}

Vec3 *func_801F5848(Ride *r, s8 i) {
    Vec3 d;

    d.vx = r->wps[i].vx - r->car->pos.vx;
    d.vy = r->wps[i].vy - r->car->pos.vy;
    d.vz = r->wps[i].vz - r->car->pos.vz;
    func_80125130(&d, &D_801F69F8);
    return &D_801F69F8;
}

void func_801F58D0(Ride *r) {
    Focus *focus;
    Player *pl;
    s32 id;
    s32 state;
    s32 busy;

    if (r->unk5 == 0) {
        focus = &D_801C34EC->focus;
        if (func_80124A94(D_801C34EC, focus->unk18, &id)) {
            state = D_801C34EC->focus.unk24[id];
            if (state == 1) {
                busy = 0;
                if (r->car != 0) {
                    busy = r->car->unk8 != 0x80;
                }
                if (!busy) {
                r->unk5 = state;
                r->car->unk8 -= 20;
                r->car->unk9 -= 20;
                func_8013CAE0(D_801C34F4, 0xF, &r->car->pos);
                func_8011BC6C(&r->car->pos, 0, 0x32, 0x49, 0, 0);
                if (r->unk7 < 5) {
                    pl = func_801244FC(D_801C34EC, id);
                    if (pl != 0) {
                        if (pl->unk82A) {
                            pl->score += 1000;
                        } else {
                            pl->score += 500;
                        }
                        func_801544FC(D_801C34EC->unk496C, &r->car->pos, &pl->unk1E4);
                    }
                }
                }
            }
        }
    }
}

void func_801F5A68(Ride *r) {
    Contact c;
    Vec3 v;
    s32 i;

    r->car->unk8--;
    if (r->car->unk8 < 40) {
        r->car->unk8 = 40;
    }
    r->car->unk9--;
    if (r->car->unk9 < 40) {
        r->car->unk9 = 40;
    }
    r->car->rot.vz += 0x38;
    func_8015A05C(&r->car->rot, &r->car->mat);
    r->car->pos.vz -= 0x18;
    if (!(rand() & 3)) {
        func_80124CF4(&v, &r->car->pos, 0x7F, 0x7F, 0x7F);
        func_8013CAE0(D_801C34F4, 0xE, &v);
        func_8011BC6C(&v, 0, 0x23, 0x49, 0, 0);
    }
    func_801683EC(r->car, &c, 1, &r->car->mat, &r->car->pos);
    if (c.hit) {
        func_8013CAE0(D_801C34F4, 0x10, &r->car->pos);
        func_8011BC6C(&r->car->pos, 0, 0x32, 0x49, 0, 0);
        for (i = 0; i < 5; i++) {
            func_80124CF4(&v, &r->car->pos, 0xFF, 0xFF, 0);
            func_8011BC6C(&v, 0, (rand() & 0x1F) + 0xA, 0x18, (rand() & 0x1F) + 0x64, 1);
        }
        if (rand() & 1) {
            func_801254DC(&r->car->pos, 0x2EE0, -0x2EE0, 0x898);
            r->wp = 1;
        } else {
            func_801254DC(&r->car->pos, 0x2EE0, 0x2EE0, 0xA00);
            r->wp = 3;
        }
        r->unk5 = 0;
        r->unk7++;
        r->car->unk8 = 0x80;
        r->car->unk9 = 0x80;
    }
}

/* the gates */

void func_801F5D1C(Gate *g, s32 which) {
    g->state = 0;
    g->timer = 0;
    g->obj = 0;
    g->lift = 0;
    switch (which) {
    case 0:
        g->pos.vx = -0xC0;
        g->pos.vy = 0x18C0;
        g->pos.vz = 0x200;
        break;
    case 1:
        g->pos.vx = 0x1528;
        g->pos.vy = -0x120;
        g->pos.vz = 0x200;
        break;
    case 2:
        g->pos.vx = 0x14C0;
        g->pos.vy = -0x16C8;
        g->pos.vz = 0x200;
        break;
    }
}

void func_801F5D9C(Gate *g, Obj *obj) {
    g->obj = obj;
    obj->hdr.f.unk2 = func_8012A0B8(D_801C34F0, 0x14, g, &g->pos);
}

void func_801F5DDC(Gate *g, Lift *lift) {
    g->lift = lift;
}

void func_801F5DE8(Gate *g) {
    Vec3 v;
    Vec3 p;
    Focus *focus;
    Light *lights;
    Player *pl;
    s32 id;
    s32 state;
    s32 i;

    if (g->obj->state != 2) {
        focus = &D_801C34EC->focus;
        if (func_80124A94(D_801C34EC, focus->unk18, &id)) {
            state = D_801C34EC->focus.unk24[id];
            if (state == 1 && focus->unk10->unk20 == 6) {
                g->state = state;
                g->speed = 0x10;
                lights = D_801C34EC->lights;
                if (g->pos.vx == -0xC0) {
                    func_801254DC(&p, -0x4C8, 0x14B8, 0x200);
                    for (i = 0; i < 5; i++) {
                        func_80124CF4(&v, &p, 0xFF, 0xFF, 0x7F);
                        func_8013CAE0(D_801C34F4, 0xE, &v);
                        func_8011BC6C(&v, 0, (rand() & 0x1F) + 0x14, 0x49, 0, 0);
                    }
                    func_801254DC(&p, 0x338, 0x1CA8, 0x200);
                    for (i = 0; i < 5; i++) {
                        func_80124CF4(&v, &p, 0xFF, 0xFF, 0x7F);
                        func_8013CAE0(D_801C34F4, 0xE, &v);
                        func_8011BC6C(&v, 0, (rand() & 0x1F) + 0x14, 0x49, 0, 0);
                    }
                    lights[1].unkC = 0x6F;
                    lights[1].unk1E = 1;
                    lights[2].unkC = 0x6F;
                    lights[2].unk1E = 1;
                } else if (g->pos.vx == 0x1528) {
                    func_801254DC(&p, 0x1940, 0x2F0, 0x200);
                    for (i = 0; i < 5; i++) {
                        func_80124CF4(&v, &p, 0xFF, 0xFF, 0x7F);
                        func_8013CAE0(D_801C34F4, 0xE, &v);
                        func_8011BC6C(&v, 0, (rand() & 0x1F) + 0x14, 0x49, 0, 0);
                    }
                    func_801254DC(&p, 0x1140, 0x4F8, 0x200);
                    for (i = 0; i < 5; i++) {
                        func_80124CF4(&v, &p, 0xFF, 0xFF, 0x7F);
                        func_8013CAE0(D_801C34F4, 0xE, &v);
                        func_8011BC6C(&v, 0, (rand() & 0x1F) + 0x14, 0x49, 0, 0);
                    }
                    lights[17].unkC = 0x6C;
                    lights[17].unk1E = 1;
                    lights[18].unkC = 0x6C;
                    lights[18].unk1E = 1;
                } else {
                    func_801254DC(&p, 0x18D0, -0x14B0, 0x200);
                    for (i = 0; i < 5; i++) {
                        func_80124CF4(&v, &p, 0xFF, 0xFF, 0x7F);
                        func_8013CAE0(D_801C34F4, 0xE, &v);
                        func_8011BC6C(&v, 0, (rand() & 0x1F) + 0x14, 0x49, 0, 0);
                    }
                    func_801254DC(&p, 0x10D0, -0x1CB8, 0x200);
                    for (i = 0; i < 5; i++) {
                        func_80124CF4(&v, &p, 0xFF, 0xFF, 0x7F);
                        func_8013CAE0(D_801C34F4, 0xE, &v);
                        func_8011BC6C(&v, 0, (rand() & 0x1F) + 0x14, 0x49, 0, 0);
                    }
                    lights[27].unkC = 0x69;
                    lights[27].unk1E = 1;
                    lights[28].unkC = 0x69;
                    lights[28].unk1E = 1;
                }
                pl = func_801244FC(D_801C34EC, id);
                if (pl != 0) {
                    if (pl->unk82A) {
                        pl->score += 1000;
                    } else {
                        pl->score += 500;
                    }
                    func_801544FC(D_801C34EC->unk496C, &g->pos, &pl->unk1E4);
                }
            }
        }
    }
}

void func_801F627C(Gate *g) {
    Vec3 v;
    Lift *lift;
    s32 snd;

    g->timer++;
    lift = g->lift;
    lift->pos.vz += g->speed;
    g->pos.vz = lift->pos.vz;
    if (g->timer < 120) {
        if (!(rand() & 3)) {
            func_80124CF4(&v, &g->pos, 0xFF, 0xFF, 0x7F);
            if (rand() & 3) {
                func_8013CAE0(D_801C34F4, 0xF, &v);
            } else {
                func_8013CAE0(D_801C34F4, 0xE, &v);
            }
            func_8011BC6C(&v, 0, (rand() & 0x1F) + 0x14, 0x49, 0, 0);
        }
        if (g->timer == 10) {
            func_8016D6BC(g->obj, 1);
        }
        if (g->timer >= 16) {
            g->speed = func_80176CBC(g->speed, -0x50, 1);
        }
        if (g->timer == 100) {
            func_8013CAE0(D_801C34F4, 0x10, &v);
            func_8011BC6C(&v, 0, 300, 0x49, 0, 0);
        }
    } else {
        g->state = 0;
        func_8016D6BC(g->obj, 2);
    }
}

/* the racers */

void func_801F6420(void) {
    s32 i;

    D_801F76A4 = 0;
    for (i = 0; i < 4; i++) {
        func_801F6628(&D_801F6A04[i], i);
    }
    D_801F76B4.vx = 0x1E0;
    D_801F76B4.vy = -0x1220;
    D_801F76B4.vz = 0xC8;
    D_801F76C4.vx = 0;
    D_801F76C4.vy = 0x22B8;
    D_801F76C4.vz = 0x1E0;
}

void func_801F64AC(Obj *obj, s32 arg1) {
    s32 idx = obj->hdr.f.unk2 - 1;

    D_801F76A4++;
    func_801F6638(&D_801F6A04[idx], obj, arg1);
}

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

static inline void SoundAt(s32 x, s32 y, s32 z) {
    D_801C31CC.pos = &D_801C3100;
    D_801C3100.vx = x;
    D_801C3100.vy = y;
    D_801C3100.vz = z;
    func_8013BDCC(D_801C34F4, 0, 0);
}

void func_801F6514(void) {
    s32 i;

    for (i = 0; i < D_801F76A4; i++) {
        func_801F66F4(&D_801F6A04[i]);
    }
    SetSound(0x27, 0x27);
    if (func_8013C568(D_801C34F4, &D_801F76C4) < func_8013C568(D_801C34F4, &D_801F76B4)) {
        SetSoundPos(&D_801F76C4);
    } else {
        SetSoundPos(&D_801F76B4);
    }
    func_8013BDCC(D_801C34F4, 0, 0);
}

void func_801F6628(Racer *rc, s32 idx) {
    rc->idx = idx;
    rc->car = 0;
}

void func_801F6638(Racer *rc, Obj *obj, s32 arg2) {
    Racer *self;

    rc->car = func_80114368(obj);
    self = &D_801F6A04[rc->idx];
    D_801F7694[rc->idx] = func_8012A0B8(D_801C34F0, 2, self, &rc->car->pos);
    rc->unk2C0 = arg2;
    rc->timer = 1;
    rc->car->unkC = 0;
}

void func_801F66F4(Racer *rc) {
    NearList near;
    Vec3 *pos;
    Player *pl;
    s32 id;
    s32 i;

    if (rc->timer != 0) {
        rc->timer -= func_80178A1C();
        if (rc->timer <= 0) {
            rc->timer = 0;
            if (rand() & 1) {
                rc->unk31C = 1;
            } else {
                rc->unk31C = 0x2E;
            }
            func_80116204(rc, rc->car, D_801C34EC->unk3C44, rc->unk2C0, D_801F7694[rc->idx], rc->unk31C);
        }
        return;
    }
    if (rc->unk2E0 < 0) {
        rc->unk2E0 = 1;
        if (rc->timer < 2) {
            rc->timer = 300;
        }
        SetSound(1, 360);
        func_8013BEA8(D_801C34F4);
        return;
    }
    func_80119BF4(rc);
    SetSound(1, 360);
    SetSoundPos(&rc->car->pos);
    D_801C31CC.unk14 = rc->unk278 * 60 / rc->unk280 + 60;
    D_801C31CC.unk10 = -1;
    func_8013BDCC(D_801C34F4, 0, 0);
    func_801787D8(&rc->car->pos, &near);
    for (i = 0; i < near.count; i++) {
        if (near.e[i].type == 0x7D2) {
            SVECTOR rot;

            func_80125518(&rot, 0, 0, 0x1000);
            func_801174C8(rc, &rot);
            rc->unk2E0 = -1;
            rc->timer = 1;
            if (rc->unk2D4 < 600) {
                if (func_80124A30(D_801C34EC, rc->unk268, &id)) {
                    pl = func_801244FC(D_801C34EC, id);
                    if (pl != 0) {
                        if (pl->unk82A) {
                            pl->score += 1000;
                        } else {
                            pl->score += 500;
                        }
                        func_801544FC(D_801C34EC->unk496C, &rc->car->pos, &pl->unk1E4);
                    }
                }
            }
        }
    }
}

}
