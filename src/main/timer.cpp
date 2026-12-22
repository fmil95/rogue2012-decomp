#include "main.h"

extern "C" {

/* start root counter 2, which counts time */
void func_80178810(void) {
    D_801C2DF0 = 0;
    EnterCriticalSection();
    D_801F5088 = OpenEvent(RCntCNT2, EvSpINT, EvMdINTR, (long (*)())func_80178AB0);
    ExitCriticalSection();
    EnableEvent(D_801F5088);
    SetRCnt(RCntCNT2, 0xFFFF, RCntMdINTR);
    StartRCnt(RCntCNT2);
    D_801C2DE0 = 0;
    D_801F508C = 60;
}

void func_801788A0(void) {
    StopRCnt(RCntCNT2);
    DisableEvent(D_801F5088);
    CloseEvent(D_801F5088);
}

/* root counter 2 plus the ticks its interrupt has counted */
u32 GetCurTics(void) {
    u32 low = GetRCnt(RCntCNT2);

    return D_801C2DF0 + low;
}

void func_80178910(void) {
    u32 now = GetCurTics();
    u32 d = now - D_801C2DE8;

    D_801C2DE8 = now;
    D_801C2DEC = now;
    D_801C2DE4 = d;
    D_801C2DD8 = (d + 35309) / 70618;
    if (D_801C2DD8 <= 0) {
        D_801C2DD8 = 3;
    }
    D_801C2DDC = D_801F508C / D_801C2DD8;
    if (D_801C2DD8 > 5) {
        D_801C2DD8 = 5;
    }
    D_801C2DDA = D_801F508C / D_801C2DD8;
    if (D_801C2DDA <= 0) {
        D_801C2DDA = 1;
    }
    D_801C2DE0++;
}

u32 func_80178A00(void) {
    return D_801C2DDC;
}

void func_80178A10(s16 v) {
    D_801C2DD8 = v;
}

s32 timerGetFrameTicks(void) {
    return D_801C2DD8;
}

s32 func_80178A2C(void) {
    return D_801C2DDA;
}

u32 timerGetFrameUsec(void) {
    return D_801C2DE4 * 236 / 1000;
}

u32 func_80178A70(void) {
    return D_801C2DE0;
}

void func_80178A80(u32 v) {
    D_801C2DE0 = v;
}

void func_80178A8C(void) {
    D_801C2DE8 = GetCurTics();
}

/* the root counter wrapped */
void func_80178AB0(void) {
    D_801C2DF0 += 0xFFFF;
}

s32 timerTicsToFrameRate(s32 tics) {
    s32 div = ((u32)tics + 0x89ED) / 70618U;
    s32 rate;

    if (div > 0) {
        rate = D_801F508C / div;
        if (rate > 0) {
            goto out;
        }
    }
    rate = 1;
out:
    return rate;
}

INCLUDE_ASM("asm/main/nonmatchings/timer", CloseEvent);

INCLUDE_ASM("asm/main/nonmatchings/timer", DisableEvent);

INCLUDE_ASM("asm/main/nonmatchings/timer", SetRCnt);

INCLUDE_ASM("asm/main/nonmatchings/timer", GetRCnt);

INCLUDE_ASM("asm/main/nonmatchings/timer", StartRCnt);

INCLUDE_ASM("asm/main/nonmatchings/timer", StopRCnt);

INCLUDE_ASM("asm/main/nonmatchings/timer", ResetRCnt);

void func_80178CB0(void) {
}

} /* extern "C" */
