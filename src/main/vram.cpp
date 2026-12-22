#include "vram.h"
#include "engine_a.h"
#include "engine_c.h"
#include "engine_render.h"
#include "game_mode.h"
#include "objects.h"
#include "sdk.h"

extern "C"
{

s32 D_801C335C = 0;

static TexSlot *D_801C37EC;
static u32 *D_801C37F0;
static void **D_801C37F4;
static BitmapRecord *D_801C37F8;
static u32 *D_801C37FC;
static s32 D_801C3800;
static s32 D_801C3804;
static s32 D_801C3808;
static char D_801CBA80[112];
static char D_801CBAF0[104];

/* the model and texture files of a car or a level */
void func_80130C7C(char *name)
{
    sprintf(D_801CBA80, "%s.dmd", name);
    sprintf(D_801CBAF0, "%s.tms", name);
}

static inline s32 texSlotOf(u8 *uv) { return D_801C3808 * 26 + (*(u16 *)(uv + 6) & 0x1F); }

void func_80130CCC(TexModel *m)
{
    s32 i = 0;
    u8 *p = m->prims;
    u8 count = m->count;
    s32 n = count;
    s32 x, idx;
    s32 v;

    while (1)
    {
        u8 *uv;
        TexPage *uv1;

        if (!(i < n))
        {
            break;
        }
        if (*(s32 *)p & 0x40)
        {
            uv = p + 0xC;
            uv1 = (TexPage *)(p + 0x10);
            idx = texSlotOf(uv);
            *(u16 *)(uv + 2) = ((D_801C37EC[idx].clutX >> 4) & 0x3F) | ((D_801C37EC[idx].clutY & 0x3FF) << 6);
            uv1->page = D_801C37EC[idx].tpage;
            if ((*(s32 *)(p + 0x10) & 0x1800000) == 0)
            {
                x = D_801C37EC[idx].x % 64 * 4;
                v = (u8)D_801C37EC[idx].y;
            }
            else if ((*(s32 *)(p + 0x10) & 0x1800000) == 0x800000)
            {
                x = D_801C37EC[idx].x % 64 * 2;
                v = (u8)D_801C37EC[idx].y;
            }
            else
            {
                x = D_801C37EC[idx].x % 64;
                v = (u8)D_801C37EC[idx].y;
            }
            if (*(s32 *)p & 0x80)
            {
                TexWin *e = (TexWin *)(p + (p[1] >> 4) * 4) - 1;

                e->x = x >> 3;
                e->y = v >> 3;
            }
            else
            {
                uv[0] += x;
                uv[1] += v;
                uv[4] += x;
                uv[5] += v;
                uv[8] += x;
                uv[9] += v;
                if (*(s32 *)p & 1)
                {
                    uv[10] += x;
                    uv[11] += v;
                }
            }
        }
        p += (p[1] >> 4) * 4;
        i++;
    }
}

s32 vramPlaceTexture(GsIMAGE *info, s32 col, s32 row)
{
    RECT r;
    BitmapRecord *known;
    s32 found = 0;
    s32 result = 0;
    s32 idx;
    s32 w, h;
    s32 px, py, x, y;
    s32 start = 0;

    D_801C3808 = row;
    idx = row * 26 + col;
    known = bitmapFindRecord(D_801C37FC[col]);
    if (known)
    {
        D_801C37EC[idx].tpage = known->slot.tpage;
        D_801C37EC[idx].x = known->slot.x;
        D_801C37EC[idx].y = known->slot.y;
        D_801C37EC[idx].clutX = known->slot.clutX;
        D_801C37EC[idx].clutY = known->slot.clutY;
        return 1;
    }
    w = info->pw;
    h = info->ph;
    for (py = 256; py < 512 && !found; py += 256)
    {
        for (px = start; px < 1024 && !found; px += 256)
        {
            for (x = px; x < px + 256 && !found; x += w)
            {
                for (y = py; y < py + 256 && !found; y += h)
                {
                    if (bitmapIsFreeXY(x, y))
                    {
                        bitmapMarkRect(x, y, w, h);
                        r.x = x;
                        r.y = y;
                        r.w = w;
                        r.h = h;
                        LoadImage(&r, info->pixel);
                        DrawSync(0);
                        result = 1;
                        if ((info->pmode >> 3) & 1)
                        {
                            if ((info->pmode & 7) == 0)
                            {
                                result = vramUploadClut(16, 1, info->clut, col, row);
                            }
                            else if ((info->pmode & 7) == 1)
                            {
                                result = vramUploadClut(256, 1, info->clut, col, row);
                            }
                        }
                        D_801C37EC[idx].tpage = GetTPage(info->pmode, 0, x, y) & 0x1F;
                        D_801C37EC[idx].x = x;
                        D_801C37EC[idx].y = y;
                        found = 1;
                    }
                }
            }
        }
    }
    return result;
}

s32 vramUploadClut(s32 w, s32 h, u_long *img, s32 col, s32 row)
{
    RECT r;
    s32 found = 0;
    s32 result = 0;
    s32 idx = row * 26 + col;
    s32 px, py, x, y;

    for (py = 0; py < 512 && !found; py += 256)
    {
        for (px = 0; px < 1024 && !found; px += 256)
        {
            for (y = py; y < py + 256 && !found; y += h)
            {
                for (x = px; x < px + 256 && !found; x += w)
                {
                    if (bitmapIsFreeXY(x, y))
                    {
                        bitmapMarkRect(x, y, w, h);
                        D_801C37EC[idx].clutX = x;
                        D_801C37EC[idx].clutY = y;
                        r.x = x;
                        r.y = y;
                        r.w = w;
                        r.h = h;
                        LoadImage(&r, img);
                        DrawSync(0);
                        result = 1;
                        found = 1;
                    }
                }
            }
        }
    }
    return result;
}

void func_801313FC(s32 *f, s32 b)
{
    s32 delta = (s32)f - (s32)0x800201D0 /* the address the file was made for */;
    s32 *p;
    u32 i, n;
    Obj *o;

    D_801C3808 = b;
    if (f[0] != 0x50535844)
    {
        exit(-1);
    }
    if (f[1] != 0x43)
    {
        exit(-1);
    }
    func_8016CE78(f[4]);
    D_801C3804 = f[4];
    p = f + 5;
    p = (s32 *)*p;
    p = (s32 *)((s32)p + delta);
    n = *p++;
    for (i = 0; i < n; i++)
    {
        if (*p == 0)
        {
            p++;
        }
        else
        {
            if ((o = (Obj *)(*p + delta)) == 0)
            {
                break;
            }
            func_80131518(o, delta);
            func_801643F8(o, D_801C3804, (void (*)(...))func_801143B8);
            p++;
        }
    }
}

void func_80131518(Obj *o, s32 delta)
{
    s32 top;
    AnimHdr *h;

    D_801C37F4[0] = o;
    top = 1;
    while (top > 0)
    {
        top--;
        h = (AnimHdr *)D_801C37F4[top];
        if (h == 0)
        {
            continue;
        }
        switch (*(u8 *)h & 0xF)
        {
        case 0:
        {
            TexModel *n = (TexModel *)h;
            if (!(h->word & 0x80000000))
            {
                n->unk4 += delta;
                n->unk8 += delta;
                n->prims += delta;
                func_80130CCC(n);
            }
            n->unk3 |= 0x80;
            break;
        }
        case 1:
        {
            HdpSphere *n = (HdpSphere *)h;
            s32 i;
            if (!(n->hdr.word & 0x80000000))
            {
                for (i = 0; i < (s32)n->hdr.f.count; i++)
                {
                    n->hit[i] = (u8 *)n->hit[i] + delta;
                    D_801C37F4[top++] = n->hit[i];
                }
            }
            ((u8 *)n)[3] |= 0x80;
            break;
        }
        case 14:
        {
            HdpMove *n = (HdpMove *)h;
            func_80179C74((U1C *)n, delta);
            if (!(n->hdr.word & 0x80000000))
            {
                n->pos.vx += delta;
                D_801C37F4[top++] = (void *)n->pos.vx;
            }
            ((u8 *)n)[3] |= 0x80;
            break;
        }
        case 2:
        {
            HdpBands *n = (HdpBands *)h;
            s32 i;
            if (!(n->hdr.word & 0x80000000))
            {
                for (i = 0; i < (s32)n->hdr.f.count; i++)
                {
                    n->band[i].hit = (u8 *)n->band[i].hit + delta;
                    D_801C37F4[top++] = n->band[i].hit;
                }
            }
            ((u8 *)n)[3] |= 0x80;
            break;
        }
        case 3:
        {
            HdpFrames *n = (HdpFrames *)h;
            s32 i;
            if (!(n->hdr.word & 0x80000000))
            {
                for (i = 0; i < (s32)n->hdr.f.count; i++)
                {
                    n->hit[i] = (u8 *)n->hit[i] + delta;
                    D_801C37F4[top++] = n->hit[i];
                }
                if (n->unk1C != 0)
                {
                    n->unk1C += delta;
                }
            }
            ((u8 *)n)[3] |= 0x80;
            break;
        }
        case 4:
        {
            HdpMove *n = (HdpMove *)h;
            s32 i;
            if (!(n->hdr.word & 0x80000000))
            {
                for (i = 0; i < (s32)n->hdr.f.count; i++)
                {
                    n->hit[i] = (u8 *)n->hit[i] + delta;
                    D_801C37F4[top++] = n->hit[i];
                }
            }
            ((u8 *)n)[3] |= 0x80;
            break;
        }
        case 5:
        {
            HdpTurn *n = (HdpTurn *)h;
            s32 i;
            if (!(n->hdr.word & 0x80000000))
            {
                for (i = 0; i < (s32)n->hdr.f.count; i++)
                {
                    n->hit[i] = (u8 *)n->hit[i] + delta;
                    D_801C37F4[top++] = n->hit[i];
                }
            }
            ((u8 *)n)[3] |= 0x80;
            break;
        }
        case 9:
        {
            HdpSteps *n = (HdpSteps *)h;
            s32 i;
            if (!(n->hdr.word & 0x80000000))
            {
                for (i = 0; i < (s32)n->hdr.f.count; i++)
                {
                    if (n->unk8 != 0)
                    {
                        n->unk8 += delta;
                    }
                    n->hit[i] = (u8 *)n->hit[i] + delta;
                    D_801C37F4[top++] = n->hit[i];
                }
            }
            ((u8 *)n)[3] |= 0x80;
            break;
        }
        case 11:
        {
            HdpSplit *n = (HdpSplit *)h;
            if (!(h->word & 0x80000000))
            {
                n->unk4 = (u8 *)n->unk4 + delta;
                n->unk8 = (u8 *)n->unk8 + delta;
                D_801C37F4[top++] = n->unk4;
                D_801C37F4[top++] = n->unk8;
            }
            ((u8 *)n)[3] |= 0x80;
            break;
        }
        case 8:
            ((u8 *)h)[3] |= 0x80;
            break;
        case 12:
        {
            HdpScale *n = (HdpScale *)h;
            s32 i;
            if (!(n->hdr.word & 0x80000000))
            {
                for (i = 0; i < (s32)n->hdr.f.count; i++)
                {
                    n->hit[i] = (u8 *)n->hit[i] + delta;
                    D_801C37F4[top++] = n->hit[i];
                }
            }
            ((u8 *)n)[3] |= 0x80;
            break;
        }
        }
    }
}

void bitmapSetupStorage(void)
{
    u32 *bits;

    D_801C37F4 = (void **)func_8016CE50();
    bits = (u32 *)func_80132F8C();
    D_801C37F0 = bits;
    D_801C37EC = (TexSlot *)((u8 *)bits + 0x10004);
    D_801C37F8 = (BitmapRecord *)func_80132F98();
}

void func_80131AC4(void)
{
    s32 i;
    u32 *p;

    bitmapSetupStorage();
    for (i = 0, p = D_801C37F0; i < 0x4000; i++)
    {
        *p = 0;
        p++;
    }
    D_801C335C = 1;
    bitmapMarkRect(0, 0, 640, 256);
    bitmapMarkRect(960, 256, 64, 64);
    D_801C3800 = 0;
}

void func_80131B34(void)
{
    D_801C335C = 0;
}

void bitmapMarkRect(s32 x, s32 y, s32 w, s32 h)
{
    s32 row, col;

    if (!D_801C335C)
    {
        return;
    }
    for (row = y; row < y + h; row++)
    {
        for (col = x; col < x + w; col++)
        {
            bitmapMarkUsed(row, col);
        }
    }
}

/* is VRAM cell (x, y) free? */
s32 bitmapIsFreeXY(s32 x, s32 y)
{
    return bitmapIsFree(y, x);
}

s32 bitmapIsFree(s32 y, s32 x)
{
    s32 bit = (y << 10) + x;
    s32 sh = bit % 32;

    bit >>= 5;
    return (D_801C37F0[bit] & (1 << sh)) == 0;
}

void bitmapMarkUsed(s32 y, s32 x)
{
    s32 bit = (y << 10) + x;
    s32 sh = bit % 32;

    bit >>= 5;
    D_801C37F0[bit] |= 1 << sh;
}

s32 bitmapAddRecord(GsIMAGE *info, s32 index, s32 flag)
{
    BitmapRecord *rec;
    s32 slot = D_801C3808 * 26 + index;

    if (D_801C335C != 0)
    {
        rec = &D_801C37F8[D_801C3800];
        rec->key = D_801C37FC[index];
        if (flag != 0)
        {
            rec->slot.tpage = D_801C37EC[slot].tpage;
            rec->slot.x = D_801C37EC[slot].x;
            rec->slot.y = D_801C37EC[slot].y;
            rec->slot.clutX = D_801C37EC[slot].clutX;
            rec->slot.clutY = D_801C37EC[slot].clutY;
        }
        else
        {
            rec->slot.tpage = GetTPage(info->pmode, 0, info->px, info->py) & 0x1F;
            rec->slot.x = info->px;
            rec->slot.y = info->py;
            rec->slot.clutX = info->cx;
            rec->slot.clutY = info->cy;
        }
        D_801C3800++;
    }
}

void bitmapSetKeyTable(u32 *keys)
{
    D_801C37FC = keys;
}

BitmapRecord *bitmapFindRecord(u32 key)
{
    s32 i;
    BitmapRecord *rec;

    for (i = 0; i < D_801C3800; i++)
    {
        rec = &D_801C37F8[i];
        if (rec->key == key)
        {
            return rec;
        }
    }
    return 0;
}

/* register a TIM image: upload its pixels (and CLUT) to VRAM and mark the area used, or hand it to
 * vramPlaceTexture when flag is set; then record it */
s32 bitmapRegisterTim(u_long *tim, s32 flag, s32 index)
{
    RECT rect;
    GsIMAGE info;

    GsGetTimInfo(tim + 1, &info);
    if (flag != 0)
    {
        vramPlaceTexture(&info, index, flag);
    }
    else
    {
        rect.x = info.px;
        rect.y = info.py;
        rect.w = info.pw;
        rect.h = info.ph;
        LoadImage(&rect, info.pixel);
        bitmapMarkRect(rect.x, rect.y, rect.w, rect.h);
        if ((info.pmode >> 3) & 1)
        { /* the TIM has a CLUT */
            rect.x = info.cx;
            rect.y = info.cy;
            rect.w = info.cw;
            rect.h = info.ch;
            LoadImage(&rect, info.clut);
            bitmapMarkRect(rect.x, rect.y, rect.w, rect.h);
        }
    }
    return bitmapAddRecord(&info, index, flag);
}

/* parse a TIM container ("TXSP", version 0x43): result word, entry count, the key table, then the
 * entries, each preceded by its size */
s32 bitmapParseContainer(u32 *data, s32 flag)
{
    u32 size;
    s32 result;
    s32 count;
    s32 i;

    if (data == 0)
    {
        return 0;
    }
    if (*data != 0x50535854)
    {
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
    bitmapSetKeyTable(data);
    data += count;
    size = *data;
    for (i = 0; i < count; i++)
    {
        data++;
        bitmapRegisterTim((u_long *)data, flag, i);
        data += size >> 2;
        size = *data;
    }
    return result;
}

} /* extern "C" */
