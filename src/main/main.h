#ifndef MAIN_H
#define MAIN_H

#include "game.h" /* types shared with the overlays: Car, Vec3, ... */
#include <stdlib.h>
#include <stdio.h>
#include <libgpu.h>
#include <libgs.h>
#include <libcd.h>
#include <libpress.h>
#include <libapi.h>
#include <libsnd.h>
#include <libmcrd.h>

/* SLUS_006.43: types, prototypes and external globals.
 * Engine code shared with Twisted Metal 2 takes its names and field meanings from TM2-Decomp
 * (docs/TM2_CARRYOVER.md); layouts are Rogue Trip's own, read from its code. */

/* ---- movie streaming (Sony's movie sample: DECENV and the strNext/strSync loop) ---- */

typedef struct DECENV {
    u_long *vlcbuf[2]; /* 0x00 VLC buffers, one per frame */
    s32 vlcid;         /* 0x08 the one being decoded into */
    u_short *imgbuf;   /* 0x0C */
    RECT rect[2];      /* 0x10 VRAM areas the frame goes to */
    s32 rectid;        /* 0x20 */
    RECT slice;        /* 0x24 the strip being transferred */
    s32 isdone;        /* 0x2C the whole frame is decoded */
} DECENV;

/* ---- palette (CLUT) animation ---- */

typedef struct ClutDef {
    u16 id;    /* 0x00 object id */
    u16 sub;   /* 0x02 */
    s32 type;  /* 0x04 */
    s32 x;     /* 0x08 CLUT position in VRAM */
    s32 y;     /* 0x0C */
    s32 count; /* 0x10 colours */
} ClutDef;

/* a running palette animation; Rogue Trip's buffers hold 10 colours (TM2's 256) */
typedef struct ClutAnim {
    s32 active;   /* 0x00 */
    s32 pos;      /* 0x04 */
    s32 pos2;     /* 0x08 */
    s32 tick;     /* 0x0C */
    s32 unk10;    /* 0x10 */
    s32 rate;     /* 0x14 frames per step */
    s32 toggle;   /* 0x18 which buffer is shown */
    s32 last;     /* 0x1C index of the last colour */
    ClutDef *def; /* 0x20 */
    u16 cur[10];  /* 0x24 */
    u16 orig[10]; /* 0x38 */
} ClutAnim;

/* the 4 slots func_801652BC hands out */
typedef struct Slot218 {
    s32 active;
    u8 pad4[0x218 - 0x4];
} Slot218;

/* ---- hit detection ---- */

/* the global hit plane: normal, distance and what a hit reports */
typedef struct HdpPlane {
    s16 x, y, z, pad;
    s32 d;
    u8 unkC, unkD;
    u16 unkE;
} HdpPlane;

/* one hit point's result (32 bytes) */
typedef struct HdpPoint {
    s32 hit;
    s32 nx, ny, nz;
    s32 depth;
    s32 unk14;
    s16 unk18, unk1A;
    s16 unk1C, unk1E;
} HdpPoint;

/* an object's hit points, after one leading word */
typedef struct HdpPoints {
    s32 unk0;
    HdpPoint pts[1];
} HdpPoints;

/* ---- texture animation (layout as TM2's; the fields used so far are checked) ---- */

typedef union AnimHdr {
    u32 word;
    struct {
        u32 kind : 4; /* 3 timed frames, 9 step list */
        u32 type : 12;
        u8 unk2;
        u32 count : 7; /* frames */
        u32 unk3_7 : 1;
    } f;
} AnimHdr;

typedef struct Anim {
    AnimHdr hdr;        /* 0x00 as every level object's */
    u8 pad4;
    u8 trigger_frame;   /* 0x05 */
    u16 period;         /* 0x06 */
    u8 first_frame;     /* 0x08 */
    u8 last_frame;      /* 0x09 */
    u8 mode;            /* 0x0A 0 loop, 1 ping-pong, 2 random, 3 weighted random */
    u8 padB;
    u8 frame;           /* 0x0C */
    s8 direction;       /* 0x0D ping-pong: 1 or -1 */
    u16 elapsed;        /* 0x0E */
    u8 done[2];         /* 0x10 updated, by frame parity */
    u8 manual;          /* 0x12 */
    u8 child_frame;     /* 0x13 */
    u16 min_on;         /* 0x14 */
    u16 max_on;         /* 0x16 */
    u16 min_off;        /* 0x18 */
    u16 max_off;        /* 0x1A */
    struct Anim *child; /* 0x1C */
} Anim;

/* a step list (kind 9) */
typedef struct AnimSteps {
    AnimHdr hdr;
    u8 cur;             /* 0x04 */
    u8 child_frame;     /* 0x05 */
    u8 trigger;         /* 0x06 */
    u8 pad7;
    struct Anim *child; /* 0x08 */
} AnimSteps;

/* ---- CD player ---- */

typedef struct CdPlayer {
    s32 unk0;
    s32 track;    /* 0x04 */
    void **vtbl;  /* 0x08 */
} CdPlayer;

/* ---- game settings ---- */

typedef struct U1122D0 {
    s32 unk0;
    s32 unk4;
    u8 pad8[0x2D-8];
    u8 unk2D[9];
    u8 pad36[0x4A-0x36];
    u8 unk4A;
} U1122D0;

/* one buffer of a double-buffered view */
typedef struct RenderFrame {
    u8 pad0[0x10];
    DRAWENV draw; /* 0x10 */
    DISPENV disp; /* 0x6C */
} RenderFrame;

typedef struct UnkB4 {
    u8 pad0[0xAC];
    s16 unkAC;
    u8 padAE[6];
} UnkB4;

typedef struct ViewMode {
    s32 projH;        /* 0x00 */
    s32 unk4;
    s32 geomScreen;   /* 0x08 */
    s32 unkC;
    s32 dispW, dispH; /* 0x10 */
    s32 w, h;         /* 0x18 */
    s32 x, y;         /* 0x20 */
    u8 pad28[0x60 - 0x28];
} ViewMode;

typedef struct View {
    s32 unk0;
    Car *unk4;
    Vec3 unk8;
    Vec3 unk14;
    u8 pad20[0x34-0x20];
} View;

typedef struct ViewEnv {
    RenderFrame b[2];
} ViewEnv;

typedef struct SfxSlot {
    s32 id;
    s32 unk4;
} SfxSlot;

typedef struct RtEvent {
    s32 time, value;
} RtEvent;

/* where a texture went in VRAM: its page, its place and its CLUT's */
typedef struct TexSlot {
    s32 tpage;
    s32 x, y;
    s32 clutX, clutY;
} TexSlot;

typedef struct BitmapRecord {
    u32 key;
    TexSlot slot;
} BitmapRecord;

typedef struct DebrisChunk {
    u8 pad0[0x14];
    Car *cs;
    s32 active;
    u8 pad1C[8];
} DebrisChunk;

typedef struct Cs {
    u8 pad[0xAC];
} Cs;

typedef struct DbScanRec {
    s32 a, b;
    Vec3 v;
    s32 c, d;
} DbScanRec;

typedef struct Unk5C {
    u8 pad0[0x5C];
} Unk5C;

typedef struct Unk3798 {
    s32 unk0;
    u8 unk4;
} Unk3798;

typedef struct FontSprite {
    u8 pad0[4];
    u8 r, g, b;
    u8 pad7[0x28 - 7];
} FontSprite;

typedef struct U58 {
    u8 pad0[0x58];
    s32 unk58;
} U58;

typedef struct UDEC {
    u8 pad0[0xDEC];
    s32 unkDEC;
} UDEC;

typedef struct U350 {
    u8 pad0[0x350];
    s32 unk350[4], unk360[4], unk370[4];
} U350;

typedef struct U428E4 {
    s32 unk0;
    u8 unk4;
    Vec3 pos;
} U428E4;

/* a point to test against the nested objects */
typedef struct HdpProbe {
    s32 unk0;
    Vec3 pos;      /* 0x04 */
    AnimHdr tag;   /* 0x10 type and unk2 are what a hit reports */
    s32 shift;     /* 0x14 */
} HdpProbe;

typedef struct HdpBand {
    u32 max, min;
    void *hit;
} HdpBand;

/* objects by distance (levels of detail) */
typedef struct HdpBands {
    AnimHdr hdr;
    Vec3 pos;      /* 0x04 */
    HdpBand band[1]; /* 0x10 */
} HdpBands;

/* one of the 5 light environments */
typedef struct LightEnv {
    u8 pad0[0x2C];
    MATRIX light;      /* 0x2C a direction per row */
    s32 angles[3][3];  /* 0x4C elevation, 0, azimuth */
} LightEnv;

/* a primitive: its packet follows a 12-byte head, whose second byte holds the length in words */
typedef struct SpriteSource {
    u32 kind;
    s32 unk4;
    s32 unk8;
    u8 *prims;    /* 0x0C */
    u8 pad10[2];
    u8 count;     /* 0x12 */
} SpriteSource;

typedef struct SpriteRect {
    u8 u, v, w, h;
    u16 tpage, clut;
    u32 unk8;
} SpriteRect;

typedef void (*HdpKindFn)(void);

/* ==== end of types ==== */

#ifdef __cplusplus
extern "C" {
#endif

/* externals and prototypes, by the file that first needed them */

/* ---- movie streaming (Sony's movie sample: DECENV and the strNext/strSync loop) ---- */

u_long *movieStrNext(DECENV *dec, u32 end);

/* ---- VRAM bitmaps: TIM images and their containers ---- */

s32 bitmapIsFree(s32 y, s32 x);
void bitmapMarkRect(s32 x, s32 y, s32 w, s32 h);
s32 bitmapAddRecord(GsIMAGE *info, s32 index, s32 flag);
void bitmapSetKeyTable(u32 *keys);
s32 vramPlaceTexture(GsIMAGE *info, s32 col, s32 row);
BitmapRecord *bitmapFindRecord(u32 key);
s32 bitmapRegisterTim(u_long *tim, s32 flag, s32 index);

/* ---- coordinate systems ---- */

/* csAlloc and dbInitCsForAModel are declared in game.h */
void func_80164168(Car *cs);             /* TM2 csListAdd */
void func_80164274(Car *cs, Obj *model); /* TM2 csSetModel */

/* ---- palette (CLUT) animation ---- */

extern ClutAnim D_801ECB48[7]; /* running palette animations */
extern Slot218 D_801F25E0[4];

/* ---- CD file I/O ---- */

extern CdlFILE D_801F2E60;   /* the open file */
extern char D_801C3630[];    /* file name format */
void fileioWaitCdSync(void);
s32 func_8015828C(s32 sectors, void *buf, s32 mode); /* CdRead (an older build than the SDK's) */

/* ---- VRAM uploads ---- */

u16 func_8015B5E8(s32 x, s32 y); /* GetClut in TM2 */
void gpuLoadImageLine(void *p, s32 x, s32 y, s32 w);

/* ---- hit detection ---- */

extern HdpPlane D_801BC1F8;

/* ---- vector maths (4.12 fixed point) ---- */

void mathMulTransVecShort(MATRIX *m, SVECTOR *in, VECTOR *out);

/* ---- small wrappers (TM2 has a function of the same shape, a different callee) ---- */

void func_801652F4(void);
void func_800EFA28(void);
s32 fileioOpenFile(char *name, s32 *size);
void func_80166E54(void);
void func_801723EC(void); /* libsnd SsUtReverbOff (one of two copies) */

/* ---- timers ---- */

extern u32 D_801C2DF0; /* ticks counted by the root counter interrupt */

/* ---- CD player ---- */

extern void *D_800F54F4[]; /* its function table */

/* ---- game settings ---- */

extern u8 D_801B2F1C[]; /* session settings */
s32 func_801F5794(void *settings); /* in the loaded overlay (MEMC.BIN has a function there) */

/* ---- game_mode.c ---- */
void func_80132060(void);
void rtClearScheduledEvents(void);
void renderSelectFrame(s32 second);
void renderSelectFrame1(s32 second);
void func_80133058(void);
void renderSyncView1Frame(void);
extern RenderFrame D_801CBB78[2], D_801CBC78[2];
extern RtEvent D_801CBB58[4];
extern Unk5C D_801B2E3C[];
void func_8016D08C(void);
void func_8017942C(void);
void func_8016BE08(s32);
void func_80133658(void);
void func_801338D4(s32, s32);
void screenLostALife(void);
s32 rtUpdateScheduledEvents(void);

/* ---- game_c.c ---- */
void func_8013B6AC(void);
s32 func_8013B6D4(void);
s32 func_801426A0(U350 *p);
s32 func_801426D0(U350 *p);
s32 func_80142700(U350 *p);
void func_801428E4(U428E4 *p, Vec3 *v);
extern UnkB4 D_801B454C[5];
s32 func_801F57BC(void *settings, s32);
s32 func_8013B690(U350 *);

/* ---- engine_a.c ---- */
s32 grutilsParse2DSprite(SpriteSource *source, SpriteRect *rec, s32 requested);
void clutAnimInit(void);
void clutAnimStartSweep(s32 id, s32 sub, s32 rate);
void clutAnimStepCycle(ClutAnim *a);
void mathBoundVector(VECTOR *v);
void dbscanPush(s32 a, s32 b, Vec3 *v, s32 c, s32 d);
s32 dbscanPop(DbScanRec *out);
void debrisClear(void);
void func_80164EA0(void);
void debrisDraw(s32 a, s32 b);
void func_8016679C(void);
s32 func_801668E0(s32 unused, s32 i);
s32 func_80166B20(char *name, s32 *size);
s32 fileioSeek(s32 fd, s32 off, s32 whence);
s32 fileioSeekToFile(char *name);
s32 fileioReadFileAsync(s32 fd, void *buf, s32 size);
s32 fileioAsyncReadCompleted(void);
void fileioInit(s32 a, s32 b);
char *fileioFormatName(char *buf, char *name);
void func_80166E34(void);
s32 fontPrintCenteredXY(s32 font, s32 x, s32 y, char *text);
void fontSetColor(s32 i, s32 r, s32 g, s32 b);
void fontPrintXY(s32 font, s16 x, s16 y, char *text);
s32 func_80167620(s32 font, s32 x, s32 y, char *text, s32 e);
u16 Load4BitClut(u_long *clut, s32 x, s32 y);
void hdpSetPlane(s16 *normal, s32 d, u8 unkD, u16 unkE);
void hdpTestPlane(Car *car, s32 *pos, HdpPoints *hp);
void func_8016A390(void *p);
void func_8016A630(void);
s32 func_8016C0A4(s32 i, s32 j);
void func_8016C0CC(s32 i, s32 j, s32 v);
void animClearList(void);
void animRegister(Anim *a);
void animStepLoop(Anim *a);
void renderFlipFrame(void);
void func_8016F064(void);
void mathMulVec(MATRIX *m, VECTOR *in, VECTOR *out);
void mathMulTransVec(MATRIX *m, VECTOR *in, VECTOR *out);
void mathMulVec2(MATRIX *m, VECTOR *in, VECTOR *out);
void mathNormalizeVec(VECTOR *in, VECTOR *out);
void memCopyWords(s32 *dst, s32 *src, s32 n);
void func_801719F8(void);
s32 timerGetFrameTicks(void);
extern ClutDef D_801ECA18[15];
ClutAnim *clutAnimFreeSlot(void);
void gpuStoreImageLine(void *p, s32 x, s32 y, s32 w);
s32 fontStringWidth(s32 font, char *text);
s32 fontPrint(s32 font, char *text);
s32 func_80167698(s32 font, char *text, s32);
extern DebrisChunk D_801F2360[8];
void csSetDrawEnable(Car *cs, s32 on);
void func_80165438(s32 a, Slot218 *s, s32 b);
extern Cs D_801ECD60[128];
void csReset(Car *cs);
extern char D_800F50A0[], D_800F50D4[], D_800F5370[];
extern Anim *D_801F35B8[100];
extern s32 D_801F3208[9][9];
extern s32 D_801F2E40[4];
extern HdpKindFn D_801F3188[16];
extern GsIMAGE D_801CC6F0;
extern FontSprite D_801BC188[];
void func_8016F088(s32);
void func_80166E90(void);
extern char D_801C3628[8];
void timIntoVRAM2(u_long *tim);
void animPickPeriod(Anim *a, s32 on);
void animControl(void *p, s32 mode);
extern LightEnv D_801F37C8[5];
void grutilsUvBounds(u8 *uv, u16 *x0, u16 *y0, u16 *x1, u16 *y1);
s32 fileioReadFile(s32 fd, void *buf, s32 size);
u32 bitmapParseContainer2(u32 *data);
static inline s32 animStepsAtTrigger(AnimSteps *s);
void animStepPingPong(Anim *a);
void animStepRandom(Anim *a);
void animStepWeightedRandom(Anim *a);
void animUpdateOne(Anim *a);
void animUpdateAll(void);
void lightSetEnvDirection(s32 env, s32 l, s16 az, s16 el);
s32 grutilsParseSpriteRects(SpriteSource *source, SpriteRect *rec, s32 requested);

/* ---- view.c ---- */
void func_8017935C(Vec3 *pos, s32 i);
void func_801794E4(Vec3 *pos, s32 i);
void viewSetBgColor(s32 r, s32 g, s32 b);
void viewGetCentre(s32 i, s32 *x, s32 *y);
s32 viewGetProjH(s32 i);
void viewGetDisplaySize(s32 *w, s32 *h);
void memCopyWords2(s32 *dst, s32 *src, s32 n);
extern ViewMode D_801C2E34[];
extern Car *D_801C38F8[2];
extern View D_801F5090[];
extern ViewEnv *D_801C3900[2];
extern s32 D_801C30D4[3];
extern char D_800F5438[];
void viewLoadMode(s32 mode);
void viewCreate(ViewEnv *env, s32 mode, s32 i);

/* ---- cd_audio.c ---- */
void cdAudioReadyCallback(u8 intr, u8 *result);
void func_8017D234(void);
void func_8017D4BC(void);
extern void *D_800F5484[];
CdPlayer *cdPlayerBaseCtor(CdPlayer *p);
void cdAudioRestart(s32);
s32 func_8017CD30(s32 mode, u_char *result);
void cdAudioVSyncPoll(void);

/* ---- game_a.c ---- */
void func_800F7E84(U58 *p);
void func_800FF868(UDEC *p);
void func_801122D0(U1122D0 *p);
void func_801143B0(void);
void func_8011A1D4(void);
void func_8011B918(u8 v, s32 i);
void func_8011FE2C(void);
void func_801251C0(void *a, void *b);
void func_8012538C(void *a, void *b);
void func_8012A120(s32 **tab, s32 i, s32 *p, s32 v);
void func_80125420(VECTOR *out, void *a);
void func_80125214(VECTOR *in, void *b);
void func_80125130(VECTOR *in, VECTOR *out);
void func_801253F4(void *b, VECTOR *in);
extern Unk3798 *D_801C3798[2];
void func_800F7EA8(U58 *p);
void func_8011ADE4(void);
s32 func_80100CBC(UDEC *p);

/* ---- engine_sfx.c ---- */
s32 func_8017D580(s32 id);
extern SfxSlot D_801C310C[24];

/* ---- vram.c ---- */
void bitmapSetupStorage(void);
s32 bitmapIsFreeXY(s32 x, s32 y);
void bitmapMarkUsed(s32 y, s32 x);
s32 bitmapParseContainer(u32 *data, s32 flag);
void *func_8016CE50(void);
void *func_80132F8C(void);
void *func_80132F98(void);
s32 vramUploadClut(s32 w, s32 h, u_long *img, s32 col, s32 row);

/* ---- timer.c ---- */
u32 timerGetFrameUsec(void);
void func_80178A8C(void);
s32 timerTicsToFrameRate(s32 tics);
void func_80178CB0(void);
extern u32 D_801F508C;
extern u32 D_801C2DE4, D_801C2DE8;
u32 GetCurTics(void);

/* ---- engine_c.c ---- */
void func_801798E0(s32 *p, s32 v);
void func_80179B68(Anim *a, s32 b, s32 c, s32 d);
void func_80179C1C(Anim *a, s32 b, s32 c, s32 d);
void func_8017A54C(void);
void func_80179F30(Anim *a, s32);
void func_8017A458(Anim *a, u8);
void func_801799C0(Anim *a, s32);
void func_80179BC0(Anim *a, s32);
void func_80179904(s32 *p, s32 v);

/* ---- movie.c ---- */

void movieStrKickCd(CdlLOC *loc);
extern char D_800F3830[];
void func_80166D2C(u32, char *);
extern DECENV D_801CB960;
void func_8012E380(void);
void movieBuffersInit(DECENV *dec, u8 id, s32 x, s32 y, s32 x2, s32 y2, s32 x3, s32 y3);
void movieStrInit(CdlLOC *loc, void (*callback)());
s32 movieStrNextVlc(DECENV *dec, u32 end);
void movieStrSync(DECENV *dec, s32 mode);
void movieStrCallback(void);
s32 moviePlay(char *name, s32 (*func)(s32, u32, s32), u8 loop, u8 rgb24, u32 end, s32 x, s32 y, s32 x2, s32 y2, s32 x3, s32 y3, DISPENV *disp, u8 *id);

/* ---- game_main.c ---- */
void func_80138368(void);
s32 func_8013A9CC(void);
extern s32 D_801B379C[];
extern u8 D_801B3964;
char *func_80136C10(void);
extern char D_800F3BF4[], D_800F3C18[], D_800F3C40[];
void timIntoVRAM(u_long *tim);
u32 shellTextureInit(u32 *data);

/* ---- link_packet.c ---- */
void func_8012D78C(void);
extern u8 D_8018459C[];
void func_8012D1AC(void *, s32);

/* ---- engine_interp.c ---- */
s32 func_80176CBC(s32 a, s32 b, s32 t);
s32 func_80176CF0(s32, s32, s32, s32);

/* ---- other ---- */

extern u_long StCdIntrFlag; /* libcd */

/* ---- engine_b.c ---- */
s32 hdpIsPtInSphere(s32 *p, s32 r, s32 *c);
void hdpPush(void *hit, Vec3 *pos, u32 type, u8 unk2, s32 shift);
void hdpTestSphereBands(HdpBands *node, HdpProbe *pr);

ClutDef *clutAnimFindDef(s32 id, s32 sub);

/* engine_hdp.cpp, engine_anim.cpp, engine_math.cpp: set-up of the hand-written hdp walkers */
void hdpInitKindTable(HdpKindFn *table);
void hdpInitKindTable2(HdpKindFn *table);
void hdpInitKindTable3(HdpKindFn *table);
void hdpKind0(void); void hdpKind1(void); void hdpKind2(void); void hdpKind3(void);
void hdpKind4(void); void hdpKind5(void); void hdpKind6(void); void hdpKind7(void);
void hdpKind8(void); void hdpKind9(void); void hdpKind10(void); void hdpKind11(void);
void hdpKind12(void); void hdpKind13(void); void hdpKind14(void); void hdpKind15(void);
void hdp2Kind0(void); void hdp2Kind1(void); void hdp2Kind2(void); void hdp2Kind3(void);
void hdp2Kind4(void); void hdp2Kind5(void); void hdp2Kind6(void); void hdp2Kind7(void);
void hdp2Kind8(void); void hdp2Kind9(void); void hdp2Kind10(void); void hdp2Kind11(void);
void hdp2Kind12(void); void hdp2Kind13(void); void hdp2Kind14(void); void hdp2Kind15(void);
void hdp3Kind0(void); void hdp3Kind1(void); void hdp3Kind2(void); void hdp3Kind3(void);
void hdp3Kind4(void); void hdp3Kind5(void); void hdp3Kind6(void); void hdp3Kind7(void);
void hdp3Kind8(void); void hdp3Kind9(void); void hdp3Kind10(void); void hdp3Kind11(void);
void hdp3Kind12(void); void hdp3Kind13(void); void hdp3Kind14(void); void hdp3Kind15(void);
void func_80147724(Player *car);
void func_80147764(Player *car, s32 frames);
void screenDisplayImage(s32 right, u_long *tim, s32 x, s32 y);

#ifdef __cplusplus
}
#endif

#endif /* MAIN_H */
