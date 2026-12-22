#include "engine_draw.h"
#include "engine_math.h"
#include "engine_render.h"
#include "main_a.h"
#include "sdk.h"
#include "view.h"

extern "C"
{

s32 D_801BC170[4];
s32 D_801C3634;
s32 D_801C3638;

static u8 *D_801F2E40[4];
static s32 D_801F2E50[4];
static CdlFILE D_801F2E60;

void func_8016679C(void *ot, void *spad)
{
    func_800EFA28((PrimCtx *)ot, (WorldPrim *)spad);
}

void func_801667BC(s32 i)
{
    MATRIX zero;
    LightEnv *l = func_8016F210(0);
    View *v;
    RenderFrame *f;
    u32 mode;

    HDP_SPAD->unk3C0 = func_8016CE84();
    v = func_801793C0(i);
    HDP_SPAD->unk3B4.vx = v->unk8.vx;
    HDP_SPAD->unk3B4.vy = v->unk8.vy;
    HDP_SPAD->unk3B4.vz = v->unk8.vz;
    zero.t[0] = 0;
    zero.t[1] = 0;
    zero.t[2] = 0;
    SetRotMatrix((MATRIX *)&v->unk14);
    SetLightMatrix(&l->light);
    SetTransMatrix(&zero);
    SetColorMatrix(&l->color);
    SetBackColor(l->unk0[0], l->unk0[1], l->unk0[2]);
    f = (RenderFrame *)func_80179894(i);
    HDP_SPAD->unk3C7 = 1;
    mode = 0xE1000000;
    if (f->draw.dtd != 0)
    {
        mode |= 0x200;
    }
    if (f->draw.dfe != 0)
    {
        mode |= 0x400;
    }
    HDP_SPAD->mode = mode;
}

s32 func_801668B0(s32 fd)
{
    fd &= 3;
    return *D_801F2E40[fd]++;
}

s32 func_801668E0(s32 unused, s32 i)
{
    i &= 3;
    return (s32)--D_801F2E40[i];
}

s32 func_80166908(u8 *buf, char *name)
{
    s32 i;

    for (i = 0; i < 4; i++)
    {
        if (!D_801BC170[i])
        {
            D_801BC170[i] = 1;
            D_801F2E50[i] = func_80166D2C((void *)buf, name);
            D_801F2E40[i] = buf;
            buf[D_801F2E50[i]] = 0xFF;
            return i;
        }
    }
    return -1;
}

void func_801669B4(s32 i)
{
    D_801BC170[i] = 0;
}

s32 fileioOpenFile(char *name, s32 *size)
{
    char path[40];
    u8 param[8];
    u8 result[8];
    u8 failed = 1;
    u8 done = 0;
    u8 mode;
    s32 tries = 0;

    sprintf(path, "\\\\%s;1", name);
    fileioWaitCdSync();
    param[0] = CdlModeSpeed;
    CdControl(CdlGetparam, param, result);
    mode = result[1];
    param[0] = CdlModeSpeed;
    while (!CdControl(CdlSetmode, param, 0))
    {
    }
    if (!(mode & CdlModeSpeed))
    {
        VSync(3);
    }
    while (!done)
    {
        if (CdSearchFile(&D_801F2E60, path))
        {
            done = 1;
            failed = 0;
        }
        else if (tries >= 300)
        {
            done = 1;
        }
        else
        {
            tries++;
            VSync(0);
        }
    }
    if (failed)
    {
        *size = 0;
        return 0;
    }
    *size = D_801F2E60.size;
    do
    {
        fileioWaitCdSync();
    } while (!CdControl(CdlSetloc, (u_char *)&D_801F2E60, 0));
    return 1;
}

s32 func_80166B20(char *name, s32 *size)
{
    return fileioOpenFile(name, size);
}

/* seek (blocking) to byte offset off inside the open file; whence must be 0 */
s32 fileioSeek(s32 fd, s32 off, s32 whence)
{
    CdlLOC loc;

    if (whence)
    {
        return -1;
    }
    CdIntToPos(CdPosToInt(&D_801F2E60.pos) + off / 2048, &loc);
    do
    {
        fileioWaitCdSync();
    } while (!CdControlB(CdlSeekL, (u_char *)&loc, 0));
    return 1;
}

/* look a file up and seek to it */
s32 fileioSeekToFile(char *name)
{
    CdSearchFile(&D_801F2E60, name);
    do
    {
        fileioWaitCdSync();
    } while (!CdControl(CdlSeekL, (u_char *)&D_801F2E60, 0));
    return 0;
}

s32 fileioReadFile(s32 fd, void *buf, s32 size)
{
    u8 result[8];
    s32 ret = 0;
    s32 sectors = (size + 2047) / 2048;
    s32 done = 0;

    for (;;)
    {
        if (done)
        {
            goto out;
        }
        func_8015828C(sectors, buf, 0x81);
        CdReadSync(0, result);
        if (result[0] == 0x22)
        {
            ret = size;
            done = 1;
        }
        else
        {
            do
            {
                fileioWaitCdSync();
            } while (!CdControl(CdlSetloc, (u_char *)&D_801F2E60, 0));
            ret = 0;
        }
    }
out:
    return ret;
}

/* start reading size bytes into buf */
s32 fileioReadFileAsync(s32 fd, void *buf, s32 size)
{
    return func_8015828C((size + 2047) / 2048, buf, CdlModeSpeed | CdlModeDA);
}

/* 1 when the asynchronous read is done */
s32 fileioAsyncReadCompleted(void)
{
    u_char result[8];

    return CdReadSync(1, result) == 0;
}

s32 func_80166D24(...)
{
    return 0;
}

#ifdef NON_MATCHING
s32 func_80166D2C(void *buf, char *name)
{
    s32 size = -1;
    s32 fd;

    do
    {
        fd = fileioOpenFile(name, &size);
        if (fd == -1)
        {
            fd = 0;
            break;
        }
        {
            s32 n = fileioReadFile(fd, buf, size);
            func_80166D24(fd);
            fd = n;
        }
    } while (size != fd);
    return fd;
}
#else
INCLUDE_ASM("asm/main/nonmatchings/engine_draw", func_80166D2C);
#endif

s32 func_80166DC0(char *out, char *name, s32 size)
{
    return 0;
}

void fileioInit(s32 a, s32 b)
{
    D_801C3634 = a;
    D_801C3638 = b;
    func_80166E90();
    CdSetDebug(0);
}

s32 func_80166DF8(void)
{
    return 1;
}

/* format a file name into buf */
char *fileioFormatName(char *buf, char *name)
{
    sprintf(buf, "%s", name);
    return buf;
}

void func_80166E34(void)
{
    func_80166E54();
}

s32 func_80166E54(void)
{
    return 0x44;
}

/* wait for the CD command to complete */
void fileioWaitCdSync(void)
{
    u_char result[8];

    while (CdSync(1, result) != CdlComplete)
    {
    }
}

} /* extern "C" */
