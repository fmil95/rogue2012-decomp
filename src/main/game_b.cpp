#include "main.h"

extern "C" {

void func_8012EEA0(Player *p) {
    if (func_8016BDA8(p->unk7D0)) {
        p->unk8A8 = 5;
        p->unk8A0 = 0;
        p->unk8A4 = 0;
        p->unk8AC = 0;
        p->unk8AD = 0;
    }
}

INCLUDE_ASM("asm/main/nonmatchings/game_b", func_8012EEE8);

INCLUDE_ASM("asm/main/nonmatchings/game_b", func_8012EFE4);

INCLUDE_ASM("asm/main/nonmatchings/game_b", func_8012F0EC);

INCLUDE_ASM("asm/main/nonmatchings/game_b", func_8012F320);

INCLUDE_ASM("asm/main/nonmatchings/game_b", func_8012FF6C);

void func_80130198(Player *p, s32 *a, s32 *b, u8 *c, u8 *d) {
    *b = 0;
    *a = *a + p->unk7D4;
    if (*a < 20) {
        s32 r = 0;

        if (!*c) {
            r = *d == 0;
        }
        if (r) {
            *c = 1;
        }
    } else if (!*d) {
        *c = 0;
        *d = 0;
    }
}

void func_80130218(Player *p, s32 *a, s32 *b, u8 *c, u8 *d) {
    *a = 0;
    *b = *b + p->unk7D4;
    if (*b > 20) {
        s32 r = 0;

        if (*c) {
            r = 1;
        } else if (*d) {
            r = 1;
        }
        if (r) {
            *c = 0;
            *d = 0;
        }
    } else if (*c) {
        *c = 0;
        *d = 1;
    }
}

INCLUDE_ASM("asm/main/nonmatchings/game_b", func_801302A4);

INCLUDE_ASM("asm/main/nonmatchings/game_b", func_80130430);

INCLUDE_ASM("asm/main/nonmatchings/game_b", func_80130984);

INCLUDE_ASM("asm/main/nonmatchings/game_b", func_80130A58);

INCLUDE_ASM("asm/main/nonmatchings/game_b", func_80130B54);

void func_80130C14(Player *p) {
    s32 id = 30;
    Vec3 *pos;

    D_801C31CC.id = id;
    D_801C31CC.idx = id;
    pos = &p->unk1E4;
    D_801C3100.vx = pos->vx;
    D_801C3100.vy = pos->vy;
    D_801C3100.vz = pos->vz;
    D_801C31CC.pos = &D_801C3100;
    func_8013BDCC(D_801C34F4, 0, 0);
}

void func_80130C7C(char *name) {
    sprintf(D_801CBA80, D_801C3360, name);
    sprintf(D_801CBAF0, D_801C3368, name);
}

} /* extern "C" */
