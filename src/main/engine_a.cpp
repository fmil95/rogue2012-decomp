#include "main.h"

extern "C" {

/* this file's own variables: defined here, so reached through $gp */
s32 D_801C3614;
Car *D_801C3618;
DbScanRec *D_801C361C;
DbScanRec *D_801C3620;
s32 D_801C3624;
s32 D_801C3634;
s32 D_801C3638;
s16 D_801C363C;
s16 D_801C363E;
s32 D_801C3640;
s32 D_801C3644;
s32 D_801C386C;
s32 D_801C3870;
s32 D_801C3874;
s32 D_801C387C;

void clutAnimInit(void) {
    s32 i;

    for (i = 0; i < 7; i++) {
        D_801ECB48[i].active = 0;
    }
    D_801C3614 = -1;
}

void clutAnimStartSweep(s32 id, s32 sub, s32 rate) {
    ClutDef *def;
    ClutAnim *a;

    def = clutAnimFindDef(id, sub);
    if (def != 0) {
        a = clutAnimFreeSlot();
        if (a != 0) {
            a->active = 1;
            a->tick = 0;
            a->pos = -1;
            a->rate = rate;
            a->def = def;
            a->toggle = 0;
            gpuStoreImageLine(a->cur, def->x, def->y, def->count);
            gpuStoreImageLine(a->orig, def->x, def->y, def->count);
            a->last = 8;
        }
    }
}

INCLUDE_ASM("asm/main/nonmatchings/engine_a", func_80163A60);

void func_80163B54(void) {
    s32 i;
    ClutAnim *a;

    for (i = 0, a = D_801ECB48; i < 7; i++, a++) {
        if (a->active) {
            if ((u32)a->def->type < 9) {
                clutAnimStepCycle(a);
                clutAnimStepCycle(a);
            }
        }
    }
}

/* palette animation types 0/3: rotate the palette by one colour, ping-ponging the two buffers */
void clutAnimStepCycle(ClutAnim *a) {
    s32 i;

    a->tick++;
    if (a->tick > a->rate) {
        if (a->toggle != 0) {
            for (i = 0; i < a->last; i++) {
                a->orig[i + 1] = a->cur[i];
            }
            a->orig[0] = a->cur[a->last];
            gpuLoadImageLine(a->orig, a->def->x, a->def->y, a->def->count);
        } else {
            for (i = 0; i < a->last; i++) {
                a->cur[i + 1] = a->orig[i];
            }
            a->cur[0] = a->orig[a->last];
            gpuLoadImageLine(a->cur, a->def->x, a->def->y, a->def->count);
        }
        a->toggle = (a->toggle == 0);
        a->tick = 0;
    }
}

ClutDef *clutAnimNewDef(s32 id, s32 sub) {
    s32 i;

    for (i = 0; i <= D_801C3614; i++) {
        if (D_801ECA18[i].id == id && D_801ECA18[i].sub == sub) {
            return 0;
        }
    }
    D_801C3614++;
    if (D_801C3614 < 15) {
        return &D_801ECA18[D_801C3614];
    }
    return 0;
}

ClutDef *clutAnimFindDef(s32 id, s32 sub) {
    s32 i;

    for (i = 0; i <= D_801C3614; i++) {
        if (D_801ECA18[i].id == id && D_801ECA18[i].sub == sub) {
            return &D_801ECA18[i];
        }
    }
    return 0;
}

/* the first free palette animation slot */
ClutAnim *clutAnimFreeSlot(void) {
    s32 i;

    for (i = 0; i < 7; i++) {
        if (D_801ECB48[i].active == 0) {
            return &D_801ECB48[i];
        }
    }
    return 0;
}

/* wrap three angles into [-2048, 2048) */
void mathBoundVector(VECTOR *v) {
    while (v->vx >= 2048) {
        v->vx -= 4096;
    }
    while (v->vx < -2048) {
        v->vx += 4096;
    }
    while (v->vy >= 2048) {
        v->vy -= 4096;
    }
    while (v->vy < -2048) {
        v->vy += 4096;
    }
    while (v->vz >= 2048) {
        v->vz -= 4096;
    }
    while (v->vz < -2048) {
        v->vz += 4096;
    }
}

/* wrap three halfword angles into [-2048, 2048) */
void mathBoundSVector(SVECTOR *v) {
    while (v->vx >= 2048) {
        v->vx -= 4096;
    }
    while (v->vx < -2048) {
        v->vx += 4096;
    }
    while (v->vy >= 2048) {
        v->vy -= 4096;
    }
    while (v->vy < -2048) {
        v->vy += 4096;
    }
    while (v->vz >= 2048) {
        v->vz -= 4096;
    }
    while (v->vz < -2048) {
        v->vz += 4096;
    }
}

/* wrap an angle into [-2048, 2048) */
void mathBoundAngle(s32 *a) {
    while (*a >= 2048) {
        *a -= 4096;
    }
    while (*a < -2048) {
        *a += 4096;
    }
}

/* mathBoundAngle for a halfword angle */
void mathBoundSAngle(s16 *a) {
    while (*a >= 2048) {
        *a -= 4096;
    }
    while (*a < -2048) {
        *a += 4096;
    }
}

/* the first coordinate system in the list */
Car *func_8016415C(void) {
    return D_801C3618;
}

/* TM2 csListAdd: put it in front of the list */
void func_80164168(Car *cs) {
    Car *head = D_801C3618;

    D_801C3618 = cs;
    cs->next = head;
}

void csReset(Car *cs) {
    cs->obj = 0;
    cs->light = func_8016F210(0);
    *(u32 *)&cs->unk8 = 0x808080;
    cs->unkC = 1;
    cs->unkD = 1;
    cs->next = 0;
    cs->rot.vx = 0;
    cs->rot.vy = 0;
    cs->rot.vz = 0;
    cs->pos.vx = 0;
    cs->pos.vy = 0;
    cs->pos.vz = 0;
    memcpy(&cs->mat, D_801BC150, sizeof(MATRIX));
}

Car *csAlloc(void) {
    Car *cs;

    if (D_801C3870 < 128) {
        cs = (Car *)&D_801ECD60[D_801C3870];
        csReset(cs);
        D_801C3870++;
        return cs;
    }
    printf(D_800F50A0, D_801C3870);
    return 0;
}

/* TM2 csSetModel */
void func_80164274(Car *cs, Obj *model) {
    cs->obj = model;
}

void func_80164280(s32 v) {
    D_801C386C = v;
}

void func_8016428C(void) {
    D_801C3870 = 0;
    D_801C3618 = 0;
}

void csSetDrawEnable(Car *cs, s32 on) {
    cs->unkC = on;
}

static inline void putRec(DbScanRec *r, s32 a, s32 b, Vec3 *v, s32 c, s32 d) {
    r->a = a;
    r->b = b;
    r->v.vx = v->vx;
    r->v.vy = v->vy;
    r->v.vz = v->vz;
    r->c = c;
    r->d = d;
}

static inline void getRec(DbScanRec *out, DbScanRec *r) {
    out->a = r->a;
    out->b = r->b;
    out->v.vx = r->v.vx;
    out->v.vy = r->v.vy;
    out->v.vz = r->v.vz;
    out->c = r->c;
    out->d = r->d;
}

void dbscanPush(s32 a, s32 b, Vec3 *v, s32 c, s32 d) {
    s32 n = D_801C3874;

    if (n < 35) {
        putRec((DbScanRec *)(n * sizeof(DbScanRec) + (u32)D_801C3620), a, b, v, c, d);
    } else {
        putRec((DbScanRec *)(n * sizeof(DbScanRec) + (u32)D_801C361C), a, b, v, c, d);
    }
    if (D_801C3874 < 0x4B78) {
        D_801C3874++;
    } else {
        printf(D_800F50D4);
    }
}

s32 dbscanPop(DbScanRec *out) {
    s32 n = D_801C3874 - 1;

    D_801C3874 = n;
    if (n >= 0) {
        if (n < 35) {
            getRec(out, (DbScanRec *)(n * sizeof(DbScanRec) + (u32)D_801C3620));
        } else {
            getRec(out, (DbScanRec *)(n * sizeof(DbScanRec) + (u32)D_801C361C));
        }
    }
    return D_801C3874;
}

INCLUDE_ASM("asm/main/nonmatchings/engine_a", func_801643F8);

INCLUDE_ASM("asm/main/nonmatchings/engine_a", MulRotMatrix0);

void func_80164D98(void) {
    s32 i;
    Car *cs;

    for (i = 0; i < 8; i++) {
        cs = csAlloc();
        D_801F2360[i].cs = cs;
        func_80164168(cs);
        csSetDrawEnable(D_801F2360[i].cs, 0);
        D_801F2360[i].active = 0;
    }
    for (i = 0; i < 4; i++) {
        D_801F25E0[i].active = 0;
    }
    csReset(&D_801F2480);
    csReset(&D_801F2530);
}

void debrisClear(void) {
    s32 i;

    for (i = 0; i < 8; i++) {
        D_801F2360[i].active = 0;
        csSetDrawEnable(D_801F2360[i].cs, 0);
    }
    for (i = 0; i < 4; i++) {
        D_801F25E0[i].active = 0;
    }
}

void func_80164EA0(void) {
    func_801652F4();
}

void debrisDraw(s32 a, s32 b) {
    s32 i;

    for (i = 0; i < 4; i++) {
        if (D_801F25E0[i].active != 0) {
            func_80165438(a, &D_801F25E0[i], b);
        }
    }
}

INCLUDE_ASM("asm/main/nonmatchings/engine_a", func_80164F34);

INCLUDE_ASM("asm/main/nonmatchings/engine_a", func_80164FEC);

/* the first free slot of D_801F25E0 */
Slot218 *func_801652BC(void) {
    s32 i;

    for (i = 0; i < 4; i++) {
        if (D_801F25E0[i].active == 0) {
            return &D_801F25E0[i];
        }
    }
    return 0;
}

INCLUDE_ASM("asm/main/nonmatchings/engine_a", func_801652F4);

INCLUDE_ASM("asm/main/nonmatchings/engine_a", func_80165438);

void func_801661D4(s32 *p) {
    if (*p >= 0x400) {
        if (*p < 0x1000) {
            *p = (*p >> 3) + 0x380;
        } else {
            *p = (*p >> 8) + 0x570;
        }
    }
}

INCLUDE_ASM("asm/main/nonmatchings/engine_a", func_80166234);

/* number the primitives of a sprite 0 to 7, in turn */
void func_80166340(SpriteSource *source) {
    PrimHead *prim;
    s32 i;

    if (D_801C3624 < 0) {
        D_801C3624 = 0;
    }
    prim = (PrimHead *)source->prims;
    for (i = 0; i < source->count; i++) {
        prim->order = D_801C3624;
        D_801C3624++;
        if (D_801C3624 >= 8) {
            D_801C3624 = 0;
        }
        prim = (PrimHead *)((u32 *)prim + prim->len);
    }
}

INCLUDE_ASM("asm/main/nonmatchings/engine_a", SetLightMatrix);

INCLUDE_ASM("asm/main/nonmatchings/engine_a", SetColorMatrix);

INCLUDE_ASM("asm/main/nonmatchings/engine_a", SetTransMatrix);

INCLUDE_ASM("asm/main/nonmatchings/engine_a", ReadSZfifo3);

INCLUDE_ASM("asm/main/nonmatchings/engine_a", ReadSZfifo4);

INCLUDE_ASM("asm/main/nonmatchings/engine_a", SetBackColor);

INCLUDE_ASM("asm/main/nonmatchings/engine_a", LocalLight);

INCLUDE_ASM("asm/main/nonmatchings/engine_a", DpqColor);

INCLUDE_ASM("asm/main/nonmatchings/engine_a", NormalColor);

INCLUDE_ASM("asm/main/nonmatchings/engine_a", NormalColor3);

INCLUDE_ASM("asm/main/nonmatchings/engine_a", NormalColorDpq);

INCLUDE_ASM("asm/main/nonmatchings/engine_a", NormalColorDpq3);

INCLUDE_ASM("asm/main/nonmatchings/engine_a", NormalColorCol);

INCLUDE_ASM("asm/main/nonmatchings/engine_a", NormalColorCol3);

INCLUDE_ASM("asm/main/nonmatchings/engine_a", ColorDpq);

INCLUDE_ASM("asm/main/nonmatchings/engine_a", ColorCol);

INCLUDE_ASM("asm/main/nonmatchings/engine_a", AverageSZ3);

INCLUDE_ASM("asm/main/nonmatchings/engine_a", AverageSZ4);

INCLUDE_ASM("asm/main/nonmatchings/engine_a", RotTransPers);

INCLUDE_ASM("asm/main/nonmatchings/engine_a", RotTransPers3);

INCLUDE_ASM("asm/main/nonmatchings/engine_a", RotTransPers4);

void func_8016679C(void) {
    func_800EFA28();
}

INCLUDE_ASM("asm/main/nonmatchings/engine_a", func_801667BC);

s32 func_801668B0(s32 fd) {
    fd &= 3;
    return *D_801F2E40[fd]++;
}

s32 func_801668E0(s32 unused, s32 i) {
    i &= 3;
    return --D_801F2E40[i];
}

s32 func_80166908(u8 *buf, char *name) {
    s32 i;

    for (i = 0; i < 4; i++) {
        if (!D_801BC170[i]) {
            D_801BC170[i] = 1;
            D_801F2E50[i] = func_80166D2C((u32)buf, name);
            D_801F2E40[i] = buf;
            buf[D_801F2E50[i]] = 0xFF;
            return i;
        }
    }
    return -1;
}

void func_801669B4(s32 i) {
    D_801BC170[i] = 0;
}

s32 fileioOpenFile(char *name, s32 *size) {
    char path[40];
    u8 param[8];
    u8 result[8];
    u8 failed = 1;
    u8 done = 0;
    u8 mode;
    s32 tries = 0;

    sprintf(path, D_801C3628, name);
    fileioWaitCdSync();
    param[0] = CdlModeSpeed;
    CdControl(CdlGetparam, param, result);
    mode = result[1];
    param[0] = CdlModeSpeed;
    while (!CdControl(CdlSetmode, param, 0)) {
    }
    if (!(mode & CdlModeSpeed)) {
        VSync(3);
    }
    while (!done) {
        if (CdSearchFile(&D_801F2E60, path)) {
            done = 1;
            failed = 0;
        } else if (tries >= 300) {
            done = 1;
        } else {
            tries++;
            VSync(0);
        }
    }
    if (failed) {
        *size = 0;
        return 0;
    }
    *size = D_801F2E60.size;
    do {
        fileioWaitCdSync();
    } while (!CdControl(CdlSetloc, (u_char *)&D_801F2E60, 0));
    return 1;
}

s32 func_80166B20(char *name, s32 *size) {
    return fileioOpenFile(name, size);
}

/* seek (blocking) to byte offset off inside the open file; whence must be 0 */
s32 fileioSeek(s32 fd, s32 off, s32 whence) {
    CdlLOC loc;

    if (whence) {
        return -1;
    }
    CdIntToPos(CdPosToInt(&D_801F2E60.pos) + off / 2048, &loc);
    do {
        fileioWaitCdSync();
    } while (!CdControlB(CdlSeekL, (u_char *)&loc, 0));
    return 1;
}

/* look a file up and seek to it */
s32 fileioSeekToFile(char *name) {
    CdSearchFile(&D_801F2E60, name);
    do {
        fileioWaitCdSync();
    } while (!CdControl(CdlSeekL, (u_char *)&D_801F2E60, 0));
    return 0;
}

s32 fileioReadFile(s32 fd, void *buf, s32 size) {
    u8 result[8];
    s32 ret = 0;
    s32 sectors = (size + 2047) / 2048;
    s32 done = 0;

    for (;;) {
        if (done) {
            goto out;
        }
        func_8015828C(sectors, buf, 0x81);
        CdReadSync(0, result);
        if (result[0] == 0x22) {
            ret = size;
            done = 1;
        } else {
            do {
                fileioWaitCdSync();
            } while (!CdControl(CdlSetloc, (u_char *)&D_801F2E60, 0));
            ret = 0;
        }
    }
out:
    return ret;
}

/* start reading size bytes into buf */
s32 fileioReadFileAsync(s32 fd, void *buf, s32 size) {
    return func_8015828C((size + 2047) / 2048, buf, CdlModeSpeed | CdlModeDA);
}

/* 1 when the asynchronous read is done */
s32 fileioAsyncReadCompleted(void) {
    u_char result[8];

    return CdReadSync(1, result) == 0;
}

s32 func_80166D24(...) {
    return 0;
}

INCLUDE_ASM("asm/main/nonmatchings/engine_a", func_80166D2C);

s32 func_80166DC0(void) {
    return 0;
}

void fileioInit(s32 a, s32 b) {
    D_801C3634 = a;
    D_801C3638 = b;
    func_80166E90();
    CdSetDebug(0);
}

s32 func_80166DF8(void) {
    return 1;
}

/* format a file name into buf */
char *fileioFormatName(char *buf, char *name) {
    sprintf(buf, D_801C3630, name);
    return buf;
}

void func_80166E34(void) {
    func_80166E54();
}

s32 func_80166E54(void) {
    return 0x44;
}

/* wait for the CD command to complete */
void fileioWaitCdSync(void) {
    u_char result[8];

    while (CdSync(1, result) != CdlComplete) {
    }
}

INCLUDE_ASM("asm/main/nonmatchings/engine_a", func_80166E90);

INCLUDE_ASM("asm/main/nonmatchings/engine_a", func_80166F14);

INCLUDE_ASM("asm/main/nonmatchings/engine_a", func_80166F3C);

INCLUDE_ASM("asm/main/nonmatchings/engine_a", func_80166F64);

INCLUDE_ASM("asm/main/nonmatchings/engine_a", fontStringWidth);

s32 fontPrintCenteredXY(s32 font, s32 x, s32 y, char *text) {
    s32 w = fontStringWidth(font, text);

    D_801C363C = x - (w >> 1);
    D_801C363E = y;
    return fontPrint(font, text);
}

void fontSetColor(s32 i, s32 r, s32 g, s32 b) {
    FontSprite *base = D_801BC188;
    FontSprite *s = &base[i];
    s->r = r;
    s->g = g;
    s->b = b;
}

void func_801670B4(s32 font) {
    FontSprite *f = &D_801BC188[font];

    switch (font) {
    case 0:
        f->r = 50;
        f->g = 90;
        f->b = 60;
        break;
    case 1:
        f->r = 50;
        f->g = 90;
        f->b = 60;
        break;
    }
}

void func_80167104(s32 font) {
    FontSprite *f = &D_801BC188[font];

    switch (font) {
    case 0:
        f->r = 62;
        f->g = 230;
        f->b = 46;
        break;
    case 1:
        f->r = 62;
        f->g = 230;
        f->b = 46;
        break;
    }
}

void func_80167154(s32 font) {
    SPRT *s = &D_801BC180[font].sprite;

    switch (font) {
    case 0:
        D_801BC180[0].r = 47;
        D_801BC180[0].g = 82;
        D_801BC180[0].b = 37;
        s->r0 = 47;
        s->g0 = 82;
        s->b0 = 37;
        break;
    case 1:
        D_801BC180[1].r = 62;
        D_801BC180[1].g = 230;
        D_801BC180[1].b = 46;
        s->r0 = 62;
        s->g0 = 230;
        s->b0 = 46;
        break;
    case 2:
        D_801BC180[2].r = 120;
        D_801BC180[2].g = 130;
        D_801BC180[2].b = 160;
        s->r0 = 120;
        s->g0 = 130;
        s->b0 = 160;
        break;
    }
}

void func_80167208(s32 font, u8 v) {
    D_801BC180[font].unk2 = v;
}

void fontPrintXY(s32 font, s32 x, s32 y, char *text) {
    D_801C363C = x;
    D_801C363E = y;
    fontPrint(font, text);
}

INCLUDE_ASM("asm/main/nonmatchings/engine_a", fontPrint);

void func_8016740C(s32 font, s16 x, s16 y, u8 c) {
    D_801C363C = x;
    D_801C363E = y;
    func_80167434(font, c);
}

INCLUDE_ASM("asm/main/nonmatchings/engine_a", func_80167434);

s32 func_801675F4(s32 font, s32 x, s32 y, char *text, s32 e) {
    D_801C363C = x;
    D_801C363E = y;
    return func_80167698(font, text, e);
}

s32 func_80167620(s32 font, s32 x, s32 y, char *text, s32 e) {
    s32 w = fontStringWidth(font, text);

    D_801C363C = x - (w >> 1);
    D_801C363E = y;
    return func_80167698(font, text, e);
}

INCLUDE_ASM("asm/main/nonmatchings/engine_a", func_80167698);

INCLUDE_ASM("asm/main/nonmatchings/engine_a", func_80167844);

/* place the sprite of a character at the cursor */
void func_801679F0(SPRT *s, s32 font, u8 c) {
    FontState *f = &D_801BC180[font];
    s32 n, row, col;
    s16 x;

    if (c >= 'a' && c <= 'z') {
        c -= 0x20;
    }
    n = c - 0x21;
    row = n >> 5;
    col = n - row * 32;
    s->u0 = f->cellW * col;
    s->v0 = f->v0 + f->h * row;
    x = D_801C363C;
    s->x0 = x;
    s->y0 = D_801C363E;
    D_801C363C = x + (f->w + f->unk2);
}

/* upload a 16-colour CLUT to (x, y) */
u16 Load4BitClut(u_long *clut, s32 x, s32 y) {
    RECT r;

    r.x = x;
    r.y = y;
    r.w = 16;
    r.h = 1;
    LoadImage(&r, clut);
    DrawSync(0);
    return func_8015B5E8(x, y);
}

/* upload one VRAM line of w pixels */
void gpuLoadImageLine(void *p, s32 x, s32 y, s32 w) {
    RECT r;

    r.x = x;
    r.y = y;
    r.w = w;
    r.h = 1;
    LoadImage(&r, p);
    DrawSync(0);
}

/* read one VRAM line of w pixels back */
void gpuStoreImageLine(void *p, s32 x, s32 y, s32 w) {
    RECT r;

    r.x = x;
    r.y = y;
    r.w = w;
    r.h = 1;
    StoreImage(&r, p);
    DrawSync(0);
}

INCLUDE_ASM("asm/main/nonmatchings/engine_a", grutilsUvBounds);

static inline s32 spriteSourceClamp(SpriteSource *source, s32 n) {
    if (n >= source->count) {
        return source->count;
    }
    return n;
}

s32 grutilsParseSpriteRects(SpriteSource *source, SpriteRect *rec, s32 requested) {
    u8 *prim;
    u8 *points;
    s32 i;
    s32 unused;
    u16 bounds[4];

    if (!source || (source->kind & 0xF) != 0) {
        return 0;
    }
    unused = source->unk4;
    prim = source->prims;
    requested = spriteSourceClamp(source, requested);
    for (i = 0; i < requested; i++) {
        points = prim + 12;
        rec->unk8 = *(u32 *)(prim + 0x18);
        grutilsUvBounds(points, &bounds[0], &bounds[1], &bounds[2], &bounds[3]);
        rec->u = bounds[0];
        rec->v = bounds[1];
        rec->w = bounds[2];
        rec->h = bounds[3];
        rec->clut = *(u16 *)(points + 2);
        rec->tpage = *(u16 *)(points + 6);
        prim += (prim[1] >> 4) * 4;
        rec++;
    }
    return requested;
}

/* sprite rectangles; their extents include the last pixel */
s32 grutilsParse2DSprite(SpriteSource *source, SpriteRect *rec, s32 requested) {
    s32 count = grutilsParseSpriteRects(source, rec, requested);
    s32 i;

    for (i = 0; i < count; i++) {
        rec->w += 1;
        rec->h += 1;
        rec++;
    }
    return count;
}

INCLUDE_ASM("asm/main/nonmatchings/engine_a", func_80167F30);

/* a second copy of timIntoVRAM */
void timIntoVRAM2(u_long *tim) {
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

u32 bitmapParseContainer2(u32 *data) {
    u32 size;
    u32 result;
    s32 count;
    s32 i;

    if (data == 0) {
        return 0;
    }
    if (*data != 0x50535854) { /* "TXSP" */
        exit(-1);
    }
    data++;
    if (*data != 0x43) {
        exit(-1);
    }
    data++;
    result = *data++;
    count = *data++;
    data += count;
    size = *data;
    for (i = 0; i < count; i++) {
        data++;
        timIntoVRAM2((u_long *)data);
        data += size >> 2;
        size = *data;
    }
    return result;
}

INCLUDE_ASM("asm/main/nonmatchings/engine_a", func_801683EC);

void func_801685F8(s32 v) {
    D_801BC204[0] = 0;
    D_801C387C = v;
    hdpInitKindTable(D_801F3108);
}

void func_80168628(s32 v) {
    D_801C3640 = v;
}

void func_80168634(s32 v) {
    D_801C3644 = v;
}

/* set the global hit plane */
void hdpSetPlane(s16 *normal, s32 d, u8 unkD, u16 unkE) {
    D_801BC1F8.x = normal[0];
    D_801BC1F8.y = normal[1];
    D_801BC1F8.z = normal[2];
    D_801BC1F8.d = d;
    D_801BC1F8.unkC = 1;
    D_801BC1F8.unkD = unkD;
    D_801BC1F8.unkE = unkE;
}

/* the hit volume is a sphere */
void func_80168678(Vec3 *centre, s32 r, u8 unkD, u16 unkE) {
    D_801BC1F8.cx = centre->vx;
    D_801BC1F8.cy = centre->vy;
    D_801BC1F8.cz = centre->vz;
    D_801BC1F8.r2 = r * r;
    D_801BC1F8.unkD = unkD;
    D_801BC1F8.unkE = unkE;
    D_801BC1F8.unkC = 2;
}

void func_801686BC(void) {
    D_801BC204[0] = 0;
}

/* test the car's hit box corners against the global hit plane */
void hdpTestPlane(Car *car, s32 *pos, HdpPoints *hp) {
    s32 i;
    s32 d;
    VECTOR v;

    for (i = 0; i < car->unk48; i++) {
        if (hp->pts[i].hit == 0) {
            mathMulTransVecShort(&car->mat, &(&car->unk4C)[i], &v);
            v.vx += pos[0];
            v.vy += pos[1];
            v.vz += pos[2];
            d = (v.vx * D_801BC1F8.x + v.vy * D_801BC1F8.y + v.vz * D_801BC1F8.z) / 4096;
            if (d + D_801BC1F8.d > 0) {
                hp->pts[i].hit = 1;
                hp->pts[i].unk14 = 0;
                hp->pts[i].unk1E = D_801BC1F8.unkE;
                hp->pts[i].unk1C = 0;
                hp->pts[i].unk18 = D_801BC1F8.unkD;
                hp->pts[i].nx = D_801BC1F8.x;
                hp->pts[i].ny = D_801BC1F8.y;
                hp->pts[i].nz = D_801BC1F8.z;
                hp->pts[i].depth = d + D_801BC1F8.d;
            }
        }
    }
}

INCLUDE_ASM("asm/main/nonmatchings/engine_a", func_80168840);

INCLUDE_ASM("asm/main/nonmatchings/engine_a", func_801689D4);

} /* extern "C" */
