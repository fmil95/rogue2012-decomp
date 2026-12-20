#include "game.h"

/* GREEK.BIN: Greek level overlay (two statues that come alive and drive along a path) */

extern "C" {

typedef struct PathNode {
    u8 pad0[0x8];
    s32 unk8;
    u8 padC[0x20 - 0xC];
} PathNode;

typedef struct Path {
    PathNode *nodes;
} Path;

/* the part of a driven object at its start (path following state) */
struct Driver {
    u8 pad0[0x1C];
    s16 unk1C;
    u8 pad1E[0x38 - 0x1E];
    Car *unk38;
    u8 pad3C[0x40 - 0x3C];
    Path *path;
    u8 pad44[0x58 - 0x44];
    s16 node;
    u8 pad5A[0x66 - 0x5A];
    u8 unk66;
    u8 unk67;
    u8 pad68[0x74 - 0x68];
};

/* second base at 0x74: converting a Statue * to Listener * is null-checked */
struct Statue : Driver, Listener {
    MATRIX mat;
    u8 pad98[0xB8 - 0x98];
    u8 unkB8[4];
    s32 unkBC;
    u8 padC0[0x260 - 0xC0];
    SVECTOR rot;
    u8 pad268[0x274 - 0x268];
    s32 unk274;
    s32 unk278;
    s32 pad27C;
    s32 unk280;
    u8 pad284[0x294 - 0x284];
    s32 unk294;
    s32 unk298;
    s32 pad29C;
    s32 unk2A0;
    u8 pad2A4[0x2AC - 0x2A4];
    s32 unk2AC;
    s32 pad2B0;
    s32 unk2B4;
    s32 unk2B8;
    u8 pad2BC[0x2C4 - 0x2BC];
    s32 unk2C4;
    u8 pad2C8[0x2E0 - 0x2C8];
    s16 unk2E0;
    u8 pad2E2[0x2EA - 0x2E2];
    s16 unk2EA;
    u8 pad2EC[0x2FE - 0x2EC];
    u16 unk2FE;
    u8 unk300;
    u8 pad301[0x318 - 0x301];
    Car *car;
    s32 pad31C;
    Obj *unk320;
    Obj *unk324;
    s32 unk328;
    s32 unk32C;
    s32 unk330;
    s32 unk334;
    s32 idx;
    s32 pad33C;
    s32 timer;
    s32 unk344;
    s32 unk348;
    u8 active;
    u8 pad34D[3];
};

void func_80100630(Statue *);
void func_8010FCF0(Player *, s32);
Car *func_80114368(Obj *);
void func_80116204(Statue *, Car *, void *, s32, s32, s32);
void func_801174C8(Statue *, s32);
void func_801181F0(Statue *);
s32 func_8012A0B8(s32, s32, Listener *, Vec3 *);
Player *func_801244FC(Game *, s32);
s32 func_80124A94(Game *, s32, s32 *);
void func_80125464(SVECTOR *, SVECTOR *);
void func_80125490(MATRIX *, MATRIX *);
void func_80125518(SVECTOR *, s32, s32, s32);
void func_8013CEA0(Sfx *, s32);
void func_8013CEBC(Sfx *, Vec3 *, s32);
void func_8013CF68(Sfx *);
void func_8015A05C(SVECTOR *, MATRIX *); /* RotMatrixYXZ */
void func_8016408C(s32 *);
void func_801683EC(Car *, void *, s32, MATRIX *, Vec3 *);
s32 func_80176C1C(s32, s32, s32);
s32 func_80176CBC(s32, s32, s32);
s16 func_80178A1C(void);

void func_801F551C(Statue *st, s32 idx);
void func_801F553C(Statue *st, Obj *obj, s32 type);
void func_801F565C(Statue *st);
void func_801F5E38(Statue *st);

extern const s32 D_801F5410 = 13; /* overlay id */

Statue D_801F5E64[2];
s32 D_801F6504[4];
Sfx D_801F6514;

void func_801F5414(void) {
    s32 i;

    for (i = 0; i < 2; i++) {
        func_801F551C(&D_801F5E64[i], i);
    }
    func_8013CEA0(&D_801F6514, 0x22);
}

void func_801F5470(Obj *obj, s32 type) {
    s32 idx = obj->hdr.f.unk2;

    func_801F553C(&D_801F5E64[0], obj, type);
}

void func_801F54A8(void) {
    s32 i;

    for (i = 0; i < 2; i++) {
        func_801F565C(&D_801F5E64[i]);
    }
    func_8013CF68(&D_801F6514);
}

void func_801F54FC(Statue *st) {
    func_801F5E38(st);
}

void func_801F551C(Statue *st, s32 idx) {
    st->idx = idx;
    st->car = 0;
    st->unk324 = 0;
    st->unk328 = 0;
    st->unk320 = 0;
    st->active = 0;
}

void func_801F553C(Statue *st, Obj *obj, s32 type) {
    Statue *self;

    switch (type) {
    case 0x186:
        st->car = func_80114368(obj);
        self = &D_801F5E64[st->idx];
        D_801F6504[st->idx] = func_8012A0B8(D_801C34F0, 2, self, &st->car->pos);
        break;
    case 0x187:
        st->unk324 = obj;
        break;
    case 0x189:
        st->unk320 = obj;
        break;
    }
    if (st->car && st->unk324 && st->unk320) {
        st->timer = 300;
    }
}

void func_801F565C(Statue *st) {
    Focus *focus;
    s32 id;
    s16 t;
    s32 v;
    s32 turn;
    s32 dist;
    PathNode *n;
    s32 prev;
    s32 snd;

    if (st->timer != 0) {
        st->timer -= func_80178A1C();
        if (st->timer <= 0) {
            st->timer = 0;
            st->active = 1;
            st->car->unkC = 1;
            st->unk330 = 0;
            st->unk334 = st->car->rot.vz;
            st->unk324->state = 0;
            st->unk320->state = 0;
            snd = 0xF;
            if (st->idx == 0) {
                snd = 1;
            }
            func_80116204(st, st->car, D_801C34EC->unk3C44, 0x186, D_801F6504[st->idx], snd);
            st->car->unk48 = 1;
            func_80125518(&st->car->unk4C, 0, st->unk2EA, 0);
            n = &st->path->nodes[st->node];
            st->unk32C = n->unk8;
        }
        return;
    }
    if (!st->active) {
        return;
    }
    if (st->car->unkC != 0) {
        if (st->unk38->pos.vz - st->unk32C < -0x28) {
            func_801683EC(st->car, st->unkB8, 1, &st->car->mat, &st->car->pos);
            if (st->unkBC != 0) {
                focus = &D_801C34EC->focus;
                if (st->unk2FE == 0 && func_80124A94(D_801C34EC, focus->unk18, &id)) {
                    st->unk2FE += 2;
                    func_8010FCF0(func_801244FC(D_801C34EC, id), st->unk2C4);
                } else if (st->unk2E0 <= 0) {
                    func_801174C8(st, 0);
                    st->active = 0;
                    st->timer = 600;
                }
            }
        }
    }
    func_8013CEBC(&D_801F6514, &st->car->pos, 0);
    if (st->unk2E0 < 0) {
        if (st->car->unkC != 0) {
            if (st->unk320 != 0 && st->unk320->state == 0) {
                st->car->unkC = 1;
                st->unk2AC = 0;
                st->unk320->state = 1;
                st->unk300 = 1;
                st->unk294 = 0x400 - (rand() & 0x7FF);
                st->unk2B8 = 3;
            }
            t = func_80178A1C();
            st->unk2B4 = st->unk2B8 * t + ((func_80178A1C() * -(st->unk2AC * 18) * st->unk2AC) >> 12);
            st->car->pos.vz += st->unk2B4;
            if ((st->unk280 >> 2) < st->unk278) {
                st->unk278 -= st->unk274 >> 2;
                if (st->unk278 < 0) {
                    st->unk278 = 0;
                }
            }
            st->unk2AC++;
            dist = st->unk294;
            if (dist < 0) {
                dist = -dist;
            }
            if (dist < 200) {
                st->unk2A0 = func_80176CBC(st->unk2A0, st->unk294 > 0 ? 3000 : -3000, 1);
                st->car->rot.vx = func_80176CBC(st->car->rot.vx, 0x2AA, 1);
                st->unk300 = 0;
            } else {
                st->unk298 = func_80176CBC(st->unk298, st->unk294, 1);
                if (st->unk2AC < 50) {
                    st->car->rot.vx = func_80176CBC(st->car->rot.vx, -0xAA, 3);
                    if (st->unk298 > 0) {
                        st->rot.vz += 0x16;
                    } else {
                        st->rot.vz -= 0x16;
                    }
                    func_8015A05C(&st->rot, &st->mat);
                } else {
                    st->car->rot.vx = func_80176CBC(st->car->rot.vx, 0x200, 1);
                }
            }
            func_801181F0(st);
        } else {
            st->active = 0;
            st->timer = 600;
        }
    } else {
        if (st->unk2E0 < 5) {
            st->unk2E0 = 5;
        }
        prev = st->unk66;
        func_80125464(&st->car->rot, &st->rot);
        func_80125490(&st->car->mat, &st->mat);
        func_80100630(st);
        if (st->unk66 && st->unk67) {
            turn = -0x71;
        } else if (st->unk278 > st->unk280) {
            turn = 0x71;
        } else {
            turn = 0x1C7 - st->unk278 * 0x155 / st->unk280;
        }
        st->unk344 = func_80176C1C(st->unk344, turn, 3);
        v = st->car->rot.vz - st->unk1C;
        func_8016408C(&v);
        turn = v * 0x2AA / 1024;
        if (turn > 0x2AA) {
            turn = 0x2AA;
        } else if (turn < -0x2AA) {
            turn = -0x2AA;
        }
        if (st->unk67 && st->unk280 && st->unk278 < st->unk280) {
            turn = turn * st->unk278 / st->unk280;
        }
        st->unk348 = func_80176C1C(st->unk348, turn, 3);
        st->car->rot.vx += st->unk344;
        st->car->rot.vy += st->unk348;
        func_8015A05C(&st->car->rot, &st->car->mat);
        if (prev && !st->unk66) {
            n = &st->path->nodes[st->node];
            st->unk32C = n->unk8 - 400;
            st->unk330 = 0;
        }
    }
    st->unk334 = st->car->rot.vz;
}

void func_801F5E38(Statue *st) {
    if (st->unk324->state == 0) {
        st->unk324->state = 1;
    }
}

}
