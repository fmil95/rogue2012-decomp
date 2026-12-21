#include "game.h"

/* NUKE.BIN: nuclear test site level overlay */

extern "C" {

extern const s32 D_801F5410 = 14; /* overlay id */

s32 D_801FBC14 = 0;
s32 D_801FBC18 = 1;
s32 D_801FBC1C = 0x5A;
s32 D_801FBC20[8];
s32 D_801FBC40[8];
s32 D_801FBC60[4];
s32 D_801FBC70[4];
s32 D_801FBC80[4];
s32 D_801FBC90[4];
s32 D_801FBCA0[4];
s32 D_801FBCB0[4];
s32 D_801FBCC0[2];

void func_8010B62C(void *, s32, s32);
void func_8010FCF0(Player *, s32);
Car *func_80114368(Obj *);
void func_8011B7D4(Vec3 *, s32, s32);
void func_8011B93C(s32);
s32 func_8011BC6C(Vec3 *, Vec3 *, s32, s32, s32, s32);
void func_8011D704(Vec3 *);
void func_8011FE34(Game *, s32, s32);
s32 func_80122F24(Game *, Vec3 *, s32, s32 *);
s32 func_80123694(Game *, Car *);
void func_8012376C(Game *, Car *, s32);
void func_801241AC(Vec3 *, s32, Car *, Vec3 *);
Player *func_801244FC(Game *, s32);
s32 func_80124A94(Game *, s32, s32 *);
Focus *func_80124CBC(Game *);
void func_80124CF4(Vec3 *, Vec3 *, s32, s32, s32);
void func_80124FC8(Vec3 *, Vec3 *, Vec3 *);
void func_80125050(Vec3 *, Vec3 *, void *);
s32 func_801250C8(Vec3 *, Vec3 *);
void func_80125130(Vec3 *, Vec3 *);
void func_801253C8(Vec3 *, Vec3 *);
void func_801253F4(SVECTOR *, Vec3 *);
void func_80125464(SVECTOR *, SVECTOR *);
void func_80125490(MATRIX *, MATRIX *);
void func_801254DC(Vec3 *, s32, s32, s32);
void func_801254F0(Vec3 *);
void func_80125504(SVECTOR *);
void func_80125518(SVECTOR *, s32, s32, s32);
s32 func_8012A0B8(s32, s32, Listener *, Vec3 *);
void func_8012A154(s32, SVECTOR *, s32, s32, s32, s32);
void func_8013BDCC(s32, s32, s32);
void func_8013BEA8(s32);
s32 func_8013C568(s32, Vec3 *);
void func_8013CAE0(s32, s32, Vec3 *);
void func_8013CDD4(s32, Vec3 *);
void func_8013CEA0(void *, s32);
void func_8013CEBC(void *, Vec3 *, s32);
void func_8013CF68(void *);
void func_80144150(Player *);
void func_80148A00(Player *, s32);
void func_8014A344(void *, s32, Vec3 *, SVECTOR *, Car *, s32, s32, s32);
void func_801544FC(void *, Vec3 *, void *);
void func_8015A05C(SVECTOR *, MATRIX *); /* RotMatrixYXZ */
s32 func_8015A62C(s32, s32); /* ratan2 */
void func_8016408C(s32 *);
void func_801640EC(s16 *);
void func_80164168(Car *);
Car *func_801641F8(void);
void func_80164274(Car *, Obj *);
void func_80164F34(Obj *, Vec3 *, SVECTOR *, s32, s32);
void func_8016D6BC(Obj *, s32);
void func_8016F740(MATRIX *, Vec3 *, Vec3 *);
s16 func_80176C1C(s16, s32, s32);
s32 func_80176CBC(s32, s32, s32);
s16 func_80178A1C(void);
s32 func_80178A70(void);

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


/* the boss: a driven car following the level path */

struct PathPt {
    Vec3 pos;
    u8 padC[0x1C - 0xC];
    s8 kind;
    u8 pad1D[0x20 - 0x1D];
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
    s16 unk5C;
    u8 pad5E[0x60 - 0x5E];
    s16 unk60;
    u8 pad62[0x66 - 0x62];
    u8 unk66;
    u8 unk67;
    u8 pad68[0x71 - 0x68];
    u8 unk71;
    u8 pad72[0x74 - 0x72];
};

/* one contact of func_801683EC */
struct Hit {
    s32 hit;
    Vec3 n;
    s32 depth;
    u8 pad14[0x1C - 0x14];
    s16 unk1C;
    s16 id;
};

struct Contact {
    s32 unk0;
    Hit hits[12];
    u8 pad184[0x188 - 0x184];
};

/* an animation player (func_80179B68 / func_80179C1C / func_80179F50) */
struct AnimDef {
    u8 pad0[0x12];
    u8 id;
};

struct Anim {
    AnimDef *def;
    u8 pad4[0x1F8 - 0x4];
    s32 time; /* frame << 5 */
    u8 pad1FC[0x210 - 0x1FC];
};

/* a sine wobble: val = sin(frame << freq) >> shift */
struct Wave {
    s32 val;
    s32 shift;
    s32 freq;
};

struct Boss : Listener, Driver {
    u8 unk78;
    u8 unk79;
    u8 unk7A;
    u8 unk7B; /* stage */
    u8 unk7C;
    u8 unk7D;
    u8 unk7E;
    u8 unk7F;
    u8 unk80;
    u8 unk81;
    u8 unk82;
    u8 unk83;
    s8 unk84;
    u8 unk85;
    u8 unk86;
    u8 unk87;
    u8 unk88;
    u8 unk89;
    u8 unk8A;
    u8 unk8B; /* chased car */
    s32 unk8C;
    s32 unk90;
    s16 unk94;
    s16 unk96;
    s16 unk98;
    s16 unk9A;
    u16 unk9C;
    s16 unk9E;
    u16 unkA0;
    s16 unkA2;
    s16 unkA4;
    s16 unkA6;
    s16 unkA8;
    s16 unkAA;
    s16 unkAC;
    s16 unkAE;
    s16 unkB0;
    u8 padB2[2];
    s32 unkB4; /* hover height */
    s32 unkB8; /* hover offset */
    Wave unkBC[4];
    s32 unkEC; /* distance to the chased car */
    s32 unkF0; /* ground height */
    Vec3 vel;
    SVECTOR unk100;
    Vec3 unk108;
    SVECTOR unk114;
    MATRIX unk11C;
    Car *car;
    Obj *unk140;
    Obj *unk144;
    Obj *unk148;
    Obj *unk14C;
    Car *unk150; /* chased car */
    Player *unk154;
    u8 pad158[0x15C - 0x158];
    Player *unk15C;
    Anim anim;
    s32 unk370;
    s32 unk374;
};

void func_800FECB4(Path *, Vec3 *, s16, void *);
s16 func_800FF2B0(Path *, Vec3 *, s32);
s32 func_800FF594(Path *, Vec3 *);
s32 func_800FF828(Path *, Vec3 *);
void func_800FF890(Driver *, Car *, void *);
void func_800FF8B8(Driver *, s16);
void func_800FF9C8(Driver *);
void func_800FFB58(Driver *, s32);
void func_801215DC(Game *, Car *, s32, s32);
void func_801683EC(Car *, Contact *, s32, MATRIX *, Vec3 *);
void func_80179B68(Anim *, s32, s32, s32);
void func_80179C1C(Anim *, s32, s32, s32);
u8 func_80179F50(Anim *);
void func_801F70D4(Boss *b);
void func_801F7210(Boss *b);
void func_801F754C(Boss *b, Contact *c);
void func_801F7600(Boss *b, Vec3 *out, Contact *c, s16 i);
void func_801F7F20(Boss *b);
void func_801F82CC(Boss *b);
void func_801F877C(Boss *b);
s32 func_801594CC(s32);
s32 func_80178A70(void);

void func_801F54A0(Boss *b) {
    b->car = 0;
    b->unk140 = 0;
    b->unk144 = 0;
    b->unk148 = 0;
    b->unk14C = 0;
    b->unk150 = 0;
    b->unk154 = 0;
    b->unk15C = 0;
}

void func_801F54C8(Boss *b) {
    if (b->car != 0) {
        u8 *paths = D_801C34EC->unk3C44;

        func_800FF890(b, b->car, paths);
        b->car->pos.vz += 0x168;
        b->active = 1;
        b->unk71 = 1;
        b->unk78 = 0;
        b->unk79 = 0;
        b->unk7A = 0;
        b->unk7B = 0;
        b->unk7C = 0;
        b->unk7D = 0;
        b->unk7E = 1;
        b->unk7F = 0;
        b->unk80 = 0;
        b->unk81 = 0;
        b->unk82 = 0;
        b->unk83 = 0;
        b->unk84 = 0;
        b->unk85 = 0;
        b->unk86 = 0;
        b->unk87 = 0;
        b->unk88 = 0;
        b->unk89 = 0;
        b->unk8A = 0;
        b->unk8B = 0;
        b->unk8C = 0;
        b->unk90 = 0;
        b->unk94 = 500;
        b->unk96 = 0;
        b->unk98 = 0;
        b->unk9A = 0;
        b->unk9C = 0;
        b->unk9E = 0x7D0;
        b->unkA0 = 0;
        b->unkA2 = 0;
        b->unkA4 = 0;
        b->unkA6 = 0;
        b->unkA8 = 0;
        b->unkAA = 0;
        b->unkAC = 0;
        b->unkAE = 0;
        b->unkB0 = 0;
        b->unkB4 = 0;
        b->unkB8 = 0;
        b->unkBC[0].val = 0;
        b->unkBC[0].shift = 7;
        b->unkBC[0].freq = 7;
        b->unkBC[1].val = 0;
        b->unkBC[1].shift = 7;
        b->unkBC[1].freq = 7;
        b->unkBC[2].val = 0;
        b->unkBC[2].shift = 7;
        b->unkBC[2].freq = 7;
        b->unkBC[3].val = 0;
        b->unkBC[3].shift = 7;
        b->unkBC[3].freq = 7;
        b->unkEC = 0;
        b->unkF0 = 0;
        func_801254DC(&b->vel, 0, func_80178A1C() * 11700 / 1000, 0);
        func_80125504(&b->unk100);
        func_801254F0(&b->unk108);
        func_80125504(&b->unk114);
        func_801254DC((Vec3 *)D_801FBC60, -0x68, 0, 0x100);
        func_801254DC((Vec3 *)D_801FBC70, 0x68, 0, 0x100);
        func_801254DC((Vec3 *)D_801FBC80, -0x90, 0x120, 0x2C);
        func_801254DC((Vec3 *)D_801FBC90, 0x90, 0x120, 0x2C);
        func_801254DC((Vec3 *)D_801FBCA0, -0x58, 0x68, 0x18);
        func_801254DC((Vec3 *)D_801FBCB0, 0x58, 0x68, 0x18);
        func_80125518((SVECTOR *)D_801FBCC0, 0, 0, 100);
        func_8012376C(D_801C34EC, b->car, 1);
        func_8015A05C(&b->car->rot, &b->car->mat);
        b->unk144->hdr.f.unk2 = b->car->obj->hdr.f.unk2;
        b->unk148->hdr.f.unk2 = b->car->obj->hdr.f.unk2;
    }
}

void func_801F57A0(Boss *b) {
    if (b->car != 0) {
        b->unk79 = 1;
        b->unk78 = 0;
        b->unk150 = D_801C34EC->unk1240C[0];
        func_801253C8(&b->unk150->pos, &D_801C34EC->players[0].unk1E4);
        b->unk5C = func_800FF2B0(b->path, &b->unk150->pos, func_800FF594(b->path, &b->unk150->pos));
        b->unk86 = 0;
        func_800FF8B8(b, b->unk5C);
        func_8015A05C(&b->car->rot, &b->car->mat);
        b->car->pos.vz += 0x578;
        func_80179C1C(&b->anim, 3, 8, 0);
        b->unk89 = func_80179F50(&b->anim);
    }
}

void func_801F58A8(Boss *b, Car *car) {
    if (car->obj->hdr.f.unk2 == 0) {
        b->car = car;
        b->car->unkD = 3;
        b->car->obj->hdr.f.unk2 = func_8012A0B8(D_801C34F0, 0x1A, b, &b->car->pos);
        b->unk140 = b->car->obj;
        b->car->unk48 = 2;
        func_80125518(&b->car->unk4C, 0, 0, 0);
        func_80125518(&b->car->unk54, 0, 0, -0x50);
        func_801215DC(D_801C34EC, car, 0xF0, b->car->obj->hdr.f.unk2);
        b->car->unkC = 1;
    }
}

void func_801F599C(Boss *b, Obj *obj) {
    if (obj->hdr.f.unk2 == 1) {
        b->unk144 = obj;
    } else if (obj->hdr.f.unk2 == 2) {
        b->unk148 = obj;
    } else if (obj->hdr.f.unk2 == 4) {
        b->unk14C = obj;
    }
}

#define ABS(x) ((x) < 0 ? -(x) : (x))

/* height the boss hovers at */
static inline s32 Ground(Boss *b) {
    return b->unkF0 + 0x168;
}

void func_801F67DC(Boss *b);
void func_801F6A00(Boss *b);
void func_801F6C0C(Boss *b);
void func_801F6F7C(Boss *b);
void func_801F7668(Boss *b);
void func_801F7C4C(Boss *b);
void func_801F7EA4(Boss *b);
void func_801F8444(Boss *b);
void func_801F86E0(Boss *b);
void func_801F8F7C(Boss *b);
void func_801F99A0(Boss *b);
void func_801FA92C(void *self, s32 id, Vec3 *pos);
void func_8013E77C(Vec3 *, MATRIX *, s32, s32);
void func_80108D60(Stats *, s32, Vec3 *, s32, s32);

static inline s32 StatCount(Stats *s) {
    return s->count;
}

void func_801F59F0(Boss *b) {
    Car *car = b->car;
    Vec3 d;
    Vec3 dir;
    Vec3 left = {-0x69, -0x6E, 0x70};
    Vec3 right = {0x69, -0x6E, 0x70};
    Vec3 up = {0, 0, -0x41};
    Vec3 pos;
    Vec3 v;
    s32 i;

    if (car == 0) {
        return;
    }
    if (D_801FBC18) {
        if (!b->unk78) {
            func_801F57A0(b);
        }
        D_801FBC18 = 0;
    }
    if (D_801FBC1C >= 0) {
        if (--D_801FBC1C == 0) {
            if (b->unk7B == 1) {
                func_801FA92C(b, 0x56, 0);
            } else {
                func_801FA92C(b, 0x55, 0);
            }
        }
    }
    if (b->unk78) {
        func_801F99A0(b);
        return;
    }
    if (D_801C34EC->unk12728 >= 2) {
        s32 other;

        b->unk150 = D_801C34EC->unk1240C[b->unk8B];
        b->unkEC = func_801250C8(&car->pos, &b->unk150->pos);
        other = func_801250C8(&car->pos, &D_801C34EC->unk1240C[b->unk8B ^ 1]->pos);
        bool closer = other < b->unkEC && b->unk9E < other;
        if (closer) {
            b->unk8B ^= 1;
            b->unk150 = D_801C34EC->unk1240C[b->unk8B];
            b->unkEC = other;
        }
    } else {
        b->unk150 = D_801C34EC->unk1240C[0];
        b->unkEC = func_801250C8(&car->pos, &b->unk150->pos);
    }
    func_800FECB4(b->path, &car->pos, b->unk58, b->unk8);
    func_80125050(&car->pos, &b->unk150->pos, &d);
    func_80125130(&d, &dir);
    b->unkA8 = dir.vz;
    func_801640EC(&b->unkA8);
    b->unkAA = car->rot.vz - dir.vz;
    func_801640EC(&b->unkAA);
    b->unkAC = dir.vx;
    if (b->unk90 == 3) {
        b->unkA0++;
    } else {
        b->unkA0 = 0;
    }
    if (b->unk7A) {
        SetSound(0x4D, 0x4D);
        func_8013BEA8(D_801C34F4);
        b->unkA4--;
        if (b->unkA4 != 0) {
            car->rot.vx += 0xAA;
            car->rot.vy += 0xAA;
            car->rot.vz += 0xAA;
            func_8015A05C(&car->rot, &car->mat);
            if (b->unkA4 < 60) {
                b->vel.vz = func_80176CBC(b->vel.vz, 0x50, 1);
                car->pos.vz += b->vel.vz;
                if (rand() & 1) {
                    func_80124CF4(&v, &car->pos, 0x7F, 0x7F, 0x7F);
                    func_8011BC6C(&v, 0, 0x1E, 0x14, 0, 0);
                }
                if (rand() & 1) {
                    func_80124CF4(&v, &car->pos, 0x7F, 0x7F, 0x7F);
                    func_8011BC6C(&v, 0, 0x1E, 0x15, 0, 0);
                }
                if (rand() & 1) {
                    func_80124CF4(&v, &car->pos, 0x7F, 0x7F, 0x7F);
                    func_8011BC6C(&v, 0, 0x1E, 0x16, 0, 0);
                }
                if (rand() & 1) {
                    func_80124CF4(&v, &car->pos, 0x7F, 0x7F, 0x7F);
                    func_8011BC6C(&v, 0, 0x1E, 0x17, 0, 0);
                }
            }
            if (rand() & 1) {
                func_80124CF4(&v, &car->pos, 0x7F, 0x7F, 0xFF);
                func_8013CAE0(D_801C34F4, 0xE, 0);
                func_8011BC6C(&v, 0, (rand() & 0xF) + 0xA, 5, 0, 0);
            }
            if (b->unkA4 == 10) {
                func_8013CAE0(D_801C34F4, 0x11, 0);
                func_8011BC6C(&car->pos, &up, 0x46, 0x49, 0, 0);
            }
        }
    } else if (b->unkA4) {
        b->unkA4--;
        if (b->unkA4 == 0) {
            if (b->unk7B == 2) {
                car->obj = b->unk148;
                car->unk48 = 1;
                func_80125518(&car->unk4C, 0, 0, -0xA0);
                func_80164F34(b->unk14C, &car->pos, (SVECTOR *)D_801FBCC0, -0x14, 100);
                func_8011BC6C(&car->pos, 0, 0x14, 7, 0, 0);
                func_8011BC6C(&car->pos, 0, 0x41, 0x45, 0, 0);
                func_8011BC6C(&car->pos, 0, 0x3C, 0xE, 0, 0);
            } else {
                u8 stage = b->unk7B;

                if (stage == 1) {
                    car->obj = b->unk144;
                    car->unk48 = stage;
                    func_80125518(&car->unk4C, 0, 0, -0xC8);
                    func_8013E77C(&car->pos, &car->mat, car->pos.vz - 800, 0xF);
                    func_8011BC6C(&car->pos, 0, 0x1E, 7, 0, 0);
                    func_8011BC6C(&car->pos, 0, 0x5A, 0x45, 0, 0);
                    func_8011BC6C(&car->pos, 0, 0x3C, 0xE, 0, 0);
                    D_801FBC1C = 0x5A;
                }
            }
        } else {
            car->rot.vz += 0xB;
            car->rot.vy += 5;
            func_8015A05C(&car->rot, &car->mat);
            if ((rand() & 3) == 0) {
                func_80124CF4(&v, &car->pos, 0xFF, 0xFF, 0xFF);
                func_8013CAE0(D_801C34F4, 0xE, 0);
                func_8011BC6C(&v, 0, (rand() & 0x1F) + 0x14, 0x49, 0, 0);
            }
            if (b->unkA4 == 10) {
                func_8013CAE0(D_801C34F4, 0x10, 0);
                func_8011BC6C(&car->pos, &up, 0x46, 0x49, 0, 0);
            }
        }
        if (b->unk7B == 1) {
            func_801F7668(b);
        }
    } else {
        b->target = b->unk150;
        b->dest = &b->target->pos;
        if (b->unkEC < b->unk9E) {
            b->unk8A = 1;
            b->unk9C++;
        } else {
            if ((rand() & 0x3FF) == 0) {
                func_801FA92C(b, 0x57, 0);
            }
            if (b->unk7B == 2) {
                b->unk9C = 200;
            } else {
                b->unk9C = 0;
            }
            if (b->unk8A) {
                b->unk8A = 0;
                func_800FFB58(b, -1);
                PathPt *next = &b->path->pts[b->unk5C];
                bool away = func_801250C8(&next->pos, &b->unk150->pos) < b->unkEC && b->unk9E < b->unkEC;
                if (away) {
                    PathPt *cur = &b->path->pts[b->unk58];

                    if (cur->kind == 7) {
                        if (next->kind == 7) {
                            b->unk85 = 1;
                        } else {
                            b->unk85 = 0;
                        }
                    } else {
                        b->unk85 = 0;
                    }
                    func_800FF9C8(b);
                }
            }
        }
        if (b->unk7B == 0) {
            b->unk4 = 3;
            b->unk54 = 0x12;
            if (b->unk85) {
                func_801F67DC(b);
            } else if (b->unk86) {
                func_801F6A00(b);
            } else {
                func_801F6C0C(b);
            }
            bool high = b->unk7F || car->pos.vz - Ground(b) > 0x50;
            if (high) {
                func_8016F740(&car->mat, &left, &pos);
                func_80124FC8(&car->pos, &pos, &pos);
                func_8011BC6C(&pos, &up, (rand() & 7) + 0xA, 5, 0, 0);
                func_8016F740(&car->mat, &right, &pos);
                func_80124FC8(&car->pos, &pos, &pos);
                func_8011BC6C(&pos, &up, (rand() & 7) + 0xA, 5, 0, 0);
                func_801FA92C(b, 0x4C, &car->pos);
            } else {
                SetSound(0x4C, 0x4C);
                func_8013BEA8(D_801C34F4);
            }
            func_801F6F7C(b);
            func_801F8F7C(b);
            for (i = 0; i < D_801C34EC->unk12728; i++) {
                Player *p = &D_801C34EC->players[i];

                if (p->unk8C) {
                    if (b->unk90 < 10) {
                        b->unk8C = rand() % 3 + 10;
                        func_801FA92C(b, 0x54, 0);
                    }
                    b->vel.vy = 0;
                }
            }
            func_801F7668(b);
        } else if (b->unk7B == 1) {
            b->unk4 = 3;
            b->unk54 = 0x12;
            func_801F7C4C(b);
            func_801F7EA4(b);
            func_801F8F7C(b);
            SetSound(0x4B, 0x4B);
            SetSoundPos(&car->pos);
            D_801C31CC.unk14 = b->vel.vy * 0x7F / 75;
            D_801C31CC.unk10 = -1;
            func_8013BDCC(D_801C34F4, 0, 0);
        } else {
            u8 stage = b->unk7B;

            if (stage == 2) {
                func_801FA92C(b, 0x4D, &car->pos);
                if (b->unkEC > 0x1900) {
                    b->unk4 = 3;
                    b->unk54 = 0x12;
                } else if (b->unkEC < b->unk9E) {
                    if (b->unk9C < 300) {
                        b->unk4 = 3;
                        b->unk54 = 0x12;
                    } else {
                        b->unk4 = 1;
                        b->unk54 = stage;
                        b->unk60 = func_800FF828(b->path, &car->pos);
                    }
                }
                func_801F8444(b);
                func_801F86E0(b);
                func_801F8F7C(b);
            }
        }
    }
    for (i = 0; i < StatCount(&D_801C34EC->unk6220); i++) {
        func_80108D60(&D_801C34EC->unk6220, 0x212, &b->car->pos, i, 0);
    }
    for (i = 0; i < D_801C34EC->unk12728; i++) {
        Car *dst = D_801C34EC->unk1240C[i];
        Car *src = D_801C34EC->unk1240C[i];

        dst->unkA = func_80176CBC(src->unkA, 0x80, 1);
    }
}

/* unreferenced zero word that follows func_801F59F0's constants in .rodata */
extern const s32 D_801F5438 = 0;


static inline s32 func_waiting(Boss *b) {
    return b->unk83 != 0 && b->unk84++ < 10;
}

void func_801F67DC(Boss *b) {
    Car *car = b->car;
    PathPt *pt;
    s16 d;
    s32 tgt;

    b->unk8C = 4;
    if (!func_waiting(b)) {
        b->unk83 = 0;
        pt = &b->path->pts[b->unk58];
        if (car->pos.vz < pt->pos.vz + 0x488) {
            car->pos.vz = func_80176CBC(car->pos.vz, pt->pos.vz + 0x488, 1);
            b->unk7F = 1;
        } else {
            b->unk7F = 0;
        }
        car->rot.vz = func_80176C1C(car->rot.vz, b->unk1C, 3);
        d = car->rot.vz - b->unk1C;
        func_801640EC(&d);
        if (ABS(d) <= 0x70) {
            car->rot.vy = func_80176CBC(car->rot.vy, 0, 3);
        } else {
            tgt = -0x155;
            if (d > 0) {
                tgt = 0x155;
            }
            car->rot.vy = func_80176CBC(car->rot.vy, tgt, 5);
        }
        func_8015A05C(&car->rot, &car->mat);
        if (func_801250C8(&car->pos, &pt->pos) < 800) {
            b->vel.vy = func_80176CBC(b->vel.vy, 0, 3);
            car->pos.vx = func_80176CBC(car->pos.vx, pt->pos.vx, 1);
            car->pos.vy = func_80176CBC(car->pos.vy, pt->pos.vy, 1);
        } else {
            b->vel.vy = func_80176CBC(b->vel.vy, func_80178A1C() * 19500 / 1000, 3);
        }
        func_801F70D4(b);
    }
}

void func_801F6A00(Boss *b) {
    Car *car = b->car;
    PathPt *pt;
    s16 d;
    s32 tgt;

    b->unk8C = 4;
    if (!func_waiting(b)) {
        b->unk83 = 0;
        pt = &b->path->pts[b->unk58];
        if (car->pos.vz < pt->pos.vz + 0x488) {
            car->pos.vz = func_80176CBC(car->pos.vz, pt->pos.vz + 0x488, 1);
            b->unk7F = 1;
        }
        car->rot.vz = func_80176C1C(car->rot.vz, b->unk1C, 5);
        d = car->rot.vz - b->unk1C;
        func_801640EC(&d);
        if (ABS(d) <= 0x70) {
            car->rot.vy = func_80176CBC(car->rot.vy, 0, 3);
        } else {
            tgt = -0x155;
            if (d > 0) {
                tgt = 0x155;
            }
            car->rot.vy = func_80176CBC(car->rot.vy, tgt, 5);
        }
        func_8015A05C(&car->rot, &car->mat);
        if (func_801250C8(&car->pos, &pt->pos) < 800 && b->unkEC < 0x1900) {
            b->vel.vy = func_80176CBC(b->vel.vy, 0, 3);
            car->pos.vx = func_80176CBC(car->pos.vx, pt->pos.vx, 1);
            car->pos.vy = func_80176CBC(car->pos.vy, pt->pos.vy, 1);
        } else {
            b->vel.vy = func_80176CBC(b->vel.vy, func_80178A1C() * 39, 1);
        }
        func_801F70D4(b);
    }
}

/* one delay slot and one argument load are scheduled differently */
#ifdef NON_MATCHING
void func_801F6C0C(Boss *b) {
    Car *car = b->car;
    s32 seg;
    s32 tseg;
    s16 d;
    s32 tgt;

    seg = func_800FF594(b->path, &car->pos);
    tseg = func_800FF594(b->path, &b->unk150->pos);
    bool close = b->unkEC < b->unk9E && b->unk9C < 300;
    if (close && seg == tseg) {
        b->unk9E = 0x960;
        b->vel.vy = func_80176CBC(b->vel.vy, 0, 9);
        if (car->pos.vz - 0x168 <= b->unkF0 + 0x50) {
            if (b->unk90 == 4 || b->unk90 == 5) {
                b->unk8C = 6;
            } else {
                b->unk8C = 1;
            }
        }
        bool turning = ABS(b->unkAA) > 0x200 || b->unk7F;
        if (turning) {
            b->unk8C = 4;
            if (func_waiting(b)) {
                return;
            }
            b->unk83 = 0;
            b->unk96++;
            if (b->unk96 < 10) {
                b->vel.vz = func_80176CBC(b->vel.vz, 0x28, 3);
                b->unk7F = 1;
            } else {
                b->unk7F = 0;
            }
        } else {
            b->unk7F = 0;
        }
        car->rot.vy = func_80176C1C(car->rot.vy, 0, 3);
        car->rot.vz = func_80176C1C(car->rot.vz, b->unkA8, 3);
    } else {
        bool chase = b->unk90 != 8 && b->unk90 != 6;
        if (chase) {
            if (b->unkEC > b->unk9E) {
                b->unk9E = 0x7D0;
            }
            b->vel.vy = func_80176CBC(b->vel.vy, func_80178A1C() * 12675 / 1000, 3);
            bool low = b->unkF0 + 0x1B8 >= car->pos.vz && !b->unk7F;
            if (low) {
                b->unk8C = 3;
            } else {
                b->unk8C = 5;
            }
            b->unk7F = 0;
            car->rot.vz = func_80176C1C(car->rot.vz, b->unk1C, 5);
            d = car->rot.vz - b->unk1C;
            func_801640EC(&d);
            tgt = 0;
            if (ABS(d) > 0x70) {
                tgt = -0xE3;
                if (d > 0) {
                    tgt = 0xE3;
                }
            }
            car->rot.vy = func_80176CBC(car->rot.vy, tgt, 5);
        }
        func_801F70D4(b);
        func_8015A05C(&car->rot, &car->mat);
    }
}
#else
INCLUDE_ASM("asm/nuke/nonmatchings/nuke", func_801F6C0C);
#endif

void func_801F6F7C(Boss *b) {
    Car *car = b->car;
    s32 lim = 0xA0;
    PathPt *next;
    PathPt *cur;

    if (b->unk90 == 4 || b->unk90 == 5) {
        if (b->unk86) {
            lim = 400;
        }
    }
    if (b->unk14 < lim) {
        if (func_800FF594(b->path, &car->pos) != func_800FF594(b->path, &b->unk150->pos)) {
            if (b->unkEC > 0x1900) {
                b->unk86 = 1;
            } else {
                b->unk86 = 0;
            }
        } else {
            b->unk86 = 0;
        }
        func_800FFB58(b, -1);
        next = &b->path->pts[b->unk5C];
        cur = &b->path->pts[b->unk58];
        if (cur->kind == 7) {
            if (next->kind == 7) {
                b->unk85 = 1;
                b->vel.vy = 0;
            } else {
                b->unk85 = 0;
            }
        } else {
            b->unk85 = 0;
        }
        func_800FF9C8(b);
    }
}

void func_801F70D4(Boss *b) {
    Car *car = b->car;
    Vec3 v;

    if (b->unk78) {
        b->unkF0 = 0;
        return;
    }
    func_801253C8(&b->unk108, &car->pos);
    b->unk108.vz -= 0x168;
    func_8016F740(&car->mat, &b->vel, &v);
    car->pos.vx += v.vx;
    car->pos.vy += v.vy;
    car->pos.vz += v.vz;
    func_801F7210(b);
    if (!b->unk7F) {
        if (car->pos.vz - Ground(b) < 0x50) {
            car->pos.vz = func_80176CBC(car->pos.vz, b->unkF0 + 0x168, 3);
            b->vel.vz = func_80176CBC(b->vel.vz, 0, 5);
            b->unk96 = 0;
        } else if (b->unkF0 < car->pos.vz - 0x168) {
            b->vel.vz = func_80176CBC(b->vel.vz, -0x10, 3);
        }
    }
}

/* a stray load of vel.vz at the end of the push-up branch, and the ground height add is scheduled differently */
#ifdef NON_MATCHING
void func_801F7210(Boss *b) {
    Contact c;
    Vec3 push;
    s32 i;
    PathPt *next;
    PathPt *cur;

    b->car->pos.vz -= 0x168;
    if (b->car->pos.vz < -0x370) {
        b->unk86 = 1;
        b->unk85 = 0;
        func_800FFB58(b, -1);
        next = &b->path->pts[b->unk5C];
        cur = &b->path->pts[b->unk58];
        func_800FF9C8(b);
        b->vel.vz = 0x40;
    }
    func_801683EC(b->car, &c, 1, &b->car->mat, &b->unk108);
    b->car->pos.vz += 0x168;
    for (i = 0; i < 2; i++) {
        if (c.hits[i].hit && c.hits[i].id >= 400 && c.hits[i].id < 0x1A3) {
            c.hits[i].hit = 0;
        }
    }
    if (c.hits[0].hit && (c.hits[0].id < 0x291 || c.hits[0].id > 0x2A6)) {
        if (c.hits[0].id < 0x120 && c.hits[0].unk1C && !b->unk78) {
            if (b->car->pos.vz - b->unk150->pos.vz < 0x118) {
                b->unk150->unkA = 0;
            }
        }
        if (b->vel.vz <= 0) {
            b->unk85 = 0;
            b->unk86 = 0;
        }
        func_801F7600(b, &push, &c, 0);
        if (push.vz >= 0) {
            if (!b->unk87) {
                b->car->pos.vx += push.vx;
                b->car->pos.vy += push.vy;
            }
            b->car->pos.vz += push.vz;
        } else {
            b->car->pos.vx += push.vx;
            b->car->pos.vy += push.vy;
            b->vel.vz = func_80176CBC(b->vel.vz, 0x28, 3);
            b->car->pos.vz += b->vel.vz;
            b->unk80 = 1;
            b->unk7F = 1;
        }
        b->unkF0 = b->car->pos.vz - 0x168;
    } else if (b->unk80) {
        b->unk80 = 0;
        b->unk7F = 0;
    } else if (c.hits[1].hit) {
        b->unkF0 = b->car->pos.vz + c.hits[1].depth - 0x1B8;
    } else {
        b->unkF0 = -80000;
    }
    if (c.hits[0].hit && c.hits[0].unk1C) {
        func_801F754C(b, &c);
    }
}
#else
INCLUDE_ASM("asm/nuke/nonmatchings/nuke", func_801F7210);
#endif

void func_801F754C(Boss *b, Contact *c) {
    s32 n = 100;
    Focus *f;

    if (c->hits[0].id < 0x120) {
        n = 1;
    }
    f = func_80124CBC(D_801C34EC);
    f->unk14 = 1;
    f->pos = &b->car->pos;
    f->unk18 = 0;
    f->unk10 = 0;
    f->unk20 = 0;
    f->unk21 = 0;
    func_8012A154(D_801C34F0, 0, n, 0x1A, c->hits[0].unk1C, 0);
}

void func_801F7600(Boss *b, Vec3 *out, Contact *c, s16 i) {
    out->vx = (c->hits[i].depth * -c->hits[i].n.vx) >> 12;
    out->vy = (c->hits[i].depth * -c->hits[i].n.vy) >> 12;
    out->vz = (c->hits[i].depth * -c->hits[i].n.vz) >> 12;
}

/* starts the animation the AI asked for (unk8C) */
static inline void PlayAnim(Boss *b, s32 id, s32 len, s32 loop) {
    func_80179B68(&b->anim, id, len, loop);
    b->unk90 = b->unk8C;
}

void func_801F7668(Boss *b) {
    Anim *anim;
    AnimDef *def;
    s32 frame;

    bool change = b->unk90 != b->unk8C || b->unk90 == 0;
    if (change) {
        switch (b->unk8C) {
        case 1:
        default:
            if (b->unk90 < 10) {
                bool busy = b->unk90 == 6 || b->unk90 == 8;
                if (busy) {
                    if (b->unk89) {
                        PlayAnim(b, 0, 12, 0);
                    }
                } else if (b->unk90 == 3) {
                    if (b->unkA0 > 20) {
                        PlayAnim(b, 0, 12, 0);
                    }
                } else {
                    PlayAnim(b, 0, 12, 0);
                }
            }
            break;
        case 2:
            if (b->unk90 < 10) {
                bool busy = b->unk90 == 6 || b->unk90 == 8;
                if (!busy || b->unk89) {
                    PlayAnim(b, 1, 8, 0);
                    func_801FA92C(b, 0x53, &b->car->pos);
                }
            }
            break;
        case 3:
            if (b->unk90 < 10) {
                bool busy = b->unk90 == 6 || b->unk90 == 8;
                if (busy) {
                    if (b->unk89) {
                        PlayAnim(b, 1, 12, 0);
                    }
                } else {
                    PlayAnim(b, 1, 12, 0);
                }
            }
            break;
        case 4:
            if (b->unk90 < 10) {
                bool busy = b->unk90 == 6 || b->unk90 == 8;
                if (busy) {
                    if (b->unk89) {
                        PlayAnim(b, 2, 16, 1);
                        b->unk83 = 1;
                        b->unk84 = 0;
                    }
                } else {
                    PlayAnim(b, 2, 16, 1);
                    b->unk83 = 1;
                    b->unk84 = 0;
                }
            }
            break;
        case 5:
            if (b->unk90 < 10) {
                bool busy = b->unk90 == 6 || b->unk90 == 8;
                if (!busy || b->unk89) {
                    PlayAnim(b, 3, 8, 1);
                    b->unk83 = 1;
                    b->unk84 = 0;
                }
            }
            break;
        case 6:
            func_80179C1C(&b->anim, 4, 12, 1);
            b->unk90 = b->unk8C;
            break;
        case 7:
            PlayAnim(b, 5, 8, 1);
            break;
        case 8:
            PlayAnim(b, 6, 8, 1);
            break;
        case 9: {
            bool busy = b->unk90 == 6 || b->unk90 == 8 || b->unk90 >= 10;
            if (busy) {
                if (b->unk89) {
                    PlayAnim(b, 7, 12, 0);
                }
            } else {
                PlayAnim(b, 7, 12, 0);
            }
            break;
        }
        case 10:
            if (b->unk90 < 10) {
                PlayAnim(b, 8, 8, 0);
            }
            break;
        case 11:
            if (b->unk90 < 10) {
                PlayAnim(b, 9, 8, 0);
            }
            break;
        case 12:
            if (b->unk90 < 10) {
                PlayAnim(b, 10, 8, 0);
            }
            break;
        }
    }
    anim = &b->anim;
    b->unk89 = func_80179F50(anim);
    if (b->unk7B == 0) {
        def = b->anim.def;
        frame = anim->time >> 5;
        bool step = b->unk374 != frame && def->id == b->unk370;
        if (step) {
            if (def->id == 1) {
                if (frame == 0 || frame == 5) {
                    func_801FA92C(b, 0x52, &b->car->pos);
                } else if (frame == 3 || frame == 8) {
                    func_801FA92C(b, 0x53, &b->car->pos);
                }
            } else if (def->id == 5) {
                if (frame == 3 || frame == 15) {
                    func_801FA92C(b, 0x52, &b->car->pos);
                } else if (frame == 9 || frame == 19) {
                    func_801FA92C(b, 0x53, &b->car->pos);
                }
            } else if (def->id == 4) {
                if (frame == 2 || frame == 7 || frame == 12 || frame == 16) {
                    func_801FA92C(b, 0x52, &b->car->pos);
                }
            } else if (def->id == 8) {
                if (frame == 2) {
                    func_801FA92C(b, 0x52, &b->car->pos);
                } else if (frame == 10) {
                    func_801FA92C(b, 0x53, &b->car->pos);
                }
            } else if (def->id == 6) {
                if (frame == 2 || frame == 6 || frame == 10 || frame == 13) {
                    func_801FA92C(b, 0x52, &b->car->pos);
                }
            } else if (def->id == 7) {
                if (frame == 2 || frame == 4 || frame == 6 || frame == 8) {
                    func_801FA92C(b, 0x52, &b->car->pos);
                }
            }
        }
        b->unk374 = frame;
        b->unk370 = def->id;
    }
}

void func_801F7C4C(Boss *b) {
    Car *car = b->car;
    s16 d;
    s32 tgt;

    if (b->unkEC < 2000) {
        b->vel.vy = func_80176CBC(b->vel.vy, 0, 5);
    } else {
        if (b->unk14 < 800) {
            car->rot.vx = func_80176CBC(car->rot.vx, 0x71, 1);
            b->vel.vy = func_80176CBC(b->vel.vy, func_80178A1C() * 11700 / 1000, 3);
        } else {
            car->rot.vx = func_80176CBC(car->rot.vx, 0xE3, 1);
            b->vel.vy = func_80176CBC(b->vel.vy, func_80178A1C() * 23400 / 1000, 3);
        }
    }
    func_801F7F20(b);
    if (b->unkEC < 2000) {
        car->rot.vx = func_80176C1C(car->rot.vx, 0, 3);
        car->rot.vy = func_80176C1C(car->rot.vy, 0, 3);
        car->rot.vz = func_80176C1C(car->rot.vz, b->unkA8, 5);
    } else {
        car->rot.vx = func_80176C1C(car->rot.vx, 0, 1);
        car->rot.vz = func_80176C1C(car->rot.vz, b->unk1C, 9);
        d = car->rot.vz - b->unk1C;
        func_801640EC(&d);
        if (ABS(d) <= 0x70) {
            car->rot.vy = func_80176CBC(car->rot.vy, 0, 3);
        } else {
            tgt = -0x155;
            if (d > 0) {
                tgt = 0x155;
            }
            car->rot.vy = func_80176CBC(car->rot.vy, tgt, 5);
        }
    }
    func_8015A05C(&car->rot, &car->mat);
}

void func_801F7EA4(Boss *b) {
    PathPt *next;

    if (b->unk14 < 400) {
        func_800FFB58(b, -1);
        next = &b->path->pts[b->unk5C];
        if (b->unkEC > 2000) {
            func_800FF9C8(b);
        }
    }
}

void func_801F7F20(Boss *b) {
    Car *car = b->car;
    Vec3 v;
    PathPt *pt;

    func_801253C8(&b->unk108, &car->pos);
    b->unk108.vz -= 0x168;
    b->vel.vz = 0;
    func_80125464(&b->unk114, &car->rot);
    b->unk114.vx = b->unk114.vy = 0;
    func_8015A05C(&b->unk114, &b->unk11C);
    func_8016F740(&b->unk11C, &b->vel, &v);
    car->pos.vx += v.vx;
    car->pos.vy += v.vy;
    car->pos.vz += v.vz;
    pt = &b->path->pts[b->unk58];
    if (b->unkAE > 0) {
        b->unkAE--;
    }
    bool shaky = b->unk94 < 150 || b->unkAE;
    if (shaky) {
        car->rot.vx = func_80176CBC(car->rot.vx, car->rot.vx + b->unkBC[2].val, 3);
        car->rot.vy = func_80176CBC(car->rot.vy, car->rot.vy + b->unkBC[3].val, 3);
        b->unkB4 = pt->pos.vz + 0xF0 + b->unkB8;
        if (car->pos.vz == b->unkB4) {
            if (b->unkB8 < 0) {
                b->unkB8 = -b->unkB8;
            } else {
                b->unkB8 = (rand() & 7) * 8;
            }
        }
        if (D_801FBC14 == 0) {
            car->pos.vz = func_80176CBC(car->pos.vz, b->unkB4, 1);
        }

        b->unkBC[2].val = func_801594CC(func_80178A70() << b->unkBC[2].freq) >> b->unkBC[2].shift;
        if (b->unkBC[2].val == 0x1000 >> b->unkBC[2].shift) {
            bool angry = b->unk94 < 100 || b->unkAE;
            if (angry) {
                b->unkBC[2].shift = (rand() & 3) + 3;
            } else {
                b->unkBC[2].shift = (rand() & 3) + 4;
            }
            b->unkBC[2].freq = (rand() & 1) + 6;
        }

        b->unkBC[3].val = func_801594CC(func_80178A70() << b->unkBC[3].freq) >> b->unkBC[3].shift;
        if (b->unkBC[3].val == 0x1000 >> b->unkBC[3].shift) {
            bool angry = b->unk94 < 100 || b->unkAE;
            if (angry) {
                b->unkBC[3].shift = (rand() & 3) + 3;
            } else {
                b->unkBC[3].shift = (rand() & 3) + 4;
            }
            b->unkBC[3].freq = (rand() & 1) + 6;
        }
    } else if (D_801FBC14 == 0) {
        car->pos.vz = func_80176CBC(car->pos.vz, pt->pos.vz + 200, 1);
    }
    func_801F82CC(b);
}

void func_801F82CC(Boss *b) {
    Contact c;
    Vec3 push;
    SVECTOR rot;

    func_80125518(&rot, 0, 0, b->car->rot.vz);
    func_8015A05C(&rot, &b->car->mat);
    D_801FBC14 = 0;
    func_801683EC(b->car, &c, 1, &b->car->mat, &b->unk108);
    if (c.hits[0].hit && c.hits[0].id >= 400 && c.hits[0].id < 0x1A3) {
        c.hits[0].hit = 0;
    }
    if (c.hits[0].hit && (c.hits[0].id < 0x291 || c.hits[0].id > 0x2A6)) {
        D_801FBC14 = 1;
        func_801F7600(b, &push, &c, 0);
        if (push.vz >= 0) {
            b->car->pos.vx += push.vx;
            b->car->pos.vy += push.vy;
            b->car->pos.vz += push.vz;
        }
    }
    if (c.hits[0].hit && c.hits[0].unk1C) {
        func_801F754C(b, &c);
    }
}

void func_801F8444(Boss *b) {
    Car *car = b->car;
    s16 d;
    s32 tgt;

    bool close = b->unkEC < 2000 && b->unk9C < 300;
    if (close) {
        b->vel.vy = func_80176CBC(b->vel.vy, 0, 5);
    } else {
        if (b->unk14 < 800) {
            car->rot.vx = func_80176CBC(car->rot.vx, 0xAA, 1);
            b->vel.vy = func_80176CBC(b->vel.vy, func_80178A1C() * 11700 / 1000, 3);
        } else {
            car->rot.vx = func_80176CBC(car->rot.vx, 0x155, 1);
            b->vel.vy = func_80176CBC(b->vel.vy, func_80178A1C() * 23400 / 1000, 3);
        }
    }
    func_801F877C(b);
    close = b->unkEC < 2000 && b->unk9C < 300;
    if (close) {
        bool calm = b->unk94 >= 20 && !b->unkAE;
        if (calm) {
            car->rot.vx = func_80176C1C(car->rot.vx, b->unkAC, 1);
            car->rot.vy = func_80176C1C(car->rot.vy, 0, 1);
        }
        car->rot.vz = func_80176C1C(car->rot.vz, b->unkA8, 5);
    } else {
        car->rot.vz = func_80176C1C(car->rot.vz, b->unk1C, 5);
        d = car->rot.vz - b->unk1C;
        func_801640EC(&d);
        if (ABS(d) <= 0x70) {
            car->rot.vy = func_80176CBC(car->rot.vy, 0, 3);
        } else {
            tgt = -0x200;
            if (d > 0) {
                tgt = 0x200;
            }
            car->rot.vy = func_80176CBC(car->rot.vy, tgt, 5);
        }
    }
    func_8015A05C(&car->rot, &car->mat);
}

void func_801F86E0(Boss *b) {
    PathPt *next;

    if (b->unk14 < 0xA0) {
        func_800FFB58(b, -1);
        next = &b->path->pts[b->unk5C];
        bool far = b->unkEC > 2000 || b->unk9C > 300;
        if (far) {
            func_800FF9C8(b);
        }
    }
}

void func_801FA148(Boss *b, s32 a1, s32 dmg, s32 a3);

void func_801F877C(Boss *b) {
    Car *car = b->car;
    PathPt *pt = &b->path->pts[b->unk58];
    Vec3 v;

    func_801253C8(&b->unk108, &car->pos);
    b->unk108.vz -= 0x168;
    b->vel.vz = 0;
    func_80125464(&b->unk114, &car->rot);
    b->unk114.vx = b->unk114.vy = 0;
    func_8015A05C(&b->unk114, &b->unk11C);
    func_8016F740(&b->unk11C, &b->vel, &v);
    car->pos.vx += v.vx;
    car->pos.vy += v.vy;
    car->pos.vz += v.vz;
    car->rot.vx = func_80176CBC(car->rot.vx, car->rot.vx + b->unkBC[2].val, 5);
    car->rot.vy = func_80176CBC(car->rot.vy, car->rot.vy + b->unkBC[3].val, 5);
    b->unkBC[2].val = func_801594CC(func_80178A70() << b->unkBC[2].freq) >> b->unkBC[2].shift;
    if (b->unkAE > 0) {
        b->unkAE--;
    }
    if (b->unkBC[2].val == 0x1000 >> b->unkBC[2].shift) {
        bool angry = b->unk94 < 20 || b->unkAE;
        if (angry) {
            b->unkBC[2].shift = (rand() & 3) + 3;
        } else {
            b->unkBC[2].shift = (rand() & 3) + 4;
        }
        b->unkBC[2].freq = (rand() & 1) + 6;
    }
    b->unkBC[3].val = func_801594CC(func_80178A70() << b->unkBC[3].freq) >> b->unkBC[3].shift;
    if (b->unkBC[3].val == 0x1000 >> b->unkBC[3].shift) {
        bool angry = b->unk94 < 20 || b->unkAE;
        if (angry) {
            b->unkBC[3].shift = (rand() & 3) + 3;
        } else {
            b->unkBC[3].shift = (rand() & 3) + 4;
        }
        b->unkBC[3].freq = (rand() & 1) + 6;
    }
    if (b->vel.vy == 0) {
        b->unkBC[0].val = func_801594CC(func_80178A70() << b->unkBC[0].freq) >> b->unkBC[0].shift;
        if (b->unkBC[0].val == 0x1000 >> b->unkBC[0].shift) {
            b->unkBC[0].shift = rand() % 3 + 6;
            b->unkBC[0].freq = (rand() & 1) + 6;
        }
        b->unkBC[1].val = func_801594CC(func_80178A70() << b->unkBC[1].freq) >> b->unkBC[1].shift;
        if (b->unkBC[1].val == 0x1000 >> b->unkBC[1].shift) {
            b->unkBC[1].shift = rand() % 3 + 6;
            b->unkBC[1].freq = (rand() & 1) + 6;
        }
        car->pos.vx = func_80176CBC(car->pos.vx, car->pos.vx + b->unkBC[0].val, 3);
        car->pos.vy = func_80176CBC(car->pos.vy, car->pos.vy + b->unkBC[1].val, 3);
        b->unkB4 = pt->pos.vz + 0xA0 + b->unkB8;
        if (car->pos.vz == b->unkB4) {
            if (b->unkB8 < 0) {
                b->unkB8 = -b->unkB8;
            } else {
                b->unkB8 = (rand() & 0xF) * 8;
            }
        }
        if (D_801FBC14 == 0) {
            car->pos.vz = func_80176CBC(car->pos.vz, b->unkB4, 1);
        }
    } else if (D_801FBC14 == 0) {
        car->pos.vz = func_80176CBC(car->pos.vz, pt->pos.vz + 200, 1);
    }
    func_801F82CC(b);
}

static inline void Shoot(Game *g, s32 type, Vec3 *pos, SVECTOR *rot, Car *target, s32 kind, s32 owner) {
    func_8014A344(g->unk496C, type, pos, rot, target, kind, owner, 0);
}

/* lets go of the grabbed player */
static inline void Release(Boss *b) {
    if (b->unk154) {
        b->unk154->unk254 = 0x1000;
    }
    b->unk81 = 0;
    b->unk98 = 0;
    b->unk154 = 0;
}

void func_801F8C38(Boss *b, s32 a1, s32 dmg, s32 a3) {
    Vec3 v = { 0 };
    Focus *focus = &D_801C34EC->focus;

    if (b->unkA4 <= 0) {
        if (!b->unk78) {
            b->unk94 -= dmg;
        } else {
            bool hit = b->unk15C && b->unk15C->unk19E;
            if (hit) {
                b->unk94 -= dmg;
            }
        }
        bool first = b->unk94 < 250 && b->unk7B == 0;
        if (first) {
            b->unk94 = 249;
        } else {
            bool second = b->unk94 < 125 && b->unk7B == 1;
            if (second) {
                b->unk94 = 124;
            }
        }
        if (b->unk94 <= 0) {
            b->unk7A = 1;
            b->unkA4 = 100;
            Release(b);
            func_8011BC6C(&b->car->pos, 0, 0x14, 7, 0, 0);
            func_8011BC6C(&b->car->pos, 0, 0x41, 0x45, 0, 0);
            func_8011BC6C(&b->car->pos, 0, 0x3C, 0xE, 0, 0);
        } else {
            bool second = b->unk94 < 125 && b->unk7B == 1;
            if (second) {
                b->unk7B = 2;
                b->unkA4 = 60;
                Release(b);
                SetSound(0x4B, 0x4B);
                func_8013BEA8(D_801C34F4);
                b->unk7D = 1;
            } else {
                bool first = b->unk94 < 250 && b->unk7B == 0;
                if (first) {
                    b->unk7B = 1;
                    b->unkA4 = 100;
                    b->unk8C = 7;
                    b->unk7C = 1;
                }
            }
        }
        if (dmg >= 3 && focus->unk10) {
            func_8013CAE0(D_801C34F4, 0xF, &b->car->pos);
            func_8011BC6C(&focus->unk10->unk14->pos, &v, (u16)(dmg + (rand() & 0xF)), 5, 0, 0);
        }
        if (b->unk78) {
            func_801FA148(b, a1, dmg, a3);
        }
    }
}

/* camera shake request */
struct Shake {
    SVECTOR v;
    s16 unk8;
    s16 unkA;
    s16 unkC;
    u8 unkE;
    u8 unkF;
    u8 unk10;
    u8 unk11;
};

extern Shake D_80180D1C;

Player *func_801129F4(Vec3 *, MATRIX *, Vec3 *, s32);
void func_8013E77C(Vec3 *, MATRIX *, s32, s32);

struct Particle {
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
};

/* what func_8016A274 found at a point */
struct Probe {
    u8 hit;
    u8 who; /* player */
    u16 id;
    u8 pad4[0x20 - 0x4];
};

s32 func_80112ECC(Player *, s32, Vec3 *);
Particle *func_8011D40C(Vec3 *, s32, Car *, s32);
s32 func_801233B4(Game *, s32);

void func_8013C824(s32, s32, Vec3 *, s32);
void func_8016A274(s32, s32, Vec3 *, s32, Probe *);

static inline void ShakeCamera(void) {
    D_80180D1C.unkE = 2;
    D_80180D1C.unk10 = 1;
    func_80125518(&D_80180D1C.v, 0, 0x50, 0);
    D_80180D1C.unk8 = -0x4B;
    D_80180D1C.unkC = 0x10;
    D_80180D1C.unk10 = 1;
    D_80180D1C.unkF = 8;
    D_80180D1C.unk11 = 2;
}

void func_801F8F7C(Boss *b) {
    Car *car = b->car;
    SVECTOR rot;
    Vec3 probe;
    Vec3 pos;
    Vec3 d;
    Vec3 dir;
    Probe hit;
    s32 i;

    func_80125518(&rot, b->unkAC, 0, b->unkA8);
    func_8015A05C(&rot, (MATRIX *)D_801FBC20);
    if (b->unk7B == 0) {
        bool above = b->unk150->pos.vz + 400 < car->pos.vz && b->unkF0 < car->pos.vz - 0x168;
        if (above) {
            return;
        }
    }
    if (b->unk7B != 2) {
        if (b->unk81) {
            func_8013C824(D_801C34F4, 3, &car->pos, 0);
            i = 6;
            do {
                if (func_80112ECC(b->unk154, i, &probe)) {
                    func_8016A274(car->obj->hdr.f.type, car->obj->hdr.f.unk2, &probe, 0x50, &hit);
                    if (hit.hit && hit.id - 0x10U < 0x110) {
                        Focus *f = func_80124CBC(D_801C34EC);
                        Player *p = func_801244FC(D_801C34EC, func_801233B4(D_801C34EC, hit.who));

                        f->unk14 = 0;
                        if (p && !p->unk8B) {
                            bool fresh = !p->unk88 && !p->unk7D;
                            if (fresh) {
                                p->unk88 = 1;
                                p->unk182 = 0;
                                p->unk740 = func_8011D40C(&p->unk244, 200, p->unk738, 0x44);
                                p->unk740->unkC = 0;
                                p->unk740->unk10 = 0;
                                p->unk740->unk14 = 4;
                                p->unk740->unk33 = 3;
                                p->unk740->unk34 = 10;
                                p->unk740->unk35 = 0;
                                p->unk740->unk36 = 0;
                                p->unk740->unk37 = 2;
                                p->unk740->unk38 = 0;
                            }
                            f->pos = &p->unk738->pos;
                            f->unk18 = 0;
                            f->unk10 = 0;
                            f->unk20 = 0;
                            f->unk21 = 0;
                            func_8012A154(D_801C34F0, 0, 2, 0x1A, hit.who, 0);
                            i = 10;
                        }
                    }
                }
                i++;
            } while (i < 10);
            b->unk98++;
            bool hold;
            if (b->unk90 == 8) {
                hold = b->unk98 < 31;
            } else {
                hold = b->unk98 < 61;
            }
            if (!hold) {
                Release(b);
            }
        } else {
            SetSound(0x1C, 2);
            func_8013BEA8(D_801C34F4);
            bool close = b->unkEC < 2000 && b->unk9C < 300;
            if (close) {
                bool idle = !b->unk82 && !b->unk154 && rand() < 1000;
                if (idle) {
                    bool low = (rand() & 3) == 0 && b->unkF0 >= car->pos.vz - 0x168;
                    if (low) {
                        b->unk82 = 1;
                        b->unk9A = 0;
                        b->unk8C = 8;
                        if (b->unk9C > 180) {
                            b->unk9C = 180;
                        }
                    } else {
                        b->unk81 = 1;
                        ShakeCamera();
                        b->unk154 = func_801129F4(&car->pos, (MATRIX *)D_801FBC20, &b->vel, 0x43);
                    }
                }
            }
            b->unk9A++;
            bool late = b->unk9A > 50 && b->unk90 != 8;
            if (late) {
                b->unk82 = 0;
                b->unk9A = 0;
            }
            bool fire = b->unk82 && b->unk9A == 50 && b->unk90 == 8;
            if (fire) {
                b->unk82 = 0;
                b->unk81 = 1;
                ShakeCamera();
                b->unk154 = func_801129F4(&car->pos, (MATRIX *)D_801FBC20, &b->vel, 0x43);
                rot.vx = b->unkAC;
                rot.vz = b->unkA8;
                Shoot(D_801C34EC, 4, &car->pos, &rot, b->unk150, 0x212, car->obj->hdr.f.unk2);
            }
        }
    }
    if (b->unkEC < 4000) {
        if (rand() < 1500) {
            if (b->unk7B == 0) {
                if (b->unk7E) {
                    func_8016F740(&car->mat, (Vec3 *)D_801FBC60, &pos);
                } else {
                    func_8016F740(&car->mat, (Vec3 *)D_801FBC70, &pos);
                }
            } else if (b->unk7B == 1) {
                if (b->unk7E) {
                    func_8016F740(&car->mat, (Vec3 *)D_801FBC80, &pos);
                } else {
                    func_8016F740(&car->mat, (Vec3 *)D_801FBC90, &pos);
                }
            } else {
                if (b->unk7E) {
                    func_8016F740(&car->mat, (Vec3 *)D_801FBCA0, &pos);
                } else {
                    func_8016F740(&car->mat, (Vec3 *)D_801FBCB0, &pos);
                }
            }
            func_80124FC8(&car->pos, &pos, &pos);
            func_80125050(&pos, &b->unk150->pos, &d);
            func_80125130(&d, &dir);
            rot.vy = 0;
            rot.vx = dir.vx;
            rot.vz = dir.vz;
            bool aimed = b->unk7B != 2 || ABS(b->unkAA) < 0x200;
            if (aimed) {
                Shoot(D_801C34EC, 0x18, &pos, &rot, b->unk150, 0x212, car->obj->hdr.f.unk2);
            }
            b->unk7E ^= 1;
        }
        bool bomb = rand() < 500 && b->unk7B != 2;
        if (bomb) {
            if (b->unk7B == 0) {
                func_801254DC(&pos, 0, 0, 0xF0);
            } else {
                func_801254DC(&pos, 0, 0, 0x50);
            }
            func_80124FC8(&car->pos, &pos, &pos);
            func_80125050(&pos, &b->unk150->pos, &d);
            func_80125130(&d, &dir);
            rot.vy = 0;
            rot.vx = dir.vx - 0x71;
            rot.vz = dir.vz;
            for (i = 0; i < 10; i++) {
                SetSound(0x4F, 0x4F);
                SetSoundPos(&pos);
                D_801C31CC.unk4 |= 8;
                func_8013BDCC(D_801C34F4, 0, 0);
                Shoot(D_801C34EC, 0x1A, &pos, &car->rot, b->unk150, 0x212, car->obj->hdr.f.unk2);
            }
        }
    }
    b->unkA2++;
    if (b->unkEC < 0x1900) {
        if (b->unkA2 > b->unkA6) {
            b->unkA2 = 0;
            b->unkA6 = (rand() & 0x3F) + 0x28;
            if (b->unk7B == 0) {
                func_801254DC(&pos, 0, 0, 0xA0);
            } else if (b->unk7B == 1) {
                func_801254DC(&pos, 0, 0, 0x50);
            } else {
                func_801254DC(&pos, 0, 0, 0);
            }
            func_80124FC8(&car->pos, &pos, &pos);
            func_80125050(&pos, &b->unk150->pos, &d);
            func_80125130(&d, &dir);
            rot.vy = 0;
            rot.vx = dir.vx;
            rot.vz = dir.vz;
            Shoot(D_801C34EC, 0x17, &pos, &rot, b->unk150, 0x212, car->obj->hdr.f.unk2);
        }
    }
}


/* the target loads b->unk15C again for each use instead of reusing one load, which also swaps the saved registers */
#ifdef NON_MATCHING
void func_801F99A0(Boss *b) {
    Car *car = b->car;
    Vec3 d;
    Vec3 dir;
    SVECTOR rot;
    Vec3 v = { 0 };
    s32 i;

    if (b->unk82) {
        b->unk9A++;
        if (b->unk9A == 1) {
            Release(b);
        } else if (b->unk9A == 50) {
            /* shake the camera, aim at the chased car and grab the player there */
        D_80180D1C.unkE = 2;
        D_80180D1C.unk10 = 1;
        func_80125518(&D_80180D1C.v, 0, 0x50, 0);
        D_80180D1C.unk8 = -0x4B;
        D_80180D1C.unkC = 0x10;
        D_80180D1C.unk10 = 1;
        D_80180D1C.unkF = 8;
        D_80180D1C.unk11 = 2;
        func_80125050(&car->pos, &b->unk150->pos, &d);
        b->unkEC = func_801250C8(&d, 0);
        func_80125130(&d, &dir);
        b->unkA8 = dir.vz;
        func_801640EC(&b->unkA8);
        b->unkAA = car->rot.vz - dir.vz;
        func_801640EC(&b->unkAA);
        b->unkAC = dir.vx;
        func_80125518(&rot, b->unkAC, 0, b->unkA8);
        func_8015A05C(&rot, (MATRIX *)D_801FBC40);
        b->vel.vx = 0;
        b->vel.vy = b->unk15C->unk208.vy >> 6;
        b->vel.vz = 0;
        b->unk154 = func_801129F4(&car->pos, (MATRIX *)D_801FBC40, &b->vel, 0x43);
            rot.vy = 0;
            rot.vx = b->unkAC;
            rot.vz = b->unkA8;
            Shoot(D_801C34EC, 4, &car->pos, &rot, b->unk150, 0x212, car->obj->hdr.f.unk2);
            b->unk8C = 1;
        } else if (b->unk9A > 60) {
            b->unk82 = 0;
            Release(b);
        }
    } else if (b->unk81) {
        b->unk98++;
        if (b->unk98 == 1) {
        D_80180D1C.unkE = 2;
        D_80180D1C.unk10 = 1;
        func_80125518(&D_80180D1C.v, 0, 0x50, 0);
        D_80180D1C.unk8 = -0x4B;
        D_80180D1C.unkC = 0x10;
        D_80180D1C.unk10 = 1;
        D_80180D1C.unkF = 8;
        D_80180D1C.unk11 = 2;
        func_80125050(&car->pos, &b->unk150->pos, &d);
        b->unkEC = func_801250C8(&d, 0);
        func_80125130(&d, &dir);
        b->unkA8 = dir.vz;
        func_801640EC(&b->unkA8);
        b->unkAA = car->rot.vz - dir.vz;
        func_801640EC(&b->unkAA);
        b->unkAC = dir.vx;
        func_80125518(&rot, b->unkAC, 0, b->unkA8);
        func_8015A05C(&rot, (MATRIX *)D_801FBC40);
        b->vel.vx = 0;
        b->vel.vy = b->unk15C->unk208.vy >> 6;
        b->vel.vz = 0;
        b->unk154 = func_801129F4(&car->pos, (MATRIX *)D_801FBC40, &b->vel, 0x43);
        } else if (b->unk98 > 60) {
            Release(b);
        }
    }
    if (b->unkA4) {
        b->unkA4--;
        if (b->unkA4 == 0) {
            if (b->unk7B == 2) {
                car->obj = b->unk148;
                car->unk48 = 1;
                func_80164F34(b->unk14C, &car->pos, (SVECTOR *)D_801FBCC0, -0x14, 100);
            } else {
                u8 stage = b->unk7B;

                if (stage == 1) {
                    car->obj = b->unk144;
                    car->unk48 = stage;
                    func_8013E77C(&car->pos, &car->mat, car->pos.vz - 800, 0xF);
                }
            }
        } else {
            car->rot.vz += 0xB;
            car->rot.vy += 5;
            func_8015A05C(&car->rot, &car->mat);
            if ((rand() & 0xF) == 0) {
                func_80124CF4(&v, &car->pos, 0xFF, 0xFF, 0xFF);
                func_8013CAE0(D_801C34F4, 0xE, 0);
                func_8011BC6C(&v, 0, (rand() & 0x1F) + 0x14, 0x49, 0, 0);
            }
        }
    }
    if (b->unk94 > 250) {
        bool hurt = b->unk7B || b->car->obj != b->unk140;
        if (hurt) {
            b->unk7B = 1;
            func_801FA148(b, 0, 0, 0);
        }
    } else if (b->unk94 > 125) {
        if (b->unk7B != 1) {
            func_801FA148(b, 0, 0, 0);
        }
    }
    if (b->unk8C != 8) {
        bool alone = D_801C34EC->unk12754 == 0 && D_801C34EC->unk1272C < 2;
        if (alone) {
            if (b->unk90 < 10) {
                b->unk8C = rand() % 3 + 10;
                func_801FA92C(b, 0x54, 0);
            }
        } else if (b->unk90 >= 10) {
            b->unk90 = 2;
            b->unk8C = 1;
            if (b->unk94 > 250) {
                b->car->obj = b->unk140;
            }
        } else if (b->unk15C->unk208.vy == 0) {
            b->unk8C = 1;
        } else if (b->unk15C->unk208.vy < 0) {
            b->unk8C = 9;
        } else if (b->unk15C->unk208.vy < b->unk15C->unkCC) {
            b->unk8C = 2;
        } else {
            b->unk8C = 3;
        }
    }
    func_801F7668(b);
    for (i = 0; i < D_801C34EC->unk12728; i++) {
        Car *c = D_801C34EC->unk1240C[i];

        if (c->unkA != 0x80) {
            c->unkA = func_80176CBC(c->unkA, 0x80, 1);
        }
    }
}
#else
INCLUDE_ASM("asm/nuke/nonmatchings/nuke", func_801F99A0);
#endif

void func_801011E4(s32 *, s32, s32, s32);
void func_8010B7C8(Player *);
void func_80142AF8(Player *);
void func_8014662C(Player *);
void func_80147764(Player *, s32);
Car *func_80123940(Game *, Player *, s32, Vec3 *, SVECTOR *);
void func_80163F4C(SVECTOR *);

/* the target loads b->unk15C again for each use instead of reusing one load, which also swaps the saved registers */
#ifdef NON_MATCHING
void func_801FA148(Boss *b, s32 a1, s32 dmg, s32 a3) {
    s32 reset = 0;

    if (b->unk7C) {
        b->unk7B = 1;
        b->unk7C = 0;
        reset = 1;
        b->car->obj = b->unk140;
    } else if (b->unk7D) {
        reset = 1;
        b->unk7B = 2;
        b->unk7D = 0;
    } else {
        bool healed = b->unk94 >= 250 && b->unk7B;
        if (healed) {
            func_801011E4(D_801C34EC->unk6220.vals, b->unk15C->unk7CC, 6, 0);
            b->unk7B = 0;
            b->car->obj = b->unk140;
            reset = 1;
            b->unk15C->unk10C = 0;
        } else {
            bool dead = b->unk94 <= 0 && b->unk15C->unk8C == 0;
            if (dead && a1) {
                func_8014662C(b->unk15C);
            }
        }
    }
    if (reset) {
        func_80142AF8(b->unk15C);
        func_8010B7C8(b->unk15C);
        func_80144150(b->unk15C);
        func_80147764(b->unk15C, 0xB4);
        b->unk15C->unk10C = b->unk94;
        s32 *vals = D_801C34EC->unk6220.vals;

        func_801011E4(vals, b->unk15C->unk7CC, vals[b->unk15C->unk7CC], 0);
    }
    b->unk15C->unk10C = b->unk94;
}
#else
INCLUDE_ASM("asm/nuke/nonmatchings/nuke", func_801FA148);
#endif

/* the target loads b->unk15C again for each use instead of reusing one load, which also swaps the saved registers */
#ifdef NON_MATCHING
void func_801FA318(Boss *b) {
    Vec3 pos;
    Vec3 d;
    Vec3 dir;
    SVECTOR rot;
    Car *car = b->car;

    if (b->unk7B == 0) {
        if (b->unk7E) {
            func_8016F740(&car->mat, (Vec3 *)D_801FBC60, &pos);
        } else {
            func_8016F740(&car->mat, (Vec3 *)D_801FBC70, &pos);
        }
    } else if (b->unk7B == 1) {
        if (b->unk7E) {
            func_8016F740(&car->mat, (Vec3 *)D_801FBC80, &pos);
        } else {
            func_8016F740(&car->mat, (Vec3 *)D_801FBC90, &pos);
        }
    } else {
        if (b->unk7E) {
            func_8016F740(&car->mat, (Vec3 *)D_801FBCA0, &pos);
        } else {
            func_8016F740(&car->mat, (Vec3 *)D_801FBCB0, &pos);
        }
    }
    b->unk7E ^= 1;
    func_80124FC8(&car->pos, &pos, &pos);
    func_80125464(&rot, &car->rot);
    rot.vx = rot.vx - (b->unk15C->unk6F0 + b->unk15C->unk704) + 0xC1;
    b->unk150 = func_80123940(D_801C34EC, b->unk15C, 2, &car->pos, &rot);
    if (b->unk150) {
        func_80125050(&pos, &b->unk150->pos, &d);
        func_80125130(&d, &dir);
        rot.vy = 0;
        rot.vx = dir.vx;
        rot.vz = dir.vz;
    }
    Shoot(D_801C34EC, 0x18, &pos, &rot, b->unk150, 0x212, car->obj->hdr.f.unk2);
}
#else
INCLUDE_ASM("asm/nuke/nonmatchings/nuke", func_801FA318);
#endif
/* the target loads b->unk15C again for each use instead of reusing one load, which also swaps the saved registers */
#ifdef NON_MATCHING
void func_801FA4EC(Boss *b) {
    Car *car = b->car;
    Vec3 pos;
    Vec3 d;
    Vec3 dir;
    SVECTOR rot;
    s32 i;

    func_80125464(&rot, &car->rot);
    rot.vx = rot.vx - (b->unk15C->unk6F0 + b->unk15C->unk704) + 0xC1;
    bool back = b->unk15C->unkBA && b->unk7B;
    if (back) {
        rot.vx += 0x800;
        rot.vz += 0x800;
    }
    func_80163F4C(&rot);
    b->unk150 = func_80123940(D_801C34EC, b->unk15C, 2, &car->pos, &rot);
    if (b->unk150) {
        func_80125050(&car->pos, &b->unk150->pos, &d);
        b->unkEC = func_801250C8(&d, 0);
        func_80125130(&d, &dir);
        b->unkA8 = dir.vz;
        func_801640EC(&b->unkA8);
        b->unkAA = car->rot.vz - dir.vz;
        func_801640EC(&b->unkAA);
        b->unkAC = dir.vx;
        bool grab = b->unk15C->unkBA && b->unk7B == 0;
        if (grab) {
            if (!b->unk82) {
                b->unk82 = 1;
                b->unk9A = 0;
                b->unk98 = 0;
                b->unk8C = 8;
            }
        } else if (b->unkEC < 1000) {
            if (!b->unk81) {
                b->unk81 = 1;
            }
        } else if (b->unkEC < 0x960) {
            if (b->unk7B == 0) {
                func_801254DC(&pos, 0, 0, 0xF0);
            } else {
                func_801254DC(&pos, 0, 0, 0x50);
            }
            func_80124FC8(&car->pos, &pos, &pos);
            func_80125050(&pos, &b->unk150->pos, &d);
            func_80125130(&d, &dir);
            rot.vy = 0;
            rot.vx = dir.vx - 0x71;
            rot.vz = dir.vz;
            i = 0;
        loop:
            if (i < 10) {
                i++;
                Shoot(D_801C34EC, 0x1A, &pos, &rot, b->unk150, 0x212, car->obj->hdr.f.unk2);
                goto loop;
            }
        } else if (b->unkEC < 0x1900) {
            if (b->unk7B == 0) {
                func_801254DC(&pos, 0, 0, 0xA0);
            } else if (b->unk7B == 1) {
                func_801254DC(&pos, 0, 0, 0x50);
            } else {
                func_801254DC(&pos, 0, 0, 0);
            }
            func_80124FC8(&car->pos, &pos, &pos);
            func_80125050(&pos, &b->unk150->pos, &d);
            func_80125130(&d, &dir);
            rot.vy = 0;
            rot.vz = dir.vz;
            rot.vx = dir.vx;
            Shoot(D_801C34EC, 0x17, &pos, &rot, b->unk150, 0x212, car->obj->hdr.f.unk2);
        }
    } else {
        if (b->unk7B == 0) {
            func_801254DC(&pos, 0, 0, 0xA0);
        } else if (b->unk7B == 1) {
            func_801254DC(&pos, 0, 0, 0x50);
        } else {
            func_801254DC(&pos, 0, 0, 0);
        }
        func_80124FC8(&car->pos, &pos, &pos);
        Shoot(D_801C34EC, 0x17, &pos, &rot, b->unk150, 0x212, car->obj->hdr.f.unk2);
    }
}
#else
INCLUDE_ASM("asm/nuke/nonmatchings/nuke", func_801FA4EC);
#endif

void func_8013C9C0(s32, s32, Vec3 *, s32);

/* play a sound at pos (0: no position) */
void func_801FA92C(void *self, s32 id, Vec3 *pos) {
    D_801C31CC.id = id;
    if (id == 0x52 || id == 0x53) {
        D_801C31CC.idx = rand();
        D_801C31CC.unk4 |= 4;
    } else {
        D_801C31CC.idx = id;
    }
    if (pos == 0) {
        D_801C31CC.unk4 |= 1;
    } else {
        SetSoundPos(pos);
    }
    func_8013BDCC(D_801C34F4, 0, 0);
}

/* the falling towers */

struct Tower : Listener {
    s8 hp;
    u8 unk5; /* falling */
    s16 unk6; /* timer */
    s16 unk8; /* fall direction */
    s16 unkA; /* fall rate */
    Vec3 vel;
    Vec3 pos;
    Obj *unk24;
    Car *car;
};

void func_801FA9E8(Tower *t, s32 idx) {
    t->hp = 0x14;
    t->unk5 = 0;
    t->unk6 = 0;
    switch (idx) {
    case 0:
        t->unk8 = 0x800;
        func_801254DC(&t->pos, -0x3900, -0x2D00, 0x600);
        break;
    case 1:
        t->unk8 = 0x800;
        func_801254DC(&t->pos, -0x2A00, -0x2D00, 0x600);
        break;
    case 2:
        t->unk8 = -0x2AA;
        func_801254DC(&t->pos, -0xF00, -0x1E00, 0x300);
        break;
    case 3:
        t->unk8 = 0x600;
        func_801254DC(&t->pos, 0x600, -0x1E00, 0x300);
        break;
    case 4:
        t->unk8 = 0x200;
        func_801254DC(&t->pos, 0x1200, -0x1200, 0x300);
        break;
    case 5:
        t->unk8 = -0x600;
        func_801254DC(&t->pos, -0x3800, -0x600, 0);
        break;
    case 6:
        t->unk8 = -0x400;
        func_801254DC(&t->pos, -0x4400, 0x900, 0);
        break;
    case 7:
        t->unk8 = 0;
        func_801254DC(&t->pos, -0x3800, 0x1800, 0);
        break;
    case 8:
        t->unk8 = 0;
        func_801254DC(&t->pos, 0x600, 0x1800, 0);
        break;
    case 9:
        t->unk8 = 0x400;
        func_801254DC(&t->pos, 0x1200, 0x900, 0);
        break;
    }
    func_801254DC(&t->vel, 0, 0, 0);
    t->unk24 = 0;
    t->car = 0;
}

void func_801FAB5C(Tower *t, Obj *obj) {
    t->unk24 = obj;
}

void func_801FAB68(Tower *t, Car *car) {
    t->car = car;
    t->car->unkC = 1;
    t->car->unkD = 3;
    func_801253C8(&t->car->pos, &t->pos);
    func_80125518(&t->car->rot, -0x400, 0, t->unk8);
    func_8015A05C(&t->car->rot, &t->car->mat);
    car->obj->hdr.f.unk2 = func_8012A0B8(D_801C34F0, 0x18, t, &t->pos);
}

void func_801FAC24(Tower *t, s32 arg1, s32 dmg, s32 kind) {
    Focus *focus;
    Player *pl;
    s32 id;
    bool special;
    bool scored;

    if (dmg >= 5) {
        focus = &D_801C34EC->focus;
        if (kind == 0x1A) {
            goto knock;
        }
        special = focus->unk10 != 0 && focus->unk10->unk50 == 0x212;
        if (special) {
            goto knock;
        }
        if (!func_80124A94(D_801C34EC, focus->unk18, &id)) {
            return;
        }
        if (D_801C34EC->focus.unk24[id] != 1) {
            return;
        }
        if (focus->unk10 == 0) {
            return;
        }
        if (t->hp <= 0) {
            return;
        }
        if (focus->unk10->unk20 == 6 || focus->unk10->unk20 == 7) {
        knock:
            t->hp = 0;
        }
        {
            t->hp -= dmg;
            if (t->hp <= 0) {
                t->unk5 = 1;
                t->unkA = 0;
                t->vel.vz = 0x18;
                scored = focus->unk10 != 0 && focus->unk10->unk1C != 0;
                if (scored) {
                    pl = focus->unk10->unk1C;
                    if (pl != 0) {
                        if (pl->unk82A) {
                            pl->score += 1000;
                        } else {
                            pl->score += 500;
                        }
                        func_801544FC(D_801C34EC->unk496C, &t->pos, &pl->unk1E4);
                    }
                }
            }
        }
    }
}

/* the stack addresses of r, m and v are kept in saved registers instead of being recomputed per use */
#ifdef NON_MATCHING
void func_801FADFC(Tower *t) {
    Vec3 at;
    Vec3 d = { 0 };
    SVECTOR r;
    Vec3 v;
    MATRIX m;
    s32 rate;

    d.vx = t->car->pos.vx;
    d.vy = t->car->pos.vy;
    d.vz = t->car->pos.vz;
    at = d;
    t->unk6++;
    if (t->unk6 < 0x14) {
        if (t->unk6 == 10) {
            t->car->pos.vz += 400;
            func_8013CAE0(D_801C34F4, 0x10, &t->car->pos);
            func_8011BC6C(&t->car->pos, 0, 200, 0x49, 0, 0);
            t->car->pos.vz -= 400;
        }
    } else if (t->unk6 < 100) {
        if (rand() & 1) {
            at.vz += 0xFA0;
            func_80124CF4(&v, &at, 0x3FF, 0x3FF, 0xFFF);
            if (rand() & 1) {
                func_8013CAE0(D_801C34F4, 0xF, &v);
            } else {
                func_8013CAE0(D_801C34F4, 0xE, &v);
            }
            func_8011BC6C(&v, 0, (rand() & 0x3F) + 100, 0x49, 0, 0);
        }
    } else if (t->unk6 < 0x15E) {
        func_8016D6BC(t->unk24, 1);
        func_80125518(&r, 0, 0, t->unk8);
        func_8015A05C(&r, &m);
        func_801254DC(&d, 0, 0x10, 0);
        func_8016F740(&m, &d, &v);
        func_80124FC8(&t->car->pos, &v, &t->car->pos);
        rate = 0;
        if (t->car->rot.vx < 0x200) {
            rate = 0xB;
        }
        t->unkA = func_80176CBC(t->unkA, rate, 1);
        t->car->rot.vx += t->unkA;
        t->car->rot.vy += 3;
        func_8015A05C(&t->car->rot, &t->car->mat);
        if (t->car->rot.vx > 0x70) {
            func_80125518(&r, 0, 0, t->unk8);
            func_8015A05C(&r, &m);
            func_801254DC(&d, 0, 0x10, 0);
            func_8016F740(&m, &d, &v);
            func_80124FC8(&t->car->pos, &v, &t->car->pos);
            if (t->car->rot.vx >= 0x200) {
                t->vel.vz -= 2;
                t->car->pos.vz += t->vel.vz;
                if (t->car->pos.vz < -0x7D0) {
                    t->car->pos.vz = -0x7D0;
                }
            }
        } else {
            t->vel.vz--;
            if (t->vel.vz < 0) {
                t->vel.vz = 0;
            }
            t->car->pos.vz += t->vel.vz;
        }
        if (rand() & 1) {
            Vec3 w = { 0, 0, -0xFA };

            t->car->rot.vx += 0x400;
            func_8015A05C(&t->car->rot, &t->car->mat);
            func_801254DC(&d, 0, 0, (rand() >> 5) * 8);
            func_8016F740(&t->car->mat, &d, &v);
            func_80124FC8(&t->car->pos, &v, &at);
            if (rand() & 1) {
                func_8013CAE0(D_801C34F4, 0xF, &at);
            } else {
                func_8013CAE0(D_801C34F4, 0xE, &at);
            }
            func_8011BC6C(&at, &w, (rand() & 0x3F) + 100, 0x49, 0, 0);
            t->car->rot.vx -= 0x400;
            func_8015A05C(&t->car->rot, &t->car->mat);
        }
        if (t->unk6 == 0x14A) {
            SetSound(0x11, 0x11);
            SetSoundPos(&t->car->pos);
            func_8013BDCC(D_801C34F4, 0, 0);
            func_8011BC6C(&t->car->pos, 0, 300, 0x49, 0, 0);
        }
    } else {
        t->car->unkC = 0;
        t->unk5 = 0;
    }
}
#else
INCLUDE_ASM("asm/nuke/nonmatchings/nuke", func_801FADFC);
#endif

/* the blast doors */

struct Door : Listener {
    u8 unk4[3]; /* opening */
    u8 unk7[3]; /* open */
    s8 sel;
    u8 padB;
    s32 speed;
    s32 dist;
    Obj *frame;
    Obj *unk18[3];
    Obj *unk24[3]; /* the moving part of each */
    Obj *unk30;
    Vec3 pos;
};

void func_801FB448(Door *d, s32 idx) {
    s32 i;

    for (i = 0; i < 3; i++) {
        d->unk4[i] = 0;
        d->unk7[i] = 0;
        d->unk18[i] = 0;
        d->unk24[i] = 0;
    }
    d->frame = 0;
    d->unk30 = 0;
    switch (idx) {
    case 0:
        d->pos.vx = -0x3900;
        d->pos.vy = -0x1E00;
        d->pos.vz = 0x600;
        break;
    case 1:
        d->pos.vx = -0x3800;
        d->pos.vy = 0x900;
        d->pos.vz = 0;
        break;
    case 2:
        d->pos.vx = 0x600;
        d->pos.vy = 0x900;
        d->pos.vz = 0;
        break;
    case 3:
        d->pos.vx = 0x1200;
        d->pos.vy = 0x1800;
        d->pos.vz = 0;
        break;
    }
}

void func_801FB510(Door *d, Obj *obj) {
    d->frame = obj;
    obj->hdr.f.unk2 = func_8012A0B8(D_801C34F0, 0x17, d, &d->pos);
}

void func_801FB550(Door *d, Obj *obj) {
    d->unk18[0] = obj;
    d->unk24[0] = (Obj *)obj->unkC;
    obj->hdr.f.unk2 = func_8012A0B8(D_801C34F0, 0x17, d, &d->pos);
}

void func_801FB598(Door *d, Obj *obj) {
    d->unk18[1] = obj;
    d->unk24[1] = (Obj *)obj->unkC;
    obj->hdr.f.unk2 = func_8012A0B8(D_801C34F0, 0x17, d, &d->pos);
}

void func_801FB5E0(Door *d, Obj *obj) {
    d->unk18[2] = obj;
    d->unk24[2] = (Obj *)obj->unkC;
    obj->hdr.f.unk2 = func_8012A0B8(D_801C34F0, 0x17, d, &d->pos);
}

void func_801FB628(Door *d, Obj *obj) {
    d->unk30 = obj;
    obj->hdr.f.unk2 = func_8012A0B8(D_801C34F0, 0x17, d, &d->pos);
}

void func_801FB668(Door *d, s32 arg1, s32 dmg) {
    Focus *focus;
    s32 id;
    s32 part;
    bool hit;
    bool idle;
    bool scored;

    if (dmg >= 5) {
        focus = &D_801C34EC->focus;
        if (D_801C34EC->unk1106D == 0) {
            if (!func_80124A94(D_801C34EC, focus->unk18, &id)) {
                return;
            }
            if (D_801C34EC->focus.unk24[id] != 1) {
                return;
            }
        }
        part = focus->unk10->unk5C;
        if (part == 0x291 || part == 0x296 || part == 0x29B || part == 0x2A0) {
            if (d->unk7[0] == 0) {
                d->sel = 0;
            } else if (d->unk7[1] == 0) {
                d->sel = 1;
            } else {
                d->sel = 2;
            }
        }
        if (part == 0x292 || part == 0x297 || part == 0x29C || part == 0x2A1) {
            d->sel = 0;
        } else if (part == 0x293 || part == 0x298 || part == 0x29D || part == 0x2A2) {
            d->sel = 1;
        } else if (part == 0x294 || part == 0x299 || part == 0x29E || part == 0x2A3) {
            d->sel = 2;
        } else if (d->unk7[2] == 0) {
            d->sel = 2;
        } else if (d->unk7[1] == 0) {
            d->sel = 1;
        } else {
            d->sel = 0;
        }
        hit = D_801C34EC->unk1106D != 0 || focus->unk10 != 0;
        if (hit) {
            idle = d->unk4[0] == 0 && d->unk4[1] == 0 && d->unk4[2] == 0;
            if (idle) {
                d->unk4[d->sel] = 1;
                scored = focus->unk10 != 0 && focus->unk10->unk1C != 0;
                if (scored) {
                    if (focus->unk10->unk1C->unk82A) {
                        focus->unk10->unk1C->score += 1000;
                    } else {
                        focus->unk10->unk1C->score += 500;
                    }
                    func_801544FC(D_801C34EC->unk496C, &d->pos, &focus->unk10->unk1C->unk1E4);
                }
            }
        }
        d->speed = 0;
        d->dist = 0;
    }
}

void func_801FB940(Door *d, s32 i) {
    Obj *part;
    Vec3 v;
    s32 k;
    bool all;

    d->speed = func_80176CBC(d->speed, 0x20, 3);
    part = d->unk24[i];
    part->unkC -= d->speed;
    d->pos.vz = part->unkC;
    d->unk30->unkC -= d->speed;
    d->dist += d->speed;
    for (k = 0; k < 2; k++) {
        func_80124CF4(&v, &d->pos, 0x3FF, 0x3FF, 0x1FF);
        if (rand() & 1) {
            func_8013CAE0(D_801C34F4, 0xF, &v);
        } else {
            func_8013CAE0(D_801C34F4, 0xE, &v);
        }
        func_8011BC6C(&v, 0, (rand() & 0x3F) + 0x1E, 5, 0, 0);
        func_8011BC6C(&v, 0, (rand() & 0x3F) + 0x1E, 0xD, 0, 0);
        func_80164F34(d->frame->unk14, &v, 0, 0x32, 0x3C);
    }
    if (d->dist > 0x500) {
        func_8013C9C0(D_801C34F4, 0xB, &d->pos, -1);
        d->unk7[i] = 1;
        d->unk4[i] = 0;
        func_8016D6BC(d->unk18[i], 1);
        all = d->unk7[0] && d->unk7[1] && d->unk7[2];
        if (all) {
            if (d->dist > 0xA00) {
                d->unk7[i] = 1;
                d->unk4[i] = 0;
                func_8016D6BC(d->frame, 1);
            } else {
                d->unk7[i] = 0;
                d->unk4[i] = 1;
            }
        }
    }
    if (i == 0) {
        if (d->unk7[1] == 0) {
            d->unk24[1]->unkC -= d->speed;
        }
        if (d->unk7[2] == 0) {
            d->unk24[2]->unkC -= d->speed;
        }
    }
    if (i == 1 && d->unk7[2] == 0) {
        d->unk24[2]->unkC -= d->speed;
    }
}

}
