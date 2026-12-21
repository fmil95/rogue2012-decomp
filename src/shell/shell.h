#ifndef SHELL_H
#define SHELL_H

#include "game.h"

/* SHELL.BIN: types, prototypes and external globals */

#ifdef __cplusplus
extern "C" {
#endif

/* options edited in the options menu */
typedef struct Options {
    u8 difficulty;
    u8 music;
    u8 sfx;
    u8 unk3;
    u8 cheat[4];   /* infinite jump, infinite turbo, double pickups, increased armor */
    u8 ctrl[2];    /* controller layout of each pad */
    u8 bonus[2];   /* bonus levels unlocked */
    u8 cars[5];    /* bonus cars unlocked */
} Options;

/* game setup shared with the main executable */
typedef struct Setup {
    u8 mode;
    u8 unk1;
    u8 unk2[2];
    u8 level;
    u8 unk5;
    u8 unk6;
    u8 link; /* link cable game */
    u8 unk8[4];
    u8 car[3];
    u8 boss;
} Setup;

/* packet sent to the other console in a link game */
typedef struct LinkMsg {
    u32 unk0 : 8;
    u32 type : 8;
    u32 level : 8;
    u32 unk3 : 8;
} LinkMsg;

extern s32 D_8013B1FC;
extern s32 D_801B394C[5]; /* menu stack */
extern Setup D_801B3960;
extern void *D_801B39B0[];
extern s32 D_801C3470;
extern s32 D_801C34FC; /* menu stack depth */
extern s32 D_801C3504;
extern s32 D_801C3508;
extern s32 D_801C36C0; /* music volume */
extern s32 D_801C36CC; /* sfx volume */
extern s32 D_801C36D8; /* volume range */
extern s32 D_801C36DC;

void func_8012D1AC(LinkMsg *, s32);
void *func_80132F8C(void);
void func_80133658(void);
void func_80133808(s32);
s32 func_80133934(s32);
s32 func_80133958(s32);
void func_801351F4(s32);
void func_80136840(void);
void func_80138370(s32, void *, s32, s32);
void func_8013841C(void *, const char *, void **);
void func_80139FC4(s32);
void func_8013AF34(s32);
void func_8013B28C(const char *, s32, s32, s32 *);
u8 func_8013B584(void);
u8 func_8013B594(void);
void func_8013BDCC(s32, s32, s32);
void func_8013BED8(s32, s32);
void func_8013C120(s32, s32, const char *);
s32 sprintf(char *, const char *, ...);
void func_8015BF70(s32);
void func_8015C008(s32);
void func_8015C66C(s32);
void func_8015C838(s32);
void func_8015EBDC(s32);
void func_8015FB80(s32, s16, s16);
s32 func_80166D2C(void *, const char *);
void func_80167020(s32, s32, s32, const char *);
void func_80167088(s32, s32, s32, s32);
void func_80167104(s32);
void func_80167228(s32, s32, s32, const char *);
u8 func_8016B6DC(s32, s32);
void func_8016BB58(void);
void func_8016BB9C(void);
void func_8016BD94(s32, s32);
s32 func_8016BDC0(s32);
u8 func_8016BF3C(s32);
void func_8016C070(s32, s32);
s32 *func_8016C088(s32);
s32 func_8016C10C(s32);
void func_8017DE0C(void);

s32 func_801F5A0C(void *buf, Options *opt);
void func_801F6BCC(s32 db, s32 *ys, s32 pad, void *buf);
s32 func_801F7004(s32 *idx, char *pw, s32 *codes);
void func_801F7190(Options *opt);
void func_801F74E4(void *buf, s32 db, s32 pad);
void func_801F7994(s32 db, void *buf, s32 pad);
void func_801F7B34(s32 db, void *buf, s32 pad);
s32 func_801F804C(s32 pad);
s32 func_801F8420(s32 pad, s32 *py, s32 *ys, const char **items);
void func_801F8858(void);
void func_801F8988(void);
s32 func_801F8C50(s32 n, s32 pad);

extern const char D_801F571C[];

#ifdef __cplusplus
}
#endif

#endif /* SHELL_H */
