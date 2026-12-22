#include "main.h"

extern "C" {

/* this file's own variables: defined here, so reached through $gp */
s32 D_801C3314;
s32 D_801C3318;
s32 D_801C331C;
s32 D_801C3320;
s32 D_801C3324;
s32 D_801C3328;
s32 D_801C332C;
s32 D_801C3330;
s32 D_801C3334;
s32 D_801C3338;

INCLUDE_ASM("asm/main/nonmatchings/link_packet", func_8012D45C);

void func_8012D78C(void) {
    func_8012D1AC(D_8018459C, D_801C331C << 5);
}

void func_8012D7B8(s32 a, s32 b, s32 c, s32 d) {
    s32 i;

    D_801C331C = a;
    D_801C3320 = b;
    D_801C3314 = c;
    D_801C3318 = d;
    D_801C3328 = -1;
    D_801C3324 = -1;
    D_801C332C = 0;
    D_801C3330 = 0;
    D_801C3334 = -1;
    D_801C3338 = -1;
    for (i = 0; i < 4; i++) {
        D_8018461C[i] = 0;
    }
}

INCLUDE_ASM("asm/main/nonmatchings/link_packet", func_8012D80C);

void func_8012DA78(s32 i) {
    if (D_801C3328 < 0) {
        D_8018461C[i] = 1;
        if (D_801C32E8) {
            D_801C3328 = i;
        } else {
            D_801C3324 = i;
        }
    }
}

void func_8012DAC4(s32 id, s32 on) {
    if (on) {
        if (!D_801C32E8 || D_801C3328 < 0) {
            D_801C3328 = id;
        }
    } else if (D_801C3328 == id) {
        D_801C3328 = -1;
    } else if (!D_801C32E8) {
        s32 other = D_801C3324;

        if (other >= 0) {
            D_801C3328 = other;
        }
    }
}

s32 func_8012DB48(s32 v) {
    return v == D_801C3328;
}

void func_8012DB5C(void) {
    s32 i = D_801C3328;

    D_801C3324 = D_801C3328 = -1;
    D_8018461C[i] = 0;
}

void func_8012DB84(void) {
    D_801C332C = 1;
}

s32 func_8012DB94(void) {
    return D_801C332C;
}

void func_8012DBA0(void) {
    D_801C3330 = 1;
}

s32 func_8012DBB0(void) {
    return D_801C3330;
}

void func_8012DBBC(void) {
    s32 i;

    D_801C3324 = D_801C3328 = -1;
    D_801C332C = 0;
    D_801C3330 = 0;
    for (i = 3; i >= 0; i--) {
        D_8018461C[i] = 0;
    }
}

void func_8012DBF8(s32 v) {
    D_801C3334 = v;
}

void func_8012DC04(s32 v) {
    D_801C3338 = v;
}

} /* extern "C" */
