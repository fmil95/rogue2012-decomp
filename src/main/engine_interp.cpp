#include "engine_interp.h"
#include "timer.h"

extern "C"
{

static s16 D_801C38F0;
static InterpState D_801F4D08[32];

/* between two angles, the short way round */
s32 func_80176C1C(s32 a, s32 b, s32 t)
{
    s32 d = b - a;
    s32 r;

    mathBoundAngle(&d);
    if ((a > 0x400 && b < -0x400) || (a < -0x400 && b > 0x400))
    {
        b = a + d;
    }
    r = func_80176CF0(d, a, b, t);
    mathBoundAngle(&r);
    return r;
}

s32 func_80176CBC(s32 a, s32 b, s32 t)
{
    return func_80176CF0(b - a, a, b, t);
}

/* did a step from from towards to go too far? */
static inline s32 stepPassed(s32 from, s32 to, s32 v)
{
    if (from < to)
    {
        return v > to;
    }
    return v < to;
}

s32 func_80176CF0(s32 v, s32 from, s32 to, s32 speed)
{
    s32 n = (s16)timerGetFrameTicks();
    s32 i, r;
    s32 d = 0;

    for (i = 0; i < n; i++)
    {
        d += v * speed;
    }
    r = from + d / 100;
    if (r == from)
    {
        if (r != to)
        {
            if (v > 0)
            {
                r++;
            }
            else
            {
                r--;
            }
        }
    }
    else if (stepPassed(from, to, r))
    {
        r = to;
    }
    return r;
}

void func_80176DCC(void)
{
    D_801C38F0 = 0;
}

/* only the registers differ: s and den swap v1/a0 */
#ifdef NON_MATCHING
static inline InterpState *interpNext(void)
{
    InterpState *s = D_801F4D08;

    return s + D_801C38F0;
}
static inline void interpBegin(InterpState *s, InterpVal *q, s32 v)
{
    s32 num, den;

    s->p = q;
    s->unk4 = 0;
    s->unk18 = v;
    num = q->unk14 * 8;
    den = q->unk18 * 45;
    q->unk14 = q->unk18 = 0;
    s->unkC = den;
    s->unk10 = -den;
    s->unk8 = num % den;
    s->unk14 = num / den;
}
void func_80176DD8(s32 v, Interp *p)
{
    if (p->active == 0)
    {
        p->active = 1;
        interpBegin(interpNext(), &p->v, v);
        D_801C38F0++;
    }
}
#else
INCLUDE_ASM("asm/main/nonmatchings/engine_interp", func_80176DD8);
#endif

void func_80176E9C(s32 n)
{
    s32 i, k, sn, cs;
    InterpState *s;
    MATRIX *m;

    for (i = 0; i < D_801C38F0; i++)
    {
        s = &D_801F4D08[i];
        for (k = n; k != 0; k--)
        {
            s->unk4 += (u16)s->unk14;
            s->unk10 += s->unk8;
            if (s->unk10 >= 0)
            {
                s->unk10 -= s->unkC;
                s->unk4++;
            }
        }
        sn = rsin(s->unk4);
        cs = rcos(s->unk4);
        m = (MATRIX *)s->p;
        switch (s->unk18)
        {
        case 0:
            m->m[2][2] = cs;
            m->m[1][1] = m->m[2][2];
            m->m[1][2] = sn;
            m->m[2][1] = -m->m[1][2];
            break;
        case 1:
            m->m[2][2] = cs;
            m->m[0][0] = m->m[2][2];
            m->m[2][0] = sn;
            m->m[0][2] = -m->m[2][0];
            break;
        case 2:
            m->m[1][1] = cs;
            m->m[0][0] = m->m[1][1];
            m->m[0][1] = sn;
            m->m[1][0] = -m->m[0][1];
            break;
        case 3:
            m->m[2][2] = cs;
            m->m[1][1] = m->m[2][2];
            m->m[2][1] = sn;
            m->m[1][2] = -m->m[2][1];
            break;
        case 4:
            m->m[2][2] = cs;
            m->m[0][0] = m->m[2][2];
            m->m[0][2] = sn;
            m->m[2][0] = -m->m[0][2];
            break;
        case 5:
            m->m[1][1] = cs;
            m->m[0][0] = m->m[1][1];
            m->m[1][0] = sn;
            m->m[0][1] = -m->m[1][0];
            break;
        }
    }
}

} /* extern "C" */
