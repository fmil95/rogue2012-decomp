#include "game_c.h"
#include "engine_anim.h"
#include "engine_c.h"
#include "engine_draw.h"
#include "engine_math.h"
#include "engine_sfx.h"
#include "game_main.h"
#include "game_mode.h"
#include "sdk.h"
#include "world.h"

extern "C"
{

u16 D_801B3A44[3][2] = {{0x824F, 48}, {0x8260, 65}, {0x8281, 97}};

char *D_801B3A50[17] = {
    "BIGGS", "NUN", "NECRO", "ORANGE", "RATMAN", "OZONE", "BUNNY", "ELVIS", "GATOR", "SNAKE", "FRANS", "",
    "STILL", "NIGHT", "BIGDAD", "ALIEN", "HELI"};

SfxDef D_801B3A94[110] = {
    {0, 0, 0, 2, 1, 1000},
    {1, 0, 1, 2, 1, 1000},
    {2, 0, 2, 2, 1, 1000},
    {3, 0, 3, 2, 1, 1000},
    {4, 0, 4, 2, 1, 1000},
    {5, 0, 5, 1, 1, 1000},
    {6, 0, 6, 2, 1, 1000},
    {7, 0, 7, 1, 1, 1000},
    {8, 0, 8, 2, 1, 5000},
    {9, 0, 9, 1, 1, 4000},
    {10, 0, 10, 1, 1, 4000},
    {11, 0, 11, 1, 1, 4000},
    {12, 0, 12, 2, 1, 2500},
    {13, 0, 13, 4, 1, 5000},
    {14, 0, 14, 2, 1, 5000},
    {15, 0, 15, 2, 1, 5000},
    {16, 0, 16, 2, 1, 5000},
    {17, 0, 17, 2, 1, 15000},
    {18, 0, 18, 2, 1, 4000},
    {19, 0, 19, 2, 1, 4000},
    {20, 0, 20, 2, 1, 4000},
    {21, 0, 21, 2, 1, 4000},
    {22, 0, 22, 3, 1, 6000},
    {23, 0, 23, 2, 1, 2500},
    {24, 0, 24, 2, 1, 2500},
    {25, 0, 25, 2, 1, 3500},
    {26, 0, 26, 1, 1, 1000},
    {27, 0, 27, 1, 1, 5000},
    {28, 0, 28, 1, 1, 1250},
    {29, 0, 29, 1, 1, 5000},
    {30, 0, 30, 2, 1, 2000},
    {31, 0, 31, 2, 1, 2000},
    {32, 0, 32, 1, 1, 2500},
    {33, 0, 33, 2, 1, 1000},
    {34, 0, 34, 2, 1, 3000},
    {35, 0, 35, 2, 1, 5000},
    {36, 0, 36, 1, 1, 1000},
    {37, 0, 37, 1, 1, 1000},
    {38, 0, 38, 2, 1, 5000},
    {39, 0, 39, 1, 100, 2500},
    {40, 0, 40, 1, 1, 3000},
    {41, 0, 41, 1, 1, 2500},
    {42, 0, 42, 3, 1, 2500},
    {43, 0, 43, 1, 1, 2500},
    {44, 1, 0, 8, 0, 5000},
    {45, 1, 1, 8, 0, 5000},
    {46, 1, 2, 8, 0, 5000},
    {47, 1, 3, 8, 0, 5000},
    {48, 1, 4, 8, 0, 5000},
    {49, 1, 5, 1, 0, 5000},
    {50, 2, 0, 1, 1000, 5000},
    {51, 2, 1, 1, 1000, 5000},
    {52, 2, 2, 1, 1000, 5000},
    {53, 2, 3, 1, 1000, 5000},
    {54, 3, 0, 1, 1, 3500},
    {55, 3, 1, 2, 1, 3500},
    {56, 4, 0, 1, 1, 3500},
    {57, 4, 1, 3, 1, 3500},
    {58, 5, 0, 1, 500, 1250},
    {59, 6, 0, 1, 1, 3500},
    {60, 7, 0, 1, 1, 3500},
    {61, 7, 1, 2, 1, 3500},
    {62, 8, 0, 2, 1, 3500},
    {63, 8, 1, 1, 1, 3500},
    {64, 9, 0, 1, 1, 3500},
    {65, 10, 0, 2, 1, 3500},
    {66, 10, 1, 1, 1, 3500},
    {67, 11, 0, 1, 1, 3500},
    {68, 12, 0, 1, 1, 3500},
    {69, 12, 1, 3, 1, 3500},
    {70, 13, 0, 2, 1, 3500},
    {71, 13, 1, 1, 1, 3500},
    {72, 14, 0, 2, 1, 3500},
    {73, 15, 0, 2, 1, 3500},
    {74, 15, 1, 2, 1, 3500},
    {75, 16, 0, 1, 1, 4500},
    {76, 16, 1, 1, 1, 4500},
    {77, 16, 2, 1, 1, 2000},
    {78, 16, 3, 2, 1, 3500},
    {79, 16, 4, 1, 1, 3500},
    {80, 16, 5, 3, 1, 3500},
    {81, 16, 6, 1, 1, 3500},
    {82, 16, 7, 5, 1, 4500},
    {83, 16, 8, 5, 1, 4500},
    {84, 16, 9, 1, 1, 5000},
    {85, 16, 10, 1, 1, 5000},
    {86, 16, 11, 1, 1, 5000},
    {87, 16, 12, 1, 1, 5000},
    {88, 17, 0, 1, 1, 3500},
    {89, 17, 1, 1, 1, 3500},
    {90, 20, 0, 1, 1, 2500},
    {91, 20, 1, 1, 1, 2500},
    {92, 20, 2, 1, 1, 5000},
    {93, 20, 3, 1, 1, 20000},
    {94, 21, 0, 4, 1, 2000},
    {95, 21, 1, 1, 1, 6000},
    {96, 22, 0, 1, 1, 2500},
    {97, 22, 1, 2, 1, 2500},
    {98, 22, 2, 1, 1, 5000},
    {99, 22, 3, 1, 1, 1250},
    {100, 24, 0, 1, 1, 5000},
    {101, 24, 1, 1, 1, 5000},
    {102, 24, 2, 1, 1, 5000},
    {103, 26, 0, 1, 1, 1000},
    {104, 26, 1, 1, 1, 5000},
    {105, 26, 2, 1, 1, 5000},
    {106, 26, 3, 1, 1, 5000},
    {107, 27, 0, 1, 10, 600},
    {108, 29, 0, 1, 1, 5000},
    {109, 30, 0, 1, 1, 5000}};

s32 D_801B432C[14] = {127, 127, 115, 110, 127, 110, 127, 127, 127, 122, 115, 118, 115, 115};
s32 D_801B4364[14] = {110, 127, 127, 127, 70, 127, 120, 127, 127, 127, 127, 127, 127, 127};

/* an ASCII digit or letter as Shift-JIS */
s32 func_8013B6F8(u8 c)
{
    s32 k;

    if (c >= '0' && c <= '9')
    {
        k = 0;
    }
    else if (c >= 'A' && c <= 'Z')
    {
        k = 1;
    }
    else if (c >= 'a' && c <= 'z')
    {
        k = 2;
    }
    else
    {
        return 0x8140;
    }
    return (u16)(D_801B3A44[k][0] + c - D_801B3A44[k][1]);
}

/* Shift-JIS (as stored) to an ASCII digit or letter */
s32 func_8013B770(u16 raw)
{
    u16 c = ((raw & 0xFF00) >> 8) | ((raw & 0xFF) << 8);
    s32 k;

    if (c >= 0x824F && c <= 0x8258)
    {
        k = 0;
    }
    else if (c >= 0x8260 && c <= 0x8279)
    {
        k = 1;
    }
    else if (c >= 0x8281 && c <= 0x829A)
    {
        k = 2;
    }
    else
    {
        return ' ';
    }
    return (u8)(D_801B3A44[k][1] + (c - D_801B3A44[k][0]));
}

void func_8013B7F8(u8 *dst, u8 *src)
{
    u8 *p;
    u16 c;

    if (dst && src)
    {
        p = dst;
        while (*src)
        {
            if (p >= dst + 64)
            {
                return;
            }
            c = func_8013B6F8(*src++);
            *p++ = c >> 8;
            *p++ = c;
        }
        if (p < dst + 64)
        {
            *p++ = 0;
            *p = 0;
        }
    }
}

void func_8013B8AC(u8 *dst, u16 *src)
{
    if (src && dst)
    {
        u16 *end = src + 32;

        while (*src && src != end)
        {
            *dst++ = func_8013B770(*src++);
        }
        *dst = 0;
    }
}

static inline void cycleInit(Cycle *c, s32 max)
{
    c->cur = 1;
    c->max = max;
}

void func_8013B928(SoundBank *b)
{
    s32 i;

    SsSetMVol(95, 95);
    func_8017D4E8(b);
    b->unk4 = PSX_RAM(0x80010000);
    for (i = 0; i < 31; i++)
    {
        b->unk8[i] = 0;
    }
    b->unk84 = 0;
    b->unk88 = 0;
    func_8013CEA0(&b->unk8C[0], 0x24);
    func_8013CEA0(&b->unk8C[1], 0x12);
    func_8013CEA0(&b->unk8C[2], 0x13);
    func_8013CEA0(&b->unk8C[3], 0x14);
    func_8013CEA0(&b->unk8C[4], 0x16);
    func_8013CEA0(&b->unk8C[5], 0x17);
    func_8013CEA0(&b->unk8C[6], 0x1C);
    func_8013CEA0(&b->unk8C[7], 0x26);
    func_8013CEA0(&b->unk8C[8], 0x38);
    func_8013CEA0(&b->unk8C[9], 0x3A);
    func_8013CEA0(&b->unk8C[10], 0x3B);
    func_8013CEA0(&b->unk8C[11], 0x41);
    func_8013CEA0(&b->unk8C[12], 0x46);
    func_8013CEA0(&b->unk8C[13], 0x4E);
    b->unk268[0] = 0;
    b->unk268[1] = 0;
    b->unk270[0] = 0;
    b->unk270[1] = 0;
    b->unk280[0] = 0;
    b->unk280[1] = 0;
    b->unk214 = -1;
    cycleInit(&b->unk218[0], D_801B3A94[9].unk8);
    cycleInit(&b->unk218[1], D_801B3A94[10].unk8);
    cycleInit(&b->unk218[2], D_801B3A94[11].unk8);
    b->unk230[0] = -1;
    b->unk230[1] = -1;
    b->unk230[2] = -1;
    cycleInit(&b->unk23C[0], D_801B3A94[14].unk8);
    cycleInit(&b->unk23C[1], D_801B3A94[15].unk8);
    cycleInit(&b->unk23C[2], D_801B3A94[16].unk8);
    b->unk264 = -1;
    cycleInit(&b->unk288[0], D_801B3A94[24].unk8);
    cycleInit(&b->unk288[4], D_801B3A94[33].unk8);
    cycleInit(&b->unk288[1], D_801B3A94[35].unk8);
    cycleInit(&b->unk288[2], D_801B3A94[42].unk8);
    cycleInit(&b->unk288[3], D_801B3A94[57].unk8);
    b->unk254 = 10;
    b->unk258 = 0;
    b->unk25C = 0;
    b->unk260 = 127;
    b->unk278[0] = 0;
    b->unk278[1] = 0;
    b->unk2B0[0] = 0;
    b->unk2B0[1] = 0;
    b->unk2B0[2] = 0;
}

static inline void bankStop(SoundBank *b, s32 id)
{
    D_801C31CC.id = id;
    func_8013BEA8((s32)b);
}

static inline void bankPlayAt(SoundBank *b, s32 id, Vec3 *pos)
{
    D_801C31CC.id = id;
    D_801C31CC.idx = id;
    soundSetPos(pos);
    func_8013BDCC((s32 *)b, 0, 0);
}
void func_8013BB4C(SoundBank *b)
{
    s32 i, j, id;

    if (D_801C34EC->unk12688 == 1)
    {
        Vec3 pos;

        pos.vx = -4880;
        pos.vy = 1000;
        pos.vz = -24;
        bankPlayAt(b, 39, &pos);
    }
    if (b->unk2B0[0] == 0)
    {
        bankStop(b, 26);
    }
    if (b->unk2B0[1] == 0)
    {
        bankStop(b, 63);
    }
    if (b->unk2B0[2] == 0)
    {
        bankStop(b, 43);
    }
    if (b->unk214 > 0)
    {
        b->unk214--;
    }
    for (i = 0; i < 3; i++)
    {
        if (b->unk230[i] > 0)
        {
            b->unk230[i]--;
        }
    }
    if (b->unk264 > 0)
    {
        b->unk264--;
    }
    if (b->unk25C == 0 && b->unk258 == 0)
    {
        b->unk258 = 1;
    }
    if (b->unk258 != 0)
    {
        id = 37;
        D_801C31CC.id = 37;
        D_801C31CC.idx = id;
        if (b->unk260 <= 0)
        {
            func_8013BEA8((s32)b);
            b->unk258 = 0;
        }
        else
        {
            b->unk260 -= b->unk254;
            D_801C31CC.unk18 = b->unk260;
            func_8013BDCC((s32 *)b, 0, 0);
        }
    }
    b->unk25C = 0;
    func_8013CF68((SfxDue *)&b->unk8C[0]);
    for (j = 0; j < 13; j++)
    {
        func_8013CF68((SfxDue *)&b->unk8C[1 + j]);
    }
    b->unk278[0] = func_8016B6DC(1, 0);
    b->unk278[1] = func_8016B6DC(1, 1);
    b->unk2B0[0] = 0;
    b->unk2B0[1] = 0;
    b->unk2B0[2] = 0;
    func_8017DE0C();
}

void func_8013BDCC(s32 *bank, s32 vary, s32 c)
{
    s32 id = D_801C31CC.id;

#ifdef PLATFORM_PC
    if (id == -1) /* no sound: the entry before the table was only read */
    {
        func_8017DDC8();
        return;
    }
#endif
    bank += D_801B3A94[id].unk4;
    if (bank[2])
    {
        if (id != -1)
        {
            D_801C31CC.unk34 = D_801B3A94[id].unk4;
            D_801C31CC.unk36 = D_801B3A94[id].unk6;
            if (c)
            {
                D_801C31CC.unk1C = 24;
            }
            else
            {
                D_801C31CC.unk1C = D_801B3A94[id].unk8;
            }
            {
                s32 a = D_801B3A94[id].unkC;
                s32 b = D_801B3A94[id].unk10;

                D_801C31CC.unk24 = a;
                D_801C31CC.unk28 = (s32)b;
            }
            if (vary)
            {
                func_8017D5BC();
            }
            else
            {
                func_8017D6E4();
            }
        }
    }
    func_8017DDC8();
}

void func_8013BEA8(s32 unused)
{
    if (D_801C31CC.id != -1)
    {
        func_8017DB4C();
    }
}

static inline void sfxVolume(s32 v)
{
    D_801C36CC = v < D_801C36D8 ? v : D_801C36D8;
    D_801C36CC = v < D_801C36DC ? D_801C36DC : v;
}
static inline void musicVolume(s32 v)
{
    D_801C36C0 = v < D_801C36D8 ? v : D_801C36D8;
    D_801C36C0 = v < D_801C36DC ? D_801C36DC : v;
    ((void (*)(s32, s32, s32))SsSetSerialVol)(0, (s16)D_801C36C0, (s16)D_801C36C0);
}
static inline void spin(void)
{
#ifdef PLATFORM_PC
    char text[21]; /* the string and its end */
#else
    char text[20];
#endif
    s32 i;

    for (i = 0; i < 100; i++)
    {
        sprintf(text, "01234567890123456789");
    }
}
void func_8013BED8(s32 bank, s32 keep)
{
    s32 vol, full;

    SsGetMVol(&D_801C36FC);
    vol = full = D_801C36FC.left;
    if (keep)
    {
        vol = full = D_801C36CC;
    }
    while (vol != 0)
    {
        vol--;
        if (keep)
        {
            sfxVolume(vol);
        }
        else
        {
            SsSetMVol(vol, vol);
        }
        spin();
    }
    func_8017DE94(bank);
    if (!keep)
    {
        s32 track = D_801C34F8->unk4;

        D_801C34F8->stop(track);
        musicVolume(0);
    }
    while (vol < full)
    {
        vol++;
        if (keep)
        {
            sfxVolume(vol);
        }
        else
        {
            SsSetMVol(vol, vol);
        }
        spin();
    }
}

static inline void soundSetIds3(s32 id)
{
    D_801C31CC.id = id;
    D_801C31CC.idx = id;
}
void func_8013C120(SoundBank *b, s32 i, char *name)
{
    char path[24];
    u8 *buf;
    s32 size;

    if (*(s32 *)((u8 *)b + 0x80) != 0)
    {
        func_8013C530((VoiceSet *)b, 30);
    }
    if (b->unk8[i] != 0)
    {
        return;
    }
    buf = (u8 *)PSX_RAM(0x800201D0);
    size = 0xA20;
    if (i == 29)
    {
        sprintf(path, "%s%s.%s", "SND\\", "INTRO", "VAB");
    }
    else if (i == 0)
    {
        func_8013B928(b);
        func_8013BED8((s32)b, 0);
        func_8017194C(D_801C34E8);
        b->unk4 = PSX_RAM(0x80010000);
        sprintf(path, "%s%s.%s", "SND\\", "RTCORE", "VAB");
    }
    else if (i == 1)
    {
        func_8013BED8((s32)b, 0);
        func_8017194C(D_801C34E8);
        b->unk4 = PSX_RAM(0x80010000);
        sprintf(path, "%s%s.%s", "SHELL\\", "RTSHELL", "VAB");
    }
    else if (i == 2)
    {
        sprintf(path, "%s%s.%s", "SND\\", name, "VAB");
    }
    else if (i >= 3 && i < 17)
    {
        sprintf(path, "%s%s.%s", "SND\\", name, "VAB");
    }
    else if (i >= 17 && i < 29)
    {
        sprintf(path, "%s%s.%s", "SND\\", name, "VAB");
    }
    else if (i == 30)
    {
        b->unk4 = b->unk88 + PSX_RAM(0x80010000);
        sprintf(path, "%s%s.%s", "SHELLVOS\\", name, "VAB");
        buf = (u8 *)PSX_RAM(0x800AB460);
    }
    func_80166D2C(buf, path);
    size += *(u16 *)(buf + 0x12) * 512;
    memcpy((void *)b->unk4, buf, size);
    if (func_80171864(D_801C34E8, (u8 *)b->unk4, (u8 *)(buf + size), (s16)i) == 0)
    {
        b->unk8[i] = 0;
        return;
    }
    b->unk4 += size;
    if (i == 0 || i == 2 || (i >= 17 && i < 29))
    {
        b->unk84 += size;
    }
    else if (i == 1)
    {
        b->unk88 = size;
    }
    b->unk8[i] = 1;
    if (i == 1)
    {
        musicVolume(D_801B399C.music);
        sfxVolume(D_801C36C0);
        soundSetIds3(49);
        func_8013BDCC((s32 *)b, 0, 0);
        func_8017DE0C();
        sfxVolume(D_801B399C.sfx);
    }
}

void func_8013C530(VoiceSet *p, s32 i)
{
    p->unk8[i] = 0;
    func_801718EC(D_801C34E8, i);
}

static inline Car *StatsCar(Stats *s, s32 i)
{
    s32 *p = &s->vals[i];

    return (Car *)p[0xE4];
}

/* the distance to the nearer view */
s32 func_8013C568(s32 unused, Vec3 *pos)
{
    s32 best;

    if (func_80133040())
    {
        s32 d;

        best = func_801250C8(&StatsCar(&D_801C34EC->unk6220, 0)->pos, pos);
        d = func_801250C8(&StatsCar(&D_801C34EC->unk6220, 1)->pos, pos);
        if (d < best)
        {
            best = d;
        }
    }
    else
    {
        best = func_801250C8(&StatsCar(&D_801C34EC->unk6220, 0)->pos, pos);
    }
    return best;
}

static inline void bankSet(s32 id)
{
    D_801C31CC.id = id;
    D_801C31CC.idx = id;
}
static inline void bankLoudNow(SoundBank *b, Vec3 *pos, s32 v, s32 c)
{
    soundSetPos(pos);
    D_801C31CC.unk4 |= 8;
    func_8013BDCC((s32 *)b, v, c);
}
static inline void bankLoudAt(SoundBank *b, s32 id, Vec3 *pos, s32 v, s32 c)
{
    D_801C31CC.id = id;
    D_801C31CC.idx = id;
    soundSetPos(pos);
    D_801C31CC.unk4 |= 8;
    func_8013BDCC((s32 *)b, v, c);
}
static inline void bankLoudCycle(SoundBank *b, s32 id, Vec3 *pos, Cycle *c)
{
    D_801C31CC.id = id;
    D_801C31CC.idx = cycleNext(c);
    soundSetPos(pos);
    D_801C31CC.unk4 |= 8;
    func_8013BDCC((s32 *)b, 0, 0);
}
static inline void bankSet2(s32 id, s32 idx)
{
    D_801C31CC.id = id;
    D_801C31CC.idx = idx;
}
static inline s32 lastStage(Game *g)
{
    return g->unk12688 == 11 && g->unk1106D != 0;
}
void func_8013C61C(s32 *bank, s32 kind, Vec3 *pos, s32 vol)
{
    s32 id, last;

    switch (kind)
    {
    case 6:
        bankLoudAt((SoundBank *)bank, 21, pos, 0, 0);
        break;
    case 8:
        bankLoudCycle((SoundBank *)bank, 24, pos, &((SoundBank *)bank)->unk288[0]);
        break;
    case 11:
        bankLoudAt((SoundBank *)bank, 25, pos, 0, 0);
        break;
    case 21:
        bankLoudAt((SoundBank *)bank, 68, pos, 0, 0);
        break;
    case 24:
        last = lastStage(D_801C34EC);
        id = 81;
        if (last || D_801C34EC->unk12688 == 3)
        {
            if (!last)
            {
                id = 92;
            }
            bankSet(id);
        }
        else
        {
            bankSet2(20, 21);
        }
        bankLoudNow((SoundBank *)bank, pos, 0, 0);
        break;
    default:
        func_8013C824(bank, kind, pos, (vol + 8) & 0xFFFF);
        break;
    }
}

void func_8013C824(s32 *bank, s32 id, Vec3 *pos, s32 d)
{
    s32 n = -1;

    switch (id)
    {
    case 0:
        n = 2;
        break;
    case 1:
        n = 1;
        break;
    case 3:
        n = 5;
        break;
    case 4:
        n = 3;
        break;
    case 2:
    case 5:
        n = 0;
        break;
    case 7:
        n = 4;
        break;
    case 10:
        n = 6;
        break;
    case 13:
        n = 7;
        break;
    case 15:
        n = 9;
        break;
    case 19:
        n = 10;
        break;
    case 14:
        n = 8;
        break;
    case 22:
        n = 11;
        break;
    case 23:
        n = 12;
        break;
    }
    if (n == 3)
    {
        func_8013CEBC((SfxDue *)&((SoundBank *)bank)->unk8C[4], pos, (u16)(d + 1));
    }
    else if (n != -1)
    {
        func_8013CEBC((SfxDue *)&((SoundBank *)bank)->unk8C[n + 1], pos, (u16)d);
    }
}

s32 func_8013C918(void *b, s32 kind)
{
    s32 r = -1;

    switch (kind)
    {
    case 1:
    case 2:
    case 4:
    case 6:
    case 7:
    case 14:
        r = 15;
        break;
    case 0:
    case 15:
    case 22:
    case 23:
    case 24:
        r = 14;
        break;
    }
    return r;
}

s32 func_8013C958(s32 a, s32 b)
{
    return D_801B432C[b >= 0 ? (b >= 15 ? 14 : b) : 0];
}

s32 func_8013C98C(s32 a, s32 b)
{
    return D_801B4364[b >= 0 ? (b >= 15 ? 14 : b) : 0];
}

void func_8013C9C0(U298 *p, s32 id, Vec3 *pos, s32 vol)
{
    if (((U214 *)p)->unk214 <= 0)
    {
        ((U214 *)p)->unk214 = (rand() & 3) + 1;
        D_801C31CC.id = id;
        D_801C31CC.idx = cycleNext(&((U214 *)p)->unk1D0[id]);
        if (pos == 0)
        {
            D_801C31CC.unk4 |= 1;
        }
        else
        {
            soundSetPos(pos);
        }
        if (vol != -1)
        {
            D_801C31CC.unk18 = vol;
        }
        D_801C31CC.unk4 |= 8;
        func_8013BDCC((s32 *)p, 0, 0);
    }
}

void func_8013CAE0(SoundBank *b, s32 id, Vec3 *pos)
{
    if (id == 17)
    {
        if (func_8017D580(24) > 0)
        {
            bankStop(b, 24);
        }
        if (func_8017D580(14) > 0)
        {
            bankStop(b, 14);
        }
        if (func_8017D580(15) > 0)
        {
            bankStop(b, 15);
        }
        if (func_8017D580(16) > 0)
        {
            bankStop(b, 16);
        }
        if (func_8017D580(5) > 0)
        {
            bankStop(b, 5);
        }
        D_801C31CC.id = id;
        D_801C31CC.idx = id;
        if (pos == 0)
        {
            D_801C31CC.unk4 |= 1;
        }
        else
        {
            soundSetPos(pos);
        }
        D_801C31CC.unk4 |= 8;
        func_8013BDCC((s32 *)b, 0, 0);
    }
    else if (b->unk230[id - 14] <= 0)
    {
        if (id == 14)
        {
            b->unk230[id - 14] = (rand() & 3) + 4;
        }
        else if (id == 15)
        {
            b->unk230[id - 14] = (rand() & 7) + 4;
        }
        else
        {
            b->unk230[id - 14] = (rand() & 15) + 4;
        }
        D_801C31CC.id = id;
        D_801C31CC.idx = cycleNext(&b->unk23C[id - 14]);
        if (pos == 0)
        {
            D_801C31CC.unk4 |= 1;
        }
        else
        {
            soundSetPos(pos);
        }
        D_801C31CC.unk4 |= 12;
        func_8013BDCC((s32 *)b, 0, 0);
    }
}

void func_8013CD5C(U25C *p, s32 v, Vec3 *pos, s32 d)
{
    s32 id = 37;

    D_801C31CC.id = id;
    D_801C31CC.idx = id;
    D_801C3100.vx = pos->vx;
    D_801C3100.vy = pos->vy;
    D_801C3100.vz = pos->vz;
    D_801C31CC.pos = &D_801C3100;
    D_801C31CC.unk18 = v;
    p->unk260 = v;
    p->unk254 = d;
    p->unk25C = 1;
    p->unk258 = 0;
    func_8013BDCC((s32 *)p, 0, 0);
}

/* the next number from 1 to max */
void func_8013CDD4(U298 *p, Vec3 *pos)
{
    if (p->unk264 <= 0)
    {
        s32 id = 42;

        D_801C31CC.id = id;
        D_801C31CC.idx = cycleNext(&p->unk298);
        D_801C3100.vx = pos->vx;
        D_801C3100.vy = pos->vy;
        D_801C3100.vz = pos->vz;
        D_801C31CC.pos = &D_801C3100;
        D_801C31CC.unk4 |= 12;
        func_8013BDCC(p->bank, 0, 0);
        p->unk264 = (rand() & 15) + 6;
    }
}

void func_8013CEA0(U18 *p, s32 v)
{
    p->unk0 = v;
    p->unk10 = -1;
    p->unk14 = 0;
    p->unk18 = 0;
}

void func_8013CEBC(SfxDue *s, Vec3 *pos, s32 v)
{
    s32 dist = func_8013C568(D_801C34F4, pos);
    s32 near = dist < s->unk10 || s->unk10 == -1;

    if (near)
    {
        s->unk10 = dist;
        s->pos.vx = pos->vx;
        s->pos.vy = pos->vy;
        s->pos.vz = pos->vz;
        s->flags = v;
    }
    s->unk14 = 1;
}

void func_8013CF68(SfxDue *s)
{
    if (s->unk14 != 0)
    {
        D_801C31CC.id = s->id;
        D_801C31CC.idx = s->id;
        soundSetPos(&s->pos);
        if (s->flags & 1)
        {
            D_801C31CC.unk4 |= 1;
        }
        if (s->flags & 2)
        {
            D_801C31CC.unk4 |= 2;
        }
        if (s->flags & 8)
        {
            D_801C31CC.unk4 |= 8;
        }
        func_8013BDCC((s32 *)D_801C34F4, 0, 0);
    }
    else
    {
        D_801C31CC.id = s->id;
        D_801C31CC.idx = s->id;
        func_8013BEA8(D_801C34F4);
    }
    s->unk10 = -1;
    s->unk14 = 0;
    s->flags = 0;
}
}
