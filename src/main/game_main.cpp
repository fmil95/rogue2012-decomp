#include "main.h"

extern "C" {

/* this file's own variables: defined here, so reached through $gp */
U47C *D_801C34E8;
Game *D_801C34EC;
s32 D_801C34F0;
s32 D_801C34F4;
Manager *D_801C34F8;
s32 D_801C34FC;
s32 D_801C3470;
s32 D_801C3504;
s32 D_801C3508;
s32 D_801C3830;
static s32 D_801C3834;
s32 D_801C3838;
s32 D_801C383C;
s32 D_801C3840;
s32 D_801C3844;

static inline void set_sfx_volume(s32 v) {
    D_801C36CC = v < D_801C36D8 ? v : D_801C36D8;
    D_801C36CC = v < D_801C36DC ? D_801C36DC : v;
}

static inline void set_music_volume(s32 v) {
    D_801C36C0 = v < D_801C36D8 ? v : D_801C36D8;
    D_801C36C0 = v < D_801C36DC ? D_801C36DC : v;
    ((void (*)(s32, s32, s32))SsSetSerialVol)(0, (s16)D_801C36C0, (s16)D_801C36C0);
}

static inline s32 isAbove(Vec3 *pos) {
    return pos->vz > 8000;
}

s32 main(void) {
    CdPlayer cd;
    s32 mode[2];
    void *buf;
    s32 heap;
    s32 state;
    s32 track;

    cdAudioCtor(&cd);
    D_801C34EC = &D_801CC820;
    D_801C34F0 = &D_801DF010;
    D_801C34F4 = (s32)&D_801DF7F0;
    D_801C34E8 = &D_801DFAB0;
    D_801C34F8 = (Manager *)&cd;
    func_80136C58();
    heap = 0x800201D0;
    func_80136CFC();
    buf = func_80132F8C();
    SetDispMask(0);
    D_801C3504 = 12;
    D_801C3844 = 0;
    D_801C3838 = 11;
    state = 1;
    D_801C3508 = 1;
    if (func_8013B28C(D_800F3980, 118, 1, func_8013B1FC) == 0x800) {
        goto skip;
    }
    if (func_8013B28C(D_800F3998, 178, 1, func_8013B1FC) != 0x800) {
        func_801F8A78(buf);
        func_8013B28C(D_800F39B0, 2009, 1, func_8013B1FC);
    } else {
    skip:
        func_801F8A78(buf);
    }
    while (1) {
        D_801C34FC = 0;
        if (state != 11) {
            func_8013C120((SoundBank *)D_801C34F4, 1, D_801C3478);
        }
        while (state != 11) {
            switch (state) {
            case 1:
                D_801C34FC = 0;
                D_801B3960.linked = 0;
                state = func_801345EC((s32)buf);
                break;
            case 2:
                state = func_801F82C0(mode, buf, (s32)&D_801B399C);
                break;
            case 3:
                state = func_801F8658(mode, buf, (s32)&D_801B399C);
                break;
            case 4:
                state = func_801347A0(mode, (s32)buf);
                break;
            case 5:
                state = ((s32 (*)(void *))func_80135260)(buf);
                break;
            case 6:
                state = func_801F5A0C(heap, (s32)&D_801B399C);
                break;
            case 7: {
                s32 fresh = 1;

                if (D_801C34EC->unk7D8 == 1 || D_801C34EC->unk7D8 == 3) {
                    fresh = 0;
                    D_801C3470 = 0;
                }
                if (D_801B3960.linked == 2) {
                    fresh = 0;
                }
                state = func_801F8F70(fresh, heap, (s32)&D_801B399C);
                break;
            }
            case 8:
                state = func_80135A84(mode[0]);
                break;
            case 10:
                state = func_80134DF4((s32)buf);
                break;
            case 9:
                state = func_8013689C();
                break;
            case 13:
                state = func_801355CC();
                break;
            case 12:
                break;
            default:
                state = 1;
                break;
            }
        }
        ((void (*)(s32))func_80136EA4)(mode[0]);
        track = 9;
        switch (D_801B3960.level) {
        case 0:
            track = 2;
            break;
        case 1:
            track = 3;
            break;
        case 2:
            track = 4;
            break;
        case 3:
            if (func_80133040() && isAbove(&D_801C34EC->players[0].unk1E4)) {
                track = 14;
            } else {
                track = 5;
            }
            break;
        case 4:
            track = 16;
            break;
        case 5:
            track = 7;
            if (D_801B3960.unkA != 0) {
                track = 15;
            }
            break;
        case 6:
            track = 8;
            break;
        case 7:
            track = 9;
            break;
        case 8:
            track = 10;
            break;
        case 9:
            track = 11;
            break;
        case 10:
            track = 12;
            break;
        case 11:
            track = 13;
            if (D_801B3960.unkB != 0) {
                track = 15;
            }
            break;
        }
        SsSetMVol(95, 95);
        if (track == 15) {
            set_sfx_volume(func_8013B584() * func_8013C958(D_801C34F4, 13) / 127);
            set_music_volume(func_8013B594() * func_8013C98C(D_801C34F4, 13) / 127);
        } else if (track == 14) {
            set_sfx_volume(func_8013B584() * func_8013C958(D_801C34F4, 12) / 127);
            set_music_volume(func_8013B594() * func_8013C98C(D_801C34F4, 12) / 127);
        } else {
            set_sfx_volume(func_8013B584() * func_8013C958(D_801C34F4, D_801B3960.level) / 127);
            set_music_volume(func_8013B594() * func_8013C98C(D_801C34F4, D_801B3960.level) / 127);
        }
        D_801C34F8->play(track);
        state = 12;
        func_80132EBC();
        while (state == 12) {
            s32 end;

            D_801C32F8 = 1;
            D_801C32FC = 0;
            end = func_80132090();
            D_801C32F8 = 0;
            state = func_801387F0(end);
        }
        func_8013BED8(D_801C34F4, 0);
        if (state != 11) {
            func_8013B5A4(1);
        }
        D_801C34F8->stop(2);
        set_music_volume(0);
        func_8013B928((SoundBank *)D_801C34F4);
        func_80170388(D_801C34E8);
    }
}

s32 func_801345EC(s32 a0) {
    s32 ret;

    func_8013841C(a0, D_800F39C8, D_801B39B0);
    func_8013841C(0x800BECE0, D_800F39D8, D_801B3A14);
    SetDispMask(1);
    D_801C3840 = 16;
    D_801C383C = 0;
    D_801C3834 = 11;
    D_801C3830 = 0;
    if (D_801C32EC != 0) {
        func_8012D130();
    }
    switch (func_801F7D80(0)) {
    case 0:
        ret = 2;
        goto load;
    case 1:
        ret = 3;
    load:;
        func_80166D2C((void *)0x800201D0, D_800F39E8);
        shellTextureInit((u32 *)0x800201D0);
        break;
    case 2:
        ret = 5;
        break;
    case 3:
        ret = 6;
        break;
    case 15:
        {
            MatchState *gs = &D_801B3960;
            Game *g = D_801C34EC;
            g->unk7D8 = 0;
            g->unk12688 = D_801B3960.level;
            D_801B399F[0] = 1;
            gs->unk5 = 1;
            D_801B3960.unk6 = 1;
        }
        D_801B38E4[0] = rand() % D_801C3834;
        ret = 11;
        func_8013B478(0, 80);
        break;
    default:;
        ret = 1;
        break;
    }
    D_801C34FC += D_801B394C[D_801C34FC] = 1;
    return ret;
}

static inline void reset_players(void) {
    s32 i;

    for (i = 0; i < 4; i++) {
        D_801B3960.lives[i] = 1;
        D_801DFF40[i] = 0;
    }
}

s32 func_801347A0(s32 *mode, s32 a1) {
    MenuList a;
    MenuList b;
    char buf[16];
    s32 flag;
    LinkMsg msg;
    s32 ret;
    s32 waiting;
    s32 shown;
    s32 n;
    s32 i;
    s32 *map2;
    s32 *map3;
    u8 *t;

    ret = 7;
    a = D_800F39F8;
    b = D_800F3A08;
    flag = 1;
    D_801B399F[0] = 0;
    reset_players();
    D_801B3960.unk5 = 0;
    screenDisplayImage(1, D_801B39B0[0], 32, 0);
    if (((s32 (*)(s32))func_8012CF84)(0x1FA400) == 0) {
        for (n = 0; n < 180; n++) {
            func_80139F20(D_800F3A18, 48, 196, &flag);
            VSync(0);
        }
        return *(D_801B394C + --D_801C34FC);
    }
    while (func_8012D058() < 0) {
        ret = func_80139DB8(60, D_800F3A34, 48, 196, &flag);
        if (ret != 0) {
            func_8012D130();
            return ret;
        }
    }
    if (D_801C32E8 != 0) {
        D_801B3960.linked = 1;
        *(s32 *)mode = func_801F8420(0, &a, &b, D_801B378C);
        ret = 7;
        switch (*mode) {
        case 0:
            D_801B3960.unk6 = 2;
            D_801C34EC->unk7D8 = 2;
            break;
        case 1:
            D_801C34EC->unk7D8 = 5;
            D_801B3960.unk6 = 3;
            break;
        case 2:
            D_801C34EC->unk7D8 = 5;
            D_801B3960.unk6 = 4;
            break;
        case 16:
            func_801351F4(0);
            return *(D_801B394C + --D_801C34FC);
        case 17:
            func_801351F4(1);
            return 1;
        }
        msg.m.op = 1;
        msg.m.arg = D_801B3960.unk6;
        func_8012D1AC(&msg, 4);
    } else {
        waiting = 1;
        shown = 0;
        func_8013841C(a1, D_800F3A50, D_801B39B0);
        flag = 1;
        while (1) {
            if (waiting == 0) {
                break;
            }
            screenDisplayImage(1, D_801B39B0[0], 32, 0);
            map2 = func_8016C088(2);
            map3 = func_8016C088(3);
            if (shown <= 0) {
                fontPrintXY(1, 48, 196, D_800F3A60);
            } else {
                fontPrintXY(1, 48, 196, buf);
                shown--;
            }
            if (func_8012D290(msg.b, 4) == 0) {
                continue;
            }
            switch (msg.m.op) {
            case 0:
                DrawSync(0);
                VSync(0);
                screenDisplayImage(1, D_801B39B0[0], 0, 0);
                for (n = 0; n < 180; n++) {
                    {
                        t = D_800F3A80;
                        func_80139F20(t, 48, 196, &flag);
                    }
                    VSync(0);
                }
                D_801C34FC--;
                func_8012D130();
                if (msg.m.arg != 0) {
                    return 1;
                }
                return D_801B394C[D_801C34FC];
            case 1:
                D_801B3960.unk6 = msg.m.arg;
                *mode = msg.m.arg - 2;
                sprintf(buf, D_800F3AA0, D_801B3960.unk6);
                shown = 10;
                if (D_801B3960.unk6 == 4) {
                    D_801C34EC->unk7D8 = 5;
                } else {
                    D_801C34EC->unk7D8 = 2;
                }
                break;
            case 2:
                D_801C3470 = msg.m.arg;
                sprintf(buf, D_800F3AAC, D_801C3470 + 1);
                shown = 10;
                break;
            case 3:
                for (i = 0; i < D_801B3960.unk6; i++) {
                    if (D_801B38E4[i] == msg.m.arg2) {
                        D_801B38F4[D_801B38E4[i]] = 1;
                        D_801B393C[i] = 1;
                    }
                }
                D_801B38E4[msg.m.arg] = msg.m.arg2;
                sprintf(buf, D_800F3AB8, msg.m.arg + 1);
                shown = 10;
                break;
            case 6:
                if (msg.m.arg == 2) {
                    map2[msg.map.idx] = msg.map.val;
                } else {
                    map3[msg.map.idx] = msg.map.val;
                }
                func_8016C070(1, msg.m.arg);
                break;
            case 4:
                D_801B3960.linked = 2;
                ret = 7;
                waiting = 0;
                break;
            default:;
                printf(D_800F3AC4, msg.m.op);
                break;
            }
        }
    }
    *mode += 3;
    return ret;
}

s32 func_80134DF4(s32 a0) {
    char buf[16];
    LinkMsg msg;
    s32 flag;
    s32 waiting;
    s32 shown;
    s32 port;
    s32 n;
    s32 i;
    s32 *map;
    s32 *map2;
    s32 *map3;

    waiting = 1;
    shown = 0;
    flag = 1;
    func_80133658();
    func_8013841C(a0, D_800F3A50, D_801B39B0);
    port = 0;
    while (1) {
        if (port >= 2) {
            break;
        }
        if (func_8016C0F0(port) != 0) {
            map = func_8016C088(port);
            msg.m.op = 6;
            msg.m.arg = port + 2;
            for (n = 0; n < 8; n++) {
                msg.map.idx = n;
                msg.map.val = map[n];
                func_8012D1AC(&msg, 4);
                VSync(0);
            }
        }
        port++;
    }
    msg.m.op = 4;
    func_8012D1AC(&msg, 4);
    while (1) {
        if (waiting == 0) {
            break;
        }
        screenDisplayImage(1, D_801B39B0[0], 32, 0);
        map2 = func_8016C088(2);
        map3 = func_8016C088(3);
        if (shown <= 0) {
            fontPrintXY(1, 48, 196, D_800F3A60);
        } else {
            fontPrintXY(1, 48, 196, buf);
            shown--;
        }
        if (func_8012D290(msg.b, 4) == 0) {
            continue;
        }
        switch ((s32)msg.m.op) {
        case 0:
            DrawSync(0);
            VSync(0);
            screenDisplayImage(1, D_801B39B0[0], 32, 0);
            for (n = 0; n < 180; n++) {
                func_80139F20(D_800F3AE8, 48, 196, &flag);
                VSync(0);
            }
            D_801C34FC--;
            func_8012D130();
            if (msg.m.arg == 0) {
                return D_801B394C[D_801C34FC];
            }
            return 1;
        case 3:
            for (i = 0; i < D_801B3960.unk6; i++) {
                if (D_801B38E4[i] == msg.m.arg2) {
                    D_801B38F4[D_801B38E4[i]] = 1;
                    D_801B393C[i] = 1;
                }
            }
            D_801B38E4[msg.m.arg] = msg.m.arg2;
            sprintf(buf, D_800F3AB8, msg.m.arg + 1);
            shown = 10;
            break;
        case 6:
            if (msg.m.arg == 2) {
                map2[msg.map.idx] = msg.map.val;
            } else {
                map3[msg.map.idx] = msg.map.val;
            }
            func_8016C070(1, msg.m.arg);
            break;
        case 4:
            waiting = 0;
            break;
        default:;
            printf(D_800F3B0C, msg.m.op);
            break;
        }
    }
    func_8013B478(0, 100);
    return 11;
}

void func_801351F4(u8 c) {
    LinkWord w;

    w.unk1 = 0;
    w.unk2 = c;
    func_8012D1AC(&w, 4);
    VSync(0);
    VSync(0);
    func_8012D130();
    D_801B3960.linked = 0;
}

s32 func_80135260(void) {
    func_8013B5A4(2);
    if (func_801F725C(D_801B2F1C, D_801C34EC, 0)) {
        func_80133658();
        func_8013B478(0, 100);
        return 11;
    }
    func_8013B5A4(1);
    return 1;
}

s32 func_801352C4(s32 count, s32 pad, s32 image, s32 sel) {
    char text[8];
    ThreeWords xs = D_800F3B30;
    s32 done = 0;
    s32 i;

    func_8016BB58();
    screenDisplayImage(1, D_801B39B0[0], 0, 0);
    screenDisplayImage(1, D_801B39B0[image], 73, 12);
    for (i = 0; i <= D_801C3838; i++) {
        if (i != D_801B3960.level) {
            func_801670B4(1);
        } else {
            screenDisplayImage(1, D_801B39B0[1], i * 20 + 40, 158);
        }
        sprintf(text, D_801C3480, i + 1);
        fontPrintXY(1, i * 20 + 48, 168, text);
    }
    while (!done) {
        s32 x;

        DrawSync(0);
        func_8016BB9C();
        func_80139FC4(1);
        for (i = 0; D_801B3818[i] != 0; i++) {
            x = i == 0 ? 69 : i == 1 ? 130 : 214;
            if (i == sel) {
                fontPrintXY(1, x, 197, D_801B3818[sel]);
            } else {
                func_801670B4(1);
                fontPrintXY(1, x, 197, D_801B3818[i]);
            }
        }
        if (func_8016B6DC(0x2000, pad)) {
            func_8013AF34(44);
            if (++sel == count) {
                sel = 0;
            }
        }
        if (func_8016B6DC(0x8000, pad)) {
            func_8013AF34(44);
            if (--sel < 0) {
                sel = count - 1;
            }
        }
        if (func_8016B6DC(0x40, pad)) {
            done = 1;
        }
        if (func_8016B6DC(0x800, pad)) {
            done = 1;
        }
        if (done == 1) {
            func_8013AF34(45);
            for (x = 0; x < 30; x++) {
                VSync(0);
                screenDisplayImage(1, D_801B39B0[2], xs.v[sel], 185);
            }
        }
        func_8017DE0C();
    }
    return sel;
}

static inline void setLevel(Game *g, s32 v) { g->unk12688 = v; }
static inline s32 carKind3(Player *p) { return p->unk7C0; }
s32 func_801355CC(void) {
    char text[8];
    s32 ret = 0;
    s32 back = 0;
    s32 pic = 0;
    s32 skip = 0;
    s32 i, buf;

    func_8013841C((u32 *)0x800BECE0, D_800F39D8, D_801B3A14);
    if (D_801B3960.level == 5 && D_801B3960.unkA == 0 && carKind3(&D_801C34EC->players[0]) != 224) {
        if (D_801B3960.unk6 < 2 || carKind3(&D_801C34EC->players[1]) != 224) {
            skip = 1;
            D_801B3960.unkA = 1;
        }
    } else if (D_801B3960.level == 11 && D_801B3960.unkB == 0) {
        skip = 1;
        D_801B3960.unkB = 1;
    }
    while (ret == 0) {
        DrawSync(0);
        VSync(0);
        func_80133658();
        if (D_801B3960.level < 6) {
            func_8013841C((u32 *)0x800201D0, D_800F3B3C, D_801B39B0);
            pic = D_801B3960.level + 4;
        } else {
            func_8013841C((u32 *)0x800201D0, D_800F3B4C, D_801B39B0);
            pic = D_801B3960.level - 2;
        }
        ret = func_801352C4(3, D_801B3960.unk6 < 2 ? 0 : 5, pic, back);
        if (ret == 0) {
            if (!skip) {
                D_801B3960.level++;
            }
            func_8013B5A4(2);
            func_801F5864(D_801B2F1C, D_801C34EC, D_801B3960.unk6 < 2 ? 0 : 5);
            func_8013B5A4(1);
            back = 1;
            if (!skip) {
                D_801B3960.level--;
            }
        } else if (ret == 2) {
            if (func_8013A440(D_801B3960.unk6 < 2 ? 0 : 5, 0) == 0) {
                ret = 0;
            }
        }
    }
    if (ret == 2) {
        func_80139D54();
        return 1;
    }
    if (skip) {
        func_80138F34();
    } else {
        D_801B3960.level++;
        screenDisplayImage(1, D_801B39B0[0], 0, 0);
        func_80139FC4(1);
        screenDisplayImage(1, D_801B39B0[pic + 1], 73, 12);
        if (D_801B3960.level == 4 || D_801B3960.level == 10) {
            buf = 0;
            for (i = 0; i < 220; i++) {
                VSync(0);
                buf = buf == 0;
                PutDrawEnv(func_80133934(buf));
                PutDispEnv(func_80133958(buf));
                screenDisplayImage(buf, D_801B39B0[0], 0, 0);
                screenDisplayImage(buf, D_801B39B0[pic + 1], 73, 12);
                screenDisplayImage(buf, D_801B39B0[3], 42, i + 19);
            }
            func_80133658();
            screenDisplayImage(1, D_801B39B0[0], 0, 0);
            screenDisplayImage(1, D_801B39B0[pic + 1], 73, 12);
        }
        screenDisplayImage(1, D_801B39B0[1], D_801B3960.level * 20 + 40, 158);
        func_8013AF34(47);
        for (i = 0; i <= D_801C3838; i++) {
            if (i != D_801B3960.level) {
                func_801670B4(1);
            }
            sprintf(text, D_801C3480, i + 1);
            fontPrintXY(1, i * 20 + 48, 168, text);
        }
    }
    setLevel(D_801C34EC, D_801B3960.level);
    func_8013B478(0, 170);
    return 11;
}

static inline void play_sound(s32 ch) {
    D_801C31CC.id = ch;
    D_801C31CC.idx = ch;
    func_8013BDCC((s32 *)D_801C34F4, 0, 0);
}

static inline void stop_sound(s32 ch) {
    D_801C31CC.id = ch;
    D_801C31CC.idx = ch;
    func_8013BEA8(D_801C34F4);
}

static inline void set_sound_volume(s32 ch, s32 vol) {
    D_801C31CC.id = ch;
    D_801C31CC.idx = ch;
    D_801C31CC.unk18 = vol;
    func_8013BDCC((s32 *)D_801C34F4, 0, 0);
}

s32 func_80135A84(s32 a0) {
    CarModels tbl;
    char buf[24];
    Node *parts[51];
    char mat[32];
    s32 s168;
    s32 turnl;
    s32 turnr;
    s32 state;
    LinkMsg msg;
    Node *obj;
    Node *sub;
    Node *kid;
    Node *part;
    SpriteSource *dp;
    Node **p;
    Node **q;
    Car *view;
    s32 model;
    s32 nloop;
    s32 autonext;
    s32 ret;
    s32 music;
    s32 i;
    s32 j;
    s32 k;
    s32 car;
    s32 player;
    s32 pl;
    s32 done;
    s32 sel;
    s32 v;
    s32 size;
    s32 idx;
    s32 port;
    s32 m;
    s32 vol;
    u32 np;
    u32 t;
    s32 *map;

    tbl = D_800F3B60;
    autonext = 0;
    ret = 9;
    music = 0;
    turnr = 0;
    turnl = 0;
    state = 0;
    DrawSync(0);
    VSync(0);
    size = func_80166D2C((void *)0x800201D0, D_800F3BA4);
    func_8013841C((s32)((s32 *)0x800201DC + size / 4), D_800F3BB4, D_801B39B0);
    model = (s32)func_80132ED4();
    obj = *(Node **)0x800201F4;
    sub = obj->parts[0];
    func_8012700C();
    if ((obj->count & 0x7F) >= 2) {
        dp = (SpriteSource *)obj->parts[1];
        func_80127148((*(u16 *)((u8 *)dp) >> 4) - 4020, dp);
        if ((obj->count & 0x7F) >= 3) {
            dp = (SpriteSource *)obj->parts[2];
            func_80127148((*(u16 *)((u8 *)dp) >> 4) - 4020, dp);
        }
    }
    for (car = 0; car < (sub->count & 0x7F); car++) {
        idx = car * 3;
        kid = sub->kids[car];
        for (j = 0; j < (kid->count & 0x7F) && j < 3; j++) {
            part = kid->parts[j];
            t = part->type >> 4;
            if (t < 4012) {
                if (t >= 4010) {
                    parts[idx++] = part;
                    continue;
                }
            }
            parts[idx++] = 0;
            j = kid->count & 0x7F;
        }
    }
    obj->count = (obj->count & 0x80) | 1;
    car = 0;
    func_8016428C();
    func_80178CB8();
    func_8016CDEC();
    func_8016F564();
    func_8016F064();
    viewCreate((ViewEnv *)model, 0, 0);
    func_8016CE78(8);
    view = csAlloc();
    view->obj = (Obj *)obj;
    func_80164168(view);
    view->pos.vz = -600;
    player = 0;
    if (D_801B3960.linked != 0) {
        np = D_801B3960.unk6;
        nloop = np >> 1;
        if ((*(s32 *)((u8 *)&D_801B3960 + 4) & 0xFFFF0000) == 0x01030000) {
            nloop = 2;
        }
        if (D_801B3960.linked == 2) {
            player = np - 1;
            if (np == 4) {
                player = 2;
            }
            ret = 11;
            autonext = 1;
        } else {
            ret = 10;
        }
    } else {
        nloop = 1;
        if (a0 >= 3) {
            nloop = 2;
        }
    }
    pl = 0;
    while (1) {
        if (pl >= nloop) {
            break;
        }
        done = 0;
        func_8016BB58();
        func_8016BB9C();
        state = 0;
        while (1) {
            if (done != 0) {
                break;
            }
            view->rot.vz += 10;
            view->rot.vy = -rsin(view->rot.vz) >> 5;
            view->rot.vx = -rcos(view->rot.vz) >> 5;
            RotMatrixYXZ(&view->rot, &view->mat);
            if (func_8016B6DC(0x10, pl) != 0) {
                if (state != 0) {
                    func_8013AF34(45);
                    state = 0;
                } else if (D_801B3960.linked != 2) {
                    D_801C34FC--;
                    func_8013AF34(45);
                    return D_801B394C[D_801C34FC];
                }
            } else if (func_8016B6DC(0x80, pl) != 0) {
                if (D_801B3960.linked != 0) {
                    func_801351F4(1);
                }
                func_8013AF34(45);
                return 1;
            } else if (func_8016B6DC(0x20, pl) != 0) {
                func_8013AF34(44);
                if (state == 0) {
                    state = 2;
                }
            } else if (func_8016B6DC(0x2000, pl) != 0 || autonext != 0) {
                car++;
                do {
                    sel = car > 16;
                    if (func_80136718(player, car) != 0) {
                        sel = 1;
                    }
                    if (sel != 0) {
                        if (car < 17) {
                            car++;
                        } else {
                            car = 0;
                        }
                    }
                } while (sel != 0);
                sub->car = car;
                turnr = 6;
                if (state == 1) {
                    state = 2;
                }
                if (autonext == 0) {
                    func_8013AF34(46);
                }
                autonext = 0;
            } else if (func_8016B6DC(0x8000, pl) != 0) {
                car--;
                do {
                    sel = car < 0;
                    if (func_80136718(player, car) != 0) {
                        sel = 1;
                    }
                    if (sel != 0) {
                        if (car < 0) {
                            car = 16;
                        } else {
                            car--;
                        }
                    }
                } while (sel != 0);
                sub->car = car;
                turnl = 6;
                if (state == 1) {
                    state = 2;
                }
                func_8013AF34(46);
            } else {
                sel = 0;
                if (func_8016B6DC(0x1000, pl) != 0) {
                    sel = 1;
                } else if (func_8016B6DC(0x4000, pl) != 0) {
                    sel = 1;
                }
                if (sel != 0 && state == 0) {
                    do {
                        car = rand() % 16;
                    } while (func_80136718(player, car) != 0);
                    sub->car = car;
                    if (state == 1) {
                        state = 2;
                    }
                    func_8013AF34(44);
                }
            }
            sel = 0;
            view->pos.vy = tbl.v[car];
            if (func_8016B6DC(0x40, pl) != 0) {
                sel = 1;
            } else if (func_8016B6DC(0x800, pl) != 0) {
                sel = 1;
            }
            if (sel != 0) {
                done = 1;
                func_8013AF34(45);
            }
            if (state == 0) {
                sprintf(buf, D_800F3AB8, player + 1);
                func_801670B4(0);
                fontPrintCenteredXY(0, 120, 38, buf);
                func_801670B4(1);
                func_80167104(1);
                fontPrintCenteredXY(1, 160, 200, D_801B37D0[car]);
            }
            func_80138494((RenderFrame *)model, (RenderFrame **)&s168, &turnl, &turnr, car, &state);
            k = 0;
            func_8017DE0C();
            idx = car * 3;
            TransposeMatrix(&view->mat, (MATRIX *)mat);
            for (; k < 3; k++) {
                dp = (SpriteSource *)parts[idx];
                if (dp == 0) {
                    break;
                }
                func_801274CC((SpriteObj *)dp, (MATRIX *)mat);
                idx++;
            }
        }
        if (D_801B3960.linked != 0) {
            msg.m.op = 3;
            msg.m.arg2 = car;
            msg.m.arg = player;
            func_8012D1AC(&msg, 4);
        }
        for (i = 0; i < D_801B3960.unk6; i++) {
            if (D_801B38E4[i] == car) {
                D_801B38F4[car] = 1;
                D_801B393C[i] = 1;
            }
        }
        D_801B38E4[player++] = car;
        autonext = 1;
        done = 0;
        func_8016BB58();
        do {
            sel = 0;
            func_8016BB9C();
            func_8017DE0C();
            if (func_8016B6DC(0x40, 0) != 0) {
                sel = 1;
            } else if (func_8016B6DC(0x40, 1) != 0) {
                sel = 1;
            }
            if (sel != 0) {
                done = 1;
            }
            sel = 0;
            if (func_8017D580(45) > 0) {
                sel = 1;
            } else if (func_8017D580(44) > 0) {
                sel = 1;
            } else if (func_8017D580(46) > 0) {
                sel = 1;
            }
        } while (sel != 0);
        if (done == 0) {
            func_8013C120((SoundBank *)D_801C34F4, 30, (char *)D_801B3A50[car]);
            if (music == 0) {
                set_sfx_volume(D_801C36C0 * 2 / 3);
                play_sound(49);
                set_sfx_volume(D_801B399C.sfx);
                func_8017DE0C();
                music = 1;
            }
            play_sound(109);
            do {
                sel = 0;
                func_8016BB9C();
                func_8017DE0C();
                if (func_8016B6DC(0x40, 0) == 0) {
                    if (func_8016B6DC(0x40, 1) == 0) {
                        sel = func_8017D580(109) > 0;
                    }
                }
            } while (sel != 0);
            if (func_8017D580(109) > 0) {
                vol = 127;
                while (1) {
                    if (vol == 0) {
                        break;
                    }
                    vol--;
                    set_sound_volume(109, vol);
                    func_8017DE0C();
                }
                stop_sound(109);
            }
        }
        pl++;
    }
    if (D_801B3960.linked == 2) {
        port = 2;
        while (1) {
            if (port >= 4) {
                break;
            }
            if (func_8016C0F0(port) != 0) {
                map = func_8016C088(port);
                msg.m.op = 6;
                msg.m.arg = port + 2;
                for (m = 0; m < 8; m++) {
                    msg.map.idx = m;
                    msg.map.val = map[m];
                    func_8012D1AC(&msg, 4);
                    VSync(0);
                }
            }
            port++;
        }
        msg.m.op = 4;
        func_8012D1AC(&msg, 4);
        func_80133658();
        func_8013B478(0, 100);
    }
    D_801B394C[D_801C34FC] = 8;
    D_801C34FC++;
    return ret;
}

s32 func_80136718(s32 player, s32 car) {
    s32 i;
    CarOptions *opt;
    s32 bonus;

    if (car == 11) {
        goto taken;
    }
    if (car >= 12) {
        opt = &D_801B399C;
        bonus = car - 12;
        if (opt->unlocked[bonus] == 0) {
            goto taken;
        }
        if (bonus == 2) {
            if (D_801B3960.level != 11) {
                goto taken;
            }
            if (D_801B399C.lock == 1) {
                goto taken;
            }
            if (D_801B3960.linked != 0) {
            taken:;
                return 1;
            }
            for (i = 0; i < D_801B3960.unk6; i++) {
                if (i != player && D_801B38E4[i] == car) {
                    goto taken;
                }
            }
        }
    }
    for (i = 0; i < D_801B3960.unk6; i++) {
        if (i != player && car == D_801B38E4[i]) {
            return D_801B38F4[car] != 0;
        }
    }
    return 0;
}

void func_80136840(void) {
    for (s32 i = 0; i < 4; i++) {
        D_801B38E4[i] = -1;
        D_801B393C[i] = 0;
    }
    for (s32 j = 0; j < 18; j++) {
        D_801B38F4[j] = 0;
    }
}

s32 func_8013689C(void) {
    if (D_801B3960.level == 0 && (D_801C34EC->unk7D8 == 1 || D_801C34EC->unk7D8 == 3)) {
        func_8013BED8(D_801C34F4, 0);
        D_801C3508 = 1;
        func_8013B28C(D_800F3BC8, 645, 1, func_8013B1FC);
        SetDispMask(0);
        func_801369BC(0x800201D0, D_800F3BE0);
        DrawSync(0);
        VSync(0);
        PutDrawEnv(func_80133934(1));
        PutDrawEnv(func_80133934(0));
        screenDisplayImage(0, (u_long *)0x800201D0, 0, 0);
        VSync(0);
        SetDispMask(1);
        func_8013B478(0, 170);
    } else {
        screenLostALife();
        func_8013B478(0, 80);
    }
    return 11;
}

void func_801369BC(u32 buf, char *name) {
    func_80133658();
    DrawSync(0);
    VSync(0);
    func_80166D2C(buf, name);
    screenDisplayImage(1, (u_long *)buf, 0, 0);
}

} /* extern "C" */
