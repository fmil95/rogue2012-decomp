#ifndef LINK_SESSION_H
#define LINK_SESSION_H

/* link_session.cpp: link cable: open, handshake, checksummed packets */
#include "main.h"

#ifdef __cplusplus
extern "C"
{
#endif

/* in this order, by address: the file lays its variables out in the order of their first declaration */
extern s32 D_801C32E0;
extern s32 D_801C32E4;
extern s32 D_801C32E8;
extern s32 D_801C32EC;
extern u32 D_801C32F0;
extern s32 D_801C32F4;
extern s32 D_801C32F8;
extern s32 D_801C32FC;
extern s32 D_801C3300;
extern s32 D_801C3304;

s32 func_8012CF24(void);
s32 func_8012CF84(void);
s32 func_8012D058(void);
void func_8012D130(void);
s32 func_8012D1AC(void *buf, s32 len);
s32 func_8012D290(u8 *buf, s32 len);
void func_8012D3D0(void);

#ifdef __cplusplus
}
#endif

#endif /* LINK_SESSION_H */
