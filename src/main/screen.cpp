#include "main.h"

extern "C" {

/* this file's own variables: defined here, so reached through $gp */
s32 D_801C3474;
U47C *D_801C34E8;
Game *D_801C34EC;
s32 D_801C34F4;
Manager *D_801C34F8;
s32 D_801C34FC;
s32 D_801C3508;
s32 D_801C3830;
s32 D_801C3838;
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

void func_80138494(RenderFrame *base, RenderFrame **cur, s32 *l, s32 *r, s32 n, s32 *state) {
    char name[32];
    void *tim = func_80132F8C();
    s32 right, on;

    *cur = *cur == base ? base + 1 : base;
    (*cur)->unk8 = (s32)(*cur)->prims;
    ClearOTagR((u_long *)(*cur)->ot, 0x600);
    if (*state == 0) {
        func_80179064(0);
        renderFlipFrame();
        func_8016DA7C(*cur, 0);
    }
    DrawSync(0);
    func_8016BB9C();
    PutDrawEnv(&(*cur)->draw);
    PutDispEnv(&(*cur)->disp);
    right = *cur != base;
    if (*state == 2) {
        on = *l <= 0 && *r <= 0;
        if (on) {
            sprintf(name, D_800F3C94, (n + 1) * 16);
            func_80166D2C(tim, name);
            *state = 1;
        }
        screenDisplayImage(right, (u_long *)tim, 0, 0);
    } else if (*state == 1) {
        screenDisplayImage(right, (u_long *)tim, 0, 0);
    } else if (*state == 0) {
        screenDisplayImage(right, D_801B39B0[0], 32, 0);
        screenDisplayImage(right, D_801B39B0[n + 3], 202, 10);
        if (D_801B3967 == 2) {
            screenDisplayImage(right, D_801B39B0[20], 148, 211);
        }
    }
    if (*l > 0) {
        if (*state == 0) {
            screenDisplayImage(right, D_801B39B0[2], 85, 196);
        } else {
            screenDisplayImage(right, D_801B39B0[21], 34, 212);
        }
        (*l)--;
    }
    if (*r > 0) {
        if (*state == 0) {
            screenDisplayImage(right, D_801B39B0[1], 222, 195);
        } else {
            screenDisplayImage(right, D_801B39B0[22], 270, 212);
        }
        (*r)--;
    }
    func_80139FC4(right);
    DrawOTag((u_long *)(*cur)->ot + 0x5FF);
}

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

s32 func_80138DB8(void) {
    s32 done = 0;
    s32 blink = 0;

    if (D_801B3960[4] == D_801C3838 && D_801B3960[11] != 0) {
        screenLostALife();
        func_8013AFF8();
        func_80139D54();
        return 1;
    }
    if (D_801B3960[4] == 5 && D_801B3960[10] != 0 && *D_801B399C == 0) {
        screenLostALife();
        func_801369BC(0x800201D0, D_800F3D08);
        while (!done) {
            DrawSync(0);
            func_80139F20(D_800F3D1C, 110, 200, &blink);
            func_8016BB9C();
            u8 ok = func_8016B6DC(0x40, 0);

            if (ok) {
                func_8013AF7C(74, 1);
                done = 1;
            }
            if (D_801C34EC->unk7D8 == 3) {
                if (func_8016B6DC(0x40, 1)) {
                    func_8013AF7C(74, 1);
                    done = 1;
                }
            }
            func_8017DE0C();
        }
        while (func_8017D580(25) > 0) {
            func_8017DE0C();
        }
        return 1;
    }
    return 0;
}

void func_80138F34(void) {
    screenLostALife();
    if (D_801B3960[4] == 5) {
        func_801369BC(0x800201D0, D_800F3D30);
    } else {
        func_801369BC(0x800201D0, D_800F3D40);
    }
}

INCLUDE_ASM("asm/main/nonmatchings/screen", func_80138F8C);

static inline s32 viewMode(U3F4 *v) { return v->unk3A8; }

void func_801395EC(void) {
    char buf[56];
    s32 dx = 0;
    s32 i;

    func_80167104(0);
    fontPrintCenteredXY(0, 200, 30, D_800F3D80);
    for (i = 0; i < D_801B3960[6]; i++) {
        s32 x;
        s32 y = 75;

        if (i == 1) {
            y = 140;
        }
        if (D_801B3960[6] > 1) {
            if (viewMode((U3F4 *)&D_801C34EC->unk6220) == 1) {
                dx = 10;
                if (i == 0) {
                    dx = -10;
                }
            }
        }
        func_8013A898(dx + 47, y - 5, 220, 18);
        fontSetColor(1, 159, 35, 35);
        sprintf(buf, D_800F3D90, func_801F56DC(i), 20900);
        x = dx + 160;
        fontPrintCenteredXY(1, x, y, buf);
        if (func_801F56DC(i) >= 20900) {
            fontSetColor(1, 159, 35, 35);
            fontPrintCenteredXY(1, x, y + 20, D_800F3DB0);
            GamePlayer(D_801C34EC, i)->score += 10000;
        }
    }
}

void func_8013978C(s32 i, s32 v) {
    D_801C3848[i] += v;
}

void func_801397B0(void) {
    char buf[56];
    s32 dx = 0;
    s32 i;

    func_80167104(0);
    fontPrintCenteredXY(0, 200, 30, D_800F3DC4);
    for (i = 0; i < D_801B3960[6]; i++) {
        s32 x;
        s32 score;
        s32 y = 75;

        if (i == 1) {
            y = 140;
        }
        if (D_801B3960[6] > 1) {
            if (viewMode((U3F4 *)&D_801C34EC->unk6220) == 1) {
                dx = 10;
                if (i == 0) {
                    dx = -10;
                }
            }
        }
        score = D_801C34EC->unk12750 * 2500;
        func_8013A898(dx + 52, y - 5, 214, 37);
        fontSetColor(1, 159, 35, 35);
        sprintf(buf, D_800F3DD0, D_801C3848[i], score);
        x = dx + 160;
        fontPrintCenteredXY(1, x, y, buf);
        if (D_801C34EC->unk12754 == 0) {
            fontSetColor(1, 159, 35, 35);
            fontPrintCenteredXY(1, x, y + 20, D_800F3DB0);
            GamePlayer(D_801C34EC, i)->score += 10000;
        }
    }
}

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

s32 func_80139DB8(s32 frames, char *s, s32 x, s32 y, s32 *blink) {
    s32 r = 0;
    s32 done = 0;

    for (; !done; frames--) {
        if (frames <= 0) {
            break;
        }
        if (*blink > 0) {
            if (s != 0) {
                func_80139F20(s, x, y, blink);
            }
        } else if (s != 0) {
            fontPrintXY(1, x, y, s);
        }
        func_8016BB9C();
        if ((u8)func_8016B6DC(0x40, 0)) {
            done = 1;
        }
        if ((u8)func_8016B6DC(0x800, 0)) {
            done = 1;
        }
        if ((u8)func_8016B6DC(0x10, 0)) {
            r = D_801B394C[--D_801C34FC];
            done = 1;
        }
        if ((u8)func_8016B6DC(0x80, 0)) {
            done = 1;
            r = 1;
        }
        VSync(0);
    }
    return r;
}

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

void func_8013A898(s32 x, s32 y, s32 w, s32 h) {
    POLY_F4 p;
    LINE_F2 l;
    s32 x2 = x + w;
    s32 y2 = y + h;

    setPolyF4(&p);
    setLineF2(&l);
    setRGB0(&l, 120, 50, 20);
    setXY4(&p, x, y, x2, y, x, y2, x2, y2);
    setRGB0(&p, 10, 10, 10);
    DrawPrim(&p);
    setXY2(&l, x, y, x2, y);
    DrawPrim(&l);
    setXY2(&l, x2, y, x2, y2);
    DrawPrim(&l);
    setXY2(&l, x2, y2, x, y2);
    DrawPrim(&l);
    setXY2(&l, x, y2, x, y);
    DrawPrim(&l);
}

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

s32 func_8013B1FC(s32 frames, u32 end, s32 c) {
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

s32 func_8013B28C(char *name, u32 end, s32 hires, s32 (*func)(s32, u32, s32)) {
    u8 id = 1;
    s32 w = 320;
    s32 h;

    func_8016BE08(1);
    VSync(0);
    h = 240;
    DrawSync(0);
    if (hires) {
        w = 480;
        SetDefDispEnv(&D_801CC7D0[0], 0, 0, 320, h);
        SetDefDispEnv(&D_801CC7D0[1], 480, 0, 320, h);
        D_801CC7D0[0].isrgb24 = 1;
        D_801CC7D0[1].isrgb24 = 1;
        PutDispEnv(&D_801CC7D0[1]);
        SetDefDrawEnv(&D_801CC710[0], 0, 0, 480, 256);
        SetDefDrawEnv(&D_801CC710[1], 480, 0, 480, 256);
        D_801CC710[0].isbg = 1;
        D_801CC710[1].isbg = 1;
        PutDrawEnv(&D_801CC710[1]);
    } else {
        SetDefDispEnv(&D_801CC7D0[0], 0, 0, 320, h);
        SetDefDispEnv(&D_801CC7D0[1], 320, 0, 320, h);
    }
    moviePlay(name, func, 0, hires, end, 0, 0, w, 0, 320, h, D_801CC7D0, &id);
    DrawSync(0);
    VSync(0);
    VSync(0);
    VSync(0);
    func_8016BE08(0);
    return D_801C3850;
}

/* the loading bar, a percent full */
void func_8013B478(s32 a, s32 y) {
    u_long *buf = (u_long *)((u8 *)func_80132F8C() + 25000);

    if (y != 0) {
        D_801C3830 = y;
        func_80166D2C(buf, D_800F3FFC);
    }
    screenDisplayImage(1, buf, 120, D_801C3830);
    setPolyF4(&D_801CC800);
    setXY4(&D_801CC800, 128, D_801C3830 + 34, a * 74 / 100 + 128, D_801C3830 + 34, 128, D_801C3830 + 41, a * 74 / 100 + 128, D_801C3830 + 41);
    setRGB0(&D_801CC800, 120, 50, 20);
    DrawPrim(&D_801CC800);
    DrawSync(0);
}

u8 func_8013B584(void) {
    return D_801B399E;
}

u8 func_8013B594(void) {
    return D_801B399D;
}

void func_8013B5A4(s32 v) {
    char name[40];

    if (v == 1) {
        sprintf(name, D_801C349C, D_801C34CC, D_801C34D4, D_801C34DC);
    } else if (v == 2) {
        sprintf(name, D_801C349C, D_801C34CC, D_801C34E0, D_801C34DC);
    } else if (D_801B38B4[D_801B3964] != 0) {
        sprintf(name, D_801C349C, D_801C34CC, D_801B379C[D_801B3964], D_801C34DC);
    } else {
        return;
    }
    func_80166D2C(D_800F4580, name);
}

s32 func_8013B690(Camera *p) {
    return D_801C3474;
}

} /* extern "C" */
