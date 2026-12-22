#include "main.h"

extern "C" {

/* this file's own variables: defined here, so reached through $gp */
s32 D_801C3474;
Game *D_801C34EC;
s32 D_801C34F4;
s32 D_801C3508;
s32 D_801C383C;
s32 D_801C3840;
s32 D_801C3844;
s32 D_801C3850;

static RECT D_801C3828;    /* screenDisplayImage: where the image goes */

/* upload a TIM image (and its CLUT, if it has one) to VRAM */
void timIntoVRAM(u_long *tim) {
    RECT rect;
    GsIMAGE img;

    GsGetTimInfo(tim + 1, &img);
    rect.x = img.px;
    rect.y = img.py;
    rect.w = img.pw;
    rect.h = img.ph;
    LoadImage(&rect, img.pixel);
    if ((img.pmode >> 3) & 1) {
        rect.x = img.cx;
        rect.y = img.cy;
        rect.w = img.cw;
        rect.h = img.ch;
        LoadImage(&rect, img.clut);
    }
}

u32 shellTextureInit(u32 *data) {
    u32 size;
    u32 result;
    s32 count;
    s32 i;

    if (data == 0) {
        return 0;
    }
    if (*data != 0x50535854) { /* "TXSP" */
        printf(D_800F3BF4, func_80136C10());
        exit(-1);
    }
    data++;
    if (*data != 0x43) {
        printf(D_800F3C18, func_80136C10());
        printf(D_800F3C40, *data, 0x43);
        exit(-1);
    }
    data++;
    result = *data++;
    count = *data++;
    data += count;
    size = *data;
    for (i = 0; i < count; i++) {
        data++;
        timIntoVRAM((u_long *)data);
        data += size >> 2;
        size = *data;
    }
    return result;
}

char *func_80136BC8(void) {
    sprintf(D_801CC6B0, D_801C3484, D_801C348C, D_801C3494);
    return D_801CC6B0;
}

char *func_80136C10(void) {
    sprintf(D_801CC6D0, D_801C3484, D_801C348C, D_801C3498);
    return D_801CC6D0;
}

/* start the hardware and the engine */
void func_80136C58(void) {
    void *a;

    SetVideoMode(MODE_NTSC);
    SetDispMask(0);
    ResetCallback();
    ResetGraph(0);
    SetGraphDebug(0);
    InitGeom();
    a = func_80132F8C();
    fileioInit((s32)a, (s32)func_80132F98());
    func_80178810();
    func_8013B5A4(2);
    func_801F57E4(D_801B2F1C);
    func_8013B5A4(1);
    func_8016B614();
    func_80132FA4();
    func_801F59F8();
}

INCLUDE_ASM("asm/main/nonmatchings/screen", func_80136CFC);

INCLUDE_ASM("asm/main/nonmatchings/screen", func_80136EA4);

void func_801382EC(s32 i) {
    u8 *k = D_801B399C;

    (D_801C34EC->players + i)->unk196 = k[7];
    (D_801C34EC->players + i)->unk198 = k[6];
    (D_801C34EC->players + i)->unk19A = k[4];
    (D_801C34EC->players + i)->unk199 = k[5];
}

void func_80138368(void) {
}

/* upload a TIM image, without its CLUT, to (x, y) of the left or right display buffer */
void screenDisplayImage(s32 right, u_long *tim, s32 x, s32 y) {
    DrawSync(0);
    GsGetTimInfo(tim + 1, &D_801CC6F0);
    D_801C3828.w = D_801CC6F0.pw;
    D_801C3828.h = D_801CC6F0.ph;
    D_801C3828.x = x;
    if (right) {
        D_801C3828.x += 320;
    }
    D_801C3828.y = y;
    LoadImage(&D_801C3828, D_801CC6F0.pixel);
    DrawSync(0);
}

INCLUDE_ASM("asm/main/nonmatchings/screen", func_8013841C);

INCLUDE_ASM("asm/main/nonmatchings/screen", func_80138494);

/* show a line of text for some frames */
void func_80138788(s32 frames, char *text) {
    while (frames > 0) {
        DrawSync(0);
        VSync(0);
        func_80167104(0);
        fontPrintCenteredXY(0, 160, 40, text);
        frames--;
    }
}

INCLUDE_ASM("asm/main/nonmatchings/screen", func_801387F0);

INCLUDE_ASM("asm/main/nonmatchings/screen", func_80138DB8);

void func_80138F34(void) {
    screenLostALife();
    if (D_801B3960[4] == 5) {
        func_801369BC(0x800201D0, D_800F3D30);
    } else {
        func_801369BC(0x800201D0, D_800F3D40);
    }
}

INCLUDE_ASM("asm/main/nonmatchings/screen", func_80138F8C);

INCLUDE_ASM("asm/main/nonmatchings/screen", func_801395EC);

void func_8013978C(s32 i, s32 v) {
    D_801C3848[i] += v;
}

INCLUDE_ASM("asm/main/nonmatchings/screen", func_801397B0);

INCLUDE_ASM("asm/main/nonmatchings/screen", func_80139994);

static inline void GameSet127AE(Game *g, s32 i, s32 v) {
    g->unk127AE[i] = v;
}

void func_80139D54(void) {
    s32 i;

    memset(D_801B3960, 0, 0x3C);
    for (i = 0; i < 4; i++) {
        GameSet127AE(D_801C34EC, i, 1);
    }
}

INCLUDE_ASM("asm/main/nonmatchings/screen", func_80139DB8);

/* blinking text */
void func_80139F20(char *text, s32 x, s32 y, s32 *tick) {
    *tick = *tick + 1;
    if (*tick > 30) {
        *tick = 1;
    }
    if (*tick > 15) {
        func_801670B4(1);
        fontPrintXY(1, x, y, text);
    } else if (*tick < 16) {
        fontPrintXY(1, x, y, text);
    }
}

/* an animated screen: 6 frames in two halves */
void func_80139FC4(s32 right) {
    if (--D_801C3840 < 0) {
        D_801C383C++;
        if (D_801C383C >= 6) {
            D_801C383C = 0;
        }
        D_801C3840 = 16;
    }
    screenDisplayImage(right, D_801B3A14[D_801C383C], 0, 0);
    screenDisplayImage(right, D_801B3A14[D_801C383C + 6], 0x11F, 0);
}

s32 func_8013A06C(void) {
    return D_801B3967;
}

INCLUDE_ASM("asm/main/nonmatchings/screen", func_8013A07C);

INCLUDE_ASM("asm/main/nonmatchings/screen", func_8013A440);

INCLUDE_ASM("asm/main/nonmatchings/screen", func_8013A654);

INCLUDE_ASM("asm/main/nonmatchings/screen", func_8013A898);

s32 func_8013A9CC(void) {
    return D_801B379C[D_801B3964];
}

u8 func_8013A9F0(s32 i) {
    return D_801B3960[i];
}

INCLUDE_ASM("asm/main/nonmatchings/screen", func_8013AA08);

INCLUDE_ASM("asm/main/nonmatchings/screen", func_8013ACCC);

/* seconds to hours, minutes and seconds */
void func_8013AECC(u32 frames, s32 *h, s32 *m, s32 *s) {
    u32 secs = frames / 60;
    u32 mins = secs / 60;
    u32 hours = mins / 60;

    *h = hours;
    *m = mins - hours * 60;
    *s = secs - mins * 60;
}

void func_8013AF34(s32 id) {
    s32 idx;

    D_801C31CC.id = id;
    idx = D_801C3844++;
    D_801C31CC.idx = idx;
    func_8013BDCC(D_801C34F4, 0, 0);
}

void func_8013AF7C(s32 a, s32 loud) {
    s32 id = 25;

    D_801C31CC.id = id;
    D_801C31CC.idx = rand();
    D_801C31CC.unk14 = a;
    D_801C31CC.unk10 = -1;
    if (loud) {
        D_801C31CC.unk18 = 100;
    } else {
        D_801C31CC.unk18 = 50;
    }
    func_8013BDCC(D_801C34F4, 0, 0);
}

INCLUDE_ASM("asm/main/nonmatchings/screen", func_8013AFF8);

s32 func_8013B1FC(s32 frames) {
    s32 r;

    D_801C3850 = 0;
    if (D_801C3508) {
        if (frames >= 35) {
            if (func_8016B6DC(0x800, 5)) {
                D_801C3850 = 0x800;
            }
            r = 0;
            if (func_8016B6DC(0x40, 5)) {
                r = 1;
            } else if (func_8016B6DC(0x800, 5)) {
                r = 1;
            }
            return r;
        }
    }
    return 0;
}

INCLUDE_ASM("asm/main/nonmatchings/screen", func_8013B28C);

INCLUDE_ASM("asm/main/nonmatchings/screen", func_8013B478);

u8 func_8013B584(void) {
    return D_801B399E;
}

u8 func_8013B594(void) {
    return D_801B399D;
}

INCLUDE_ASM("asm/main/nonmatchings/screen", func_8013B5A4);

s32 func_8013B690(Camera *p) {
    return D_801C3474;
}

} /* extern "C" */
