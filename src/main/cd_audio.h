#ifndef CD_AUDIO_H
#define CD_AUDIO_H

/* cd_audio.cpp: CD audio player */
#include "main.h"

typedef struct CdTrack
{
    s32 unk0;
    s32 track;
} CdTrack;

#define FROM_BCD(b) (((b) & 15) + ((b) >> 4) * 10)
#define TO_BCD(n)   (((n) / 10 << 4) | ((n) % 10))

#ifdef __cplusplus
extern "C"
{
#endif

extern const CdVEntry D_800F5484[6];

CdPlayer *cdAudioCtor(CdPlayer *p);
void func_8017CA2C(void);
void func_8017CA60(CdPlayer *p, s32 track);
s32 func_8017CAA4(CdTrack *t, s32 n, s32 from, s32 len);
void *func_8017CC14(s32 a, void *b);
s32 func_8017CC78(CdPlayer *p, s32 v);
s32 func_8017CD30(s32 mode, u_char *result);
void func_8017CD50(void *unused, s32 a, s32 b);
void func_8017CE00(void *unused, s32 a, s32 b);
void cdAudioReadyCallback(u8 intr, u8 *result);
void cdAudioVSyncPoll(void);
void cdAudioRestart(s32);
void func_8017D090(CdlLOC *l, CdlLOC *n);
void func_8017D234(void);
void func_8017D23C(void);
s32 func_8017D248(void);
s32 func_8017D254(void);
s32 func_8017D260(void);

#ifdef __cplusplus
}
#endif

#endif /* CD_AUDIO_H */
