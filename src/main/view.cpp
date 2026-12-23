#include "view.h"
#ifdef PLATFORM_PC
#include "game_mode.h"
#endif
#include "engine_a.h"

extern "C"
{

MATRIX D_801C2E14 = {{{4096, 0, 0}, {0, 0, -4096}, {0, 4096, 0}}, {0, 0, 0}};

ViewMode D_801C2E34[7] = {
    {90, 67, 200, 200, 320, 240, 320, 240, 0, 0, 4096, 3690, 3690, {0, 0, 176, 244, 80, 11, 0, 0, 0, 0, 80, 11, 80, 11, 0, 0, 0, 0, 0, 0, 255, 15, 0, 0, 0, 0, 0, 0, 153, 9, 52, 243, 0, 0, 0, 0, 153, 9, 204, 12, 0, 0, 0, 0, 1, 240, 0, 0, 0, 0}},
    {70, 55, 228, 228, 320, 240, 320, 240, 0, 0, 4096, 3690, 3690, {0, 0, 229, 242, 45, 9, 0, 0, 0, 0, 27, 13, 45, 9, 0, 0, 0, 0, 0, 0, 255, 15, 0, 0, 0, 0, 0, 0, 112, 7, 214, 241, 0, 0, 0, 0, 112, 7, 42, 14, 0, 0, 0, 0, 1, 240, 0, 0, 0, 0}},
    {70, 55, 228, 228, 320, 240, 320, 120, 0, 0, 4096, 3690, 3690, {0, 0, 130, 242, 152, 8, 0, 0, 0, 0, 126, 13, 152, 8, 0, 0, 0, 0, 0, 0, 255, 15, 0, 0, 0, 0, 0, 0, 229, 6, 145, 241, 0, 0, 0, 0, 229, 6, 111, 14, 0, 0, 0, 0, 1, 240, 0, 0, 0, 0}},
    {70, 55, 228, 228, 320, 240, 320, 120, 0, 120, 4096, 3690, 3690, {0, 0, 130, 242, 152, 8, 0, 0, 0, 0, 126, 13, 152, 8, 0, 0, 0, 0, 0, 0, 255, 15, 0, 0, 0, 0, 0, 0, 229, 6, 145, 241, 0, 0, 0, 0, 229, 6, 111, 14, 0, 0, 0, 0, 1, 240, 0, 0, 0, 0}},
    {70, 55, 91, 91, 320, 240, 101, 30, 211, 20, -4096, 3690, 3690, {0, 0, 130, 242, 152, 8, 0, 0, 0, 0, 126, 13, 152, 8, 0, 0, 0, 0, 0, 0, 255, 15, 0, 0, 0, 0, 0, 0, 229, 6, 145, 241, 0, 0, 0, 0, 229, 6, 111, 14, 0, 0, 0, 0, 1, 240, 0, 0, 0, 0}},
    {60, 47, 138, 138, 320, 240, 160, 240, 0, 0, 4096, 3690, 3690, {0, 0, 37, 242, 0, 8, 0, 0, 0, 0, 219, 13, 0, 8, 0, 0, 0, 0, 0, 0, 255, 15, 0, 0, 0, 0, 0, 0, 121, 10, 232, 243, 0, 0, 0, 0, 121, 10, 24, 12, 0, 0, 0, 0, 1, 240, 0, 0, 0, 0}},
    {60, 47, 138, 138, 320, 240, 160, 240, 160, 0, 4096, 3690, 3690, {0, 0, 37, 242, 0, 8, 0, 0, 0, 0, 219, 13, 0, 8, 0, 0, 0, 0, 0, 0, 255, 15, 0, 0, 0, 0, 0, 0, 121, 10, 232, 243, 0, 0, 0, 0, 121, 10, 24, 12, 0, 0, 0, 0, 1, 240, 0, 0, 0, 0}}};

s32 D_801C30D4[3];
s32 D_801C3698;
s32 D_801C369C;

static Car *D_801C38F8[2];
static ViewEnv *D_801C3900[2];
static s32 D_801C3908[2];
static s32 D_801C3910[2];
static View D_801F5090[2];
static MATRIX D_801F5100;

#ifdef PLATFORM_PC
s32 rt_wide_extra;
s32 rt_wide_frozen;

/* the views that levels have, as wide as the screen, or back to the PS1's */
void viewWide(s32 on)
{
    s32 w = on ? psx_wide_width() : 320;
    s32 i;

    rt_wide_extra = w - 320;
    for (i = 0; i < 7; i++)
    {
        if (i != 4)
        {
            D_801C2E34[i].dispW = w;
            D_801C2E34[i].w = i < 4 ? w : w / 2;
        }
    }
    D_801C2E34[6].x = w / 2;
}

/* the wide buffers are not where the PS1's are */
static void wideBuffers(ViewEnv *env, s32 x, s32 y)
{
    s32 i, bx, by;

    for (i = 0; i < 2; i++)
    {
        psx_wide_buffer(i, &bx, &by);
        env->b[i].draw.clip.x = env->b[i].draw.ofs[0] = bx + x;
        env->b[i].draw.clip.y = env->b[i].draw.ofs[1] = by + y;
        env->b[i ^ 1].disp.disp.x = bx;
        env->b[i ^ 1].disp.disp.y = by;
    }
}

/* For each side but the left one, a place in the list of what is drawn: before it the origin moves there,
 * and after it back */
typedef struct HudPlace
{
    DR_OFFSET to;
    u_long list;
    DR_OFFSET back;
} HudPlace;
static HudPlace hud_places[2][2][HUD_SIDES];
static u_long *hud_list[HUD_SIDES];

void rtHudBegin(RenderFrame *f, s32 view)
{
    s32 buf = f != func_80132ED4(); /* the other one may be being drawn */
    s32 i;

    for (i = 0; i < HUD_SIDES; i++)
    {
        HudPlace *p = &hud_places[buf][view][i];
        s32 dx = i == HUD_RIGHT ? rt_wide_extra : i == HUD_TOP ? SCREEN_W / 2 - 202 : 0;
        u_short to[2];

        hud_list[i] = (u_long *)f->ot;
        if (rt_wide_extra == 0 || dx <= 0)
        {
            continue;
        }
        to[0] = f->draw.ofs[0] + dx;
        to[1] = f->draw.ofs[1];
        SetDrawOffset(&p->to, to);
        SetDrawOffset(&p->back, (u_short *)f->draw.ofs);
        setlen(&p->list, 0);
        AddPrim((u_long *)f->ot, &p->back);
        AddPrim((u_long *)f->ot, &p->list);
        AddPrim((u_long *)f->ot, &p->to);
        hud_list[i] = &p->list;
    }
}

u_long *rtHudSide(HudSide side)
{
    return hud_list[side];
}
#endif

void func_80178CB0(void)
{
}

void func_80178CB8(void)
{
    s32 i;

    for (i = 0; i < 2; i++)
    {
        D_801C38F8[i] = 0;
        D_801C3900[i] = 0;
        D_801C3908[i] = 1;
        D_801F5090[i].unk0 = 0;
        D_801F5090[i].unk4 = 0;
    }
    func_8017942C();
    D_801C30D4[2] = 0;
    D_801C30D4[1] = 0;
    D_801C30D4[0] = 0;
    D_801C369C = 0;
}

void viewCreate(ViewEnv *env, s32 mode, s32 i)
{
    s32 w, h, x, y, dw, dh;

    if (i >= 2)
    {
        printf("Trying to create a view greater than MAX \n");
        return;
    }
    D_801C3908[i] = mode;
    D_801C3900[i] = env;
    w = D_801C2E34[mode].w;
    h = D_801C2E34[mode].h;
    x = D_801C2E34[mode].x;
    y = D_801C2E34[mode].y;
    dw = D_801C2E34[mode].dispW;
    dh = D_801C2E34[mode].dispH;
    SetDefDrawEnv(&env->b[0].draw, x, y, w, h);
    SetDefDispEnv(&env->b[1].disp, 0, 0, dw, dh);
    if (dw == 640)
    {
        SetDefDrawEnv(&env->b[1].draw, x, y, w, h);
        SetDefDispEnv(&env->b[0].disp, 0, 0, 640, dh);
    }
    else
    {
        SetDefDrawEnv(&env->b[1].draw, x + dw, y, w, h);
        SetDefDispEnv(&env->b[0].disp, dw, 0, dw, dh);
    }
#ifdef PLATFORM_PC
    if (rt_wide_extra != 0)
    {
        wideBuffers(env, x, y);
    }
#endif
    SetGeomScreen(D_801C2E34[mode].geomScreen);
    SetGeomOffset(w / 2, h / 2);
    env->b[0].draw.isbg = 1;
    env->b[1].draw.isbg = 1;
    env->b[0].draw.dtd = 1;
    env->b[1].draw.dtd = 1;
    env->b[0].draw.r0 = D_801C30D4[0];
    env->b[0].draw.g0 = D_801C30D4[1];
    env->b[0].draw.b0 = D_801C30D4[2];
    env->b[1].draw.r0 = D_801C30D4[0];
    env->b[1].draw.g0 = D_801C30D4[1];
    env->b[1].draw.b0 = D_801C30D4[2];
    if (!D_801C38F8[i])
    {
        D_801C38F8[i] = csAlloc();
    }
    viewLoadMode(mode);
}

void viewLoadMode(s32 mode)
{
    ViewMode *m = &D_801C2E34[mode];
    s32 w = m->dispW;
    s32 h = m->dispH;

    SetGeomScreen(m->geomScreen);
    SetGeomOffset(w / 2, h / 2);
    D_801C2E14.m[0][0] = m->unk28;
    D_801C2E14.m[1][2] = -m->unk2C;
    D_801C2E14.m[2][1] = m->unk2A;
    D_801F5100 = D_801C2E14;
}

void func_80179064(s32 i)
{
    Car *cs;
    View *v;

    if (D_801C3908[i] == 4)
    {
        memCopyWords2((s32 *)&D_801C38F8[1]->rot, (s32 *)&D_801C38F8[0]->rot, 3);
        memCopyWords2((s32 *)&D_801C38F8[1]->pos, (s32 *)&D_801C38F8[0]->pos, 3);
        D_801C38F8[1]->rot.vz += 0x800;
        D_801C38F8[1]->rot.vx -= 0x38;
    }
    cs = D_801C38F8[i];
    v = &D_801F5090[i];
    D_801C3698 = i;
    RotMatrixYXZ(&cs->rot, &cs->mat);
    D_801F5100.m[0][0] = D_801C2E34[D_801C3908[i]].unk28;
    D_801F5100.m[1][2] = -D_801C2E34[D_801C3908[i]].unk2C;
    D_801F5100.m[2][1] = D_801C2E34[D_801C3908[i]].unk2A;
    SetRotMatrix(&D_801F5100);
    MulRotMatrix0(&cs->mat, (MATRIX *)&v->unk14);
    v->unk8.vx = -cs->pos.vx;
    v->unk8.vy = -cs->pos.vy;
    v->unk8.vz = -cs->pos.vz;
    SetGeomScreen(D_801C3910[i]);
    SetGeomOffset(D_801C2E34[D_801C3908[i]].w / 2, D_801C2E34[D_801C3908[i]].h / 2);
}

Vec3 *func_80179278(s32 i)
{
    return &D_801F5090[i].unk8;
}

Vec3 *func_8017929C(s32 i)
{
    return &D_801F5090[i].unk14;
}

s32 func_801792C0(s32 i)
{
    return D_801C3908[i];
}

SVECTOR *func_801792DC(s32 i)
{
    return &D_801C38F8[i]->rot;
}

Vec3 *func_801792F8(s32 i)
{
    return &D_801C38F8[i]->pos;
}

void func_80179314(SVECTOR *rot, s32 i)
{
    D_801C38F8[i]->rot.vx = rot->vx;
    D_801C38F8[i]->rot.vy = rot->vy;
    D_801C38F8[i]->rot.vz = rot->vz;
}

void func_8017935C(Vec3 *pos, s32 i)
{
    D_801C38F8[i]->pos.vx = pos->vx;
    D_801C38F8[i]->pos.vy = pos->vy;
    D_801C38F8[i]->pos.vz = pos->vz;
}

Car *func_801793A4(s32 i)
{
    return D_801C38F8[i];
}

View *func_801793C0(s32 i)
{
    return &D_801F5090[i];
}

void func_801793E4(s32 v)
{
    D_801F5090[0].unk0 = v;
    D_801F5090[1].unk0 = v;
}

s32 func_801793F8(s32 i)
{
    return D_801C3910[i];
}

void func_80179414(s32 v, s32 i)
{
    D_801C3910[i] = v;
}

void func_8017942C(void)
{
    s32 v = 220;
    s32 i;

    for (i = 1; i >= 0; i--)
    {
        D_801C3910[i] = v;
    }
}

void func_80179454(Car *cs, s32 v)
{
    D_801F5090[0].unk4 = cs;
    D_801C369C = v;
    if (cs)
    {
        Car *c = csAlloc();

        D_801F5090[1].unk4 = c;
        func_80164274(c, cs->obj);
    }
    else
    {
        D_801F5090[1].unk4 = 0;
    }
}

Car *func_801794B8(s32 i)
{
    return D_801F5090[i].unk4;
}

void func_801794E4(Vec3 *pos, s32 i)
{
    if (D_801F5090[i].unk4)
    {
        D_801F5090[i].unk4->pos.vx = pos->vx;
        D_801F5090[i].unk4->pos.vy = pos->vy;
        D_801F5090[i].unk4->pos.vz = pos->vz;
    }
}

void viewSetBgColor(s32 r, s32 g, s32 b)
{
    s32 i;
    ViewEnv *env;

    D_801C30D4[0] = r;
    D_801C30D4[1] = g;
    D_801C30D4[2] = b;
    for (i = 0; i < 2; i++)
    {
        if (D_801C38F8[i])
        {
            env = D_801C3900[i];
            env->b[0].draw.r0 = r;
            env->b[0].draw.g0 = g;
            env->b[0].draw.b0 = b;
            env->b[1].draw.r0 = r;
            env->b[1].draw.g0 = g;
            env->b[1].draw.b0 = b;
        }
    }
}

/* the background colour of view i, in both buffers */
void func_801795BC(s32 i, u8 r, u8 g, u8 b)
{
    if (D_801C38F8[i])
    {
        ViewEnv *env = D_801C3900[i];

        env->b[0].draw.r0 = r;
        env->b[0].draw.g0 = g;
        env->b[0].draw.b0 = b;
        env->b[1].draw.r0 = r;
        env->b[1].draw.g0 = g;
        env->b[1].draw.b0 = b;
    }
}

void func_80179610(s32 *r, s32 *g, s32 *b)
{
    *r = D_801C30D4[0];
    *g = D_801C30D4[1];
    *b = D_801C30D4[2];
}

void viewGetCentre(s32 i, s32 *x, s32 *y)
{
    *x = D_801C2E34[D_801C3908[i]].w / 2;
    *y = D_801C2E34[D_801C3908[i]].h / 2;
}

void func_801796BC(s32 i, s32 *x, s32 *y, s32 *w, s32 *h)
{
    *x = D_801C2E34[D_801C3908[i]].x;
    *y = D_801C2E34[D_801C3908[i]].y;
    *w = D_801C2E34[D_801C3908[i]].w;
    *h = D_801C2E34[D_801C3908[i]].h;
}

s32 func_8017976C(void)
{
    return D_801C369C;
}

void func_80179778(void)
{
    D_801C369C = 1;
}

/* PAL: lower on the screen, and 256 lines */
void func_80179788(DISPENV *disp)
{
    disp->screen.y += 16;
    disp->screen.h = 256;
    disp->screen.w = 256;
    disp->pad0 = 1;
}

s32 func_801797B4(s32 i)
{
    return D_801C3910[i];
}

s32 viewGetProjH(s32 i)
{
    return D_801C2E34[D_801C3908[i]].projH;
}

void viewGetDisplaySize(s32 *w, s32 *h)
{
    *w = D_801C2E34[D_801C3908[0]].dispW;
    *h = D_801C2E34[D_801C3908[0]].dispH;
}

s32 func_8017985C(void)
{
    return D_801C3698;
}

/* a second copy of memCopyWords */
void memCopyWords2(s32 *dst, s32 *src, s32 n)
{
    s32 i;

    for (i = 0; i < n; i++)
    {
        *dst++ = *src++;
    }
}

ViewEnv *func_80179894(s32 i)
{
    return D_801C3900[i];
}

} /* extern "C" */
