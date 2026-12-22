#ifndef LINK_EVENTS_H
#define LINK_EVENTS_H

/* link_events.cpp: link cable: pickup and object events */
#include "main.h"

typedef struct UCar8
{
    u8 pad0[8];
    Obj *unk8;
} UCar8;

typedef struct ObjRec18
{
    s32 unk0;
    u8 unk4;
    u8 pad5[3];
    Obj *obj;  /* 0x08 */
    Vec3 pos;  /* 0x0C */
} ObjRec18;

typedef union Rec4C
{
    u8 unk0;
    s32 word;
} Rec4C;

#ifdef __cplusplus
extern "C"
{
#endif

void func_8012E3AC(void);
void func_8012E484(Obj *o, Vec3 *pos);
s32 func_8012E544(Vec3 *pos, Vec3 *out, s32 far, s32 small);
s32 func_8012E738(Vec3 *pos);
void func_8012E7D4(void);
void func_8012E9C0(ObjRec18 *r, Obj *o, Vec3 *pos);
void func_8012EA50(ObjRec18 *r, void *b, void *c, s32 kind);
u8 func_8012EAEC(UCar8 *p);
void func_8012EB08(s32 i);
void func_8012EB68(Player *p, Car *cs, s32 who, s32 kind, GamePath *path, s32 e);

#ifdef __cplusplus
}
#endif

#endif /* LINK_EVENTS_H */
