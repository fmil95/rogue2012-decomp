#include "game.h"

/* GHOST.BIN: ghost-town level overlay (two haunted cars) */

extern "C" {

typedef struct Ghost {
    u8 pad0[4];
    u8 unk4;
    u8 unk5;
    s16 unk6;
    Obj *obj;
    Obj *unkC;
    Car *car;
} Ghost;

void func_8011BC6C(Vec3 *, Vec3 *, s32, s32, s32, s32);
s32 func_8012A0B8(s32, s32, void *, Vec3 *);
void func_8012376C(Game *, Car *, s32);
Player *func_801244FC(Game *, s32);
s32 func_80124A94(Game *, s32, s32 *);
void func_80124CF4(Vec3 *, Vec3 *, s32, s32, s32);
void func_801254DC(Vec3 *, s32, s32, s32);
void func_80125518(SVECTOR *, s32, s32, s32);
void func_8013C9C0(s32, s32, Vec3 *, s32);
void func_8013CAE0(s32, s32, Vec3 *);
void func_8013CEA0(Sfx *, s32);
void func_8013CEBC(Sfx *, Vec3 *, s32);
void func_8013CF68(Sfx *);
void func_801544FC(void *, Vec3 *, void *);
void func_8015A05C(SVECTOR *, MATRIX *); /* RotMatrixYXZ */
void func_80164F34(Obj *, Vec3 *, void *, s32, s32);
void func_8016D6BC(Obj *, s32);
s16 func_80176CBC(s16, s32, s32);

extern const s32 D_801F5410 = 10; /* overlay id */

Vec3 D_801F5F94 = { -0x600, 0x30, 0x20 };
Vec3 D_801F5FA0[2] = { { -0xC86, -0xDD3, 0x1E }, { -0xB2, 0xACB, 0x1E } };
Vec3 D_801F5FB8 = { -0x858, 0x4D8, 0x1E0 };
Sfx D_801F5FC4 = { 0 };

/* first ghost car */

void func_801F5424(Ghost *g) {
    g->obj = 0;
    g->unkC = 0;
    g->car = 0;
}

void func_801F5438(Ghost *g) {
    if (g->car != 0) {
        g->unk4 = 0;
        func_8012376C(D_801C34EC, g->car, 0);
        func_801254DC(&g->car->pos, -0x600, 0x30, 0x20);
        func_80125518(&g->car->rot, 0, 0, -0x400);
        func_8015A05C(&g->car->rot, &g->car->mat);
    }
}

void func_801F54C0(Ghost *g, Obj *obj) {
    g->obj = obj;
    func_8016D6BC(g->obj, 0);
    g->obj->hdr.f.unk2 = func_8012A0B8(D_801C34F0, 0x16, g, &D_801F5F94);
    g->unkC = g->obj->unk14;
}

void func_801F552C(Ghost *g, Car *car) {
    g->car = car;
    g->car->unkC = 0;
    g->car->unkD = 1;
}

void func_801F5550(Ghost *g) {
    SVECTOR ofs = { 0, 0, 100 };
    Vec3 vel = { 0 };
    Car *car;
    Vec3 *pos;
    s32 id;
    s32 state;
    Player *pl;
    Focus *focus;

    car = g->car;
    if (car->unkC == 0) {
        focus = &D_801C34EC->focus;
        if (!func_80124A94(D_801C34EC, focus->unk18, &id)) {
            return;
        }
        state = D_801C34EC->focus.unk24[id];
        if (state == 1) {
            pos = &car->pos;
            g->unk4 = state;
            g->unk6 = 0;
            car->pos.vz += 0x50;
            func_8013CAE0(D_801C34F4, 0xF, pos);
            func_8011BC6C(pos, &vel, 0x32, 0x49, 0, 0);
            car->pos.vz -= 0x50;
            func_80164F34(car->obj, pos, &ofs, -0x1E, 0x3C);
            func_80164F34(g->unkC, pos, &ofs, -0x1E, 0x3C);
            g->obj->hdr.f.kind = 6;
            g->obj->hdr.f.level = 0;
            car->unkC = state;
            pl = func_801244FC(D_801C34EC, id);
            if (pl != 0) {
                if (pl->unk82A) {
                    pl->score += 1000;
                } else {
                    pl->score += 500;
                }
                func_801544FC(D_801C34EC->unk496C, &car->pos, pl->unk1E4);
            }
        }
    }
}

void func_801F5760(Ghost *g) {
    SVECTOR ofs = { 0, 0, 100 };
    Vec3 v;
    Car *car;
    Vec3 *pos;
    s32 i;

    car = g->car;
    if (car->rot.vx < 0x400) {
        g->unk6 = func_80176CBC(g->unk6, 0x38, 1);
        car->rot.vx += g->unk6;
        func_8015A05C(&car->rot, &car->mat);
        return;
    }
    for (i = 0; i < 5; i++) {
        func_80124CF4(&v, &car->pos, 0xFF, 0xFF, 0);
        func_8011BC6C(&v, 0, (rand() & 0x1F) + 0xA, 0x18, (rand() & 0x1F) + 0x3C, 1);
    }
    pos = &car->pos;
    car->pos.vz += 0x50;
    func_8013CAE0(D_801C34F4, 0xE, pos);
    func_8011BC6C(pos, 0, 0x32, 0x49, 0, 0);
    car->pos.vz -= 0x50;
    g->car->unkD = 0;
    func_80164F34(g->unkC, pos, &ofs, -0x1E, 0x3C);
    func_8016D6BC(g->obj, 1);
    g->unk4 = 0;
}

/* second ghost car */

void func_801F5918(Ghost *g) {
    g->obj = 0;
    g->unkC = 0;
    g->car = 0;
}

void func_801F592C(Ghost *g) {
    func_8013CEA0(&D_801F5FC4, 0x6B);
    if (g->car != 0) {
        g->unk4 = 0;
        g->unk5 = 0;
        func_8012376C(D_801C34EC, g->car, 0);
        func_801254DC(&g->car->pos, -0x858, 0x4D8, 0x1E0);
        func_80125518(&g->car->rot, 0, 0, 0);
        func_8015A05C(&g->car->rot, &g->car->mat);
    }
}

void func_801F59C8(Ghost *g, Obj *obj) {
    g->obj = obj;
    func_8016D6BC(g->obj, 0);
    g->obj->hdr.f.unk2 = func_8012A0B8(D_801C34F0, 0x15, g, &D_801F5FB8);
    g->unkC = g->obj->unk14;
}

void func_801F5A34(Ghost *g, Car *car) {
    g->car = car;
    g->car->unkC = 0;
    g->car->unkD = 1;
}

void func_801F5A58(Ghost *g) {
    s16 ofs[4] = { 0, 0, 100 }; /* not an SVECTOR: gcc gives it its own rodata copy */
    Vec3 vel = { 0 };
    Focus *focus;
    s32 id;
    s32 state;
    Player *pl;

    if (g->unk4 || g->unk5) {
        return;
    }
    focus = &D_801C34EC->focus;
    if (!func_80124A94(D_801C34EC, focus->unk18, &id)) {
        return;
    }
    state = D_801C34EC->focus.unk24[id];
    if (state == 1) {
        g->unk4 = state;
        g->unk5 = 0;
        func_8013CAE0(D_801C34F4, 0xF, &g->car->pos);
        func_8011BC6C(&g->car->pos, &vel, 0x32, 0x49, 0, 0);
        g->car->pos.vz = 0x20;
        func_8013CAE0(D_801C34F4, 0xE, &g->car->pos);
        func_8011BC6C(&g->car->pos, &vel, 0x1E, 0x49, 0, 0);
        g->car->pos.vz = 0x1E0;
        func_80164F34(g->car->obj, &g->car->pos, ofs, -0x1E, 0x3C);
        func_80164F34(g->unkC, &g->car->pos, ofs, -0x1E, 0x3C);
        g->unk6 = 0;
        func_8016D6BC(g->obj, 1);
        g->car->unkC = state;
        pl = func_801244FC(D_801C34EC, id);
        if (pl != 0) {
            if (pl->unk82A) {
                pl->score += 1000;
            } else {
                pl->score += 500;
            }
            func_801544FC(D_801C34EC->unk496C, &g->car->pos, pl->unk1E4);
        }
    }
}

void func_801F5C90(Ghost *g) {
    Vec3 v;
    s32 i;

    if (g->car->pos.vz > 0x20) {
        g->unk6 = func_80176CBC(g->unk6, 0x18, 1);
        g->car->pos.vz -= g->unk6;
        g->car->rot.vx = func_80176CBC(g->car->rot.vx, -0x200, 1);
        g->car->rot.vy = func_80176CBC(g->car->rot.vy, -0x200, 1);
        g->car->rot.vz += 0x16;
        func_8015A05C(&g->car->rot, &g->car->mat);
        return;
    }
    if (g->unk5 == 0) {
        for (i = 0; i < 5; i++) {
            func_80124CF4(&v, &g->car->pos, 0xFF, 0xFF, 0);
            func_8011BC6C(&v, 0, (rand() & 0x1F) + 0xA, 0x18, (rand() & 0x1F) + 0x3C, 1);
        }
        func_8013C9C0(D_801C34F4, 0xB, &g->car->pos, -1);
        g->car->pos.vz += 0x50;
        func_8013CAE0(D_801C34F4, 0xF, &g->car->pos);
        func_8011BC6C(&g->car->pos, 0, 0x50, 0x49, 0, 0);
        g->car->pos.vz -= 0x50;
        g->unk5 = 1;
        return;
    }
    g->car->rot.vx = func_80176CBC(g->car->rot.vx, 0, 5);
    g->car->rot.vy = func_80176CBC(g->car->rot.vy, 0, 5);
    g->car->rot.vz += 0x16;
    func_8015A05C(&g->car->rot, &g->car->mat);
    if (g->car->rot.vx == 0) {
        g->unk4 = 0;
    }
}

void func_801F5F38(void) {
    func_8013CEBC(&D_801F5FC4, &D_801F5FA0[0], 0);
    func_8013CEBC(&D_801F5FC4, &D_801F5FA0[1], 0);
    func_8013CF68(&D_801F5FC4);
}

}
