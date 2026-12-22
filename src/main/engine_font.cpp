#include "engine_font.h"
#include "engine_a.h"
#include "engine_anim.h"
#include "engine_draw.h"
#include "engine_hdp.h"
#include "engine_math.h"
#include "model_walk.h"
#include "sdk.h"
#include "view.h"

extern "C"
{

s16 D_801C363C = 0;
s16 D_801C363E = 0;
s32 D_801C3640 = 3;
s32 D_801C3644 = 0;
s32 *D_801C3648 = (s32 *)PSX_SPAD(0x1F800000);

FontState D_801BC180[3];
HdpPlane D_801BC1F8;

static s32 D_801C387C;
static HdpPoints *D_801C3880;
static u8 D_801F2E78[608];
static u8 D_801F30D8[48];
static HdpKindFn D_801F3108[16];
static u8 D_801F3148[64];

s32 fontStringWidth(s32 font, char *text)
{
    FontState *f = &D_801BC180[font];
    s32 w = 0;
    u8 c;

    while ((c = *(u8 *)text) != 0)
    {
        switch (c)
        {
        case '\n':
            w = 0;
            break;
        case '\b':
            w--;
            break;
        case '\t':
        case '\r':
            break;
        case ' ':
        default:
            w += f->w + f->unk2;
            break;
        }
        text++;
    }
    return w;
}

s32 fontPrintCenteredXY(s32 font, s32 x, s32 y, char *text)
{
    s32 w = fontStringWidth(font, text);

    D_801C363C = x - (w >> 1);
    D_801C363E = y;
    return fontPrint(font, text);
}

void fontSetColor(s32 i, s32 r, s32 g, s32 b)
{
    SPRT *base = &D_801BC180[0].sprite;
    SPRT *s = (SPRT *)((u8 *)base + i * sizeof(FontState));

    s->r0 = r;
    s->g0 = g;
    s->b0 = b;
}

void func_801670B4(s32 font)
{
    SPRT *s = &D_801BC180[font].sprite;

    switch (font)
    {
    case 0:
        s->r0 = 50;
        s->g0 = 90;
        s->b0 = 60;
        break;
    case 1:
        s->r0 = 50;
        s->g0 = 90;
        s->b0 = 60;
        break;
    }
}

void func_80167104(s32 font)
{
    SPRT *s = &D_801BC180[font].sprite;

    switch (font)
    {
    case 0:
        s->r0 = 62;
        s->g0 = 230;
        s->b0 = 46;
        break;
    case 1:
        s->r0 = 62;
        s->g0 = 230;
        s->b0 = 46;
        break;
    }
}

void func_80167154(s32 font)
{
    SPRT *s = &D_801BC180[font].sprite;

    switch (font)
    {
    case 0:
        D_801BC180[0].r = 47;
        D_801BC180[0].g = 82;
        D_801BC180[0].b = 37;
        s->r0 = 47;
        s->g0 = 82;
        s->b0 = 37;
        break;
    case 1:
        D_801BC180[1].r = 62;
        D_801BC180[1].g = 230;
        D_801BC180[1].b = 46;
        s->r0 = 62;
        s->g0 = 230;
        s->b0 = 46;
        break;
    case 2:
        D_801BC180[2].r = 120;
        D_801BC180[2].g = 130;
        D_801BC180[2].b = 160;
        s->r0 = 120;
        s->g0 = 130;
        s->b0 = 160;
        break;
    }
}

void func_80167208(s32 font, u8 v)
{
    D_801BC180[font].unk2 = v;
}

void fontPrintXY(s32 font, s32 x, s32 y, char *text)
{
    D_801C363C = x;
    D_801C363E = y;
    fontPrint(font, text);
}

static inline void fontRestore(s32 font, FontState *f)
{
    f->sprite.r0 = f->r;
    f->sprite.g0 = f->g;
    f->sprite.b0 = f->b;
    if (font == 1)
    {
        f->unk2 = 1;
    }
    else if (font == 0 || font == 2)
    {
        f->unk2 = 3;
    }
    DrawSync(0);
}

s32 fontPrint(s32 font, char *text)
{
    FontState *f = &D_801BC180[font];
    u8 c;

    DrawSync(0);
    DrawPrim(f->unk1C);
    while ((c = *(u8 *)text) != 0)
    {
        switch (c)
        {
        case '\n':
            D_801C363C = 0;
            D_801C363E += D_801BC180[font].h;
            break;
        case '\r':
            D_801C363E += D_801BC180[font].h;
            break;
        case ' ':
            D_801C363C += f->w + f->unk2;
            break;
        case '\t':
            D_801C363C += f->w + (f->unk2 >> 1);
            break;
        case '\b':
            D_801C363C--;
            break;
        default:
            func_801679F0(&f->sprite, font, c);
            DrawSync(0);
            DrawPrim(&f->sprite);
            break;
        }
        text++;
    }
    fontRestore(font, f);
}

void func_8016740C(s32 font, s16 x, s16 y, u8 c)
{
    D_801C363C = x;
    D_801C363E = y;
    func_80167434(font, c);
}

void func_80167434(s32 font, u8 c)
{
    FontState *f = &D_801BC180[font];
    u8 ch;

    DrawSync(0);
    DrawPrim(f->unk1C);
    ch = c;
    switch (ch)
    {
    case '\n':
        D_801C363C = 0;
        D_801C363E += D_801BC180[font].h;
        break;
    case '\r':
        D_801C363E += D_801BC180[font].h;
        break;
    case ' ':
        D_801C363C += f->w + f->unk2;
        break;
    case '\t':
        D_801C363C += f->w + (f->unk2 >> 1);
        break;
    case '\b':
        D_801C363C--;
        break;
    default:
        func_801679F0(&f->sprite, font, ch);
        DrawSync(0);
        DrawPrim(&f->sprite);
        break;
    }
    fontRestore(font, f);
}

s32 func_801675F4(s32 font, s32 x, s32 y, char *text, TextPrims *t)
{
    D_801C363C = x;
    D_801C363E = y;
    return func_80167698(font, text, t);
}

s32 func_80167620(s32 font, s32 x, s32 y, char *text, TextPrims *t)
{
    s32 w = fontStringWidth(font, text);

    D_801C363C = x - (w >> 1);
    D_801C363E = y;
    return func_80167698(font, text, t);
}

s32 func_80167698(s32 font, char *text, TextPrims *t)
{
    FontState *f = &D_801BC180[font];
    u8 *prim = t->prim;
    u8 c;

    while ((c = *(u8 *)text) != 0)
    {
        switch (c)
        {
        case '\n':
            D_801C363C = 0;
        case '\r':
            D_801C363E += f->h;
            break;
        case ' ':
            D_801C363C += f->w + f->unk2;
            break;
        case '\t':
            D_801C363C += f->w + (f->unk2 >> 1);
            break;
        case '\b':
            D_801C363C--;
            break;
        default:
            memCopyWords((s32 *)prim, (s32 *)&f->sprite, 5);
            func_801679F0((SPRT *)prim, font, c);
            AddPrim(t->ot, prim);
            prim += 20;
            break;
        }
        text++;
    }
    f->sprite.r0 = f->r;
    f->sprite.g0 = f->g;
    f->sprite.b0 = f->b;
    memCopyWords((s32 *)prim, (s32 *)f->unk1C, 3);
    AddPrim(t->ot, prim);
    t->prim = prim + 12;
}

void func_80167844(void *buf, char *name)
{
    GsIMAGE tim;
    RECT rc;
    FontState *p;
    FontState *f;
    s32 i = 0;
    u16 clut;

    D_801C363C = 0;
    D_801C363E = 0;
    p = D_801BC180;
    p->unk2 = 3;
    p->w = 8;
    p->h = 13;
    p->cellW = 8;
    p->v0 = 0;
    p++;
    p->unk2 = 1;
    p->w = 5;
    p->h = 8;
    p->cellW = 8;
    p->v0 = 26;
    p++;
    p->unk2 = 3;
    p->w = 8;
    p->h = 13;
    p->cellW = 8;
    p->v0 = 42;
    if (name != 0)
    {
        func_80166D2C(buf, name);
    }
    GsGetTimInfo((u_long *)buf + 1, &tim);
    rc.x = 960;
    rc.y = 256;
    rc.w = tim.pw;
    rc.h = tim.ph;
    LoadImage(&rc, tim.pixel);
    clut = 0;
    if (tim.clut != 0)
    {
        clut = Load4BitClut(tim.clut, 960, 319);
    }
    do
    {
        s32 w, h;
        u16 page;

        f = &D_801BC180[i];
        f->sprite.clut = clut;
        setSprt(&f->sprite);
        func_80167154(i);
        w = D_801BC180[i].w;
        h = D_801BC180[i].h;
        setUV0(&f->sprite, 0, 0);
        setWH(&f->sprite, w, h);
        func_8015B7B4(&f->sprite, 0);
        setSemiTrans(&f->sprite, 1);
        page = GetTPage(tim.pmode, 0, rc.x, rc.y);
        setDrawTPage((DR_TPAGE *)f->unk1C, 0, 0, page);
        i++;
    } while (i < 3);
    DrawSync(0);
}

/* place the sprite of a character at the cursor */
void func_801679F0(SPRT *s, s32 font, u8 c)
{
    FontState *f = &D_801BC180[font];
    s32 n, row, col;
    s16 x;

    if (c >= 'a' && c <= 'z')
    {
        c -= 0x20;
    }
    n = c - 0x21;
    row = n >> 5;
    col = n - row * 32;
    s->u0 = f->cellW * col;
    s->v0 = f->v0 + f->h * row;
    x = D_801C363C;
    s->x0 = x;
    s->y0 = D_801C363E;
    D_801C363C = x + (f->w + f->unk2);
}

/* upload a 16-colour CLUT to (x, y) */
u16 Load4BitClut(u_long *clut, s32 x, s32 y)
{
    RECT r;

    r.x = x;
    r.y = y;
    r.w = 16;
    r.h = 1;
    LoadImage(&r, clut);
    DrawSync(0);
    return func_8015B5E8(x, y);
}

/* upload one VRAM line of w pixels */
void gpuLoadImageLine(void *p, s32 x, s32 y, s32 w)
{
    RECT r;

    r.x = x;
    r.y = y;
    r.w = w;
    r.h = 1;
    LoadImage(&r, (u_long *)p);
    DrawSync(0);
}

/* read one VRAM line of w pixels back */
void gpuStoreImageLine(void *p, s32 x, s32 y, s32 w)
{
    RECT r;

    r.x = x;
    r.y = y;
    r.w = w;
    r.h = 1;
    StoreImage(&r, (u_long *)p);
    DrawSync(0);
}

/* the box around the texture coordinates of a four-cornered primitive */
void grutilsUvBounds(u8 *uv, u16 *x0, u16 *y0, u16 *x1, u16 *y1)
{
    s32 right, bottom;

    *x0 = uv[0];
    *y0 = uv[1];
    right = uv[0];
    bottom = uv[1];
    *x0 = MIN(*x0, uv[4]);
    *y0 = MIN(*y0, uv[5]);
    right = UV_MAX(right, uv[4]);
    bottom = UV_MAX(bottom, uv[5]);
    *x0 = MIN(*x0, uv[8]);
    *y0 = MIN(*y0, uv[9]);
    right = UV_MAX(right, uv[8]);
    bottom = UV_MAX(bottom, uv[9]);
    *x0 = MIN(*x0, uv[10]);
    *y0 = MIN(*y0, uv[11]);
    right = UV_MAX(right, uv[10]);
    bottom = UV_MAX(bottom, uv[11]);
    *x1 = right - *x0;
    *y1 = bottom - *y0;
}

static inline s32 spriteSourceClamp(SpriteSource *source, s32 n)
{
    if (n >= source->count)
    {
        return source->count;
    }
    return n;
}

s32 grutilsParseSpriteRects(SpriteSource *source, SpriteRect *rec, s32 requested)
{
    u8 *prim;
    u8 *points;
    s32 i;
    s32 unused;
    u16 bounds[4];

    if (!source || (source->kind & 0xF) != 0)
    {
        return 0;
    }
    unused = source->unk4;
    prim = source->prims;
    requested = spriteSourceClamp(source, requested);
    for (i = 0; i < requested; i++)
    {
        points = prim + 12;
        *(u32 *)&rec->r = *(u32 *)(prim + 0x18);
        grutilsUvBounds(points, &bounds[0], &bounds[1], &bounds[2], &bounds[3]);
        rec->u = bounds[0];
        rec->v = bounds[1];
        rec->w = bounds[2];
        rec->h = bounds[3];
        rec->clut = *(u16 *)(points + 2);
        rec->tpage = *(u16 *)(points + 6);
        prim += (prim[1] >> 4) * 4;
        rec++;
    }
    return requested;
}

/* sprite rectangles; their extents include the last pixel */
s32 grutilsParse2DSprite(SpriteSource *source, SpriteRect *rec, s32 requested)
{
    s32 count = grutilsParseSpriteRects(source, rec, requested);
    s32 i;

    for (i = 0; i < count; i++)
    {
        rec->w += 1;
        rec->h += 1;
        rec++;
    }
    return count;
}

void func_80167F30(s32 n, SPRT *s, SpriteRect *font, u_long *ot)
{
    s32 h, t, u;

    if (n < 10)
    {
        s->u0 = font[n].u;
        s->v0 = font[n].v;
        s->w = font[n].w;
        s->h = font[n].h;
        AddPrim(ot, s);
    }
    else if (n < 100)
    {
        s32 u;

        u = n / 10;
        h = n % 10;
        s->u0 = font[u].u;
        s->v0 = font[u].v;
        s->w = font[u].w;
        s->h = font[u].h;
        AddPrim(ot, s);
        s[1].x0 = s->x0 + s->w + 1;
        s[1].u0 = font[h].u;
        s[1].v0 = font[h].v;
        s[1].w = font[h].w;
        s[1].h = font[h].h;
        AddPrim(ot, &s[1]);
    }
    else
    {
        if (n >= 1000)
        {
            n %= 1000;
        }
        u = n % 10;
        t = n % 100 / 10;
        h = n / 100;
        s->u0 = font[h].u;
        s->v0 = font[h].v;
        s->w = font[h].w;
        s->h = font[h].h;
        AddPrim(ot, s);
        s[1].x0 = s->x0 + s->w + 1;
        s[1].u0 = font[t].u;
        s[1].v0 = font[t].v;
        s[1].w = font[t].w;
        s[1].h = font[t].h;
        AddPrim(ot, &s[1]);
        s[2].x0 = s[1].x0 + s[1].w + 1;
        s[2].u0 = font[u].u;
        s[2].v0 = font[u].v;
        s[2].w = font[u].w;
        s[2].h = font[u].h;
        AddPrim(ot, &s[2]);
    }
}

/* a second copy of timIntoVRAM */
void timIntoVRAM2(u_long *tim)
{
    RECT rect;
    GsIMAGE img;

    GsGetTimInfo(tim + 1, &img);
    rect.x = img.px;
    rect.y = img.py;
    rect.w = img.pw;
    rect.h = img.ph;
    LoadImage(&rect, img.pixel);
    if ((img.pmode >> 3) & 1)
    {
        rect.x = img.cx;
        rect.y = img.cy;
        rect.w = img.cw;
        rect.h = img.ch;
        LoadImage(&rect, img.clut);
    }
}

u32 bitmapParseContainer2(u32 *data)
{
    u32 size;
    u32 result;
    s32 count;
    s32 i;

    if (data == 0)
    {
        return 0;
    }
    if (*data != 0x50535854)
    { /* "TXSP" */
        exit(-1);
    }
    data++;
    if (*data != 0x43)
    {
        exit(-1);
    }
    data++;
    result = *data++;
    count = *data++;
    data += count;
    size = *data;
    for (i = 0; i < count; i++)
    {
        data++;
        timIntoVRAM2((u_long *)data);
        data += size >> 2;
        size = *data;
    }
    return result;
}

void func_801683EC(Car *cs, HdpPoints *hp, s32 a, s32 b, s32 c)
{
    VECTOR v;
    s32 i;
    s32 n;

    HdpKindFn *kinds;

    HDP_SPAD->unk10.half[1] = D_801C3640;
    D_801C3648[0] = D_801C387C;
    kinds = D_801F3108;
    D_801C3648[1] = (s32)kinds;
    D_801C3648[7] = (s32)func_801793C0(0);
    D_801C3648[8] = (s32)D_801F2E78;
    D_801C3648[40] = (s32)D_801F3148;
    D_801C3648[45] = (s32)D_801F30D8;
    D_801C3648[54] = (s32)func_8016415C();
    n = 0;
    for (i = 0; i < cs->unk48; i++)
    {
        hp->pts[i].hit = 0;
        mathMulTransVecShort(&cs->mat, &(&cs->unk4C)[i], &v);
        v.vx += cs->pos.vx;
        v.vy += cs->pos.vy;
        v.vz += cs->pos.vz;
        if (func_8016B374(v.vx >> D_801C3640, v.vy >> D_801C3640, v.vz >> D_801C3640))
        {
            hp->pts[i].hit = 2;
            n++;
        }
    }
    if (n == cs->unk48)
    {
        D_801C3648[9] = 1;
    }
    else
    {
        D_801C3648[9] = 0;
    }
    D_801C3880 = hp;
    func_80169BB8(cs, hp, a, b, c);
    if (D_801BC1F8.unkC == 1)
    {
        hdpTestPlane(cs, (s32 *)&cs->pos, hp);
    }
    else if (D_801BC1F8.unkC == 2)
    {
        func_80168840(cs, (s32 *)&cs->pos, hp);
    }
}

void func_801685F8(s32 v)
{
    D_801BC1F8.unkC = 0;
    D_801C387C = v;
    hdpInitKindTable(D_801F3108);
}

void func_80168628(s32 v)
{
    D_801C3640 = v;
}

void func_80168634(s32 v)
{
    D_801C3644 = v;
}

/* set the global hit plane */
void hdpSetPlane(s16 *normal, s32 d, u8 unkD, u16 unkE)
{
    D_801BC1F8.x = normal[0];
    D_801BC1F8.y = normal[1];
    D_801BC1F8.z = normal[2];
    D_801BC1F8.d = d;
    D_801BC1F8.unkC = 1;
    D_801BC1F8.unkD = unkD;
    D_801BC1F8.unkE = unkE;
}

/* the hit volume is a sphere */
void func_80168678(Vec3 *centre, s32 r, u8 unkD, u16 unkE)
{
    D_801BC1F8.cx = centre->vx;
    D_801BC1F8.cy = centre->vy;
    D_801BC1F8.cz = centre->vz;
    D_801BC1F8.r2 = r * r;
    D_801BC1F8.unkD = unkD;
    D_801BC1F8.unkE = unkE;
    D_801BC1F8.unkC = 2;
}

void func_801686BC(void)
{
    D_801BC1F8.unkC = 0;
}

/* test the car's hit box corners against the global hit plane */
void hdpTestPlane(Car *car, s32 *pos, HdpPoints *hp)
{
    s32 i;
    s32 d;
    VECTOR v;

    for (i = 0; i < car->unk48; i++)
    {
        if (hp->pts[i].hit == 0)
        {
            mathMulTransVecShort(&car->mat, &(&car->unk4C)[i], &v);
            v.vx += pos[0];
            v.vy += pos[1];
            v.vz += pos[2];
            d = (v.vx * D_801BC1F8.x + v.vy * D_801BC1F8.y + v.vz * D_801BC1F8.z) / 4096;
            if (d + D_801BC1F8.d > 0)
            {
                hp->pts[i].hit = 1;
                hp->pts[i].unk14 = 0;
                hp->pts[i].unk1E = D_801BC1F8.unkE;
                hp->pts[i].unk1C = 0;
                hp->pts[i].unk18 = D_801BC1F8.unkD;
                hp->pts[i].nx = D_801BC1F8.x;
                hp->pts[i].ny = D_801BC1F8.y;
                hp->pts[i].nz = D_801BC1F8.z;
                hp->pts[i].depth = d + D_801BC1F8.d;
            }
        }
    }
}

/* the points of a car that a sphere has reached */
void func_80168840(Car *car, s32 *pos, HdpPoints *hp)
{
    s32 i;
    s32 d;
    VECTOR v;
    Vec3 u;
    VECTOR n;

    for (i = 0; i < car->unk48; i++)
    {
        if (hp->pts[i].hit == 0)
        {
            mathMulTransVecShort(&car->mat, &(&car->unk4C)[i], &v);
            v.vx += pos[0];
            v.vy += pos[1];
            v.vz += pos[2];
            u.vx = v.vx - D_801BC1F8.cx;
            u.vy = v.vy - D_801BC1F8.cy;
            u.vz = v.vz - D_801BC1F8.cz;
            d = u.vx * u.vx + u.vy * u.vy + u.vz * u.vz;
            if (d > D_801BC1F8.r2)
            {
                hp->pts[i].hit = 1;
                hp->pts[i].unk14 = 0;
                hp->pts[i].unk1E = D_801BC1F8.unkE;
                hp->pts[i].unk1C = 0;
                hp->pts[i].unk18 = D_801BC1F8.unkD;
                VectorNormal((VECTOR *)&u, &n);
                hp->pts[i].nx = n.vx;
                hp->pts[i].ny = n.vy;
                hp->pts[i].nz = n.vz;
                hp->pts[i].depth = SquareRoot0(d) - SquareRoot0(D_801BC1F8.r2);
            }
        }
    }
}

void func_801689D4(ObjRef *a, s32 x, s32 y, s32 z)
{
    u16 i;
    Car *cs;

    cs = (Car *)D_801C3648[2];
    for (i = 0; i < (u16)HDP_SPAD->unk10.half[0]; i++)
    {
        s32 j, d, s;
        VECTOR v, t;
        SVECTOR p, q;
        VECTOR n;

        if (D_801C3880->pts[i].hit == 0)
        {
            mathMulTransVecShort(&cs->mat, &(&cs->unk4C)[i], &v);
            for (j = 0; j < D_801C3648[10]; j++)
            {
                t.vx = v.vx;
                t.vy = v.vy;
                t.vz = v.vz;
                mathMulVec(((MATRIX **)D_801F2E78)[j], &t, &v);
            }
            s = D_801C3648[9] - D_801C3640;
            if (s < 0)
            {
                s = ABS(s);
                v.vx >>= s;
                v.vy >>= s;
                v.vz >>= s;
            }
            else if (s > 0)
            {
                v.vx <<= s;
                v.vy <<= s;
                v.vz <<= s;
            }
            v.vx += x;
            v.vy += y;
            v.vz += z;
            if (func_80169F08(a, (Vec3 *)&v, D_801C3648[9], &p, &q))
            {
                if (!(((u16 *)*(void **)((u8 *)a + 4))[9] & 1))
                {
                    d = ((p.vx * v.vx + p.vy * v.vy + p.vz * v.vz) >> 12) + p.pad;
                    n.vx = p.vx;
                    n.vy = p.vy;
                    n.vz = p.vz;
                }
                else
                {
                    d = ((p.vx * v.vx + p.vy * v.vy + p.vz * v.vz) >> 12) + p.pad;
                    n.vx = p.vx;
                    n.vy = p.vy;
                    n.vz = p.vz;
                    if (d >= 0)
                    {
                        d = ((q.vx * v.vx + q.vy * v.vy + q.vz * v.vz) >> 12) + q.pad;
                        n.vx = q.vx;
                        n.vy = q.vy;
                        n.vz = q.vz;
                    }
                }
                if (d < 0)
                {
                    if (d > -30 << D_801C3648[9])
                    {
                        D_801C3880->pts[i].hit = 1;
                        D_801C3880->pts[i].unk14 = D_801C3648[43];
                        D_801C3880->pts[i].unk1E = D_801C3648[12];
                        D_801C3880->pts[i].unk1C = D_801C3648[13];
                        D_801C3880->pts[i].unk18 = ((u8 *)a)[0xB];
                        for (j = D_801C3648[10] - 1; j >= 0; j--)
                        {
                            VECTOR w;

                            w.vx = n.vx;
                            w.vy = n.vy;
                            w.vz = n.vz;
                            mathMulTransVec(((MATRIX **)D_801F2E78)[j], &w, &n);
                        }
                        D_801C3880->pts[i].nx = -n.vx;
                        D_801C3880->pts[i].ny = -n.vy;
                        D_801C3880->pts[i].nz = -n.vz;
                        D_801C3880->pts[i].depth = -d;
                    }
                }
            }
        }
    }
}

} /* extern "C" */
