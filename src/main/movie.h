#ifndef MOVIE_H
#define MOVIE_H

/* movie.cpp: movie streaming (libpress) */
#include "main.h"

typedef struct DECENV
{
    u_long *vlcbuf[2]; /* 0x00 VLC buffers, one per frame */
    s32 vlcid;         /* 0x08 the one being decoded into */
    u_short *imgbuf;   /* 0x0C */
    RECT rect[2];      /* 0x10 VRAM areas the frame goes to */
    s32 rectid;        /* 0x20 */
    RECT slice;        /* 0x24 the strip being transferred */
    s32 isdone;        /* 0x2C the whole frame is decoded */
} DECENV;

#ifdef __cplusplus
extern "C"
{
#endif

void movieBuffersInit(DECENV *dec, s32 id, s32 x, s32 y, s32 x2, s32 y2, s32 x3, s32 y3);
void movieStrInit(CdlLOC *loc, void (*callback)(ANYARGS));
void movieStrCallback(void);
s32 movieStrNextVlc(DECENV *dec, u32 end);
u_long *movieStrNext(DECENV *dec, u32 end);
void movieStrSync(DECENV *dec, s32 mode);
void movieStrKickCd(CdlLOC *loc);
s32 moviePlay(char *name, s32 (*func)(s32, u32, s32), u8 loop, u8 rgb24, u32 end, s32 x, s32 y, s32 x2, s32 y2, s32 x3, s32 y3, DISPENV *disp, u8 *id);
void func_8012E380(void);

#ifdef __cplusplus
}
#endif

#endif /* MOVIE_H */
