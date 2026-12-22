#include "link_session.h"
#include "timer.h"

extern "C"
{

s32 D_801C32E0 = 0;
s32 D_801C32E4 = 0;
s32 D_801C32E8 = 0;
s32 D_801C32EC = 0;
u32 D_801C32F0 = 0;
s32 D_801C32F4 = 0;
s32 D_801C32F8 = 0;
s32 D_801C32FC = 0;
s32 D_801C3300 = 0;
s32 D_801C3304 = 0;

s32 D_801C3310;

static s32 D_801C37C8;

/* 0 once the time has run out */
s32 func_8012CF24(void)
{
    if (D_801C32F8)
    {
        if (GetCurTics() - D_801C32F0 > (u32)(3000000 << D_801C37C8))
        {
            D_801C32F4 = 1;
            return 0;
        }
        D_801C32F4 = 0;
    }
    return 1;
}

/* open the link; 0 if there is no cable */
s32 func_8012CF84(void)
{
    D_801C32EC = 0;
    AddCOMB();
    if (!((((u_long)_comb_control(0, 0, 0) >> 7) ^ 1) & 1))
    {
        DelCOMB();
        return 0;
    }
    _comb_control(2, 0, 0);
    _comb_control(3, 0, 0);
    _comb_control(1, 3, 1036800);
    _comb_control(1, 4, 4);
    D_801C32E4 = open("sio:", 2);
    D_801C32E0 = open("sio:", 1);
    D_801C3310 = 0;
    D_801C37C8 = 0;
    D_801C3304 = 0;
    return 1;
}

/* find out which side of the link this is: 0 first, 1 second, -1 not yet known */
s32 func_8012D058(void)
{
    s32 r = -1;

    D_801C32F0 = GetCurTics();
    if (_comb_control(3, 1, 0) != 0)
    {
        if (D_801C3310 == 0)
        {
            D_801C32E8 = 0;
            D_801C32EC = 1;
            _comb_control(3, 0, 1);
            r = 0;
        }
        else
        {
            goto answered;
        }
    }
    else if (D_801C3310 != 0)
    {
    answered:
        if (_comb_control(3, 1, 0) != 0)
        {
            D_801C32E8 = 1;
            D_801C32EC = 1;
            r = 1;
        }
    }
    else
    {
        _comb_control(3, 0, 1);
        D_801C3310 = 1;
    }
    _comb_control(4, 0, (u_long)func_8012CF24);
    return r;
}

/* close the link cable */
void func_8012D130(void)
{
    D_801C32EC = 0;
    D_801C32E8 = 0;
    D_801C32F0 = GetCurTics();
    _comb_control(4, 0, 0);
    if (D_801C32E4)
    {
        close(D_801C32E4);
        D_801C32E4 = 0;
    }
    if (D_801C32E0)
    {
        close(D_801C32E0);
        D_801C32E0 = 0;
    }
    DelCOMB();
}

/* send a packet, its first byte the sum of the others */
s32 func_8012D1AC(void *buf, s32 len)
{
    s32 tries = 3;
    s32 i, sent;
    u8 *sum = (u8 *)buf;
    u8 *p = sum + 1;

    *sum = 0;
    for (i = 1; i < len; i++)
    {
        *sum += *p++;
    }
    D_801C32F0 = GetCurTics();
    sent = write(D_801C32E4, buf, len);
    while (sent != len && tries != 0)
    {
        sent += write(D_801C32E4, (u8 *)buf + sent, len - sent);
        tries--;
    }
    if (sent != len)
    {
        D_801C37C8 = 1;
    }
    else
    {
        D_801C37C8 = 0;
    }
    return sent;
}

s32 func_8012D290(u8 *buf, s32 len)
{
    s32 tries, i, got;
    u8 sum;
    u8 *q;
    u8 *p;

    D_801C32F0 = GetCurTics();
    got = read(D_801C32E0, buf, len);
    tries = 3;
    while (got != len)
    {
        if (tries == 0)
        {
            break;
        }
        D_801C32F0 = GetCurTics();
        got += read(D_801C32E0, buf + got, len - got);
        if (D_801C32F4 != 0)
        {
            if (got == 0)
            {
                D_801C3304++;
            }
            return 0;
        }
        tries--;
    }
    if (got != len && got == 0)
    {
        D_801C3304++;
        return 0;
    }
    sum = 0;
    p = buf + 1;
    q = buf;
    for (i = 1; i < len; i++)
    {
        sum += *p++;
    }
    D_801C3300 = 0;
    if (sum == *q)
    {
        D_801C37C8 = 0;
        D_801C3304 = 0;
    }
    return sum == *q;
}

void func_8012D3D0(void)
{
    D_801C32F0 = GetCurTics();
    ResetGraph(1);
    _comb_control(3, 0, 1);
    while (_comb_control(3, 1, 0))
    {
    }
    SetDispMask(0);
    _comb_control(5, 0, 0);
    _comb_control(3, 0, 0);
    VSync(0);
    SetDispMask(1);
}

} /* extern "C" */
