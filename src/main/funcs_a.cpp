#include "funcs_a.h"

extern "C"
{

void func_800F012C(Prim *p, s32 color)
{
    s32 code = ((s8 *)p)[0x37];

    *(s32 *)&p->pad34[0] = color;
    ((u8 *)p)[0x37] = code;
}

void func_800F013C(Prim *p, s32 v)
{
    p->w44 = v;
}

void func_800F0144(Prim *p, s32 v)
{
    p->w48 = v;
}

void func_800F014C(Prim *p, s32 v)
{
    p->w4C = v;
}

#ifdef NON_MATCHING
void func_800F0154(Prim *p, s32 i, Vec3 *pos)
{
    s32 *q = (s32 *)((s32)p + i * 12);
    s32 x = pos->vx;
    s32 y = pos->vy;

    q[1] = x;
    x = pos->vz;
    q[2] = y;
    q[3] = x;
}
#else
INCLUDE_ASM("asm/main/nonmatchings/funcs_a", func_800F0154);
#endif

void func_800F0180(Prim *p, s32 a, s32 b, s32 c)
{
    p->w04 = a;
    p->w08 = b;
    p->w0C = c;
}

void func_800F0190(Prim *p, s32 a, s32 b, s32 c)
{
    p->w10 = a;
    p->w14 = b;
    p->w18 = c;
}

void func_800F01A0(Prim *p, s32 a, s32 b, s32 c)
{
    p->w1C = a;
    p->w20 = b;
    p->w24 = c;
}

void func_800F01B0(Prim *p, s32 a, s32 b, s32 c)
{
    p->w28 = a;
    p->w2C = b;
    p->w30 = c;
}

void func_800F01C0(Prim *p, u16 a, u16 b)
{
    p->h3A = b;
    p->h3E = a;
}

void func_800F01CC(Prim *p, s32 v)
{
    p->b0 = (p->b0 & 0xF1) | ((v & 7) << 1);
}

void func_800F01E8(Prim *p, s32 unused, s32 v)
{
    p->h2 = (p->h2 & 0xF01F) | ((v & 0x7F) << 5);
}

#ifdef NON_MATCHING
void func_800F0204(Prim *p, s32 on)
{
    s32 flags = p->h36;
    s32 r = flags & 0xFEFF;

    if (on)
    {
        r = flags | 0x100;
    }
    p->h36 = r;
}
#else
INCLUDE_ASM("asm/main/nonmatchings/funcs_a", func_800F0204);
#endif

#ifdef NON_MATCHING
void func_800F0220(Prim *p, s32 on)
{
    s32 flags = p->h36;
    s32 r = flags & 0xFDFF;

    if (on)
    {
        r = flags | 0x200;
    }
    p->h36 = r;
}
#else
INCLUDE_ASM("asm/main/nonmatchings/funcs_a", func_800F0220);
#endif

void func_800F023C(Prim *p, u8 a, u8 b)
{
    p->b38 = a;
    p->b39 = b;
}

void func_800F0248(Prim *p, u8 a, u8 b)
{
    p->b3C = a;
    p->b3D = b;
}

void func_800F0254(Prim *p, u8 a, u8 b)
{
    p->b40 = a;
    p->b41 = b;
}

void func_800F0260(Prim *p, u8 a, u8 b)
{
    p->b42 = a;
    p->b43 = b;
}

#ifdef NON_MATCHING
/* the texture's rectangle, as the four corners' u and v */
void func_800F026C(Prim *p, u8 x, u8 y, s32 w, s32 h)
{
    p->b38 = x;
    p->b39 = y;
    p->b3C = x + w;
    p->b3D = y;
    p->b40 = x + w;
    p->b41 = y + h;
    p->b42 = x;
    p->b43 = y + h;
}
#else
INCLUDE_ASM("asm/main/nonmatchings/funcs_a", func_800F026C);
#endif

} /* extern "C" */
