#include "main.h"

extern "C" {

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

INCLUDE_ASM("asm/main/nonmatchings/screen", func_80136BC8);

INCLUDE_ASM("asm/main/nonmatchings/screen", func_80136C10);

INCLUDE_ASM("asm/main/nonmatchings/screen", func_80136C58);

INCLUDE_ASM("asm/main/nonmatchings/screen", func_80136CFC);

INCLUDE_ASM("asm/main/nonmatchings/screen", func_80136EA4);

INCLUDE_ASM("asm/main/nonmatchings/screen", func_801382EC);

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

INCLUDE_ASM("asm/main/nonmatchings/screen", func_80138788);

INCLUDE_ASM("asm/main/nonmatchings/screen", func_801387F0);

INCLUDE_ASM("asm/main/nonmatchings/screen", func_80138DB8);

INCLUDE_ASM("asm/main/nonmatchings/screen", func_80138F34);

INCLUDE_ASM("asm/main/nonmatchings/screen", func_80138F8C);

INCLUDE_ASM("asm/main/nonmatchings/screen", func_801395EC);

INCLUDE_ASM("asm/main/nonmatchings/screen", func_8013978C);

INCLUDE_ASM("asm/main/nonmatchings/screen", func_801397B0);

INCLUDE_ASM("asm/main/nonmatchings/screen", func_80139994);

INCLUDE_ASM("asm/main/nonmatchings/screen", func_80139D54);

INCLUDE_ASM("asm/main/nonmatchings/screen", func_80139DB8);

INCLUDE_ASM("asm/main/nonmatchings/screen", func_80139F20);

INCLUDE_ASM("asm/main/nonmatchings/screen", func_80139FC4);

INCLUDE_ASM("asm/main/nonmatchings/screen", func_8013A06C);

INCLUDE_ASM("asm/main/nonmatchings/screen", func_8013A07C);

INCLUDE_ASM("asm/main/nonmatchings/screen", func_8013A440);

INCLUDE_ASM("asm/main/nonmatchings/screen", func_8013A654);

INCLUDE_ASM("asm/main/nonmatchings/screen", func_8013A898);

s32 func_8013A9CC(void) {
    return D_801B379C[D_801B3964];
}

INCLUDE_ASM("asm/main/nonmatchings/screen", func_8013A9F0);

INCLUDE_ASM("asm/main/nonmatchings/screen", func_8013AA08);

INCLUDE_ASM("asm/main/nonmatchings/screen", func_8013ACCC);

INCLUDE_ASM("asm/main/nonmatchings/screen", func_8013AECC);

INCLUDE_ASM("asm/main/nonmatchings/screen", func_8013AF34);

INCLUDE_ASM("asm/main/nonmatchings/screen", func_8013AF7C);

INCLUDE_ASM("asm/main/nonmatchings/screen", func_8013AFF8);

INCLUDE_ASM("asm/main/nonmatchings/screen", func_8013B1FC);

INCLUDE_ASM("asm/main/nonmatchings/screen", func_8013B28C);

INCLUDE_ASM("asm/main/nonmatchings/screen", func_8013B478);

INCLUDE_ASM("asm/main/nonmatchings/screen", func_8013B584);

INCLUDE_ASM("asm/main/nonmatchings/screen", func_8013B594);

INCLUDE_ASM("asm/main/nonmatchings/screen", func_8013B5A4);

INCLUDE_ASM("asm/main/nonmatchings/screen", func_8013B690);

} /* extern "C" */
