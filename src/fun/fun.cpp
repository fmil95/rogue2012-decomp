#include "game.h"

/* FUN.BIN: amusement-park level overlay (two moving rides, bonus targets) */

extern "C" {

/* a moving ride: speed and the position it drives */
typedef struct Mover {
    s32 speed;
    Vec3 *pos;
} Mover;

/* ride spawn point read from the level */
typedef struct Spawn {
    u8 unk0[2];
    u8 slot;
    u8 unk3;
    Vec3 pos;
} Spawn;

/* sound request filled in before func_8013BDCC */
typedef struct SoundReq {
    Vec3 *pos;
    s32 unk4;
    s32 id;
    s32 idx;
} SoundReq;

extern Vec3 D_801C3100;
extern SoundReq D_801C31CC;

void func_8011A2A8(Obj *, s32, s32, s32, void (*)(s32, Obj *));
void func_8011BC6C(Vec3 *, Vec3 *, s32, s32, s32, s32);
Player *func_801244FC(Game *, s32);
s32 func_80124A94(Game *, s32, s32 *);
s32 func_80126E2C(Game *, s32);
void func_8013BDCC(s32, s32, s32);
void func_8013CAE0(s32, s32, Vec3 *);
void func_801544FC(void *, Vec3 *, void *);
void func_80164F34(Obj *, Vec3 *, void *, s32, s32);
int printf(const char *, ...); /* func_80154AEC */

void func_801F57C8(s32 arg0, Obj *obj);

extern const s32 D_801F5410 = 12; /* overlay id */

Mover D_801F5BA4[2] = { 0 };
Mover *D_801F5BB4 = 0;
s32 D_801F5BB8[4] = { 0 };   /* bonus points per player */
Obj *D_801F5BC8[8] = { 0 };  /* the five big targets */
s32 D_801F5BE8[5] = { 0 };   /* hits on each big target */
s32 D_801F5BFC = 0;          /* last bonus scored */

void func_801F5480(void) {
    if (D_801F5BA4[0].speed < -D_801F5BA4[1].speed) {
        D_801F5BA4[0].speed += 2;
    } else {
        D_801F5BA4[1].speed -= 2;
    }
}

void func_801F54B4(Spawn *sp) {
    D_801F5BA4[sp->slot - 1].pos = &sp->pos;
    D_801F5BA4[sp->slot - 1].speed = (sp->slot & 1) ? 12 : -12;
    sp->slot = 0;
}

static inline void PlaySound(s32 id, s32 idx, Mover *m) {
    Vec3 *pos;

    D_801C31CC.id = id;
    D_801C31CC.idx = idx;
    pos = m->pos;

    D_801C3100.vx = pos->vx;
    D_801C3100.vy = pos->vy;
    D_801C3100.vz = pos->vz;
    D_801C31CC.pos = &D_801C3100;
    func_8013BDCC(D_801C34F4, 0, 0);
}

void func_801F550C(s32 dt) {
    s32 i;
    s32 j;

    for (i = 0; i < 2; i++) {
        Mover *m = &D_801F5BA4[i];

        m->pos->vx += m->speed * dt;
        D_801F5BB4 = m;
        if (m->speed > 0) {
            if (m->pos->vx > 0x3458) {
                m->pos->vx = -0x3458;
            }
        } else if (m->pos->vx < -0x3458) {
            m->pos->vx = 0x3458;
        }
    }
    for (j = 0; j < 2; j++) {
        PlaySound(0x5E, j, &D_801F5BA4[j]);
        if ((rand() & 0xFF) == 0) {
            PlaySound(0x5F, j, &D_801F5BA4[j]);
        }
    }
}

s32 func_801F56DC(s32 i) {
    return D_801F5BB8[i];
}

void func_801F56F8(Obj *obj, s32 arg1) {
    s32 i;

    for (i = 4; i >= 0; i--) {
        D_801F5BE8[i] = 0;
    }
    if (OBJ_KIND(obj) != 9) {
        printf("Bad boy %lx \n", obj);
        return;
    }
    D_801F5BB8[0] = 0;
    D_801F5BB8[1] = 0;
    D_801F5BFC = 0;
    if ((u32)(OBJ_TYPE(obj) - 0x2AD) < 5) {
        D_801F5BC8[OBJ_TYPE(obj) - 0x2AD] = obj;
    } else {
        func_8011A2A8(obj, arg1, 1, 0x28, func_801F57C8);
    }
}

/* a target was hit: score its bonus, count hits on the five big targets */
INCLUDE_ASM("asm/fun/nonmatchings/fun", func_801F57C8);
#ifdef NON_MATCHING
/* Same behaviour; still differs in register use: the original keeps `focus` in two
 * registers (s0 for the sparkle, s1 afterwards) and reads player->score before the
 * object type. */
static inline void Sparkle(Focus *focus) {
    Vec3 pos;

    pos.vx = focus->pos->vx;
    pos.vy = focus->pos->vy;
    pos.vz = focus->pos->vz + 30;
    func_8011BC6C(&pos, 0, 30, 0x16, 0, 0);
    pos.vz += rand() & 0x1F;
    func_8011BC6C(&pos, 0, 30, 0x15, 0, 0);
}

void func_801F57C8(s32 arg0, Obj *obj) {
    Game *game;
    Focus *focus;
    Player *player;
    s32 pts;
    s16 pl;
    s32 i;

    if (arg0 > 0) {
        return;
    }
    focus = &D_801C34EC->focus;
    if (focus->pos == 0) {
        return;
    }
    if (func_80126E2C(D_801C34EC, D_801C34EC->unk12688) != 0) {
        Sparkle(focus);
        {
            s32 bonus[18] = { 1000, 1500, 2000, 0, 0, 0, 0, 0, 0, 125, 50, 100, 150, 200, 50, 200, 400, 600 };
            s32 needed[5] = { 12, 24, 12, 12, 10 };
            s32 id;

            if (func_80124A94(D_801C34EC, focus->unk18, &id)) {
                Player *actor = func_801244FC(D_801C34EC, id);

                if (actor->unk7B8 == 1) {
                    pl = actor->unk7D0;
                    game = D_801C34EC;
                    player = &game->players[pl];
                    player->score += pts = bonus[OBJ_TYPE(obj) - 0x2A9];
                    D_801F5BB8[pl] += pts;
                    if (pts > 0) {
                        func_801544FC(game->unk496C, focus->pos, actor->unk1E4);
                        D_801F5BFC = pts;
                    }
                }
            }
            if ((u32)(OBJ_TYPE(obj) - 0x2A9) < 4) {
                func_801F5480();
                return;
            }
            if ((u32)(OBJ_TYPE(obj) - 0x2B2) < 5) {
                i = OBJ_TYPE(obj) - 0x2B2;
                D_801F5BE8[i]++;
                if (D_801F5BE8[i] >= needed[i]) {
                    if (OBJ_LEVEL(D_801F5BC8[i]) >= 3) {
                        D_801F5BC8[i]->state = 2;
                        func_80164F34(D_801F5BC8[i], focus->pos, 0, 0x28, 0x2D);
                    }
                    func_8011BC6C(focus->pos, 0, 0x28, 5, 0, 0);
                    func_8011BC6C(focus->pos, 0, 0x28, 0x48, 0, 0);
                    func_8013CAE0(D_801C34F4, 0xF, focus->pos);
                    D_801F5BC8[i]->state = 1;
                    return;
                }
                goto hit;
            }
        }
    } else if ((u32)(OBJ_TYPE(obj) - 0x2B2) < 5) {
    hit:
        if (OBJ_LEVEL(obj) >= 3) {
            obj->state = 2;
            func_80164F34(obj, focus->pos, 0, 0x28, 0x2D);
            obj->state = 1;
        }
    }
}
#endif

s32 func_801F5B94(void) {
    return D_801F5BFC;
}

}
