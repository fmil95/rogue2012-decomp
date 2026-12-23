#include "engine_render.h"
#include "engine_a.h"
#include "engine_font.h"
#include "engine_hdp.h"
#include "engine_hit.h"
#include "engine_math.h"
#include "main_b.h"
#include "model_walk.h"
#include "near_split.h"
#include "timer.h"
#include "view.h"

#ifdef PLATFORM_PC
#include "rt_tween.h"
#endif

extern "C"
{

s32 D_801C3654 = 4800;
s32 D_801C3658 = 4800;
RenderSpad *D_801C365C = (RenderSpad *)PSX_SPAD(0x1F800000);
s32 D_801C3660 = 0;
s32 D_801C3664 = 1;
s32 D_801C3668 = 0;
RenderSpad *D_801C366C = (RenderSpad *)PSX_SPAD(0x1F800000);

#ifdef PLATFORM_PC
RenderLists rt_render_lists;
#else
u32 D_801BC2B8[1100];
LightRec D_801BD3E8[240];
LightRec D_801BE6A8[240];
MATRIX D_801BF968[150];
#endif
#ifdef PLATFORM_PC
s32 D_801C0C28[RENDER_MATRICES * 8]; /* one for each of the matrices */
#else
s32 D_801C0C28[1200];
#endif
#ifdef PLATFORM_PC
s32 D_801C1EE8[RENDER_MATRICES * 2]; /* and a pair of pointers for each */
#else
s32 D_801C1EE8[340];
#endif
HdpKindFn D_801C2438[16];
s32 D_801C3670;
s32 D_801C3674;
s32 D_801C3678;
s32 D_801C367C;
s32 D_801C3680;
u8 D_801C3684[4];    /* the renderer also reads the four flags as one word */

static s32 D_801C38D8;
static s32 D_801C38DC;
static Car *D_801C38E0;
static s32 D_801F3518[20];
static LightRec D_801F3568[4];
static Anim *D_801F35B8[100];

void func_8016CBE0(RenderFrame *f, Car *car, s32 near_)
{
    if (car->obj != 0)
    {
        D_801C3654 = D_801C3658;
        D_801C38DC = (s16)timerGetFrameTicks();
        func_8016D9A0(func_8017985C());
        if (D_801C3684[3] == 0)
        {
            D_801C3684[1] = 1;
        }
        *(s32 *)&D_801C366C->litEnd = D_801C3684[1];
        if (car->padE[0] == 0)
        {
            D_801C3684[1] = 0;
            return;
        }
        D_801C3684[1] = 0;
        *(s32 *)&D_801C366C->litEnd = 0;
        D_801C38D8 = D_801C366C->unk3C;
        SetDrawMode(&D_801C366C->plain, f->draw.dfe, f->draw.dtd, f->draw.tpage, &f->draw.tw);
        setDrawTPage(&D_801C366C->litMode, f->draw.dfe, f->draw.dtd, 0);
        D_801C366C->unk4C = D_801BC2B8;
        D_801C366C->unk88 = 0;
        D_801C366C->unk40 = 70;
        if (near_)
        {
            func_800F03B8(f, (ModelRec *)D_801BD3E8, D_801C38D8, D_801BF968, (MATRIX *)D_801C0C28);
            renderNearPolys(f, D_801BC2B8, D_801C366C->numNear);
        }
    }
}

void func_8016CD60(Car *cs)
{
    typedef struct
    {
        u8 pad[0x16];
        u16 lights;
    } AnimSpad;
    s32 n;

    D_801C3684[1] = 1;
    D_801C3684[0] = 1;
    D_801C3654 = D_801C3658;
    func_8016D9A0(func_8017985C());
    ((void (*)(Car *))func_8016EB48)(cs);
    n = ((AnimSpad *)PSX_SPAD(0x1F800000))->lights;
    D_801C3684[0] = 0;
    D_801C3684[1] = 0;
    D_801C38D8 = n;
    ((void (*)(LightRec *, s32, MATRIX *, s32 *))func_80166234)(D_801BD3E8, n, D_801BF968, D_801C0C28);
}

void func_8016CDEC(void)
{
    func_801685F8((s32)D_801BC2B8);
    func_8016A390(D_801BC2B8);
    hdpInitKindTable3(D_801C2438);
    D_801C3684[1] = 0;
    D_801C3684[0] = 0;
    D_801C3684[3] = 0;
    D_801C3668 = 0;
    D_801C38E0 = csAlloc();
    animClearList();
}

void *func_8016CE50(void)
{
    return D_801BC2B8;
}

void *func_8016CE5C(void)
{
    return D_801BF968;
}

void func_8016CE68(s32 v)
{
    D_801C3654 = D_801C3658 = v;
}

void func_8016CE78(s32 v)
{
    D_801C3684[2] = v;
}

s32 func_8016CE84(void)
{
    return D_801C3684[2];
}

void func_8016CE90(void)
{
    D_801C3684[3] = 1;
}

void animClearList(void)
{
    s32 i;

    D_801C3670 = 0;
    D_801C3674 = 0;
    for (i = 0; i < 100; i++)
    {
        D_801F35B8[i] = 0;
    }
}

void animUpdateAll(void)
{
    s32 i;
    Anim *a;

    if (D_801C3674 == 0)
    {
        return;
    }
    for (i = 0; i < D_801C3670; i++)
    {
        a = D_801F35B8[i];
        a->done[D_801C3664] = 0;
        if (a->done[D_801C3660] == 0)
        {
            if (a->mode == 0)
            {
                animStepLoop(a);
            }
            else if (a->mode == 1)
            {
                animStepPingPong(a);
            }
            else if (a->mode == 2)
            {
                animStepRandom(a);
            }
            else if (a->mode == 3)
            {
                animStepWeightedRandom(a);
            }
            a->done[D_801C3660] = 1;
        }
    }
}

void animRegister(Anim *a)
{
    s32 i;

    if (a == 0)
    {
        return;
    }
    if (D_801C3670 >= 100)
    {
        printf("Can't add: Limit of constant animations is execeeded \n");
        return;
    }
    for (i = 0; i < D_801C3670; i++)
    {
        if (D_801F35B8[i] == a)
        {
            return;
        }
    }
    D_801F35B8[D_801C3670] = a;
    D_801C3670++;
}

void func_8016D08C(void)
{
    D_801C3674 = 0;
}

void func_8016D098(void)
{
    D_801C3674 = 1;
}

void animUpdateOne(Anim *a)
{
    if (a->manual == 0)
    {
        a->done[D_801C3664] = 0;
        if (a->done[D_801C3660] == 0)
        {
            if (a->mode == 0)
            {
                animStepLoop(a);
            }
            else if (a->mode == 1)
            {
                animStepPingPong(a);
            }
            else if (a->mode == 2)
            {
                animStepRandom(a);
            }
            else if (a->mode == 3)
            {
                animStepWeightedRandom(a);
            }
            a->done[D_801C3660] = 1;
        }
    }
}

void animStepLoop(Anim *a)
{
    a->elapsed = a->elapsed + D_801C38DC;
    if (a->elapsed > a->period)
    {
        if (a->frame == 0)
        {
            animPickPeriod(a, 1);
        }
        a->frame++;
        if (a->frame > a->last_frame)
        {
            a->frame = a->first_frame;
        }
        if (a->child && a->frame == a->trigger_frame)
        {
            animControl(a->child, a->child_frame);
        }
        if (a->frame == 0)
        {
            animPickPeriod(a, 0);
        }
        a->elapsed = 0;
    }
}

void animStepPingPong(Anim *a)
{
    a->elapsed = a->elapsed + D_801C38DC;
    if (a->elapsed > a->period)
    {
        if (a->frame == 0)
        {
            animPickPeriod(a, 1);
        }
        a->frame = a->frame + a->direction;
        if (a->frame == 0)
        {
            animPickPeriod(a, 0);
        }
        if (a->frame == a->last_frame)
        {
            a->direction = -1;
        }
        else if (a->frame == a->first_frame)
        {
            a->direction = 1;
        }
        if (a->child && a->frame == a->trigger_frame)
        {
            animControl(a->child, a->child_frame);
        }
        a->elapsed = 0;
    }
}

void animStepRandom(Anim *a)
{
    a->elapsed = a->elapsed + D_801C38DC;
    if (a->elapsed > a->period)
    {
        a->frame = (u32)rand() % (a->hdr.f.count - 1);
        if (a->frame == 0)
        {
            animPickPeriod(a, 0);
        }
        else
        {
            animPickPeriod(a, 1);
        }
        if (a->child && a->frame == a->trigger_frame)
        {
            animControl(a->child, a->child_frame);
        }
        a->elapsed = 0;
    }
}

void animStepWeightedRandom(Anim *a)
{
    s32 n, k, i, sum, r, acc;

    a->elapsed = a->elapsed + D_801C38DC;
    if (a->elapsed <= a->period)
    {
        return;
    }
    k = a->hdr.f.count - 1;
    sum = 0;
    n = k;
    for (i = 1; i <= n; i++)
    {
        sum += i;
    }
    r = rand() % sum;
    acc = 0;
    for (i = 0; i < n; i++)
    {
        acc += n - i;
        if (r < acc)
        {
            k = i + 1;
            break;
        }
    }
    a->frame = k;
    if (a->child && a->frame == a->trigger_frame)
    {
        animControl(a->child, a->child_frame);
    }
}

/* the next period: random in [min, max] of the on or off phase */
void animPickPeriod(Anim *a, s32 on)
{
    u16 v;

    if (on == 0)
    {
        if (a->max_off - a->min_off >= 2)
        {
            v = rand() % (a->max_off + 1 - a->min_off) + a->min_off;
        }
        else
        {
            v = a->min_off;
        }
    }
    else
    {
        if (a->max_on - a->min_on >= 2)
        {
            v = rand() % (a->max_on + 1 - a->min_on) + a->min_on;
        }
        else
        {
            v = a->min_on;
        }
    }
    a->period = v;
}

/* put a step list at step n */
void func_8016D6BC(AnimSteps *s, u32 n)
{
    s32 ok = 0;

    if (s && n < s->hdr.f.count)
    {
        u32 k = s->hdr.word;

        k &= 0xF;
        ok = k == 9;
    }
    if (ok)
    {
        s32 hit;

        s->cur = n;
        hit = 0;
        if (s->child)
        {
            hit = s->cur == s->trigger;
        }
        if (hit)
        {
            animControl(s->child, s->child_frame);
        }
    }
}

void animControl(void *p, s32 mode)
{
    AnimSteps *s = (AnimSteps *)p;

    if ((s->hdr.word & 0xF) == 3)
    {
        Anim *a = (Anim *)p;

        if (mode == 0)
        {
            a->elapsed = 0;
            a->frame = 0;
        }
        else if (mode == 1)
        {
            a->elapsed = a->period + 1;
            if (a->mode == 0)
            {
                animStepLoop(a);
            }
            else if (a->mode == 1)
            {
                animStepPingPong(a);
            }
            else if (a->mode == 2)
            {
                animStepRandom(a);
            }
            else if (a->mode == 3)
            {
                animStepWeightedRandom(a);
            }
        }
        else if (mode == 2)
        {
            a->elapsed = 0;
            a->frame = a->hdr.f.count - 1;
        }
        if (mode != 1)
        {
            if (a->child && a->frame == a->trigger_frame)
            {
                animControl(a->child, a->child_frame);
            }
        }
    }
    else if ((s->hdr.word & 0xF) == 9)
    {
        if (mode == 0)
        {
            s->cur = 0;
        }
        if (mode == 2)
        {
            s->cur = s->hdr.f.count - 1;
        }
        if (mode == 1)
        {
            s->cur++;
            if (s->cur >= s->hdr.f.count)
            {
                s->cur = 0;
            }
        }
        if (s->child && s->cur == s->trigger)
        {
            animControl(s->child, s->child_frame);
        }
    }
}

void renderFlipFrame(void)
{
    D_801C3664 = D_801C3660;
    D_801C3660 = D_801C3660 == 0;
    D_801C38DC = (s16)timerGetFrameTicks();
}

void func_8016D9A0(s32 a)
{
    u32 **q;

    q = (u32 **)D_801C366C;
    *q = D_801BC2B8;
    D_801C366C->stack = D_801C1EE8;
    D_801C366C->unkC = D_801F3518;
    D_801C366C->scene = D_801C3654;
    D_801C366C->mats = D_801BF968;
    D_801C366C->colors = D_801C0C28;
    D_801C366C->lit = D_801BD3E8;
    D_801C366C->flags = *(s32 *)D_801C3684;
#ifdef PLATFORM_PC
    /* Models have simpler versions for a distance, or none, which saved time on the PS1. With stable
     * geometry each is drawn as it is from nearby, so that nothing appears or changes shape */
    if (psx_exact_enabled())
    {
        ((u8 *)&D_801C366C->flags)[0] = 1; /* Walk3Spad's fullDetail */
    }
#endif
    D_801C366C->litEnd = &D_801BD3E8[LAST_MODEL];
    D_801C366C->kinds = D_801C2438;
    D_801C366C->root = D_801C38E0;
    D_801C366C->glowEnd = &D_801BE6A8[LAST_MODEL];
    D_801C366C->glow = D_801BE6A8;
    D_801C366C->saved = (s32 *)D_801F3568;
    D_801C366C->view = func_801793C0(a);
    D_801C366C->car[1] = func_8016415C();
}

void func_8016DA7C(RenderFrame *f, s32 v)
{
    RenderSpad *spad = (RenderSpad *)PSX_SPAD(0x1F800000);

    func_8016D9A0(v);
    func_8016DC60();
    D_801C38D8 = spad->numLit;
    D_801C3678 = spad->numGlow;
    setDrawTPage(&D_801C366C->glowMode, f->draw.dfe, f->draw.dtd, 0);
    D_801C366C->litEnd = D_801F3568;
    D_801C366C->unk88 = 0;
    if (spad->numGlow != 0)
    {
        func_800F1684(f, (ModelRec *)D_801BE6A8, spad->numGlow, D_801BF968, (MATRIX *)D_801C0C28);
    }
    SetDrawMode(&D_801C366C->plain, f->draw.dfe, f->draw.dtd, f->draw.tpage, &f->draw.tw);
    setDrawTPage(&D_801C366C->litMode, f->draw.dfe, f->draw.dtd, 0);
    D_801C366C->unk4C = D_801BC2B8;
    func_800F03B8(f, (ModelRec *)D_801BD3E8, D_801C38D8, D_801BF968, (MATRIX *)D_801C0C28);
    renderNearPolys(f, D_801BC2B8, D_801C366C->numNear);
#ifdef PLATFORM_PC
    if (rt_tween)
    {
        return;
    }
#endif
    animUpdateAll();
}

void func_8016DBFC(s32 v)
{
    D_801C3668 = v;
}

} /* extern "C" */
