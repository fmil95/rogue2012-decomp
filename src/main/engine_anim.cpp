#include "engine_anim.h"
#include "model_walk.h"
#include "sdk.h"

extern "C"
{

#ifdef PLATFORM_PC
PadRec D_801BC218[4]; /* func_8016B614 clears four */
#else
PadRec D_801BC218[2];
#endif
u32 *D_801C3650;

static s32 D_801C3888;
static s32 D_801C388C;
static s32 D_801C3890;
static s32 D_801C3894;
static s32 D_801C3898;
static s32 D_801C389C;
static s32 D_801C38A0;
static s32 D_801C38A4;
static s32 D_801C38A8;
static s32 D_801C38AC;
static s32 D_801C38B0;
static u8 D_801C38B4[4];
static u8 D_801C38B8;
#ifdef PLATFORM_PC
/* the cars that no one plays have player -1, and what is around the array makes that controller 0 */
#define PAD_OF(player) ((u32)(player) < 4 ? D_801C38B4[player] : 0)
#else
#define PAD_OF(player) D_801C38B4[player]
#endif
static s32 D_801C38BC[2];
static s32 D_801C38C4[2];
static s32 D_801C38CC[2];
static s32 D_801C38D4;
static s32 D_801F3208[4][9];
static s32 D_801F3298[4];

/* the second walker's handler for each of the 16 node kinds. They are labels in
 * hdp_walk2.s; the kinds it does not handle share an address */
void hdpInitKindTable2(HdpKindFn *table)
{
#ifndef PLATFORM_PC /* only the asm walkers use the tables */
    table[0] = hdp2Kind0;
    table[1] = hdp2Kind1;
    table[2] = hdp2Kind2;
    table[3] = hdp2Kind3;
    table[4] = hdp2Kind4;
    table[5] = hdp2Kind5;
    table[6] = hdp2Kind6;
    table[7] = hdp2Kind7;
    table[8] = hdp2Kind8;
    table[9] = hdp2Kind9;
    table[10] = hdp2Kind10;
    table[11] = hdp2Kind11;
    table[12] = hdp2Kind12;
    table[13] = hdp2Kind13;
    table[14] = hdp2Kind14;
    table[15] = hdp2Kind15;
#endif
}

void func_8016B1F0(s32 *p)
{
    if (p != 0)
    {
        D_801C3888 = *p++;
        D_801C388C = *p++;
        D_801C3890 = *p++;
        D_801C3894 = *p++;
        D_801C3898 = *p++;
        D_801C389C = *p++;
        D_801C38A0 = *p++;
        D_801C3650 = (u32 *)p;
        D_801C38A4 = D_801C3894 / D_801C38A0;
        D_801C38A8 = D_801C3898 / D_801C38A0;
        D_801C38AC = D_801C389C / D_801C38A0;
        D_801C38B0 = D_801C38A4 * D_801C38A8;
    }
    else
    {
        D_801C3650 = 0;
    }
}

/* is the bit of cell (x, y, z) clear? */
s32 func_8016B320(s32 x, s32 y, s32 z)
{
    s32 n = z * D_801C38B0 + y * D_801C38A4 + x;

    return (D_801C3650[n >> 5] & (1 << (n & 31))) == 0;
}

s32 func_8016B374(s32 x, s32 y, s32 z)
{
    if (D_801C3650 != 0)
    {
        if (x > D_801C3888 && x < D_801C3888 + D_801C3894 && y > D_801C388C && y < D_801C388C + D_801C3898 &&
            z > D_801C3890 && z < D_801C3890 + D_801C389C)
        {
            x -= D_801C3888;
            y -= D_801C388C;
            z -= D_801C3890;
            return func_8016B320(x / D_801C38A0, y / D_801C38A0, z / D_801C38A0);
        }
        return 0;
    }
    return 0;
}

void func_8016B4CC(Rec12 *p, s32 n, s32 *last)
{
    s32 i;

    for (i = 0; i < n; i++)
    {
        p[i].unk0 = 0;
        p[i].unk8 = -1;
        p[i].unk4 = -1;
    }
    *last = -1;
}

void func_8016B504(Rec12 *p, s32 i, s32 *head)
{
    Rec12 *e = p + i;

    if (!e->unk0)
    {
        if (*head != -1)
        {
            p[*head].unk4 = i;
            e->unk8 = *head;
            e->unk4 = -1;
            *head = i;
        }
        else
        {
            *head = i;
        }
        e->unk0 = 1;
    }
}

/* take entry i out of the list of the used ones */
void func_8016B574(Rec12 *p, s32 i, s32 *head)
{
    Rec12 *q = &p[i];

    if (q->unk0 == 1)
    {
        s32 next = q->unk8;

        if (next != -1)
        {
            p[next].unk4 = q->unk4;
        }
        if (i == *head)
        {
            *head = q->unk8;
        }
        else
        {
            p[q->unk4].unk8 = q->unk8;
        }
        q->unk8 = -1;
        q->unk4 = -1;
        q->unk0 = 0;
    }
}

static inline void matSet(s32 *w)
{
    s32 j;

    for (j = 0; j < 9; j++)
    {
        w[j] = 0;
    }
}
void func_8016B614(void)
{
    s32 i, k;

    for (i = 0;; i++)
    {
        if (i >= 4)
        {
            break;
        }
        matSet(D_801BC218[i].w);
    }
    func_8016C150(D_801BC218, &D_801BC218[1]);
    func_80162000();
    D_801C38D4 = 1;
    for (k = 0;; k++)
    {
        s32 j;

        if (k >= 4)
        {
            break;
        }
        D_801F3298[k] = 0;
        for (j = 0; j < 9; j++)
        {
            D_801F3208[k][j] = j;
        }
    }
}

u8 func_8016B6DC(s32 button, s32 v)
{
    PadRec *p;

    if (v == 5)
    {
        s32 either = 0;

        if (func_8016B6DC(button, 0))
        {
            either = 1;
        }
        else if (func_8016B6DC(button, 1))
        {
            either = 1;
        }
        return either;
    }
    if (D_801C38D4 == 0)
    {
        return 0;
    }
    if (!func_8016C10C(v))
    {
        return 0;
    }
    if (D_801C38B8 == 1)
    {
        v = PAD_OF(v);
    }
    if (D_801C38B8 == 0)
    {
        s32 analog;

        if (D_801C38CC[v])
        {
            return 0;
        }
        analog = 0;
        if (func_8016BDC0(v) == 5)
        {
            goto set;
        }
        if (func_8016BDC0(v) == 7)
        {
        set:
            analog = 1;
        }
        if (analog)
        {
            if (func_8016B9B8(button, v))
            {
                D_801C38CC[v] = 1;
                return 1;
            }
        }
    }
    else if (D_801F3298[v])
    {
        s32 k = -1;

        switch (button)
        {
        case 0x1:
            k = 0;
            break;
        case 0x2:
            k = 1;
            break;
        case 0x4:
            k = 2;
            break;
        case 0x8:
            k = 3;
            break;
        case 0x10:
            k = 4;
            break;
        case 0x20:
            k = 5;
            break;
        case 0x40:
            k = 6;
            break;
        case 0x80:
            k = 7;
            break;
        }
        if (k >= 0)
        {
            s32 i = 0;
            s32 look = 1;

            for (; i < 8 && look; i++)
            {
                if (D_801F3208[v][i] == k)
                {
                    button = 1 << i;
                    look = 0;
                }
            }
        }
    }
    p = &D_801BC218[v];
    if (p->b[0])
    {
        return 0;
    }
    if (~(p->b[2] << 8 | p->b[3]) & button)
    {
        if (D_801C38B8 == 0)
        {
            D_801C38CC[v] = 1;
        }
        return 1;
    }
    return 0;
}

s32 func_8016B9B8(s32 button, s32 pad)
{
    s32 r = 0;
    s32 rx = 128 - func_8016BE78(2, pad);
    s32 ry = 128 - func_8016BE78(3, pad);
    s32 lx = 128 - func_8016BE78(0, pad);
    s32 ly = 128 - func_8016BE78(1, pad);

    switch (button)
    {
    case 0x8000:
        if (rx > 120)
        {
            r = 1;
        }
        break;
    case 0x2000:
        if (rx < -120)
        {
            r = 1;
        }
        break;
    case 0x1000:
        if (ry > 120)
        {
            r = 1;
        }
        break;
    case 0x4000:
        if (ry < -120)
        {
            r = 1;
        }
        break;
    case 0x80:
        if (lx > 120)
        {
            r = 1;
        }
        break;
    case 0x20:
        if (lx < -120)
        {
            r = 1;
        }
        break;
    case 0x10:
        if (ly > 120)
        {
            r = 1;
        }
        break;
    case 0x40:
        if (ly < -120)
        {
            r = 1;
        }
        break;
    }
    return r;
}

void func_8016BB58(void)
{
    for (s32 i = 0; i < 2; i++)
    {
        PadRec *p = &D_801BC218[i];

        for (s32 j = 0; j < 9; j++)
        {
            p->w[j] = 0;
        }
    }
}

void func_8016BB9C(void)
{
    s32 i;

    if (D_801C38B8 == 0)
    {
        VSync(0);
        for (i = 0; i < 2; i++)
        {
            if ((u8)func_8016BF3C(i))
            {
                if (D_801C38CC[i] != 0)
                {
                    D_801C38C4[i]++;
                    if (D_801C38C4[i] > D_801C38BC[i])
                    {
                        D_801C38BC[i] = 8;
                        D_801C38C4[i] = 0;
                    }
                }
                else
                {
                    D_801C38BC[i] = 16;
                    D_801C38C4[i] = 0;
                }
            }
            else
            {
                D_801C38CC[i] = 0;
                D_801C38BC[i] = 16;
                D_801C38C4[i] = 0;
            }
        }
    }
}

void func_8016BCB4(s32 w, s32 player)
{
    s32 i;

    player = D_801C38B4[player];
    i = player * 9;
    {
        s32 *p = D_801BC218[0].w + i;
        *p = w;
    }
}

void func_8016BCEC(s32 w, s32 player)
{
    s32 i;

    player = D_801C38B4[player];
    i = player * 9;
    {
        s32 *p = &D_801BC218[0].w[1] + i;
        *p = w;
    }
}

s32 func_8016BD24(s32 i)
{
    s32 *p = &D_801BC218[D_801C38B4[i]].w[0];

    return *p;
}

s32 func_8016BD5C(s32 i)
{
    s32 *p = &D_801BC218[D_801C38B4[i]].w[1];

    return *p;
}

void func_8016BD94(s32 i, u8 v)
{
    D_801C38B4[i] = v;
}

s32 func_8016BDA8(s32 i)
{
    return PAD_OF(i) < 2;
}

/* the type of the controller */
s32 func_8016BDC0(s32 i)
{
    PadRec *p;

    if (D_801C38B8 == 1)
    {
        i = D_801C38B4[i];
    }
    p = &D_801BC218[i];
    return p->b[1] >> 4;
}

void func_8016BE08(s32 on)
{
    s32 i;

    if (!(D_801C38B8 = on))
    {
        for (i = 0; i < 2; i++)
        {
            D_801C38CC[i] = 0;
            D_801C38BC[i] = 16;
            D_801C38C4[i] = 0;
        }
    }
}

s32 func_8016BE60(s32 i)
{
    return D_801C38B4[i];
}

u8 func_8016BE78(s16 axis, s16 p)
{
    PadRec *r;

    if (D_801C38B8 == 1)
    {
        p = D_801C38B4[p];
    }
    r = &D_801BC218[p];
    switch (axis)
    {
    case 0:
        return r->b[4];
    case 1:
        return r->b[5];
    case 2:
        return r->b[6];
    case 3:
        return r->b[7];
    }
    return 80;
}

s32 func_8016BF3C(s32 i)
{
    PadRec *r;
    s32 k;

    if (func_8016C10C(i) != 0)
    {
        if (D_801C38B8 == 1)
        {
            i = D_801C38B4[i];
        }
        r = &D_801BC218[i];
        if (~(r->b[2] << 8 | r->b[3]) & 0xFFFF)
        {
            return 1;
        }
        if (func_8016BDC0(i) == 5 || func_8016BDC0(i) == 7)
        {
            for (k = 0; k < 4; k++)
            {
                if (ABS(128 - *(k + &r->b[4])) > 120)
                {
                    return 1;
                }
            }
        }
    }
    return 0;
}

void func_8016C064(s32 v)
{
    D_801C38D4 = v;
}

void func_8016C070(s32 v, s32 i)
{
    D_801F3298[i] = v;
}

s32 *func_8016C088(s32 i)
{
    return D_801F3208[i];
}

s32 func_8016C0A4(s32 i, s32 j)
{
    return D_801F3208[i][j];
}

void func_8016C0CC(s32 i, s32 j, s32 v)
{
    D_801F3208[i][j] = v;
}

s32 func_8016C0F0(s32 i)
{
    return D_801F3298[i];
}

/* a controller is connected */
s32 func_8016C10C(s32 i)
{
    if (D_801C38B8 == 1)
    {
        i = PAD_OF(i);
    }
    return D_801BC218[i].b[0] == 0;
}

} /* extern "C" */
