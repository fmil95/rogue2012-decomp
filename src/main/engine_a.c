#include "main.h"

INCLUDE_ASM("asm/main/nonmatchings/engine_a", func_801639C0);

INCLUDE_ASM("asm/main/nonmatchings/engine_a", func_80163A60);

INCLUDE_ASM("asm/main/nonmatchings/engine_a", func_80163B54);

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

INCLUDE_ASM("asm/main/nonmatchings/engine_a", func_80163D20);

INCLUDE_ASM("asm/main/nonmatchings/engine_a", func_80163DA8);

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

INCLUDE_ASM("asm/main/nonmatchings/engine_a", func_8016415C);

INCLUDE_ASM("asm/main/nonmatchings/engine_a", func_80164168);

INCLUDE_ASM("asm/main/nonmatchings/engine_a", func_8016417C);

INCLUDE_ASM("asm/main/nonmatchings/engine_a", csAlloc);

INCLUDE_ASM("asm/main/nonmatchings/engine_a", func_80164274);

INCLUDE_ASM("asm/main/nonmatchings/engine_a", func_80164280);

INCLUDE_ASM("asm/main/nonmatchings/engine_a", func_8016428C);

INCLUDE_ASM("asm/main/nonmatchings/engine_a", func_8016429C);

INCLUDE_ASM("asm/main/nonmatchings/engine_a", func_801642A8);

INCLUDE_ASM("asm/main/nonmatchings/engine_a", func_80164358);

INCLUDE_ASM("asm/main/nonmatchings/engine_a", func_801643F8);

INCLUDE_ASM("asm/main/nonmatchings/engine_a", MulRotMatrix0);

INCLUDE_ASM("asm/main/nonmatchings/engine_a", func_80164D98);

INCLUDE_ASM("asm/main/nonmatchings/engine_a", func_80164E30);

void func_80164EA0(void) {
    func_801652F4();
}

INCLUDE_ASM("asm/main/nonmatchings/engine_a", func_80164EC0);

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

INCLUDE_ASM("asm/main/nonmatchings/engine_a", func_801661D4);

INCLUDE_ASM("asm/main/nonmatchings/engine_a", func_80166234);

INCLUDE_ASM("asm/main/nonmatchings/engine_a", func_80166340);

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

INCLUDE_ASM("asm/main/nonmatchings/engine_a", func_801668B0);

INCLUDE_ASM("asm/main/nonmatchings/engine_a", func_801668E0);

INCLUDE_ASM("asm/main/nonmatchings/engine_a", func_80166908);

INCLUDE_ASM("asm/main/nonmatchings/engine_a", func_801669B4);

INCLUDE_ASM("asm/main/nonmatchings/engine_a", func_801669CC);

void func_80166B20(void) {
    func_801669CC();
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

INCLUDE_ASM("asm/main/nonmatchings/engine_a", func_80166C04);

/* start reading size bytes into buf */
s32 fileioReadFileAsync(s32 fd, void *buf, s32 size) {
    return func_8015828C((size + 2047) / 2048, buf, CdlModeSpeed | CdlModeDA);
}

/* 1 when the asynchronous read is done */
s32 fileioAsyncReadCompleted(void) {
    u_char result[8];

    return CdReadSync(1, result) == 0;
}

INCLUDE_ASM("asm/main/nonmatchings/engine_a", func_80166D24);

INCLUDE_ASM("asm/main/nonmatchings/engine_a", func_80166D2C);

INCLUDE_ASM("asm/main/nonmatchings/engine_a", func_80166DC0);

INCLUDE_ASM("asm/main/nonmatchings/engine_a", func_80166DC8);

INCLUDE_ASM("asm/main/nonmatchings/engine_a", func_80166DF8);

/* format a file name into buf */
char *fileioFormatName(char *buf, char *name) {
    sprintf(buf, D_801C3630, name);
    return buf;
}

void func_80166E34(void) {
    func_80166E54();
}

INCLUDE_ASM("asm/main/nonmatchings/engine_a", func_80166E54);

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

INCLUDE_ASM("asm/main/nonmatchings/engine_a", func_80166F90);

INCLUDE_ASM("asm/main/nonmatchings/engine_a", func_80167020);

INCLUDE_ASM("asm/main/nonmatchings/engine_a", func_80167088);

INCLUDE_ASM("asm/main/nonmatchings/engine_a", func_801670B4);

INCLUDE_ASM("asm/main/nonmatchings/engine_a", func_80167104);

INCLUDE_ASM("asm/main/nonmatchings/engine_a", func_80167154);

INCLUDE_ASM("asm/main/nonmatchings/engine_a", func_80167208);

INCLUDE_ASM("asm/main/nonmatchings/engine_a", func_80167228);

INCLUDE_ASM("asm/main/nonmatchings/engine_a", func_80167250);

INCLUDE_ASM("asm/main/nonmatchings/engine_a", func_8016740C);

INCLUDE_ASM("asm/main/nonmatchings/engine_a", func_80167434);

INCLUDE_ASM("asm/main/nonmatchings/engine_a", func_801675F4);

INCLUDE_ASM("asm/main/nonmatchings/engine_a", func_80167620);

INCLUDE_ASM("asm/main/nonmatchings/engine_a", func_80167698);

INCLUDE_ASM("asm/main/nonmatchings/engine_a", func_80167844);

INCLUDE_ASM("asm/main/nonmatchings/engine_a", func_801679F0);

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

INCLUDE_ASM("asm/main/nonmatchings/engine_a", func_80167B88);

INCLUDE_ASM("asm/main/nonmatchings/engine_a", grutilsParseSpriteRects);

/* sprite rectangles; their extents include the last pixel (records are 12 bytes in Rogue Trip) */
s32 grutilsParse2DSprite(void *source, u8 *records, u32 requested) {
    s32 count = grutilsParseSpriteRects(source, records, requested);
    s32 i;

    for (i = 0; i < count; i++) {
        records[2] += 1;
        records[3] += 1;
        records += 12;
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

INCLUDE_ASM("asm/main/nonmatchings/engine_a", func_8016830C);

INCLUDE_ASM("asm/main/nonmatchings/engine_a", func_801683EC);

INCLUDE_ASM("asm/main/nonmatchings/engine_a", func_801685F8);

INCLUDE_ASM("asm/main/nonmatchings/engine_a", func_80168628);

INCLUDE_ASM("asm/main/nonmatchings/engine_a", func_80168634);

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

INCLUDE_ASM("asm/main/nonmatchings/engine_a", func_80168678);

INCLUDE_ASM("asm/main/nonmatchings/engine_a", func_801686BC);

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

INCLUDE_ASM("asm/main/nonmatchings/engine_a", func_80168DF4);

INCLUDE_ASM("asm/main/nonmatchings/engine_a", func_80169344);

INCLUDE_ASM("asm/main/nonmatchings/engine_a", func_8016939C);

INCLUDE_ASM("asm/main/nonmatchings/engine_a", func_801694D8);

INCLUDE_ASM("asm/main/nonmatchings/engine_a", func_80169578);

INCLUDE_ASM("asm/main/nonmatchings/engine_a", func_80169A74);

INCLUDE_ASM("asm/main/nonmatchings/engine_a", func_80169B0C);

INCLUDE_ASM("asm/main/nonmatchings/engine_a", func_80169BB8);

INCLUDE_ASM("asm/main/nonmatchings/engine_a", func_80169E40);

INCLUDE_ASM("asm/main/nonmatchings/engine_a", func_80169F08);

INCLUDE_ASM("asm/main/nonmatchings/engine_a", func_8016A274);

INCLUDE_ASM("asm/main/nonmatchings/engine_a", func_8016A390);

INCLUDE_ASM("asm/main/nonmatchings/engine_a", func_8016A3B8);

INCLUDE_ASM("asm/main/nonmatchings/engine_a", func_8016A3C4);

INCLUDE_ASM("asm/main/nonmatchings/engine_a", func_8016A5A0);

void func_8016A630(void) {
}

INCLUDE_ASM("asm/main/nonmatchings/engine_a", func_8016A638);

INCLUDE_ASM("asm/main/nonmatchings/engine_a", func_8016AB6C);

INCLUDE_ASM("asm/main/nonmatchings/engine_a", func_8016ABC4);

INCLUDE_ASM("asm/main/nonmatchings/engine_a", func_8016AD00);

INCLUDE_ASM("asm/main/nonmatchings/engine_a", func_8016B128);

INCLUDE_ASM("asm/main/nonmatchings/engine_a", func_8016B1F0);

INCLUDE_ASM("asm/main/nonmatchings/engine_a", func_8016B320);

INCLUDE_ASM("asm/main/nonmatchings/engine_a", func_8016B374);

INCLUDE_ASM("asm/main/nonmatchings/engine_a", func_8016B4CC);

INCLUDE_ASM("asm/main/nonmatchings/engine_a", func_8016B504);

INCLUDE_ASM("asm/main/nonmatchings/engine_a", func_8016B574);

INCLUDE_ASM("asm/main/nonmatchings/engine_a", func_8016B614);

INCLUDE_ASM("asm/main/nonmatchings/engine_a", func_8016B6DC);

INCLUDE_ASM("asm/main/nonmatchings/engine_a", func_8016B9B8);

INCLUDE_ASM("asm/main/nonmatchings/engine_a", func_8016BB58);

INCLUDE_ASM("asm/main/nonmatchings/engine_a", func_8016BB9C);

INCLUDE_ASM("asm/main/nonmatchings/engine_a", func_8016BCB4);

INCLUDE_ASM("asm/main/nonmatchings/engine_a", func_8016BCEC);

INCLUDE_ASM("asm/main/nonmatchings/engine_a", func_8016BD24);

INCLUDE_ASM("asm/main/nonmatchings/engine_a", func_8016BD5C);

INCLUDE_ASM("asm/main/nonmatchings/engine_a", func_8016BD94);

INCLUDE_ASM("asm/main/nonmatchings/engine_a", func_8016BDA8);

INCLUDE_ASM("asm/main/nonmatchings/engine_a", func_8016BDC0);

INCLUDE_ASM("asm/main/nonmatchings/engine_a", func_8016BE08);

INCLUDE_ASM("asm/main/nonmatchings/engine_a", func_8016BE60);

INCLUDE_ASM("asm/main/nonmatchings/engine_a", func_8016BE78);

INCLUDE_ASM("asm/main/nonmatchings/engine_a", func_8016BF3C);

INCLUDE_ASM("asm/main/nonmatchings/engine_a", func_8016C064);

INCLUDE_ASM("asm/main/nonmatchings/engine_a", func_8016C070);

INCLUDE_ASM("asm/main/nonmatchings/engine_a", func_8016C088);

INCLUDE_ASM("asm/main/nonmatchings/engine_a", func_8016C0A4);

INCLUDE_ASM("asm/main/nonmatchings/engine_a", func_8016C0CC);

INCLUDE_ASM("asm/main/nonmatchings/engine_a", func_8016C0F0);

INCLUDE_ASM("asm/main/nonmatchings/engine_a", func_8016C10C);

INCLUDE_ASM("asm/main/nonmatchings/engine_a", func_8016C150);

INCLUDE_ASM("asm/main/nonmatchings/engine_a", func_8016C2A0);

INCLUDE_ASM("asm/main/nonmatchings/engine_a", func_8016C308);

INCLUDE_ASM("asm/main/nonmatchings/engine_a", func_8016C3E0);

INCLUDE_ASM("asm/main/nonmatchings/engine_a", func_8016C49C);

INCLUDE_ASM("asm/main/nonmatchings/engine_a", func_8016C718);

INCLUDE_ASM("asm/main/nonmatchings/engine_a", func_8016C750);

INCLUDE_ASM("asm/main/nonmatchings/engine_a", bzero);

INCLUDE_ASM("asm/main/nonmatchings/engine_a", func_8016C780);

INCLUDE_ASM("asm/main/nonmatchings/engine_a", func_8016C7A4);

INCLUDE_ASM("asm/main/nonmatchings/engine_a", func_8016C86C);

INCLUDE_ASM("asm/main/nonmatchings/engine_a", func_8016CAD0);

INCLUDE_ASM("asm/main/nonmatchings/engine_a", func_8016CBA8);

INCLUDE_ASM("asm/main/nonmatchings/engine_a", func_8016CBE0);

INCLUDE_ASM("asm/main/nonmatchings/engine_a", func_8016CD60);

INCLUDE_ASM("asm/main/nonmatchings/engine_a", func_8016CDEC);

INCLUDE_ASM("asm/main/nonmatchings/engine_a", func_8016CE50);

INCLUDE_ASM("asm/main/nonmatchings/engine_a", func_8016CE5C);

INCLUDE_ASM("asm/main/nonmatchings/engine_a", func_8016CE68);

INCLUDE_ASM("asm/main/nonmatchings/engine_a", func_8016CE78);

INCLUDE_ASM("asm/main/nonmatchings/engine_a", func_8016CE84);

INCLUDE_ASM("asm/main/nonmatchings/engine_a", func_8016CE90);

INCLUDE_ASM("asm/main/nonmatchings/engine_a", func_8016CEA0);

INCLUDE_ASM("asm/main/nonmatchings/engine_a", func_8016CED0);

INCLUDE_ASM("asm/main/nonmatchings/engine_a", func_8016CFF4);

INCLUDE_ASM("asm/main/nonmatchings/engine_a", func_8016D08C);

INCLUDE_ASM("asm/main/nonmatchings/engine_a", func_8016D098);

INCLUDE_ASM("asm/main/nonmatchings/engine_a", func_8016D0A8);

INCLUDE_ASM("asm/main/nonmatchings/engine_a", func_8016D18C);

INCLUDE_ASM("asm/main/nonmatchings/engine_a", func_8016D27C);

INCLUDE_ASM("asm/main/nonmatchings/engine_a", func_8016D378);

INCLUDE_ASM("asm/main/nonmatchings/engine_a", func_8016D45C);

/* the next period: random in [min, max] of the on or off phase */
void animPickPeriod(Anim *a, s32 on) {
    u16 v;

    if (on == 0) {
        if (a->max_off - a->min_off >= 2) {
            v = rand() % (a->max_off + 1 - a->min_off) + a->min_off;
        } else {
            v = a->min_off;
        }
    } else {
        if (a->max_on - a->min_on >= 2) {
            v = rand() % (a->max_on + 1 - a->min_on) + a->min_on;
        } else {
            v = a->min_on;
        }
    }
    a->period = v;
}

INCLUDE_ASM("asm/main/nonmatchings/engine_a", func_8016D6BC);

INCLUDE_ASM("asm/main/nonmatchings/engine_a", func_8016D750);

INCLUDE_ASM("asm/main/nonmatchings/engine_a", func_8016D968);

INCLUDE_ASM("asm/main/nonmatchings/engine_a", func_8016D9A0);

INCLUDE_ASM("asm/main/nonmatchings/engine_a", func_8016DA7C);

INCLUDE_ASM("asm/main/nonmatchings/engine_a", func_8016DBFC);

INCLUDE_ASM("asm/main/nonmatchings/engine_a", func_8016DC08);

INCLUDE_ASM("asm/main/nonmatchings/engine_a", func_8016DC60);

INCLUDE_ASM("asm/main/nonmatchings/engine_a", func_8016DE54);

INCLUDE_ASM("asm/main/nonmatchings/engine_a", func_8016E594);

INCLUDE_ASM("asm/main/nonmatchings/engine_a", func_8016E62C);

INCLUDE_ASM("asm/main/nonmatchings/engine_a", func_8016E75C);

INCLUDE_ASM("asm/main/nonmatchings/engine_a", func_8016E7FC);

INCLUDE_ASM("asm/main/nonmatchings/engine_a", func_8016E894);

INCLUDE_ASM("asm/main/nonmatchings/engine_a", func_8016E9F8);

INCLUDE_ASM("asm/main/nonmatchings/engine_a", func_8016EA80);

INCLUDE_ASM("asm/main/nonmatchings/engine_a", func_8016EB48);

INCLUDE_ASM("asm/main/nonmatchings/engine_a", func_8016EC58);

INCLUDE_ASM("asm/main/nonmatchings/engine_a", func_8016EE30);

INCLUDE_ASM("asm/main/nonmatchings/engine_a", func_8016EFC0);

INCLUDE_ASM("asm/main/nonmatchings/engine_a", func_8016F018);

INCLUDE_ASM("asm/main/nonmatchings/engine_a", func_8016F064);

INCLUDE_ASM("asm/main/nonmatchings/engine_a", func_8016F088);

INCLUDE_ASM("asm/main/nonmatchings/engine_a", func_8016F168);

INCLUDE_ASM("asm/main/nonmatchings/engine_a", func_8016F184);

INCLUDE_ASM("asm/main/nonmatchings/engine_a", func_8016F1B0);

INCLUDE_ASM("asm/main/nonmatchings/engine_a", func_8016F210);

INCLUDE_ASM("asm/main/nonmatchings/engine_a", func_8016F240);

INCLUDE_ASM("asm/main/nonmatchings/engine_a", func_8016F490);

INCLUDE_ASM("asm/main/nonmatchings/engine_a", func_8016F564);

/* out = m * in / 4096 */
void mathMulVec(MATRIX *m, VECTOR *in, VECTOR *out) {
    out->vx = (in->vx * m->m[0][0] + in->vy * m->m[0][1] + in->vz * m->m[0][2]) / 4096;
    out->vy = (in->vx * m->m[1][0] + in->vy * m->m[1][1] + in->vz * m->m[1][2]) / 4096;
    out->vz = (in->vx * m->m[2][0] + in->vy * m->m[2][1] + in->vz * m->m[2][2]) / 4096;
}

/* out = transpose(m) * in / 4096 */
void mathMulTransVec(MATRIX *m, VECTOR *in, VECTOR *out) {
    out->vx = (in->vx * m->m[0][0] + in->vy * m->m[1][0] + in->vz * m->m[2][0]) / 4096;
    out->vy = (in->vx * m->m[0][1] + in->vy * m->m[1][1] + in->vz * m->m[2][1]) / 4096;
    out->vz = (in->vx * m->m[0][2] + in->vy * m->m[1][2] + in->vz * m->m[2][2]) / 4096;
}

/* a second copy of mathMulVec */
void mathMulVec2(MATRIX *m, VECTOR *in, VECTOR *out) {
    out->vx = (in->vx * m->m[0][0] + in->vy * m->m[0][1] + in->vz * m->m[0][2]) / 4096;
    out->vy = (in->vx * m->m[1][0] + in->vy * m->m[1][1] + in->vz * m->m[1][2]) / 4096;
    out->vz = (in->vx * m->m[2][0] + in->vy * m->m[2][1] + in->vz * m->m[2][2]) / 4096;
}

/* out = transpose(m) * in / 4096, for a halfword vector */
void mathMulTransVecShort(MATRIX *m, SVECTOR *in, VECTOR *out) {
    out->vx = (in->vx * m->m[0][0] + in->vy * m->m[1][0] + in->vz * m->m[2][0]) / 4096;
    out->vy = (in->vx * m->m[0][1] + in->vy * m->m[1][1] + in->vz * m->m[2][1]) / 4096;
    out->vz = (in->vx * m->m[0][2] + in->vy * m->m[1][2] + in->vz * m->m[2][2]) / 4096;
}

/* out = in scaled to length 4096 (the zero vector when the length is not positive) */
void mathNormalizeVec(VECTOR *in, VECTOR *out) {
    s32 len;

    len = SquareRoot0(in->vx * in->vx + in->vy * in->vy + in->vz * in->vz);
    if (len > 0) {
        out->vx = (in->vx << 12) / len;
        out->vy = (in->vy << 12) / len;
        out->vz = (in->vz << 12) / len;
    } else {
        out->vx = 0;
        out->vy = 0;
        out->vz = 0;
    }
}

INCLUDE_ASM("asm/main/nonmatchings/engine_a", func_8016FC78);

/* copy n words */
void memCopyWords(s32 *dst, s32 *src, s32 n) {
    s32 i;

    for (i = 0; i < n; i++) {
        *dst++ = *src++;
    }
}

INCLUDE_ASM("asm/main/nonmatchings/engine_a", func_8016FDC4);

INCLUDE_ASM("asm/main/nonmatchings/engine_a", func_8016FEA4);

INCLUDE_ASM("asm/main/nonmatchings/engine_a", func_8016FEF8);

INCLUDE_ASM("asm/main/nonmatchings/engine_a", func_8016FF7C);

INCLUDE_ASM("asm/main/nonmatchings/engine_a", func_8016FF8C);

INCLUDE_ASM("asm/main/nonmatchings/engine_a", func_801701E4);

INCLUDE_ASM("asm/main/nonmatchings/engine_a", func_80170388);

INCLUDE_ASM("asm/main/nonmatchings/engine_a", func_8017046C);

INCLUDE_ASM("asm/main/nonmatchings/engine_a", func_80170598);

INCLUDE_ASM("asm/main/nonmatchings/engine_a", func_80170704);

INCLUDE_ASM("asm/main/nonmatchings/engine_a", func_80170C14);

INCLUDE_ASM("asm/main/nonmatchings/engine_a", func_80170C50);

INCLUDE_ASM("asm/main/nonmatchings/engine_a", func_80170DF0);

INCLUDE_ASM("asm/main/nonmatchings/engine_a", func_80171058);

INCLUDE_ASM("asm/main/nonmatchings/engine_a", func_80171500);

INCLUDE_ASM("asm/main/nonmatchings/engine_a", func_80171580);

INCLUDE_ASM("asm/main/nonmatchings/engine_a", func_80171658);

INCLUDE_ASM("asm/main/nonmatchings/engine_a", func_801716DC);

INCLUDE_ASM("asm/main/nonmatchings/engine_a", func_801716F0);

INCLUDE_ASM("asm/main/nonmatchings/engine_a", func_8017173C);

INCLUDE_ASM("asm/main/nonmatchings/engine_a", func_80171790);

INCLUDE_ASM("asm/main/nonmatchings/engine_a", func_80171864);

INCLUDE_ASM("asm/main/nonmatchings/engine_a", func_801718D8);

INCLUDE_ASM("asm/main/nonmatchings/engine_a", func_801718EC);

INCLUDE_ASM("asm/main/nonmatchings/engine_a", func_8017194C);

INCLUDE_ASM("asm/main/nonmatchings/engine_a", func_80171998);
