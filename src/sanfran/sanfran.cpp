#include "game.h"

/* SANFRAN.BIN: San Francisco level overlay (a car lifted off and dropped, a blast set piece, four racers) */

extern "C" {

/* lifts a car into the air, swings it and drops it once it is shot down */
struct Hoist : Listener {
    s8 hp;
    u8 active;
    u8 dir; /* swing direction */
    u8 pad7[0xC - 0x7];
    s16 timer;
    u8 padE[0x10 - 0xE];
    Vec3 vel;
    Vec3 pos;
    u8 pad28[0x34 - 0x28];
    SVECTOR rot;
    MATRIX mat;
    Obj *obj;
    Obj *obj2;
    Car *car;
};

/* blast set piece, set off by shooting it */
struct Blast : Listener {
    s8 hp;
    u8 active;
    s16 timer;
    Vec3 vel;
    Vec3 pos;
    Obj *obj;
    Obj *obj2;
    Obj *debris;
    Car *car;
};

/* path-following state at the start of a driven object */
struct Driver {
    u8 pad0[0x38];
    Car *car;
    Car *target;
    void *path;
    u8 pad44[0x66 - 0x44];
    u8 unk66;
    u8 pad67[0x74 - 0x67];
};

/* racer driving the city circuit */
struct Racer : Driver, Listener {
    u8 pad78[0x278 - 0x78];
    s32 unk278;
    s32 pad27C;
    s32 unk280;
    u8 pad284[0x2C0 - 0x284];
    s32 kind;
    s32 unk2C4;
    u8 pad2C8[0x2D8 - 0x2C8];
    s32 unk2D8;
    u8 pad2DC[0x2E0 - 0x2DC];
    s16 unk2E0;
    u8 pad2E2[0x306 - 0x2E2];
    u8 unk306;
    u8 pad307[0x312 - 0x307];
    u8 unk312;
    u8 pad313[0x318 - 0x313];
    s32 idx;
    s32 unk31C;
    s32 timer;
    s32 unk324;
    s32 unk328;
    s32 unk32C;
};

/* particle returned by func_8011D40C */
typedef struct Particle {
    u8 pad0[0xC];
    Vec3 vel;
    u8 pad18[0x20 - 0x18];
    SVECTOR rot;
    u8 pad28[0x33 - 0x28];
    u8 unk33;
    u8 unk34;
    u8 unk35;
    u8 unk36;
    u8 unk37;
    u8 unk38;
    u8 pad39[0x3B - 0x39];
    u8 unk3B;
    u8 unk3C;
    u8 pad3D;
    u8 unk3E;
} Particle;

s32 func_800FF594(void *, Vec3 *);
Car *func_80114368(Obj *);
void func_80116204(Racer *, Car *, void *, s32, s32, s32);
void func_80119BBC(Racer *);
void func_80119BF4(Racer *);
void func_8011BC6C(Vec3 *, Vec3 *, s32, s32, s32, s32);
Particle *func_8011D40C(Vec3 *, s32, s32, s32);
s32 func_80122F24(Game *, Vec3 *, s32, s32 *);
Player *func_801244FC(Game *, s32);
s32 func_80124A94(Game *, s32, s32 *);
void func_80124CF4(Vec3 *, Vec3 *, s32, s32, s32);
void func_80124FC8(Vec3 *, Vec3 *, Vec3 *);
void func_80125050(Vec3 *, Vec3 *, Vec3 *);
s32 func_801250C8(Vec3 *, Vec3 *);
void func_80125130(Vec3 *, Vec3 *);
void func_801253C8(Vec3 *, Vec3 *);
void func_801254DC(Vec3 *, s32, s32, s32);
void func_80125518(SVECTOR *, s32, s32, s32);
s32 func_8012A0B8(s32, s32, Listener *, Vec3 *);
void func_8013BDCC(s32, s32, s32);
void func_8013BEA8(s32);
void func_8013CAE0(s32, s32, Vec3 *);
void func_8014A344(void *, s32, Vec3 *, SVECTOR *, s32, s32, s32, s32);
void func_801544FC(void *, Vec3 *, void *);
void func_8015A05C(SVECTOR *, MATRIX *); /* RotMatrixYXZ */
void func_801640EC(s16 *);
void func_80164F34(Obj *, Vec3 *, void *, s32, s32);
void func_8016D6BC(Obj *, s32);
void func_8016F740(MATRIX *, Vec3 *, Vec3 *);
s32 func_80176C1C(s32, s32, s32);
s32 func_80176CBC(s32, s32, s32);
s16 func_80178A1C(void);

void func_801F5EF8(Racer *rc, s32 idx);
void func_801F5F08(Racer *rc, Obj *obj, s32 kind);
void func_801F5FE8(Racer *rc);

extern const s32 D_801F5410 = 0xB; /* overlay id */

s32 D_801F6D7C; /* hoisted car swing speed */
s32 D_801F6D80; /* blast car tilt speed */
Racer D_801F6D84[4];
s32 D_801F7A44[4];
s32 D_801F7A54; /* racers in use */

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

/* the hoist */

void func_801F542C(Hoist *h) {
    h->hp = 0x28;
    h->active = 0;
    h->timer = 0;
    func_801254DC(&h->pos, 0x1848, 0x3551, 0x7B2);
    func_801254DC(&h->vel, 0, 0, 0);
    h->obj = 0;
    h->obj2 = 0;
    h->car = 0;
}

void func_801F5490(Hoist *h, Obj *obj) {
    h->obj = obj;
    obj->hdr.f.unk2 = func_8012A0B8(D_801C34F0, 0xA, h, &h->pos);
}

void func_801F54D0(Hoist *h, Obj *obj) {
    h->obj2 = obj;
}

void func_801F54DC(Hoist *h, Car *car) {
    h->car = car;
    h->car->unkC = 1;
    h->car->unkD = 1;
    func_801253C8(&h->car->pos, &h->pos);
    func_80125518(&h->car->rot, -0x400, 0, 0x800);
    func_80125518(&h->rot, -0x400, 0, 0x800);
    func_8015A05C(&h->car->rot, &h->car->mat);
    func_8015A05C(&h->rot, &h->mat);
    car->obj->hdr.f.unk2 = func_8012A0B8(D_801C34F0, 0xA, h, &h->pos);
}

void func_801F55B8(Hoist *h, s32 arg1, s32 dmg) {
    Focus *focus;
    Player *pl;
    s32 id;

    focus = &D_801C34EC->focus;
    if (func_80124A94(D_801C34EC, focus->unk18, &id)) {
        if (D_801C34EC->focus.unk24[id] == 1) {
            if (h->hp > 0) {
                h->hp -= dmg;
                if (focus->unk10 != 0) {
                    if (focus->unk10->unk20 == 6 || focus->unk10->unk20 == 7) {
                        h->hp = 0;
                    }
                }
                if (h->hp <= 0) {
                    h->active = 1;
                    func_8013CAE0(D_801C34F4, 0xF, &h->pos);
                    func_8011BC6C(&h->pos, 0, 100, 5, 0, 0);
                    h->dir = 1;
                    h->vel.vy = 0;
                    h->vel.vz = 0x20;
                    pl = func_801244FC(D_801C34EC, id);
                    if (pl != 0) {
                        if (pl->unk82A) {
                            pl->score += 1000;
                        } else {
                            pl->score += 500;
                        }
                        func_801544FC(D_801C34EC->unk496C, &h->pos, &pl->unk1E4);
                    }
                }
            }
        }
    }
}

void func_801F5750(Hoist *h) {
    s32 n;
    s32 i;

    n = D_801C34EC->unk12728;
    for (i = 0; i < n; i++) {
        Car *c = D_801C34EC->unk1240C[i];

        if (func_801250C8(&h->car->pos, &c->pos) < 0xC08) {
            h->car->unkC = 1;
            return;
        }
        h->car->unkC = 0;
    }
}

void func_801F581C(Hoist *h) {
    Vec3 d;
    Vec3 n;
    Vec3 drop = { 0x1888, 0x1DA8, 0x5E8 };

    h->timer++;
    if (h->timer < 50) {
        func_8016D6BC(h->obj, 1);
        if (h->dir) {
            D_801F6D7C = func_80176CBC(D_801F6D7C, 0x22, 1);
            h->car->rot.vx += D_801F6D7C;
            if (h->car->rot.vx >= -0x355) {
                h->dir = 0;
            }
        } else {
            D_801F6D7C = func_80176CBC(D_801F6D7C, -0x22, 1);
            h->car->rot.vx += D_801F6D7C;
            if (h->car->rot.vx < -0x38D) {
                h->dir = 1;
            }
        }
        func_8015A05C(&h->car->rot, &h->car->mat);
        h->vel.vz--;
        h->car->pos.vy += 8;
        h->car->pos.vz += h->vel.vz;
        if (rand() & 1) {
            func_8013CAE0(D_801C34F4, 0xE, &h->car->pos);
            func_8011BC6C(&h->car->pos, 0, (rand() & 0x1F) + 0x1E, 0x49, 0, 0);
        }
    } else if (h->timer < 150) {
        func_80125050(&h->car->pos, &drop, &d);
        func_80125130(&d, &n);
        h->rot.vx = func_80176CBC(h->rot.vx, n.vx, 1);
        func_8015A05C(&h->rot, &h->mat);
        if (h->timer < 80) {
            if (h->dir) {
                D_801F6D7C = func_80176CBC(D_801F6D7C, 0x22, 1);
                h->car->rot.vx += D_801F6D7C;
                if (h->car->rot.vx >= -0x271) {
                    h->dir = 0;
                }
            } else {
                D_801F6D7C = func_80176CBC(D_801F6D7C, -0x22, 1);
                h->car->rot.vx += D_801F6D7C;
                if (h->car->rot.vx < -0x2E2) {
                    h->dir = 1;
                }
            }
            h->car->rot.vz = func_80176CBC(h->car->rot.vz, h->rot.vz, 5);
        } else {
            h->car->rot.vx = func_80176CBC(h->car->rot.vx, h->rot.vx, 3);
            h->car->rot.vz = func_80176CBC(h->car->rot.vz, h->rot.vz, 3);
        }
        func_8015A05C(&h->car->rot, &h->car->mat);
        if (h->car->pos.vz - h->pos.vz < 400) {
            h->vel.vy = func_80176CBC(h->vel.vy, 0x20, 1);
        } else {
            h->vel.vy += 4;
            if (h->vel.vy > 200) {
                h->vel.vy = 200;
            }
        }
        h->vel.vz = func_80176CBC(h->vel.vz, 0, 1);
        func_8016F740(&h->mat, &h->vel, &n);
        func_80124FC8(&h->car->pos, &n, &h->car->pos);
        func_8013CAE0(D_801C34F4, 0xE, &h->car->pos);
        func_8011BC6C(&h->car->pos, 0, (rand() & 0x1F) + 0x1E, 0x49, 0, 0);
    } else if (h->timer == 150) {
        func_8013CAE0(D_801C34F4, 0x10, &h->car->pos);
        func_8011BC6C(&h->car->pos, 0, 200, 0x48, 0, 0);
        func_80164F34(h->car->obj, &h->car->pos, 0, 0x32, 0xFA);
        h->car->unkC = 0;
    } else if (h->timer < 200) {
        func_80124CF4(&d, &drop, 0x7FF, 0x1FF, 0xFF);
        func_8013CAE0(D_801C34F4, 0xF, &d);
        func_8011BC6C(&d, 0, (rand() & 0x3F) + 0x32, 0x48, 0, 0);
        func_80124CF4(&d, &drop, 0x7FF, 0x1FF, 0xFF);
        func_8011BC6C(&d, 0, (rand() & 0x3F) + 0x32, 0x14, 0, 0);
    } else {
        func_8016D6BC(h->obj2, 1);
        h->active = 0;
    }
}

/* the racers */

void func_801F5DE0(void) {
    s32 i;

    D_801F7A54 = 0;
    for (i = 0; i < 4; i++) {
        func_801F5EF8(&D_801F6D84[i], i);
    }
}

void func_801F5E34(Obj *obj, s32 kind) {
    func_801F5F08(&D_801F6D84[D_801F7A54], obj, kind);
    D_801F7A54++;
}

void func_801F5E94(void) {
    s32 i;

    for (i = 0; i < D_801F7A54; i++) {
        func_801F5FE8(&D_801F6D84[i]);
    }
}

void func_801F5EF8(Racer *rc, s32 idx) {
    rc->idx = idx;
    rc->car = 0;
}

void func_801F5F08(Racer *rc, Obj *obj, s32 kind) {
    Racer *self;

    rc->car = func_80114368(obj);
    self = &D_801F6D84[rc->idx];
    D_801F7A44[rc->idx] = func_8012A0B8(D_801C34F0, 2, self, &rc->car->pos);
    rc->kind = kind;
    if (rc->kind == 0x168) {
        rc->unk31C = 7;
    } else if (rand() & 1) {
        rc->unk31C = 0x10;
    } else {
        rc->unk31C = 0x16;
    }
    rc->timer = 1;
    rc->car->unkC = 0;
}

static inline void Shoot(Game *g, Vec3 *pos, SVECTOR *rot, s32 kind, s32 owner) {
    func_8014A344(g->unk496C, 8, pos, rot, 0, kind, owner, 0);
}

void func_801F5FE8(Racer *rc) {
    Vec3 d;
    Vec3 v;
    SVECTOR rot;
    s32 tmp;
    s32 seg;
    s32 loud;

    if (rc->timer != 0) {
        if (rc->timer > 0) {
            if (!func_80122F24(D_801C34EC, &rc->car->pos, 0x2EE0, &tmp)) {
                rc->timer -= func_80178A1C();
            }
            if (rc->kind == 0x168) {
                SetSound(0x67, 0x67);
                func_8013BEA8(D_801C34F4);
            }
        }
        if (rc->timer < 2) {
            rc->timer = 0;
            if (rc->kind == 0x169) {
                if (rand() & 1) {
                    rc->unk31C = 0x10;
                } else {
                    rc->unk31C = 0x16;
                }
            }
            func_80116204(rc, rc->car, D_801C34EC->unk3C44, rc->kind, D_801F7A44[rc->idx], rc->unk31C);
            func_80119BBC(rc);
            rc->car->pos.vz += 0x10;
        }
        return;
    }
    if (rc->unk2E0 < 0) {
        rc->unk2E0 = 1;
        if (rc->timer < 2) {
            rc->timer = 300;
        }
        return;
    }
    if (rc->unk306 == 0) {
        if (rc->kind == 0x168) {
            SetSound(0x67, 0x67);
            SetSoundPos(&rc->car->pos);
            D_801C31CC.unk14 = rc->unk278 * 0x7F / rc->unk280;
            D_801C31CC.unk10 = -1;
            func_8013BDCC(D_801C34F4, 0, 0);
            seg = func_800FF594(rc->path, &rc->car->pos);
            if (seg < 5 || seg >= 8) {
                rc->unk306 = 1;
                rc->unk66 = 1;
                rc->unk2D8 = 600;
            }
        }
        loud = 0;
        if (rc->kind == 0x169) {
            loud = (rand() % 128) == 0;
        }
        if (loud) {
            SetSound(0x69, 0x69);
            SetSoundPos(&rc->car->pos);
            func_8013BDCC(D_801C34F4, 0, 0);
        }
        if (rc->unk312) {
            if (rc->unk324 != 0) {
                rc->unk324 -= func_80178A1C();
                if (rc->unk324 < 0) {
                    rc->unk324 = 0;
                }
            } else {
                func_80125050(&rc->car->pos, &rc->target->pos, &v);
                func_80125130(&v, &d);
                rc->unk328 = func_80176C1C(rc->unk328, d.vx, 3);
                rot.vx = rc->unk328;
                rot.vy = 0;
                rot.vz = rc->car->rot.vz;
                func_801640EC(&rot.vz);
                if (rc->unk32C == 0) {
                    v.vx = 0x20;
                } else {
                    v.vx = -0x20;
                }
                rc->unk32C = rc->unk32C == 0;
                v.vy = 0;
                v.vz = 0x28;
                func_8016F740(&rc->car->mat, &v, &d);
                func_80124FC8(&d, &rc->car->pos, &d);
                Shoot(D_801C34EC, &d, &rot, rc->kind, rc->unk2C4);
                rc->unk324 = 7;
            }
        } else if (rc->unk328 != 0) {
            rc->unk328 = 0;
        }
    } else if (rc->kind == 0x168) {
        SetSound(0x67, 0x67);
        func_8013BEA8(D_801C34F4);
    }
    func_80119BF4(rc);
}

/* the blast */

void func_801F648C(Blast *b) {
    b->hp = 0x28;
    b->active = 0;
    b->timer = 0;
    func_801254DC(&b->pos, 0xB, 0x3660, 0x1230);
    func_801254DC(&b->vel, 0, 0, 0);
    b->obj = 0;
    b->obj2 = 0;
    b->car = 0;
}

void func_801F64F0(Blast *b, Obj *obj) {
    b->obj = obj;
    obj->hdr.f.unk2 = func_8012A0B8(D_801C34F0, 9, b, &b->pos);
}

void func_801F6530(Blast *b, Obj *obj) {
    b->obj2 = obj;
    b->debris = obj->unk14;
}

void func_801F6548(Blast *b, Car *car) {
    b->car = car;
    b->car->unkC = 0;
    b->car->unkD = 0;
    func_801253C8(&b->car->pos, &b->pos);
    func_80125518(&b->car->rot, -0x382, 0x800, 0x400);
    func_8015A05C(&b->car->rot, &b->car->mat);
}

void func_801F65C0(Blast *b, s32 arg1, s32 dmg) {
    Focus *focus;
    Player *pl;
    s32 id;
    s32 state;

    focus = &D_801C34EC->focus;
    if (func_80124A94(D_801C34EC, focus->unk18, &id)) {
        state = D_801C34EC->focus.unk24[id];
        if (state == 1 && focus->unk10 != 0) {
            if (b->hp > 0) {
                b->hp -= dmg;
                if (focus->unk10->unk20 == 6 || focus->unk10->unk20 == 7) {
                    b->hp = 0;
                }
                if (b->hp <= 0) {
                    b->active = state;
                    b->vel.vz = 0x40;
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
}

void func_801F6724(Blast *b) {
    Vec3 v;
    Vec3 at = { 0xB, 0x3660, 0x898 };
    Particle *p;
    Light *lights;
    s32 i;

    b->timer++;
    if (b->timer < 20) {
        if (b->timer == 10) {
            func_8013CAE0(D_801C34F4, 0x10, 0);
            func_8011BC6C(&at, 0, 200, 0x49, 0, 0);
        }
    } else if (b->timer < 180) {
        if (b->timer == 20) {
            p = func_8011D40C(&at, 0xA0, 0, 0x48);
            p->rot.vx = 0;
            p->rot.vy = 0;
            p->rot.vz = 0x38;
            p->unk3E = 0;
            p->vel.vx = 0;
            p->vel.vy = 0;
            p->vel.vz = 0x50;
            p->unk33 = 0x7F;
            p->unk34 = 0x4B;
            p->unk35 = 0x3F;
            p->unk36 = 0;
            p->unk37 = 2;
            p->unk38 = 0;
            p->unk3B = 0x49;
            p->unk3C = 0x80;
        }
        if (!(rand() & 7)) {
            func_80124CF4(&v, &b->car->pos, 0x1FF, 0x1FF, 0x7FB);
            func_8013CAE0(D_801C34F4, 0xE, 0);
            func_8011BC6C(&v, 0, (rand() & 0x3F) + 0x4B, 0x49, 0, 0);
        }
    } else if (b->timer < 330) {
        if (b->timer == 180) {
            b->car->unkC = 1;
            func_8016D6BC(b->obj, 1);
            for (i = 0; i < 5; i++) {
                func_80124CF4(&v, &at, 0xFF, 0x1FF, 0);
                v.vz = 0x1130;
                func_8011BC6C(&v, 0, (rand() & 0x1F) + 0x32, 0x18, (rand() & 0x1F) + 0x12C, 1);
            }
        }
        if (b->car->pos.vx > 0x730) {
            D_801F6D80 = func_80176CBC(D_801F6D80, -0x16, 5);
            if (rand() & 1) {
                func_80124CF4(&v, &b->car->pos, 0xFF, 0x3FF, 0x3FF);
                func_8013CAE0(D_801C34F4, 0xE, 0);
                func_8011BC6C(&v, 0, (rand() & 0x3F) + 0x4B, 0x49, 0, 0);
            }
            if ((s16)(b->timer % 30) == 0) {
                func_80124CF4(&v, &b->car->pos, 0xFF, 0x3FF, 0x1FF);
                v.vx -= 400;
                func_80164F34(b->debris, &v, 0, 0x32, 0x64);
            }
        } else {
            D_801F6D80 = func_80176CBC(D_801F6D80, 5, 1);
        }
        b->car->rot.vx += D_801F6D80;
        b->car->rot.vy += 2;
        if (b->car->rot.vx > -0x155) {
            b->car->rot.vx = -0x155;
        }
        if (b->car->rot.vx < -0x31C) {
            b->car->rot.vx = -0x31C;
        }
        func_8015A05C(&b->car->rot, &b->car->mat);
        b->vel.vz -= 2;
        b->car->pos.vx += 0x28;
        if (b->car->pos.vx > 0x910) {
            b->car->pos.vx = 0x910;
        }
        b->car->pos.vz += b->vel.vz;
        if (b->car->pos.vz < 0xA00) {
            b->car->pos.vz = 0xA00;
        }
    } else if (b->timer == 330) {
        for (i = 0; i < 5; i++) {
            func_80124CF4(&v, &b->car->pos, 0xFF, 0x1FF, 0);
            v.vz = 0xA00 + i * 200;
            func_8013CAE0(D_801C34F4, 0xF, 0);
            func_8011BC6C(&v, 0, (rand() & 0x3F) + 0x96, 0x49, 0, 0);
            func_80164F34(b->debris, &v, 0, 0x32, 0x64);
            func_8011BC6C(&v, 0, (rand() & 0x1F) + 0x32, 0x18, (rand() & 0x1F) + 0x12C, 1);
        }
    } else if (b->timer == 350) {
        lights = D_801C34EC->lights;
        lights[41].unk18 = 0x84;
        lights[41].unk1E = 7;
        lights[132].unkE = 0x29;
        lights[132].unk1E = 2;
        func_8016D6BC(b->obj2, 1);
        b->car->unkC = 0;
        b->active = 0;
    }
}

}
