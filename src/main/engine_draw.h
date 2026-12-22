#ifndef ENGINE_DRAW_H
#define ENGINE_DRAW_H

/* engine_draw.cpp: SingleTrac engine (models, lights, CD files) */
#include "main.h"

#ifdef __cplusplus
extern "C"
{
#endif

void func_8016679C(void *ot, void *spad);
void func_801667BC(s32 i);
s32 func_801668B0(s32 fd);
s32 func_801668E0(s32 unused, s32 i);
s32 func_80166908(u8 *buf, char *name);
void func_801669B4(s32 i);
s32 fileioOpenFile(char *name, s32 *size);
s32 func_80166B20(char *name, s32 *size);
s32 fileioSeek(s32 fd, s32 off, s32 whence);
s32 fileioSeekToFile(char *name);
s32 fileioReadFile(s32 fd, void *buf, s32 size);
s32 fileioReadFileAsync(s32 fd, void *buf, s32 size);
s32 fileioAsyncReadCompleted(void);
s32 func_80166D24(...);
s32 func_80166D2C(void *buf, char *name);
s32 func_80166DC0(char *out, char *name, s32 size);
void fileioInit(s32 a, s32 b);
s32 func_80166DF8(void);
char *fileioFormatName(char *buf, char *name);
void func_80166E34(void);
s32 func_80166E54(void);
void fileioWaitCdSync(void);

#ifdef __cplusplus
}
#endif

#endif /* ENGINE_DRAW_H */
