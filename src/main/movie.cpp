#include "movie.h"
#include "engine_draw.h"
#include "sdk.h"

extern "C"
{

s32 D_801C333C;
s32 D_801C3340;
s32 D_801C3344;

static u8 D_801C37CC;
static CdlLOC D_801C37D0;
static s32 D_801C37D4;
static u_long *D_801C37D8;
static DECENV D_801CB960;

void movieBuffersInit(DECENV *dec, s32 id, s32 x, s32 y, s32 x2, s32 y2, s32 w, s32 h)
{
    dec->vlcbuf[0] = (u_long *)PSX_RAM(0x800501D0);
    dec->vlcbuf[1] = (u_long *)PSX_RAM(0x80062DD0);
    dec->vlcid = 0;
    dec->imgbuf = (u_short *)PSX_RAM(0x800759D0);
    dec->rectid = id ^ 1;
    dec->isdone = 0;
    dec->rect[0].x = x;
    dec->rect[0].y = y;
    dec->rect[0].w = w;
    dec->rect[0].h = h;
    dec->rect[1].x = x2;
    dec->rect[1].y = y2;
    dec->rect[1].w = w;
    dec->rect[1].h = h;
    if (D_801C37CC)
    {
        (&dec->slice)->x = (x), (&dec->slice)->y = (y), (&dec->slice)->w = (24), (&dec->slice)->h = (h);
    }
    else
    {
        (&dec->slice)->x = (x), (&dec->slice)->y = (y), (&dec->slice)->w = (16), (&dec->slice)->h = (h);
    }
}

void movieStrInit(CdlLOC *loc, void (*callback)(ANYARGS))
{
    DecDCTReset(0);
    D_801C37D4 = 0;
    DecDCToutCallback(callback);
    StSetRing(D_801C37D8, 32);
    StSetStream(D_801C37CC, 1, (u_long)-1, 0, 0);
    movieStrKickCd(loc);
}

void movieStrCallback(void)
{
    if (D_801C37CC)
    {
        if (StCdIntrFlag)
        {
            StCdInterrupt();
            StCdIntrFlag = 0;
        }
    }
    LoadImage(&D_801CB960.slice, (u_long *)D_801CB960.imgbuf);
    D_801CB960.slice.x += D_801CB960.slice.w;
    if (D_801CB960.slice.x < D_801CB960.rect[D_801CB960.rectid].x + D_801CB960.rect[D_801CB960.rectid].w)
    {
        DecDCTout((u_long *)D_801CB960.imgbuf, D_801CB960.slice.w * D_801CB960.slice.h / 2);
    }
    else
    {
        D_801CB960.isdone = 1;
        D_801CB960.rectid = D_801CB960.rectid ? 0 : 1;
        D_801CB960.slice.x = D_801CB960.rect[D_801CB960.rectid].x;
        D_801CB960.slice.y = D_801CB960.rect[D_801CB960.rectid].y;
    }
}

/* wait for the next frame and VLC-decode it into the other buffer (Sony's strNextVlc) */
s32 movieStrNextVlc(DECENV *dec, u32 end)
{
    s32 cnt = 0x800000;
    u_long *next;

    while ((next = movieStrNext(dec, end)) == 0)
    {
        if (--cnt == 0)
        {
            return -1;
        }
    }
    dec->vlcid = dec->vlcid ? 0 : 1;
    DecDCTvlc(next, dec->vlcbuf[dec->vlcid]);
    StFreeRing(next);
    return 0;
}

u_long *movieStrNext(DECENV *dec, u32 end)
{
    u_long *addr;
    StHEADER *sector;
    s32 cnt = 0x800000;

    while (StGetNext(&addr, (u_long **)&sector))
    {
        if (--cnt == 0)
        {
            return 0;
        }
    }
    D_801C333C = sector->frameCount;
    if (sector->frameCount >= end)
    {
        D_801C37D4 = 1;
    }
    if (D_801C3340 != sector->width || D_801C3344 != sector->height)
    {
        D_801C3340 = sector->width;
        D_801C3344 = sector->height;
    }
    if (D_801C37CC)
    {
        dec->rect[0].w = dec->rect[1].w = D_801C3340 * 3 / 2;
    }
    else
    {
        dec->rect[0].w = dec->rect[1].w = D_801C3340;
    }
    dec->rect[0].h = dec->rect[1].h = D_801C3344;
    dec->slice.h = D_801C3344;
    return addr;
}

/* wait for the frame decode to finish; on a timeout, switch buffers anyway (Sony's strSync, whose
 * busy-wait counter is volatile) */
void movieStrSync(DECENV *dec, s32 mode)
{
    volatile u32 cnt = 0x800000;

    while (dec->isdone == 0)
    {
        if (--cnt == 0)
        {
            dec->isdone = 1;
            dec->rectid = dec->rectid ? 0 : 1;
            dec->slice.x = dec->rect[dec->rectid].x;
            dec->slice.y = dec->rect[dec->rectid].y;
        }
    }
    dec->isdone = 0;
}

/* seek to loc and start the streaming read */
void movieStrKickCd(CdlLOC *loc)
{
    while (CdControl(CdlSeekL, (u_char *)loc, 0) == 0)
    {
    }
    while (CdRead2(CdlModeStream | CdlModeSpeed | CdlModeRT) == 0)
    {
    }
}

s32 moviePlay(char *name, s32 (*func)(s32, u32, s32), u8 loop, u8 rgb24, u32 end, s32 x, s32 y, s32 x2, s32 y2,
    s32 x3, s32 y3, DISPENV *disp, u8 *id)
{
    CdlFILE file;
    s32 ret = 0;
    u8 done = 0;
    s32 mode = 2;
    s32 buf;

    D_801C37CC = rgb24;
    if (rgb24)
    {
        mode = 3;
    }
    func_8012E380();
    if (CdSearchFile(&file, name) == 0)
    {
        return 0;
    }
    D_801C37D8 = (u_long *)PSX_RAM(0x800401D0);
    SsSetSerialAttr(0, 0, 1);
    SsSetSerialVol(0, 0x4B, 0x4B);
    do
    {
        D_801C37D0.minute = file.pos.minute;
        D_801C37D0.second = file.pos.second;
        D_801C37D0.sector = file.pos.sector;
        movieBuffersInit(&D_801CB960, *id, x, y, x2, y2, x3, y3);
        movieStrInit(&D_801C37D0, (void (*)(...))movieStrCallback);
        movieStrNextVlc(&D_801CB960, end);
        for (;;)
        {
            if (ret != 0)
            {
                goto stop;
            }
            DecDCTin(D_801CB960.vlcbuf[D_801CB960.vlcid], mode);
            DecDCTout((u_long *)D_801CB960.imgbuf, D_801CB960.slice.w * D_801CB960.slice.h / 2);
            movieStrNextVlc(&D_801CB960, end);
            movieStrSync(&D_801CB960, 0);
            VSync(0);
            buf = D_801CB960.rectid ? 0 : 1;
            *id = buf;
            if (rgb24)
            {
                disp[buf].isrgb24 = D_801C37CC;
            }
            PutDispEnv(&disp[buf]);
            SetDispMask(1);
            if (!rgb24)
            {
                FntFlush(-1);
            }
            if (D_801C37D4 == 1)
            {
                break;
            }
            if (func)
            {
                ret = func(D_801C333C, end, buf);
            }
        }
    stop:
        if (ret || !D_801C37D4 || !loop)
        {
            done = 1;
        }
    } while (!done);
    SsSetSerialVol(0, 0, 0);
    DecDCToutCallback(0);
    CdDataCallback(0);
    CdReadyCallback(0);
    return ret;
}

void func_8012E380(void)
{
    func_80166D2C((void *)PSX_RAM(0x800201D0), "MOVIE.BIN");
}

} /* extern "C" */
