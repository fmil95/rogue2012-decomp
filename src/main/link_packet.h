#ifndef LINK_PACKET_H
#define LINK_PACKET_H

/* link_packet.cpp: link cable: the packet of each frame */
#include "main.h"

typedef struct LinkPacket
{
    union
    {
        s32 word;
        struct
        {
            u32 unk0 : 8;
            u32 player : 2;
            u32 weapon : 4;
            u32 armed : 1;
            u32 active : 1;
            u32 flag16 : 1;
            u32 flag17 : 1;
            u32 flag18 : 1;
            u32 flag19 : 1;
            u32 unk20 : 2;
            u32 eventB : 1;
            u32 eventA : 1;
            u32 arg : 8;
        } f;
    } hdr;
    s32 pads[2];
    Vec3 pos;
    s16 rz;
    s16 rx;
    s16 ry;
    s16 health;
} LinkPacket;

#ifdef __cplusplus
extern "C"
{
#endif

s32 func_8012D45C(void);
void func_8012D78C(void);
void func_8012D7B8(s32 a, s32 b, s32 c, s32 d);
void func_8012D80C(void);
void func_8012DA78(s32 i);
void func_8012DAC4(s32 id, s32 on);
s32 func_8012DB48(s32 v);
void func_8012DB5C(void);
void func_8012DB84(void);
s32 func_8012DB94(void);
void func_8012DBA0(void);
s32 func_8012DBB0(void);
void func_8012DBBC(void);
void func_8012DBF8(s32 v);
void func_8012DC04(s32 v);

#ifdef __cplusplus
}
#endif

#endif /* LINK_PACKET_H */
