#ifndef GAME_MODE_H
#define GAME_MODE_H

/* game_mode.cpp: game mode: race frame buffers, scheduled events, lives, car select helpers */
#include "main.h"

typedef struct RtEvent
{
    s32 time, value;
} RtEvent;

/* a light value: edited as a word, handed on as a halfword */
typedef union LightVal
{
    s32 word;
    s16 half;
} LightVal;

typedef struct LightCfg
{
    LightVal back[3];
    LightVal dir[3][3];
    LightVal color[3][3];
} LightCfg;

typedef struct LightFile
{
    LightCfg a;
    s32 bg[3];
    Vec3 pos;
    Vec3 rot;
    u8 pad78[0x178 - 0x78];
    LightCfg b;
    Vec3 pos2;
    Vec3 rot2;
    LightCfg c;
    u8 pad238[0x800 - 0x238]; /* the file is read as a whole CD sector */
} LightFile;

#ifdef __cplusplus
extern "C"
{
#endif

/* in this order, by address: the file lays its variables out in the order of their first declaration */
#ifdef PLATFORM_PC
/* one block: the menus load pictures over both of the first two, and the
 * list of textures takes more than one of the others */
#define FRAME_PRIMS 0x400000
typedef struct FrameMemory
{
    s32 prims[2][FRAME_PRIMS / 4 + 40]; /* 82000 bytes on the PS1: a wider view has more in it, and full detail much more */
    s32 ots[4][1536];
} FrameMemory;
extern FrameMemory rt_frame_memory;
#define D_80184D7C rt_frame_memory.prims[0]
#define D_80198DCC rt_frame_memory.prims[1]
#define D_801ACE1C rt_frame_memory.ots[0]
#define D_801AE61C rt_frame_memory.ots[1]
#define D_801AFE1C rt_frame_memory.ots[2]
#define D_801B161C rt_frame_memory.ots[3]
#else
extern s32 D_80184D7C[];
extern s32 D_80198DCC[];
extern s32 D_801ACE1C[];
extern s32 D_801AE61C[];
extern s32 D_801AFE1C[];
extern s32 D_801B161C[];
#endif
extern char D_801B2E1C[];

void func_80132060(void);
s32 func_80132090(void);
void func_801327B8(s32 *result, s32 *start);
s32 func_80132C78(s32 a, s32 b);
void func_80132CF4(s32 value, s32 time);
void rtClearScheduledEvents(void);
s32 rtUpdateScheduledEvents(void);
void func_80132EA4(s32 v);
void func_80132EBC(void);
s32 func_80132EC8(void);
RenderFrame *func_80132ED4(void);
s32 func_80132EE0(void);
s32 func_80132EF8(void);
RenderFrame *func_80132F10(void);
RenderFrame *func_80132F1C(void);
RenderFrame *func_80132F28(void);
void renderSelectFrame(s32 second);
void renderSelectFrame1(s32 second);
s32 func_80132F74(void);
void *func_80132F8C(void);
void *func_80132F98(void);
void func_80132FA4(void);
RenderFrame *func_80133034(void);
s32 func_80133040(void);
void func_8013304C(s32 v);
void func_80133058(void);
void renderSyncView1Frame(void);
void func_80133098(void);
void func_801330E4(void);
void func_801333BC(char *name);
void func_80133658(void);
void screenLostALife(void);
void func_80133808(s32 v);
void func_801338D4(s32 right, s32 unused);
DRAWENV *func_80133934(s32 i);
Rec14 *func_80133958(s32 i);
void func_80133974(void);
void func_801339B8(s32 a, Obj *o, s32 c);
s32 func_80133AE0(s32 port, s32 i);
void func_80133B08(Player *p);

#ifdef __cplusplus
}
#endif

#endif /* GAME_MODE_H */
