#ifndef CD_PLAYER_H
#define CD_PLAYER_H

/* cd_player.cpp: base class of the CD player */
#include "main.h"

#ifdef __cplusplus
extern "C"
{
#endif

extern const CdVEntry D_800F54F4[5]; /* its function table */

void func_8017D4BC(void);
CdPlayer *cdPlayerBaseCtor(CdPlayer *p);
void func_8017D4E4(void);

#ifdef __cplusplus
}
#endif

#endif /* CD_PLAYER_H */
