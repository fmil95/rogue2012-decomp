#include "player.h"
#include "car.h"
#include "debris.h"
#include "engine_a.h"
#include "engine_anim.h"
#include "engine_interp.h"
#include "engine_math.h"
#include "engine_sfx.h"
#include "game_a.h"
#include "game_b.h"
#include "game_c.h"
#include "game_main.h"
#include "game_mode.h"
#include "hud.h"
#include "link_events.h"
#include "overlay.h"
#include "particles.h"
#include "path.h"
#include "sdk.h"
#include "timer.h"
#include "traps.h"
#include "view.h"
#include "world.h"

extern "C"
{

const Vec3 D_800F4308 = {0, 400, 80};

void func_80142918(UDEC *a)
{
    Player *p = (Player *)a;
    s32 a0 = p->unk19E & 0xFF;
    s32 a1 = p->unk1A3 & 0xFF;
    s32 a2 = p->unk196 & 0xFF;
    s32 a3 = p->unk197 & 0xFF;
    s32 a4 = p->unk198 & 0xFF;
    s32 i;

    memset((u8 *)p + 0xBC, 0, 0xE8);
    p->unk19E = a0;
    p->unk1A3 = a1;
    p->unk196 = a2;
    p->unk197 = a3;
    p->unk198 = a4;
    memset((u8 *)p + 0x7C, 0, 0x2B);
    p->unk1A2 = 0;
    func_80147934(p);
    p->unk19C = 1;
    p->unk19E = 1;
    p->unk34 = 0;
    p->unk7E0 = 0;
    p->unk7E4 = 0;
    p->unk7E8 = 0;
    p->unk7EC = 0;
    p->unk7F0 = 0;
    p->unk7F4 = 0;
    p->unk7F8 = 0;
    p->unk804 = 0;
    p->unk784 = (rand() & 0xFF) + 1800;
    p->unk10C = 0;
    func_80142AF8(p);
    func_80147D10(p);
    func_8010B7C8(p);
    p->unk500 = 0;
    p->unk508 = 1200;
    p->unk10C = p->unk110;
    p->unk162 = p->unk160;
    p->unk537 = 0;
    p->unk504 = 0;
    p->unk208.vx = 0;
    p->unk208.vy = 0;
    p->unk208.vz = 0;
    p->unk214.vx = 0;
    p->unk214.vy = 0;
    p->unk214.vz = 0;
    for (i = 0; i < 4; i++)
    {
        p->wheels[i].unk34 = 0;
        p->wheels[i].unk36 = -1;
    }
    p->unk260 = 0;
    func_80144150(p);
    for (i = 0; i < 4; i++)
    {
        p->wheels[i].unk48 = -1;
        p->wheels[i].unk4E = 0;
        p->wheels[i].unk50 = 0;
        p->wheels[i].unk51 = 0;
    }
    func_8012A3F0(&p->weapons, p);
    if (func_8013A06C() == 0)
    {
        func_80149BA4((U17DC *)D_801C34EC->unk496C);
    }
}

/* the figures of each vehicle: speed, weight, size, wheels, guns */
void func_80142AF8(Player *p)
{
    s32 kind, level, base, span;

    p->unk744[0] = 0;
    p->unkF4 = 100;
    kind = p->unk7C0 >> 4;
    level = D_801C34EC->unk12688 * 100 / 11;
    switch (D_801C34EC->unk7D4)
    {
    case 0:
        base = 5400;
        span = 3000;
        break;
    case 1:
        base = 1800;
        span = 600;
        break;
    default:
        base = 1200;
        span = 600;
        break;
    }
    p->unk814 = base - span * level / 100;
    switch (kind)
    {
    case 1:
        p->unk758 = 150;
        p->unkBC = 36;
        p->unk104 = 135;
        p->unk100 = 7;
        p->unkD4 = 28;
        p->unkE8 = 8;
        p->unk160 = 22;
        p->unk110 = 110;
        p->unk16C = -30;
        p->unk16A = 35;
        p->unk16E = 24;
        p->unk172 = 36;
        p->unk174 = -45;
        p->unk170 = 10;
        p->unk166 = 66;
        p->unk168 = -90;
        p->unk164 = 59;
        p->unk108 = 170;
        p->unkFC = 150;
        p->unk18A = 113;
        p->unk178 = 120;
        p->unk17A = 30;
        p->unk17C = 3600;
        p->unk6B4 = 6;
        p->unk6B8 = -6;
        p->unk150 = 79;
        func_801254DC(&p->unk714, 0, 40, 24);
        func_801254DC(&p->unk720, -27, 72, -4);
        p->unk744[0] = -24;
        p->unk744[1] = 56;
        p->unk744[2] = -3;
        p->unk748[0] = 16;
        p->unk748[1] = -80;
        p->unk748[2] = -16;
        p->unk7D8 = 0;
        break;
    case 2:
        p->unk758 = 180;
        p->unkBC = 31;
        p->unk104 = 118;
        p->unk100 = 7;
        p->unkD4 = 28;
        p->unkE8 = 8;
        p->unk160 = 51;
        p->unk110 = 120;
        p->unk16C = -43;
        p->unk16A = 35;
        p->unk16E = 29;
        p->unk172 = 64;
        p->unk174 = -66;
        p->unk170 = 15;
        p->unk166 = 88;
        p->unk168 = -104;
        p->unk164 = 69;
        p->unk108 = 250;
        p->unkFC = 150;
        p->unk18A = 56;
        p->unk178 = 180;
        p->unk17A = 60;
        p->unk17C = 7200;
        p->unk6B4 = 6;
        p->unk6B8 = -10;
        p->unk150 = 34;
        func_801254DC(&p->unk714, 0, 40, 24);
        func_801254DC(&p->unk720, -38, 80, -10);
        p->unk744[1] = 74;
        p->unk744[2] = -6;
        p->unk748[0] = 14;
        p->unk748[1] = -95;
        p->unk748[2] = -32;
        p->unk7D8 = 1;
        break;
    case 3:
        p->unk758 = 180;
        p->unkBC = 32;
        p->unk104 = 131;
        p->unk100 = 8;
        p->unkD4 = 22;
        p->unkE8 = 8;
        p->unk160 = 75;
        p->unk110 = 120;
        p->unk16C = -29;
        p->unk16A = 70;
        p->unk16E = 34;
        p->unk172 = 75;
        p->unk174 = -63;
        p->unk170 = 17;
        p->unk166 = 98;
        p->unk168 = -104;
        p->unk164 = 78;
        p->unk108 = 136;
        p->unkFC = 160;
        p->unk18A = 45;
        p->unk178 = 180;
        p->unk17A = 60;
        p->unk17C = 4800;
        p->unk6B4 = 6;
        p->unk6B8 = -10;
        p->unk150 = 34;
        func_801254DC(&p->unk714, 0, 40, 64);
        func_801254DC(&p->unk720, -30, 112, 4);
        p->unk744[1] = 96;
        p->unk744[2] = 10;
        p->unk748[0] = 16;
        p->unk748[1] = -104;
        p->unk748[2] = -20;
        p->unk7D8 = 1;
        break;
    case 4:
        p->unk758 = 110;
        p->unkBC = 29;
        p->unk104 = 121;
        p->unk100 = 9;
        p->unkD4 = 28;
        p->unkE8 = 9;
        p->unk160 = 50;
        p->unk110 = 110;
        p->unk16C = -16;
        p->unk16A = 32;
        p->unk16E = 40;
        p->unk172 = 46;
        p->unk174 = -46;
        p->unk170 = 22;
        p->unk166 = 51;
        p->unk168 = -48;
        p->unk164 = 98;
        p->unk108 = 56;
        p->unkFC = 200;
        p->unk18A = 22;
        p->unk178 = 120;
        p->unk17A = 30;
        p->unk17C = 1800;
        p->unk6B4 = 6;
        p->unk6B8 = -6;
        p->unk150 = 34;
        func_801254DC(&p->unk714, 0, 40, 32);
        func_801254DC(&p->unk720, -24, 32, 16);
        p->unk744[1] = -40;
        p->unk744[2] = 19;
        p->unk748[0] = 26;
        p->unk748[1] = -31;
        p->unk748[2] = -12;
        p->unk7D8 = 1;
        break;
    case 5:
        p->unk758 = 130;
        p->unkBC = 40;
        p->unk104 = 151;
        p->unk100 = 8;
        p->unkD4 = 30;
        p->unkE8 = 12;
        p->unk160 = 29;
        p->unk110 = 95;
        p->unk16C = -22;
        p->unk16A = 17;
        p->unk16E = 26;
        p->unk172 = 48;
        p->unk174 = -26;
        p->unk170 = 11;
        p->unk166 = 80;
        p->unk168 = -43;
        p->unk164 = 65;
        p->unk108 = 125;
        p->unkFC = 190;
        p->unk18A = 113;
        p->unk178 = 60;
        p->unk17A = 30;
        p->unk17C = 900;
        p->unk6B4 = 5;
        p->unk6B8 = -8;
        p->unk150 = 68;
        func_801254DC(&p->unk714, 0, 40, 24);
        func_801254DC(&p->unk720, -20, 72, -9);
        p->unk744[1] = 54;
        p->unk744[2] = 0;
        p->unk748[0] = 12;
        p->unk748[1] = -35;
        p->unk748[2] = -14;
        p->unk7D8 = 0;
        break;
    case 6:
        p->unk758 = 130;
        p->unkBC = 34;
        p->unk104 = 136;
        p->unk100 = 8;
        p->unkD4 = 26;
        p->unkE8 = 10;
        p->unk160 = 30;
        p->unk110 = 100;
        p->unk16C = -20;
        p->unk16A = 30;
        p->unk16E = 31;
        p->unk172 = 43;
        p->unk174 = -36;
        p->unk170 = 10;
        p->unk166 = 68;
        p->unk168 = -72;
        p->unk164 = 72;
        p->unk108 = 341;
        p->unkFC = 180;
        p->unk18A = 193;
        p->unk178 = 90;
        p->unk17A = 30;
        p->unk17C = 4200;
        p->unk6B4 = 7;
        p->unk6B8 = -8;
        p->unk150 = 68;
        func_801254DC(&p->unk714, 0, 40, 24);
        func_801254DC(&p->unk720, -32, 80, 5);
        p->unk744[1] = 57;
        p->unk744[2] = 8;
        p->unk748[0] = 16;
        p->unk748[1] = -72;
        p->unk748[2] = -12;
        p->unk7D8 = 0;
        break;
    case 7:
        p->unk758 = 120;
        p->unkBC = 40;
        p->unk104 = 142;
        p->unk100 = 13;
        p->unkD4 = 29;
        p->unkE8 = 12;
        p->unk160 = 26;
        p->unk110 = 105;
        p->unk16C = -24;
        p->unk16A = 16;
        p->unk16E = 23;
        p->unk172 = 33;
        p->unk174 = -37;
        p->unk170 = 15;
        p->unk166 = 62;
        p->unk168 = -62;
        p->unk164 = 57;
        p->unk108 = 113;
        p->unkFC = 199;
        p->unk18A = 136;
        p->unk178 = 90;
        p->unk17A = 30;
        p->unk17C = 4800;
        p->unk6B4 = 5;
        p->unk6B8 = -6;
        p->unk150 = 68;
        func_801254DC(&p->unk714, 0, 40, 24);
        func_801254DC(&p->unk720, -26, 64, -4);
        p->unk744[1] = 54;
        p->unk744[2] = 8;
        p->unk748[0] = 16;
        p->unk748[1] = -64;
        p->unk748[2] = -12;
        p->unk7D8 = 0;
        break;
    case 8:
        p->unk758 = 110;
        p->unkBC = 36;
        p->unk104 = 134;
        p->unk100 = 10;
        p->unkD4 = 29;
        p->unkE8 = 12;
        p->unk160 = 27;
        p->unk110 = 100;
        p->unk16C = -22;
        p->unk16A = 22;
        p->unk16E = 28;
        p->unk172 = 36;
        p->unk174 = -43;
        p->unk170 = 13;
        p->unk166 = 59;
        p->unk168 = -75;
        p->unk164 = 64;
        p->unk108 = 113;
        p->unkFC = 190;
        p->unk18A = 136;
        p->unk178 = 90;
        p->unk17A = 30;
        p->unk17C = 2400;
        p->unk6B4 = 5;
        p->unk6B8 = -6;
        p->unk150 = 79;
        p->unk744[1] = 44;
        p->unk744[2] = 4;
        p->unk748[0] = -17;
        p->unk748[1] = -64;
        p->unk748[2] = -8;
        func_801254DC(&p->unk714, 0, 40, 24);
        func_801254DC(&p->unk720, -26, 64, 4);
        p->unk7D8 = 0;
        break;
    case 9:
        p->unk758 = 126;
        p->unkBC = 32;
        p->unk104 = 126;
        p->unk100 = 8;
        p->unkD4 = 25;
        p->unkE8 = 12;
        p->unk160 = 39;
        p->unk110 = 110;
        p->unk16C = -28;
        p->unk16A = 50;
        p->unk16E = 39;
        p->unk172 = 39;
        p->unk174 = -29;
        p->unk170 = 21;
        p->unk166 = 67;
        p->unk168 = -60;
        p->unk164 = 96;
        p->unk108 = 204;
        p->unkFC = 195;
        p->unk18A = 56;
        p->unk178 = 120;
        p->unk17A = 60;
        p->unk17C = 7800;
        p->unk6B4 = 7;
        p->unk6B8 = -8;
        p->unk150 = 56;
        func_801254DC(&p->unk714, 0, 40, 24);
        func_801254DC(&p->unk720, -15, 72, 10);
        p->unk744[1] = -55;
        p->unk744[2] = 13;
        p->unk748[0] = 8;
        p->unk748[1] = -60;
        p->unk748[2] = -7;
        p->unk7D8 = 2;
        break;
    case 10:
        p->unk758 = 130;
        p->unkBC = 40;
        p->unk104 = 139;
        p->unk100 = 8;
        p->unkD4 = 32;
        p->unkE8 = 13;
        p->unk160 = 21;
        p->unk110 = 95;
        p->unk16C = -22;
        p->unk16A = 46;
        p->unk16E = 35;
        p->unk172 = 66;
        p->unk174 = -30;
        p->unk170 = 17;
        p->unk166 = 68;
        p->unk168 = -50;
        p->unk164 = 62;
        p->unk108 = 136;
        p->unkFC = 200;
        p->unk18A = 170;
        p->unk178 = 120;
        p->unk17A = 30;
        p->unk17C = 2400;
        p->unk6B4 = 6;
        p->unk6B8 = -8;
        p->unk150 = 56;
        func_801254DC(&p->unk714, 0, 40, 24);
        func_801254DC(&p->unk720, -21, 56, 4);
        p->unk744[1] = -46;
        p->unk744[2] = 5;
        p->unk748[0] = 8;
        p->unk748[1] = -48;
        p->unk748[2] = -12;
        p->unk7D8 = 2;
        break;
    case 11:
        p->unk758 = 110;
        p->unkBC = 36;
        p->unk104 = 135;
        p->unk100 = 10;
        p->unkD4 = 29;
        p->unkE8 = 12;
        p->unk160 = 18;
        p->unk110 = 95;
        p->unk16C = -24;
        p->unk16A = 24;
        p->unk16E = 30;
        p->unk172 = 36;
        p->unk174 = -22;
        p->unk170 = 15;
        p->unk166 = 57;
        p->unk168 = -50;
        p->unk164 = 70;
        p->unk108 = 113;
        p->unkFC = 190;
        p->unk18A = 113;
        p->unk178 = 90;
        p->unk17A = 30;
        p->unk17C = 1200;
        p->unk6B4 = 5;
        p->unk6B8 = -7;
        p->unk150 = 79;
        func_801254DC(&p->unk714, 0, 40, 24);
        func_801254DC(&p->unk720, -23, 56, -2);
        p->unk744[1] = 46;
        p->unk744[2] = 0;
        p->unk748[0] = -11;
        p->unk748[1] = -42;
        p->unk748[2] = -11;
        p->unk7D8 = 2;
        break;
    case 13:
        p->unk758 = 140;
        p->unkBC = 27;
        p->unk104 = 115;
        p->unk100 = 7;
        p->unkD4 = 26;
        p->unkE8 = 6;
        p->unk160 = 85;
        p->unk110 = 190;
        p->unk16C = -34;
        p->unk16A = 58;
        p->unk16E = 40;
        p->unk172 = 80;
        p->unk174 = -61;
        p->unk170 = 24;
        p->unk166 = 111;
        p->unk168 = -110;
        p->unk164 = 100;
        p->unk108 = 56;
        p->unkFC = 200;
        p->unk18A = 22;
        p->unk178 = 120;
        p->unk17A = 60;
        p->unk17C = 1200;
        p->unk6B4 = 6;
        p->unk6B8 = -8;
        p->unk150 = 22;
        func_801254DC(&p->unk714, 0, 40, 32);
        func_801254DC(&p->unk720, -44, 72, 32);
        p->unk744[1] = 29;
        p->unk744[2] = 5;
        p->unk748[0] = -29;
        p->unk748[1] = -80;
        p->unk748[2] = 50;
        p->unk7D8 = 1;
        break;
    case 14:
        p->unk178 = 90;
        p->unk17A = 30;
        p->unk17C = 900;
        func_801254DC(&p->unk714, 0, 72, 24);
        func_801254DC(&p->unk720, -63, 88, 31);
        p->unk744[0] = 9;
        p->unk744[1] = -39;
        p->unk744[2] = 22;
        p->unk748[0] = -46;
        p->unk748[1] = -83;
        p->unk748[2] = 1;
        if (p->unk10C == 0)
        {
            p->unk758 = 100;
            p->unkBC = 37;
            p->unk104 = 146;
            p->unk100 = 11;
            p->unkD4 = 29;
            p->unkE8 = 14;
            p->unk160 = 85;
            p->unk110 = 300;
            p->unk16C = -23;
            p->unk16A = 94;
            p->unk16E = 69;
            p->unk172 = 83;
            p->unk174 = -83;
            p->unk170 = 46;
            p->unk166 = 90;
            p->unk168 = -90;
            p->unk164 = 185;
            p->unk108 = 91;
            p->unkFC = 195;
            p->unk18A = 113;
            p->unk6B4 = 6;
            p->unk6B8 = -8;
            p->unk150 = 22;
            p->unk7D8 = 1;
        }
        else
        {
            p->unk758 = 90;
            p->unkBC = 40;
            p->unk104 = 126;
            p->unk100 = 12;
            p->unkD4 = 32;
            p->unkE8 = 15;
            p->unk160 = 64;
            p->unk16C = -68;
            p->unk16A = 68;
            p->unk16E = 8;
            p->unk172 = 8U;
            p->unk174 = -8;
            p->unk170 = 8;
            p->unk166 = 67;
            p->unk168 = -67;
            p->unk164 = 139;
            p->unk108 = 113;
            p->unkFC = 199;
            p->unk18A = 113;
            p->unk6B4 = 1;
            p->unk6B8 = -1;
            p->unk150 = 11;
            p->unk7D8 = 0;
        }
        func_800FEBAC(p);
        break;
    case 15:
        p->unk758 = 110;
        p->unk160 = 100;
        p->unk110 = 500;
        p->unkFC = 300;
        p->unk18A = 0;
        p->unk178 = 90;
        p->unk17A = 30;
        p->unk17C = 600;
        p->unk6B4 = 6;
        p->unk6B8 = -8;
        p->unk150 = 22;
        func_801254DC(&p->unk714, 0, 200, -40);
        p->unk744[0] = -78;
        p->unk744[1] = 54;
        p->unk744[2] = -8;
        p->unk748[0] = 64;
        p->unk748[1] = 64;
        p->unk748[2] = -8;
        p->unkE8 = 12;
        p->unk108 = -113;
        p->unk7D8 = 1;
        if (p->unk10C == 0)
        {
            p->unkBC = 22;
            p->unk104 = 90;
            p->unk100 = 10;
            p->unkD4 = 29;
            p->unk16C = -340;
            p->unk16A = 320;
            p->unk16E = 96;
            p->unk172 = 164;
            p->unk174 = -166;
            p->unk170 = 80;
            p->unk166 = 187;
            p->unk168 = -177;
            p->unk164 = 322;
            p->unk108 = -113;
        }
        else if (p->unk10C >= 75)
        {
            p->unkBC = 30;
            p->unk104 = 120;
            p->unk100 = 14;
            p->unkD4 = 33;
            p->unk16C = -84;
            p->unk16A = 98;
            p->unk16E = 96;
            p->unk172 = 164;
            p->unk174 = -166;
            p->unk170 = 80;
            p->unk166 = 187;
            p->unk168 = -177;
            p->unk164 = 308;
            p->unkF4 = 0;
        }
        else
        {
            p->unkBC = 22;
            p->unk104 = 85;
            p->unk100 = 14;
            p->unkD4 = 29;
            p->unk16C = -84;
            p->unk16A = 98;
            p->unk16E = 96;
            p->unk172 = 84;
            p->unk174 = -166;
            p->unk170 = 80;
            p->unk166 = 187;
            p->unk168 = -177;
            p->unk164 = 204;
            p->unkF4 = 0;
        }
        break;
    case 16:
        p->unk758 = 110;
        p->unkBC = 200;
        p->unk104 = 145;
        p->unk100 = 15;
        p->unkD4 = 35;
        p->unkE8 = 13;
        p->unk160 = 31;
        p->unk110 = 100;
        p->unk16C = -6;
        p->unk16A = 24;
        p->unk16E = 24;
        p->unk172 = 35;
        p->unk174 = -22;
        p->unk170 = 13;
        p->unk166 = 80;
        p->unk168 = -80;
        p->unk164 = 160;
        p->unk108 = 113;
        p->unkFC = 190;
        p->unk18A = -56;
        p->unk178 = 90;
        p->unk17A = 30;
        p->unk17C = 5400;
        p->unk6B4 = 8;
        p->unk6B8 = -8;
        p->unk150 = 22;
        func_801254DC(&p->unk714, 0, 64, 24);
        func_801254DC(&p->unk720, 0, 64, 24);
        p->unk744[0] = 14;
        p->unk744[1] = -6;
        p->unk744[2] = 16;
        p->unk748[0] = -14;
        p->unk748[1] = 6;
        p->unk748[2] = 16;
        p->unk7D8 = 40;
        p->unkF4 = 0;
        break;
    case 17:
    default:
        p->unk758 = 110;
        p->unkBC = 28;
        p->unk104 = 135;
        p->unk100 = 7;
        p->unkD4 = 23;
        p->unkE8 = 5;
        p->unk160 = 21;
        p->unk110 = 100;
        p->unk16C = -30;
        p->unk16A = 32;
        p->unk16E = 24;
        p->unk172 = 35;
        p->unk174 = -22;
        p->unk170 = 13;
        p->unk166 = 120;
        p->unk168 = -160;
        p->unk164 = 218;
        p->unk108 = -455;
        p->unkFC = 190;
        p->unk18A = 113;
        p->unk178 = 90;
        p->unk17A = 30;
        p->unk17C = 4800;
        p->unk6B4 = 8;
        p->unk6B8 = -8;
        p->unk150 = 22;
        func_801254DC(&p->unk714, 0, 80, 24);
        func_801254DC(&p->unk720, -30, 24, -14);
        p->unk744[0] = 19;
        p->unk744[1] = -28;
        p->unk744[2] = 5;
        p->unk748[0] = -13;
        p->unk748[1] = -28;
        p->unk748[2] = 5;
        p->unk7D8 = 34;
        p->unkF4 = 0;
        break;
    }
    if (p->unk7D8 == 0)
    {
        p->unk120 = 8064;
        p->unk124 = 4480;
        p->unk128 = 2560;
        p->unk12C = 5760;
        p->unk130 = 1664;
        p->unk134 = 6400;
        p->unk138 = 1280;
        p->unk13C = 7680;
        p->unk140 = 4480;
        p->unk144 = 1664;
        p->unk148 = 4480;
        p->unk14C = 3840;
    }
    else if (p->unk7D8 == 1)
    {
        p->unk120 = 11392;
        p->unk124 = 8320;
        p->unk128 = 1920;
        p->unk12C = 9344;
        p->unk130 = 1280;
        p->unk134 = 9728;
        p->unk138 = 1280;
        p->unk13C = 10880;
        p->unk140 = 8320;
        p->unk144 = 1536;
        p->unk148 = 8320;
        p->unk14C = 3072;
    }
    else
    {
        p->unk120 = 9472;
        p->unk124 = 5760;
        p->unk128 = 1920;
        p->unk12C = 6400;
        p->unk130 = 1920;
        p->unk134 = 7680;
        p->unk138 = 1280;
        p->unk13C = 8960;
        p->unk140 = 5760;
        p->unk144 = 1920;
        p->unk148 = 5760;
        p->unk14C = 1280;
    }
    p->unk176 = p->unk172 - p->unk174;
    p->unk6B4 *= 16;
    p->unk6B8 *= 16;
    p->unk156 = 15;
    p->unk15C = 100;
}

void func_80144150(Player *p)
{
    s32 rate, n, m, k;

    p->unkC0 = p->unkBC;
    p->unkD8 = p->unkD4;
    rate = func_80178A2C();
    if (rate != 0 && rate != 20)
    {
        p->unkC0 = p->unkC0 * 20 / rate;
        p->unkD8 = p->unkD8 * 20 / rate;
        p->unk238 = p->unk238 * 20 / rate;
        p->unk23C = p->unk23C * 20 / rate;
        p->unk240 = p->unk240 * 20 / rate;
    }
    n = p->unk15C * 5;
    p->unkC4 = p->unkC0 * n / 100;
    p->unkEC = p->unkC0 * p->unk100;
    p->unkC8 = p->unkC4 * 10;
    m = p->unk15C * 5;
    p->unkDC = p->unkD8 * m / 100;
    p->unkE0 = p->unkD8 * p->unk156;
    p->unkE4 = p->unkE0 * p->unkFC / 100;
    k = (s16)timerGetFrameTicks() * 195;
    p->unkD0 = ((p->unk104 * k / 1000) << 6) * p->unk15C / 100;
    p->unkCC = p->unkD0 >> 1;
    p->unk760 = p->unk764 * p->unkD0 >> 6;
    if (p->unk760 < ((s16)timerGetFrameTicks() * 975 / 1000) << 6)
    {
        p->unk760 = ((s16)timerGetFrameTicks() * 975 / 1000) << 6;
    }
    if (rate != 0)
    {
        p->unk208.vx = p->unk208.vx * p->unk754 / rate;
        p->unk208.vy = p->unk208.vy * p->unk754 / rate;
        p->unk208.vz = p->unk208.vz * p->unk754 / rate;
        p->unk214.vz = p->unk214.vz * p->unk754 / rate;
    }
    p->unk754 = rate;
    p->unk25C = p->unkD0;
}

void func_801446AC(Player *p, s32 v)
{
    p->unk15C = p->unk1A2 + v;
    func_80144150(p);
}

static inline void set2(Player *p, Weapons *a, u8 z, u8 w)
{
    p->weapons.unk37 = z;
    a->unk38 = w;
}

static inline void draw_for_view(Stats *g, s32 unused, s32 a, Vec3 *b, s32 i, u8 c)
{
    func_80108D60((Hud *)g, a, b, i, c);
}

static inline void set_wrecked(Player *p, s32 t)
{
    p->unk1A2 = 0;
    D_801C34EC->unk1275C = t;
    ((void (*)(Player *, s32))func_80144BC8)(p, 0);
}

static inline Player *viewCar(Hud *t, s32 i)
{
    return t->players[i];
}

void func_801446DC(Player *p)
{
    s32 doit;
    s32 f1;
    s32 f2;
    s32 f3;
    s32 f4;
    s32 f5;
    s32 v;
    s32 d;
    s32 before;
    s32 i;
    u8 pal;
    Stats *g;
    Stats *t;
    Weapons *a;

    p->unk7D4 = timerGetFrameTicks();
    if (p->unk8C != 0)
    {
        if (p->unk820 != 0 && p->unkA0 == 0 && (t = &D_801C34EC->unk6220, t->vals[p->unk7CC] != 3) && func_8013A06C() == 0)
        {
            v = func_801793F8(p->unk7CC);
            if (v > 160)
            {
                d = (223 - v) >> 1;
            }
            else
            {
                d = (v - 93) >> 3;
            }
            v -= d;
            if (v < 150)
            {
                v = 150;
            }
            func_80179414(v, p->unk7CC);
        }
    }
    else
    {
        if (func_80178A2C() != p->unk754)
        {
            func_80144150(p);
        }
        if (p->unk820 != 0)
        {
            p->unk829 = 1;
            p->unk7AC = 1;
        }
        else
        {
            p->unk829 = func_80122F24(D_801C34EC, &p->unk1E4, 4800, &p->unk7AC);
        }
        pal = p->unk96;
        if (p->unk87 != 0)
        {
            func_801476C0(p);
            p->unk810 = 0;
        }
        else if (p->unk10C > 0)
        {
            p->unkB2 = p->unkAE;
            p->unkB3 = p->unkAF;
            p->unkB4 = p->unkB0;
            p->unkB5 = p->unkB1;
            p->unk810 += p->unk7D4;
            if (p->unk9A != 0 || p->unk9B != 0)
            {
                func_80144EC0(p);
                func_80148DB0(p);
            }
            else
            {
                p->unk82D = 0;
                if (p->unk7B8 == 1)
                {
                    func_8012F320(p);
                }
                else if (p->unk7B8 == 2)
                {
                    func_800F5EBC((UDEC *)p);
                }
            }
            if (p->unkF4 != 0)
            {
                p->unkB0 = (p->unkB1 = 0);
            }
            if (p->unk82A != 0 && *(s16 *)((u8 *)p + 0x81E) < 1000 && func_80178A70() & 1)
            {
                p->unk81E++;
                p->score++;
            }
        }
        if (p->unkAF != 0 || p->unkAE != 0 || p->unkB0 != 0 || p->unkB1 != 0)
        {
            p->unk80 = 1;
        }
        else
        {
            p->unk80 = 0;
        }
        if (p->unkAC != 0 || p->unkAA != 0)
        {
            p->unk7C = 1;
        }
        else
        {
            p->unk7C = 0;
        }
        before = p->unk208.vy;
        func_801451E0(p);
        func_80146E4C(p);
        p->unkF8 = (p->unk208.vy - before) / p->unk7D4;
        func_80148420(p, pal);
        func_80148704(p);
        func_8014645C(p);
        func_80149628(p);
        if (p->unk86 != 0)
        {
            func_80146040(p);
        }
        i = 0;
        while (1)
        {
            g = &D_801C34EC->unk6220;
            if (!(i < g->count))
            {
                break;
            }
            f5 = 1;
            if (p->unk820 != 0)
            {
                f5 = i != p->unk7CC;
            }
            if (f5)
            {
                draw_for_view(g, (s32)viewCar((Hud *)g, i), p->unk7C0, &p->unk1E4, i, p->unk82A);
            }
            i++;
        }
        if (p->unk8C == 0)
        {
            a = &p->weapons;
            a->unk35 = p->unkB6;
            a->unk36 = p->unkB7;
            set2(p, a, p->unkB8, p->unkB9);
            func_8012A5F0(a);
            func_801253C8((Vec3 *)((u8 *)p + 0x238), &p->unk208);
        }
    }
    if (p->score > 99999)
    {
        p->score = 99999;
    }
}

void func_80144BC8(Player *p, s32 a, s32 b)
{
    s32 z;

    if (p->unk88 != 0)
    {
        p->unk88 = 0;
        func_8011B994(p->unk740);
    }
    if (p->unkA0 != 0)
    {
        func_8011D704(&p->unk1E4);
    }
    else
    {
        z = func_80133AE0(p->unk7C0, p->unk78);
        func_8013E77C(&p->unk738->pos, &p->unk738->mat, z, p->unk7C0 >> 4);
        func_8011BC6C(&p->unk738->pos, 0, 8, 7, 0, 0);
        func_8011BC6C(&p->unk738->pos, 0, 40, 14, 0, 0);
        func_8011BC6C(&p->unk738->pos, 0, 10, 72, 0, 0);
        func_8011BC6C(&p->unk738->pos, 0, 15, 73, 0, 0);
        if (p->unkF4 != 0)
        {
            p->unk738->pos.vz = z;
            func_8011BC6C(&p->unk738->pos, 0, 10, 24, 200, 1);
            p->unk738->pos.vy += 48;
            func_8011BC6C(&p->unk738->pos, 0, 6, 24, 150, 1);
            p->unk738->pos.vx -= 48;
            p->unk738->pos.vy -= 80;
            func_8011BC6C(&p->unk738->pos, 0, 5, 24, 120, 1);
            p->unk738->pos.vx += 80;
            func_8011BC6C(&p->unk738->pos, 0, 4, 24, 100, 1);
        }
    }
    func_8013CAE0((SoundBank *)D_801C34F4, 17, &p->unk738->pos);
    p->unk738->unkC = 0;
    p->unk19C = 0;
    if (p->unk7C0 == 0x10)
    {
        D_801C34EC->unk610C[p->unk78]->unkC = 0;
    }
    if (p->unk7C0 == 0x50)
    {
        D_801C34EC->unk6154[p->unk78]->unkC = 0;
    }
    D_801C31CC.id = p->unk7D8;
    D_801C31CC.idx = p->unk7C4;
    func_8013BEA8((s32)D_801C34F4);
    D_801C31CC.id = 5;
    D_801C31CC.idx = p->unk7C4;
    func_8013BEA8((s32)D_801C34F4);
    p->unk9D = 1;
    func_80133B08(p);
    p->unk19C = 0;
    func_80147764(p, 600);
}

void func_80144EC0(Player *p)
{
    s32 i, n = 20;
    u8 *q = &p->unkA7;

    for (i = 0; i < n; i++)
    {
        *q++ = 0;
    }
}

s32 func_80144EE8(Player *p, s32 a, s32 b, s32 max)
{
    Vec3 d, to;
    VECTOR ang;

    func_801241AC(&p->unk1E4, b, (Car *)a, &to);
    func_80125050(&p->unk1E4, &to, &d);
    func_80125130((VECTOR *)&d, &ang);
    d.vz = ang.vz - p->unk738->rot.vz;
    mathBoundAngle(&d.vz);
    d.vx = ang.vx - p->unk738->rot.vx;
    mathBoundAngle(&d.vx);
    if (__builtin_abs(d.vz) < max && __builtin_abs(d.vx) < max)
    {
        func_80144FF8((UDEC *)p, ang.vz);
        return 1;
    }
    return 0;
}

void func_80144FF8(UDEC *p, s32 v)
{
    s32 ang = v - (p->unk1F8 + (p->unk21C >> 3));

    mathBoundAngle(&ang);
    ang *= 8;
    if (ABS(ang) <= 112)
    {
        p->unk1F8 = func_80176C1C(p->unk1F8, v, 5);
        p->unk21C = 0;
        return;
    }
    if (p->unk7A4 > p->unkC8)
    {
        if (ang > p->unkE4)
        {
            ang = p->unkE4;
        }
        else if (ang < -p->unkE4)
        {
            ang = -p->unkE4;
        }
    }
    ang = ang * 127 / p->unkE0;
    if (ABS(ang) > 127)
    {
        p->unkA9 = 1;
        if (ang > 0)
        {
            ang = 127;
        }
        else
        {
            ang = -127;
        }
    }
    if (ang > 0)
    {
        if (p->unkA9 != 0)
        {
            p->unkAF = 1;
        }
        else
        {
            p->unkAF = func_80176CBC(p->unkB3, ang, 5);
        }
    }
    else if (ang < 0)
    {
        p->unkAE = p->unkA9 != 0 ? 1 : func_80176CBC(p->unkB2, -ang, 5);
    }
}

static inline s32 iabs(s32 v)
{
    return ABS(v);
}
void func_801451E0(Player *p)
{
    s32 top, accel, turn, n;

    p->unk7A4 = iabs(p->unk208.vy);
    top = p->unkD0;
    if (p->unkAC != 0)
    {
        if (p->weapons.unk28 > 5 || p->unk199 != 0)
        {
            p->unk25C = p->unkD0 + (p->unkD0 >> 2);
            p->weapons.unk28 -= 5;
            if (p->weapons.unk28 < 0)
            {
                p->weapons.unk28 = 0;
            }
        }
        else
        {
            p->unk25C = p->unkD0;
            p->unkAC = 0;
        }
    }
    else
    {
        p->unk25C = p->unkD0;
    }
    accel = p->unkC4;
    p->unk114 = p->unk25C * 2 / 3;
    p->unk118 = p->unk25C - (p->unk25C >> 3);
    p->unk11C = p->unk25C - p->unkC0;
    if (p->unk208.vy < 0)
    {
        p->unk7FC = 0;
        p->unk804 = 0;
    }
    else if (p->unk208.vy < p->unk114)
    {
        p->unk7FC = 1;
    }
    else if (p->unk208.vy < p->unk118)
    {
        if (p->unk7FC == 1)
        {
            p->unk804 = 1;
        }
        p->unk7FC = 2;
    }
    else if (p->unk208.vy < p->unk11C)
    {
        if (p->unk7FC == 2)
        {
            p->unk804 = 1;
        }
        p->unk7FC = 3;
    }
    else
    {
        if (p->unk7FC == 3)
        {
            p->unk804 = 1;
        }
        p->unk7FC = 4;
    }
    p->unk96 = 0;
    if (p->unk7B8 == 1)
    {
        if (p->unkAC != 0 && p->unkAB == 0 && p->unk91 == 0)
        {
            if (p->unk208.vy < p->unkD0 >> 1)
            {
                p->unk96 = 1;
            }
        }
    }
    if (p->unk96 == 0 && func_8017D580(4) > 0)
    {
        soundSetId(4);
        D_801C31CC.idx = p->unk7C4;
        func_8013BEA8(D_801C34F4);
    }
    if (p->unkAD != 0 && p->unk86 == 0)
    {
        if (p->unk208.vy != 0)
        {
            s32 step = p->unkEC;

            if (p->unk7F != 0)
            {
                step += p->unkEC >> 2;
            }
            if (p->unk208.vy > 0)
            {
                p->unk208.vy -= step;
                if (p->unk208.vy < 0)
                {
                    p->unk208.vy = 0;
                }
            }
            else
            {
                p->unk208.vy += step;
                if (p->unk208.vy > 0)
                {
                    p->unk208.vy = 0;
                }
            }
        }
        if (p->unk260 != 0)
        {
            if (p->unk260 > 0)
            {
                p->unk260 -= p->unkEC;
                if (p->unk260 < 0)
                {
                    p->unk260 = 0;
                }
            }
            else
            {
                p->unk260 += p->unkEC;
                if (p->unk260 > 0)
                {
                    p->unk260 = 0;
                }
            }
        }
    }
    else if (p->unkAB != 0)
    {
        if (p->unk208.vy > 0)
        {
            p->unk208.vy -= p->unkC4;
        }
        else
        {
            if (p->unkAC != 0)
            {
                top = -p->unkD0;
            }
            else
            {
                top = (top >> 2) - p->unkD0;
            }
            BY_STICK(top, p->unkAB);
            p->unk208.vy = func_80176CBC(p->unk208.vy, top, 1);
        }
    }
    else if (p->unkAA != 0)
    {
        if (p->unkAC != 0)
        {
            if (p->unk96 != 0 && p->unk712 < 60)
            {
                accel = p->unk712 * p->unkC4 / 60;
            }
            else
            {
                accel = p->unkC4 * 2;
            }
            top = p->unkD0 + (p->unkD0 >> 2);
            top += p->unk1A2 * top / 100;
            p->unk25C = p->unk25C < top ? top : p->unk25C;
        }
        else
        {
            top = p->unkD0;
            BY_STICK(top, p->unkAA);
        }
        if (p->unk508 == 0)
        {
            COAST(p, p->unkC0);
        }
        else if (p->unk208.vy < top)
        {
            if (p->unk208.vy < 0)
            {
                n = p->unkEC;
            }
            else if (p->unk208.vy < p->unk114)
            {
                n = accel - (accel - p->unkC0) * p->unk7A4 / p->unk114;
            }
            else if (p->unkAC != 0)
            {
                n = p->unkC0;
            }
            else
            {
                n = p->unkC0 >> 1;
            }
            p->unk208.vy += n;
            if (p->unk208.vy >= top)
            {
                p->unk208.vy = top - 1;
            }
        }
        else
        {
            p->unk208.vy = func_80176CBC(p->unk208.vy, top, 3);
        }
    }
    else
    {
        COAST(p, p->unkBC);
    }
    turn = p->unkE0;
    if (p->unkA9 != 0)
    {
        turn *= 2;
    }
    else if (p->unk7B8 == 1)
    {
        if ((u8)(p->unkAE + 1) > 2 || (u8)(p->unkAF + 1) > 2)
        {
            s8 right = p->unkAF;
            s8 left = p->unkAE;

            n = iabs(left);
            if (n < iabs(right))
            {
                n = iabs(right);
            }
            turn = p->unkE0 * n / 127;
            if (n > 110)
            {
                turn *= 2;
            }
            if (p->unk208.vy > 0 && p->unkAB != 0)
            {
                p->unk84 = 1;
            }
        }
    }
    if (p->unkA5 != 0)
    {
        if (p->unk81 != 0)
        {
            if (p->unk7A4 < p->unkCC)
            {
                p->unk208.vy += p->unkC4;
            }
            p->unk214.vz = p->unkE0 * 8;
            p->unk84 = 1;
        }
        else
        {
            p->unkA5 = 0;
        }
    }
    else if (p->unkAF != 0)
    {
        BY_STICK(turn, p->unkAF);
        p->unk214.vz = func_80176CBC(p->unk214.vz, turn, p->unkE8);
    }
    else if (p->unkAE != 0)
    {
        BY_STICK(turn, p->unkAE);
        p->unk214.vz = func_80176CBC(p->unk214.vz, -turn, p->unkE8);
    }
    else if (p->unk214.vz > 0)
    {
        p->unk214.vz >>= 1;
        if (p->unk214.vz < p->unkDC)
        {
            p->unk214.vz = 0;
        }
    }
    else if (p->unk214.vz < 0)
    {
        p->unk214.vz >>= 1;
        if (-p->unkDC < p->unk214.vz)
        {
            p->unk214.vz = 0;
        }
    }
    turn = p->unkE0;
    if (p->unkA9 != 0)
    {
        turn *= 2;
    }
    if (p->unkB0 != 0)
    {
        BY_STICK(turn, p->unkB0);
        p->unk214.vx = func_80176CBC(p->unk214.vx, -turn, p->unkE8 >> 1);
    }
    else if (p->unkB1 != 0)
    {
        BY_STICK(turn, p->unkB1);
        p->unk214.vx = func_80176CBC(p->unk214.vx, turn, p->unkE8 >> 1);
    }
    else if (p->unk214.vx != 0)
    {
        s32 step = p->unk214.vx >> 3;

        if (step != 0)
        {
            p->unk214.vx -= step;
        }
        else
        {
            p->unk214.vx = 0;
        }
    }
    if (p->unk214.vy != 0 && p->unk9B == 0 && p->unk9A == 0)
    {
        s32 step = p->unk214.vy >> 3;

        if (step != 0)
        {
            p->unk214.vy -= step;
        }
        else
        {
            p->unk214.vy = 0;
        }
    }
    if (p->unkF4 == 0)
    {
        s32 lim = 682;

        p->unk86 = 0;
        if (p->unk7C0 == 0x100)
        {
            lim = 227;
        }
        n = -lim * p->unk214.vz / p->unkE0;
        if (iabs(p->unk1F4) > lim)
        {
            n = p->unk1F4 > 0 ? lim : -lim;
        }
        p->unk1F4 = func_80176C1C(p->unk1F4, n, 5);
    }
    else if (p->unk90 != 0 || p->unk9A != 0 || p->unk9B != 0)
    {
        p->unk86 = 1;
    }
    else if (p->unk80 != 0)
    {
        if (p->unk86 == 0)
        {
            if (func_80145FDC(p))
            {
                p->unk86 = 1;
            }
        }
    }
    if (p->unk208.vx != 0)
    {
        p->unk208.vx = func_80176CBC(p->unk208.vx, 0, 9);
    }
    if (p->unk208.vz != 0)
    {
        p->unk208.vz = func_80176CBC(p->unk208.vz, 0, 9);
    }
    p->unk7A4 = iabs(p->unk208.vy);
}

s32 func_80145FDC(Player *p)
{
    s32 r = 0;
    s32 moving = 0;

    if (p->unk84)
    {
        moving = 1;
    }
    else
    {
        s32 v = __builtin_abs(p->unk214.vz);

        if (p->unkE4 < v)
        {
            moving = 1;
        }
    }
    if (moving && p->unk7A4 > p->unkCC)
    {
        r = 1;
    }
    return r;
}

/* only one branch differs: the first `off > 1536` test jumps to the second one instead of past it */
#ifdef NON_MATCHING
void func_80146040(Player *a)
{
    s32 d;
    s32 off, slow, turn, rate;

    if (a->unkF4 == 0)
    {
        goto stop;
    }
    if (a->unk7A4 < a->unkC4 * 2)
    {
    stop:
        a->unk86 = 0;
    }
    else if (a->unk91 != 0)
    {
        if (a->unk1FC.vx != 0)
        {
            a->unk208.vy = a->unk208.vy * rcos(a->unk1FC.vx) >> 12;
            a->unk1FC.vx = 0;
        }
    }
    else
    {
        d = a->unk1F8 - a->unk1FC.vz;
        mathBoundAngle(&d);
        off = ABS(d);
        if (off > 1536)
        {
            a->unk208.vy = -a->unk208.vy;
            a->unk1FC.vz += 2048;
            mathBoundAngle(&a->unk1FC.vz);
        }
        else
        {
            slow = 0;
        }
        if (off > 1536)
        {
            s32 hard = 0;

            if (a->unkAC != 0)
            {
                hard = 1;
            }
            else if (a->unkAA != 0)
            {
                hard = 1;
            }
            if (hard)
            {
                slow = a->unkEC * 2;
            }
            else
            {
                slow = a->unkEC;
            }
        }
        else
        {
            slow = a->unkEC * off / 1422;
            if (func_80145FDC(a) != 0)
            {
                rate = 0;
            }
            else if (off < 227)
            {
                rate = a->unk7D4 * 5;
            }
            else
            {
                s32 loose = a->unk80 == 0 && a->unkAA == 0;

                if (loose)
                {
                    rate = a->unk7D4;
                }
                else
                {
                    rate = a->unk7D4 * 3;
                }
            }
            turn = (rate << 12) / 360;
            if (a->unkAA != 0)
            {
                turn *= 2;
                if (a->unkAC != 0)
                {
                    turn += turn >> 1;
                }
            }
            if (a->unkF4 > 0 && a->unkF4 < 100)
            {
                turn = turn * a->unkF4 / 100;
            }
            if (d > 0)
            {
                a->unk1FC.vz += turn;
                mathBoundAngle(&a->unk1FC.vz);
                d = a->unk1F8 - a->unk1FC.vz;
                mathBoundAngle(&d);
                if (d < 0)
                {
                    d = 0;
                    a->unk1FC.vz = a->unk1F8;
                }
            }
            else if (d < 0)
            {
                a->unk1FC.vz -= turn;
                mathBoundAngle(&a->unk1FC.vz);
                d = a->unk1F8 - a->unk1FC.vz;
                mathBoundAngle(&d);
                if (d > 0)
                {
                    d = 0;
                    a->unk1FC.vz = a->unk1F8;
                }
            }
            if (d == 0)
            {
                a->unk86 = 0;
            }
        }
        if (a->unk537 != 0)
        {
            s32 far = a->unk450 - a->unk1F8;
            s32 e = ABS(far);

            if (e > 341)
            {
                slow >>= 2;
            }
            else
            {
                slow -= slow * e / 341;
            }
        }
        if (a->unk208.vy > 0)
        {
            a->unk208.vy -= slow;
            if (a->unk208.vy < 0)
            {
                a->unk208.vy = 0;
            }
        }
        else
        {
            a->unk208.vy += slow;
            if (a->unk208.vy > 0)
            {
                a->unk208.vy = 0;
            }
        }
    }
    a->unk7A4 = ABS(a->unk208.vy);
}
#else
INCLUDE_ASM("asm/main/nonmatchings/player", func_80146040);
#endif

void func_8014645C(Player *p)
{
    Vec3 v;
    SVECTOR r;

    if (p->unk85 == 0)
    {
        func_801253C8(&p->unk220, &p->unk1E4);
        func_801253C8(&p->unk22C, (Vec3 *)&p->unk1F0);
        func_80125490((s32 *)&p->unk1C4, (s32 *)&p->unk738->mat);
    }
    p->unk1F0 += p->unk214.vx >> 3;
    p->unk1F4 += p->unk214.vy >> 3;
    if (ABS(p->unk1F0) < 1536)
    {
        p->unk1F8 += p->unk214.vz >> 3;
    }
    else
    {
        p->unk1F8 -= p->unk214.vz >> 3;
    }
    mathBoundAngle(&p->unk1F0);
    mathBoundAngle(&p->unk1F4);
    mathBoundAngle(&p->unk1F8);
    func_801253F4(&r, (VECTOR *)&p->unk1F0);
    RotMatrixYXZ(&r, &p->unk738->mat);
    if (p->unk86 == 0)
    {
        func_801253C8(&p->unk1FC, (Vec3 *)&p->unk1F0);
    }
    func_801253F4(&r, (VECTOR *)&p->unk1FC);
    RotMatrixYXZ(&r, &p->unk1A4);
    v.vx = p->unk208.vx >> 6;
    v.vy = (p->unk208.vy + p->unk260) >> 6;
    v.vz = p->unk208.vz >> 6;
    mathMulTransVec(&p->unk1A4, (VECTOR *)&v, (VECTOR *)&p->unk244);
    p->unk1E4.vx += p->unk244.vx;
    p->unk1E4.vy += p->unk244.vy;
    p->unk1E4.vz += p->unk244.vz;
    func_801253C8(&p->unk738->pos, &p->unk1E4);
}

void func_8014662C(Player *p, Vec3 *src, s32 dmg, s32 type)
{
    s32 v18[4];
    Vec3 v28;
    s32 v38[4];
    s32 idx;
    s32 f1;
    s32 f2;
    s32 f3;
    s32 f4;
    s32 f5;
    s32 f6;
    s32 f7;
    s32 f8;
    s32 f9;
    s32 rumble;
    s32 n;
    s32 k;
    s32 m;
    s32 snd;
    s32 i;
    Focus *c;
    Player *o;
    Slot *s;
    Stats *g;

    n = 0;
    if (type != 30 && p->unk7B8 == 1)
    {
        if (p->weapons.unk3C != 0)
        {
            return;
        }
    }
    c = &D_801C34EC->focus;
    if (func_80124A94(D_801C34EC, c->unk18, &idx) != 0)
    {
        o = func_801244FC(D_801C34EC, idx);
    }
    else
    {
        o = 0;
    }
    if (c->unk10 != 0 && c->unk10->unk20 == 10)
    {
        if (p->unk7C0 >= 208)
        {
            n = 1;
        }
        else if (p->unk8B == 0)
        {
            func_80147724(p);
            func_800FE458(p, 1);
        }
    }
    if (p->unk7B8 == 1 && c->unk14 != 1)
    {
        m = 20;
        if (dmg < 21)
        {
            m = dmg;
        }
        func_8012EEE8(p, 0, m * 255 / 20, 60);
    }
    f2 = 0;
    if (p->unk8B != 0)
    {
        f2 = 1;
    }
    else if (p->unkA3 != 0)
    {
        f2 = 1;
    }
    if (f2 || n)
    {
        if (c->unk10->unk20 != 3)
        {
            c->unk20 = 1;
            if (o != 0 && p->unk180 != 0 && (u32)c->unk10->unk18 > 0)
            {
                c->unk21 = 1;
            }
            if (src != 0)
            {
                func_80125420((VECTOR *)v18, src);
                func_80125130((VECTOR *)v18, (VECTOR *)c);
                c->unk8 += 0x800;
                if (c->unk21 != 0)
                {
                    c->unk0 -= 455;
                }
            }
            else
            {
                c->unk20 = 0;
                c->unk21 = 0;
            }
            c->unk0 -= (rand() & 0xFF) + 128;
            c->unk8 += 128 - (rand() & 0xFF);
            mathBoundVector((VECTOR *)c);
        }
        dmg = 0;
    }
    if (src != 0)
    {
        if (c->unk10 != 0 && c->unk10->unk20 != 8)
        {
            k = (dmg * 8) >> 1;
            if (k > 160)
            {
                k = 160;
            }
            func_80125420((VECTOR *)v18, src);
            func_8010FDC4(p, (VECTOR *)v18, k);
        }
    }
    if (c->unk14 == 1)
    {
        if (p->unk829 != 0 && p->unk7AC < 1600)
        {
            if (dmg != 0)
            {
                dmg >>= 2;
                if (dmg == 0 && o != 0 && o->unk7C0 >= 208)
                {
                    dmg = 1;
                }
            }
        }
        else
        {
            dmg = 0;
        }
    }
    if (p->unk19E == 0)
    {
        return;
    }
    if (p->unk196 != 0)
    {
        dmg >>= 1;
    }
    p->unk10C -= dmg;
    if (p->unk87 != 0 && p->unk82F == 0)
    {
        p->unk818 += dmg;
        if (p->unk818 >= 16)
        {
            func_80147778(p);
        }
    }
    if (func_8013A06C() != 0)
    {
        if (func_8016BDA8(p->unk7D0) == 0)
        {
            if (type != 30 && p->unk10C <= 0)
            {
                p->unk10C = 1;
            }
        }
        if (o != 0 && o != p)
        {
            func_80149444(o, dmg);
        }
    }
    if (p->unk829 != 0)
    {
        n = func_80133AE0(p->unk7C0, p->unk78);
        switch (rand() & 7)
        {
        case 0:
            func_8011BC6C(&p->unk1E4, &p->unk244, 3, 16, n, 0);
            break;
        case 1:
            func_8011BC6C(&p->unk1E4, &p->unk244, 3, 17, n, 0);
            break;
        case 2:
            func_8011BC6C(&p->unk1E4, &p->unk244, 2, 18, n, 0);
            break;
        case 3:
            func_8011BC6C(&p->unk1E4, &p->unk244, 3, 19, n, 0);
            break;
        case 4:
            func_8011BC6C(&p->unk1E4, &p->unk244, 3, 27, n, 0);
            break;
        case 5:
            func_8011BC6C(&p->unk1E4, &p->unk244, 1, 28, n, 0);
            break;
        case 6:
            func_8011BC6C(&p->unk1E4, &p->unk244, 2, 29, n, 0);
            break;
        case 7:
        default:
            func_8011BC6C(&p->unk1E4, &p->unk244, 3, 30, n, 0);
            break;
        }
    }
    if (p->unk10C <= 0 && p->unk8C == 0)
    {
        p->unk8C = 1;
        p->unk542 = 0;
        f8 = 0;
        if (D_801C34EC->unk123F8 != 0)
        {
            D_801C34EC->unk12408 = (U210 *)(s32)p;
            f8 = D_801C34EC->unk12408 != 0;
        }
        if (f8)
        {
            D_801C34EC->unk123F8 = 0;
            D_801C34EC->unk12408 = 0;
        }
        if (p->unkA3 == 1)
        {
            i = 0;
            g = (Stats *)D_801C34EC;
            while (1)
            {
                if (!(i < 2))
                {
                    break;
                }
                s = (Slot *)((u8 *)g + 0x12380 + ((s16)i) * 28);
                if ((Player *)s->unk18 == p)
                {
                    s->unk18 = 0;
                    s->unk16 = 0;
                }
                i++;
            }
        }
        set_wrecked(p, 180);
        if (p->unk7B8 == 1)
        {
            func_8012EEE8(p, 0, 0, 0);
            snd = (rand() & 7) | 0x40;
        }
        else
        {
            func_8010B62C(&D_801C34EC->unk6220, (p->unk7C0 >> 4) + 71, 0);
            func_801214D8(D_801C34EC, p->unk7D0);
            func_8010B62C(&D_801C34EC->unk6220, D_801C34EC->unk12754 - 1, 1);
            f9 = 0;
            if (D_801C34EC->unk12688 == 10)
            {
                if (D_801C34EC->unk7D8 == 1)
                {
                    f9 = 1;
                }
                else if (D_801C34EC->unk7D8 == 3)
                {
                    f9 = 1;
                }
            }
            if (!f9 || o == 0 || o->unk7B8 != 1)
            {
                return;
            }
            v28 = D_800F4308;
            mathMulTransVec((MATRIX *)((s8 *)o->unk738 + 0x28), (VECTOR *)&v28, (VECTOR *)v38);
            func_80124FC8(&o->unk1E4, (Vec3 *)v38, &v28);
            func_801544FC((U17DC *)D_801C34EC->unk496C, &v28, (s32)&o->unk1E4);
            o->score += 2500;
            func_8013978C(o->unk7D0, 2500);
            snd = 91;
        }
        func_8010B62C(&D_801C34EC->unk6220, snd, 0);
    }
}

static inline Player *ViewPlayer(Hud *v, s32 i) { return v->players[i]; }
static inline s32 viewLock(Game *g)
{
    Hud *v = (Hud *)&g->unk6220;

    return (s32)(func_8012468C(g, &ViewPlayer(v, 0)->unk1E4, ViewPlayer(v, 0)->unk738));
}

void func_80146E4C(Player *p)
{
    s32 kind = p->unk7C0;
    s32 hit;

    func_800FDE00(p);
    func_800FE080(p);
    hit = p->unk8B != 0 || p->unk192 != 0;
    if (hit)
    {
        p->unk192 -= p->unk7D4;
        if ((s16)p->unk192 <= 0)
        {
            p->unk192 = 0;
            p->unk8B = 0;
            func_800FE250(p, 0);
        }
    }
    if (((s8)p->unkAC ^ p->unk7D) != 0)
    {
        if (p->unkAC != 0)
        {
            p->unk208.vy += p->unkC4 * 2;
        }
        func_800FE36C((UDEC *)p, (s8)p->unkAC);
        p->unk7D = p->unkAC;
    }
    func_800FE4CC((UDEC *)p);
    if (p->unk820 != 0)
    {
        goto own;
    }
    if ((s32)p == viewLock(D_801C34EC))
    {
    own:
        func_80146FA4(p);
    }
    else
    {
        p->unk804 = 0;
    }
}

static inline void soundSetPitchB(s32 fine, s32 note)
{
    D_801C31CC.unk10 = fine;
    D_801C31CC.unk14 = note;
}
static inline void soundSetBend2(s32 on, s32 note, s32 fine)
{
    D_801C31CC.unk30 = on;
    D_801C31CC.unk14 = note;
    D_801C31CC.unk10 = fine;
}
void func_80146FA4(Player *p)
{
    struct CarSounds
    {
        u8 pad0[0x280];
        s32 on[2];
    };
    s32 on;

    D_801C31CC.id = p->unk7D8;
    D_801C31CC.idx = p->unk7C4;
    if (p->unk10C > 0)
    {
        soundSetPos(&p->unk1E4);
        if (p->unk7D8 == 34 || p->unk7D8 == 40)
        {
            soundSetPitchB(-1, p->unk7A4 * 127 / p->unk25C);
        }
        else
        {
            func_80147348(p);
            soundSetBend2(1, p->unk7F8 >> 7, p->unk7F8 & 0x7F);
        }
        func_8013BDCC((s32 *)D_801C34F4, 0, 0);
        if (p->unk7C0 >> 4 == 9)
        {
            soundSetId(34);
            D_801C31CC.idx = p->unk7C4;
            D_801C31CC.unk30 = 1;
            D_801C31CC.unk14 = 75;
            D_801C31CC.unk18 = 12;
            D_801C31CC.unk10 = 0;
            soundSetPos(&p->unk1E4);
            func_8013BDCC((s32 *)D_801C34F4, 0, 0);
        }
        else if (p->unk7C0 >> 4 == 14)
        {
            soundSetId(73);
            D_801C31CC.idx = p->unk7C4;
            soundSetPitchB(-1, p->unk7A4 * 127 / p->unk25C);
            D_801C31CC.unk18 = p->unk7A4 * 127 / p->unk25C;
            soundSetPos(&p->unk1E4);
            func_8013BDCC((s32 *)D_801C34F4, 0, 0);
        }
        D_801C31CC.unk30 = 0;
        if (p->unk820)
        {
            on = 0;
            if (p->unk7D)
            {
                on = ((CarSounds *)D_801C34F4)->on[p->unk7CC] == 0;
            }
            if (on)
            {
                soundSetId(5);
                D_801C31CC.idx = p->unk7C4;
                func_8013BDCC((s32 *)D_801C34F4, 0, 0);
            }
        }
    }
    else
    {
        func_8013BEA8((s32)D_801C34F4);
        soundSetId(5);
        D_801C31CC.idx = p->unk7C4;
        func_8013BEA8((s32)D_801C34F4);
        if (p->unk7C0 >> 4 == 9)
        {
            soundSetId(34);
            D_801C31CC.idx = p->unk7C4;
            func_8013BEA8((s32)D_801C34F4);
        }
        else if (p->unk7C0 >> 4 == 14)
        {
            soundSetId(73);
            D_801C31CC.idx = p->unk7C4;
            func_8013BEA8((s32)D_801C34F4);
        }
    }
    if (p->unk820)
    {
        ((CarSounds *)D_801C34F4)->on[p->unk7CC] = p->unk7D;
    }
}

void func_80147348(Player *p)
{
    s32 v, on;

    if (func_80178A70() & 1)
    {
        if (p->unkAA != 0)
        {
            on = p->unk804 != 0;
            if (p->unk91 != 0)
                if (p->unk6C4 > 30)
                {
                    on = 1;
                }
            if (p->unk96 != 0)
            {
                on = 1;
            }
            if (on)
            {
                if (p->unk804 != 0)
                {
                    if (p->unk7FC == 4)
                    {
                        v = p->unk7F8;
                        p->unk804 = 0;
                    }
                    else if (p->unk804 == 1)
                    {
                        v = p->unk7F8 + 256;
                        p->unk804++;
                    }
                    else
                    {
                        v = p->unk7F8 - 256;
                        p->unk804 = 0;
                    }
                }
                else
                {
                    v = func_80176CBC(p->unk7F8, p->unk120, 9);
                }
            }
            else if (p->unk7FC == 0)
            {
                v = p->unk124;
            }
            else if (p->unk7FC == 1)
            {
                v = p->unk124 + p->unk7A4 * p->unk128 / p->unk114;
            }
            else if (p->unk7FC == 2)
            {
                v = p->unk12C + (p->unk7A4 - p->unk114) * p->unk130 / (p->unk118 - p->unk114);
            }
            else if (p->unk7FC == 3)
            {
                v = p->unk134 + (p->unk7A4 - p->unk118) * p->unk138 / (p->unk11C - p->unk118);
            }
            else
            {
                v = p->unk13C + (rand() & 0x7F);
            }
            p->unk7F8 = v;
        }
        else
        {
            p->unk804 = 0;
            if (p->unkAB != 0)
            {
                v = p->unk140 + p->unk7A4 * p->unk144 / p->unkCC;
            }
            else
            {
                v = p->unk148 + p->unk7A4 * p->unk14C / (p->unk25C * 2);
            }
            p->unk7F8 = func_80176CBC(p->unk7F8, v, 5);
        }
        p->unk800 = func_80176CBC(p->unk800, 25, 5);
    }
}

void func_801476C0(Player *p)
{
    func_80144EC0(p);
    p->unkAD = 1;
    p->unk154 -= p->unk7D4;
    if (p->unk154 < 0)
    {
        p->unk87 = 0;
        func_800FE458(p, 0);
    }
}

void func_80147724(Player *car)
{
    func_80147764(car, 180);
    car->unk818 = 0;
}

void func_80147750(Player *p, s32 unused, s16 v)
{
    p->unk8F = 1;
    p->unk17E = v;
}

void func_80147764(Player *p, s32 frames)
{
    p->unk154 = frames;
    p->unk87 = 1;
}

void func_80147778(Player *p)
{
    p->unk154 = 0;
}

static inline void heliSetPlayer(Heli *h, Player *p) { h->unk15C = p; }
static inline void heliTo(Game *g, s32 i, s32 on)
{
    Heli *h = (Heli *)g->unk10FF4;

    func_801F54C8(h);
    h->unk78 = on;
    heliSetPlayer(h, &g->players[i]);
}

void func_80147784(Player *p)
{
    s32 i, alone;

    if (p->unk7B8 == 1)
    {
        for (i = 0; i < 10; i++)
        {
            s32 d;

            if (p->unk7C0 == 0xF0)
            {
                heliTo(D_801C34EC, p->unk7D0, 1);
            }
            func_8012EB68(p, p->unk738, p->unk750, p->unk7C0, (GamePath *)p->unk44, p->unk7C4);
            func_8011FF4C(D_801C34EC, p->unk7D0);
            d = func_801250C8(&p->unk1E4, &func_8012468C(D_801C34EC, &p->unk1E4, p->unk738)->unk1E4);
            if (d > 1200)
            {
                break;
            }
        }
        p->unk738->unkC = 1;
        alone = D_801C34EC->unk12728 > 1 && D_801C34EC->unk127E5 == 0;
        if (alone)
        {
            p->score = 3000;
        }
        else
        {
            p->score = 0;
        }
        func_800FE848(p);
        func_80179414(220, p->unk7CC);
        D_801C34EC->unk127E2 = 0;
    }
}

void func_80147934(Player *p)
{
    p->unk15C = 100;
    if (p->unk7B8 == 2)
    {
        switch (D_801C34EC->unk7D4)
        {
        case 0:
            p->unk15C = p->unk15C * 3 >> 2;
            break;
        case 2:
            p->unk15C = p->unk15C * 5 >> 2;
            break;
        }
    }
    func_801446AC(p, p->unk15C);
    p->unk15E = p->unk15C;
}

void func_801479F0(Player *p, u8 on)
{
    if (on || p->unk1A2)
    {
        p->unk15C = p->unk15E;
        p->unk1A2 = 0x21;
        p->unk1A3 = 1;
    }
    else
    {
        p->unk15C = p->unk15E;
        p->unk1A2 = 0;
        p->unk1A3 = 0;
    }
    func_801446AC(p, p->unk15E);
}

/* aim at a point dist ahead of the car */
void func_80147A6C(UDEC *a, s32 dist)
{
    VECTOR out;
    Vec3 v;

    v.vx = 0;
    if (__builtin_abs(dist) > 800)
    {
        v.vy = dist * a->unk7A4 / a->unk25C;
    }
    else
    {
        v.vy = dist;
    }
    v.vz = 0;
    mathMulTransVec(&a->unk738->mat, (VECTOR *)&v, &out);
    func_80124FC8((Vec3 *)&out, &a->unk1E4, (Vec3 *)&out);
    out.vz = a->unk1E4.vz;
    a->unk60 = func_800FF2B0(a->unk44, (Vec3 *)&out, func_800FF594(a->unk44, &a->unk1E4));
    func_800FF9C8(UdecFollower(a));
    func_800FFB58(UdecFollower(a), -1);
    a->unk68 = 1;
}

static inline s32 angleNear(s32 d, s32 t, s32 lim)
{
    s32 e = d - t;

    if (t * e < 0)
    {
        return 1;
    }
    return ABS(e) < lim;
}

s32 func_80147B88(UDEC *p)
{
    VECTOR a, b;
    s32 d, r;

    d = p->step.yaw - p->unk1F8;
    mathBoundAngle(&d);
    r = angleNear(d, (p->unk21C * 2) >> 3, p->unk7D4 * 45);
    if (r == 0)
    {
        if (p->unk71 == 0)
        {
            u8 k = pathPt(p->unk60, p->unk44)->unk1F - 1;

            if (k >= 2)
            {
                func_801481F0(p, &a, 1);
                func_801481F0(p, &b, 0);
                if (a.vx * a.vx + a.vy * a.vy > b.vx * b.vx + b.vy * b.vy)
                {
                    func_800FF9C8(UdecFollower(p));
                    func_800FFB58(UdecFollower(p), -1);
                    func_80147DD0(p);
                }
            }
        }
    }
    return r;
}

void func_80147D10(Player *p)
{
    s32 v = p->unk758 * p->unk15C / 100;

    p->unk768 = v * 4;
    p->unk76C = v * 8;
    p->unk770 = v * 960 / 100;
    p->unk774 = v * 1040 / 100;
    p->unk778 = v * 1440 / 100;
}

void func_80147DD0(UDEC *p)
{
    s32 d = (s16)p->unk24 - p->unk1F8;
    s32 a, v, want, spd;

    mathBoundAngle(&d);
    a = ABS(d);
    p->unk764 = 63;
    if (a < 455)
    {
        want = 320;
        p->unk75C = p->unk768;
        p->unk764 += p->unk764;
    }
    else if (a < 796)
    {
        want = 1600;
        p->unk75C = p->unk76C;
        p->unk764 += p->unk764 >> 1;
    }
    else if (a < 1137)
    {
        want = 2000;
        p->unk75C = p->unk770;
    }
    else if (a < 1479)
    {
        want = 1600;
        p->unk75C = p->unk774;
    }
    else
    {
        want = 800;
        p->unk75C = p->unk778;
    }
    if (p->step.unk10 < want && a > 113)
    {
        p->unk764 = p->unk764 * p->step.unk10 / want;
    }
    if (a > 113)
    {
        spd = ABS(p->step.ofs.vx) >= ABS(p->step.ofs.vy) ? p->step.ofs.vx : p->step.ofs.vy;
        if (ABS(spd) < 16)
        {
            p->unk764 >>= 2;
            p->unk75C >>= 2;
        }
    }
    if (p->unk75C > p->step.dist >> 1)
    {
        p->unk75C = p->step.dist >> 1;
    }
    if (p->unk75C < 160)
    {
        p->unk75C = 160;
    }
    p->unk760 = p->unk764 * p->unkD0 >> 6;
    if (p->unk760 < ((s16)timerGetFrameTicks() * 5850 / 1000) << 6)
    {
        p->unk760 = ((s16)timerGetFrameTicks() * 5850 / 1000) << 6;
        p->unk764 = (p->unk760 << 6) / p->unkD0;
    }
    v = D_801C34EC->unk12688 == 3 && p->unk5C == 126;
    if (v)
    {
        p->unk760 = ((s16)timerGetFrameTicks() * 8970 / 1000) << 6;
        p->unk764 = (p->unk760 << 6) / p->unkD0;
    }
    if (a < 113)
    {
        p->unk7B0 = 0;
    }
    else
    {
        p->unk7B0 = p->unk75C + 800;
    }
}

void func_801481F0(UDEC *p, VECTOR *out, u8 which)
{
    GamePathPt *a, *b;
    s32 dx, dy, ax, ay, both, mx, my, x0, y0;

    if (which)
    {
        b = p->unk44->pts + p->unk5C;
        a = p->unk44->pts + p->unk5E;
    }
    else
    {
        b = p->unk44->pts + p->unk60;
        a = p->unk44->pts + p->unk5C;
    }
    dx = b->pos.vx - a->pos.vx;
    ax = ABS(dx) < 40;
    dy = b->pos.vy - a->pos.vy;
    ay = ABS(dy) < 40;
    both = !ax && !ay;
    if (both)
    {
        mx = a->pos.vx + (dx >> 1);
        my = a->pos.vy + (dy >> 1);
    }
    else if (ax)
    {
        mx = a->pos.vx;
        my = 0;
    }
    else
    {
        mx = 0;
        my = a->pos.vy;
    }
    x0 = a->pos.vx;
    y0 = a->pos.vy;
    if (both)
    {
        if (dy != 0)
        {
            out->vx = p->unk1E4.vx - x0 - dx * (p->unk1E4.vy - y0) / dy;
        }
        else
        {
            out->vx = 0;
        }
        if (dx != 0)
        {
            out->vy = p->unk1E4.vy - y0 - dy * (p->unk1E4.vx - x0) / dx;
            if (ABS(out->vx) > ABS(out->vy))
            {
                out->vx = 0;
            }
            else
            {
                out->vy = 0;
            }
        }
        else
        {
            out->vy = 0;
        }
    }
    else if (ax)
    {
        out->vx = p->unk1E4.vx - mx;
        out->vy = 0;
    }
    else
    {
        out->vx = 0;
        out->vy = p->unk1E4.vy - my;
    }
}

void func_80148420(Player *p, s32 v)
{
    s32 moved = 0;
    VECTOR d;
    s32 goal;

    if (p->unk96 != 0)
    {
        if (v == 0)
        {
            p->unk712 = 0;
            p->unk70C = 0;
            p->unk710 = p->unk18A - (p->unk18A >> 1) * p->unk208.vy / p->unkD0;
            if (rand() & 1)
            {
                p->unk70A = 32;
            }
            else
            {
                p->unk70A = -32;
            }
        }
        if (p->unk80 != 0)
        {
            goal = -1024;
            if (p->unk214.vz > 0)
            {
                goal = 1024;
            }
            p->unk70C = func_80176C1C(p->unk70C, goal, 5);
            if (p->unk710 < p->unk18A)
            {
                p->unk710 = func_80176CBC(p->unk710, p->unk18A, 1);
            }
        }
        else
        {
            if (p->unk214.vz > 0)
            {
                p->unk70A = 32;
            }
            else if (p->unk214.vz < 0)
            {
                p->unk70A = -32;
            }
            p->unk70C += p->unk70A * p->unk7D4;
            if (ABS(p->unk70C) > 1024)
            {
                p->unk70C += p->unk70A * p->unk7D4;
            }
        }
        if (ABS(p->unk70C) >= 4096)
        {
            p->unk710 -= p->unk710 >> 2;
            p->unk70C = 0;
        }
        p->unk70E = rsin(p->unk70C) * p->unk710 >> 12;
        moved = 1;
    }
    else if (p->unk70E != 0)
    {
        p->unk70E = func_80176C1C(p->unk70E, 0, 5);
        moved = 1;
    }
    if (moved)
    {
        d.vx = -rsin(p->unk70E) * p->unk166 >> 12;
        d.vy = 0;
        d.vz = 0;
        mathMulTransVec(&p->unk738->mat, &d, (VECTOR *)&p->unk6D4);
        p->unk712 += timerGetFrameTicks();
    }
}

void func_80148704(Player *p)
{
    s32 want = 0;
    s32 up;

    if (p->unk97 != 0)
    {
        p->unk6C2 = 1024;
        if (p->unk98 != 0)
        {
            p->unk97 = 0;
        }
        else if (p->unk7A4 < p->unkC8)
        {
            p->unk97 = 0;
        }
        else
        {
            up = p->unk91 != 0 && p->unk6C4 > 15;
            if (up)
            {
                p->unk97 = 0;
            }
            else if (p->unk99 != 0)
            {
                want = 910;
                p->wheels[1].unk34 = 0;
                p->wheels[2].unk34 = 0;
                p->wheels[1].unk4A = 0;
                p->wheels[2].unk4A = 0;
            }
            else
            {
                want = -910;
                p->wheels[0].unk34 = 0;
                p->wheels[3].unk34 = 0;
                p->wheels[0].unk4A = 0;
                p->wheels[3].unk4A = 0;
            }
        }
        p->unk1F4 = func_80176C1C(p->unk1F4, want, 5);
        if (ABS(p->unk1F4) > 568)
        {
            p->unk97 = 0;
            p->unk98 = 1;
        }
        return;
    }
    if (p->unk98 == 0)
    {
        return;
    }
    if (ABS(p->unk1F4) < 341)
    {
        p->unk98 = 0;
    }
    else
    {
        up = p->unk91 != 0 && p->unk6C4 > 15;
        if (up)
        {
        }
        else if (p->unk7A4 < p->unkC8)
        {
        }
        else
        {
            if (p->unk99 != 0)
            {
                if (p->unk214.vz > p->unkE0 - p->unkD8)
                {
                    p->unk9A = 1;
                }
                else if (p->unk214.vz > -(p->unkE0 >> 1))
                {
                    if (p->unkAF != 0)
                    {
                        p->unk1F4 = func_80176C1C(p->unk1F4, 796, 5);
                        p->wheels[1].unk34 = 0;
                        p->wheels[2].unk34 = 0;
                    }
                    else if (p->unk1F4 >= 456)
                    {
                        p->unk1F4 = func_80176C1C(p->unk1F4, 682, 5);
                        p->wheels[1].unk34 = 0;
                        p->wheels[2].unk34 = 0;
                    }
                }
            }
            else
            {
                if (p->unk214.vz <= p->unkD8 - p->unkE0)
                {
                    p->unk9A = 1;
                }
                else if (p->unk214.vz < p->unkE0 >> 1)
                {
                    if (p->unkAE != 0)
                    {
                        p->unk1F4 = func_80176C1C(p->unk1F4, -796, 5);
                        p->wheels[0].unk34 = 0;
                        p->wheels[3].unk34 = 0;
                    }
                    else if (p->unk1F4 < -455)
                    {
                        p->unk1F4 = func_80176C1C(p->unk1F4, -682, 5);
                        p->wheels[0].unk34 = 0;
                        p->wheels[3].unk34 = 0;
                    }
                }
            }
        }
    }
    if (p->unk9A != 0)
    {
        p->unk18E = p->unk1FC.vz;
        if (p->unk214.vz > 0)
        {
            p->unk214.vy = 1;
            p->unk190 = p->unk1FC.vz + 1024;
        }
        else
        {
            p->unk214.vy = -1;
            p->unk190 = p->unk1FC.vz - 1024;
        }
        mathBoundSAngle(&p->unk190);
        p->unk18C = 0;
        p->unk98 = 0;
    }
}

void func_80148A00(Player *p, s32 v)
{
    Vec3 vel;
    s32 i, hit, turn, n;

    if (p->unk95 != 0)
    {
        p->unk95 = 0;
        p->unk81 = 1;
        p->unk98 = 0;
        p->unk97 = 0;
        if (p->unkF4 != 0)
        {
            switch (v)
            {
            case 3:
                hit = 5;
                break;
            case 1:
                hit = 10;
                if (p->unk7C0 == 0xF0)
                {
                    hit = 18;
                }
                if (p->unk1A2 != 0)
                {
                    s32 cheat = p->unk1A2;

                    hit += cheat / 10;
                }
                vel.vx = p->unk244.vx;
                vel.vy = p->unk244.vy;
                vel.vz = p->unk244.vz + 18;
                func_8011BC6C(&p->wheels[0].pos, &vel, 5, 39, 0, 0);
                func_8011BC6C(&p->wheels[1].pos, &vel, 5, 39, 0, 0);
                func_8011BC6C(&p->wheels[2].pos, &vel, 5, 39, 0, 0);
                func_8011BC6C(&p->wheels[3].pos, &vel, 5, 39, 0, 0);
                soundSetId(6);
                soundSetPos(&p->unk1E4);
                func_8013BDCC((s32 *)D_801C34F4, 0, 0);
                break;
            case 5:
                hit = 10;
                break;
            case 7:
                hit = 2;
                p->unkA5 = 1;
                break;
            case 8:
                hit = 5;
                p->unkA5 = 1;
                break;
            case 4:
                hit = 13;
                break;
            case 6:
                hit = 13;
                break;
            case 2:
                hit = 2;
                break;
            case 9:
                hit = 2;
                break;
            default:
                hit = 0;
                break;
            }
            n = 2;
            hit += p->wheels[0].unk36;
            for (i = 0; i < n; i++)
            {
                func_80128E80(p, (U4C *)&p->wheels[i]);
                p->wheels[i].unk36 = hit;
            }
            if (v >= 3)
            {
                if (p->unk208.vy >= 0)
                {
                    if (rand() & 1)
                    {
                        i = 0;
                    }
                    else
                    {
                        i = 1;
                    }
                }
                else
                {
                    i = 3;
                    if (rand() & 1)
                    {
                        i = 2;
                    }
                }
                p->wheels[i].unk34++;
            }
            p->unk188 = p->unk1F4;
            turn = (rand() & 0x1F) + 102;
            if (p->unk214.vz != 0)
            {
                turn += (turn << 1) * p->unk214.vz / p->unkE0;
                p->unk188 += turn;
            }
            else
            {
                turn >>= 1;
                if (rand() & 1)
                {
                    p->unk188 -= turn;
                }
                else
                {
                    p->unk188 += turn;
                }
            }
            mathBoundSAngle(&p->unk188);
            p->unk1E4.vz += 32;
            p->unk738->pos.vz += 32;
        }
    }
}

void func_80148DB0(Player *p)
{
    s32 amt, on, v;

    if (p->unkF4 == 0)
    {
        p->unk9A = 0;
        p->unk9B = 0;
        p->unk214.vy = 0;
        return;
    }
    switch (p->unk194)
    {
    case 5:
        amt = 227;
        break;
    case 6:
    case 7:
        amt = 56;
        break;
    case 2:
    case 3:
    case 4:
    case 8:
    case 9:
    case 10:
        amt = 341;
        break;
    case 0:
    case 1:
    default:
        amt = 455;
        break;
    }
    if (p->unk90 == 0)
    {
        p->unk95 = 1;
        func_80148A00(p, 3);
    }
    if (p->unk9A != 0)
    {
        if (p->unk214.vy > 0)
        {
            p->unk1F4 += amt;
            p->unk188 = p->unk1F4;
        }
        else
        {
            p->unk1F4 -= amt;
            p->unk188 = p->unk1F4;
        }
        mathBoundSAngle(&p->unk188);
        if (p->unk1F4 * p->unk188 < 0)
        {
            p->unk18C++;
        }
    }
    if (p->unk9B != 0)
    {
        if (p->unk214.vy > 0)
        {
            p->unk1F0 += amt;
            p->unk186 = p->unk1F0;
        }
        else
        {
            p->unk1F0 -= amt;
            p->unk186 = p->unk1F0;
        }
        mathBoundSAngle(&p->unk186);
        if (p->unk1F0 * p->unk186 < 0)
        {
            p->unk18C++;
        }
    }
    on = p->unk7A4 < p->unkC8 && p->unk18C > 0;
    if (on)
    {
        if (p->unk9B != 0)
        {
            if (ABS(p->unk1F0) < amt * 3)
            {
                p->unk9B = 0;
                p->unk214.vy = 0;
                p->unk1F0 = 0;
                p->unk188 = 0;
                p->unk186 = 0;
                p->unk18C = 0;
            }
        }
        else
        {
            if (ABS(p->unk1F4) < amt * 3)
            {
                p->unk9A = 0;
                p->unk214.vy = 0;
                p->unk1F4 = 0;
                p->unk188 = 0;
                p->unk186 = 0;
                p->unk18C = 0;
            }
        }
    }
    else
    {
        v = p->unkEC;
        if (p->unk18C < 3)
        {
            v >>= 3 - p->unk18C;
        }
        if (p->unk208.vy != 0)
        {
            if (p->unk208.vy > 0)
            {
                p->unk208.vy -= v;
            }
            else
            {
                p->unk208.vy += v;
            }
        }
        p->unk1FC.vz = p->unk18E;
        p->unk86 = 1;
        p->unk1F8 = func_80176C1C(p->unk1F8, p->unk190, 3);
    }
}

void func_801490D4(Player *p)
{
    s32 on, weak;

    p->unk738->rot.vx += p->unk6F0;
    p->unk738->rot.vx += p->unk704;
    p->unk738->rot.vy += p->unk6F2;
    p->unk738->rot.vy += p->unk706;
    p->unk738->rot.vy += p->unk70E >> 1;
    p->unk738->rot.vz += p->unk70E;
    RotMatrixYXZ(&p->unk738->rot, &p->unk738->mat);
    func_801253C8(&p->unk738->pos, &p->unk1E4);
    func_80124FC8(&p->unk6D4, &p->unk738->pos, &p->unk738->pos);
    if (p->unkA4 != 0)
    {
        p->unk738->pos.vz += p->unk16C - p->unk16C * p->unk738->unkA / 128;
        weak = p->unk10C >= 2 && p->unk19E != 0;
        if (weak && (func_80178A70() & 3) == 1)
        {
            p->unk10C--;
        }
    }
    on = p->unk7AC < 2000 && p->unk7C0 != 0xF0 && p->unk160 != 0x40;
    if (on)
    {
        func_8013D134(p);
    }
    if (p->unk7C0 == 0x10)
    {
        if (D_801C34EC->unk6122[p->unk78] == 0)
        {
            func_8014945C(p);
        }
    }
    if (p->unk85 != 0)
    {
        if (p->unk89 != 0)
        {
            func_801253C8(&((Car **)p->unk74C)[5]->pos, &p->unk1E4);
            func_8014EAA8((U17DC *)D_801C34EC->unk496C, (FocusTarget *)p->unk74C);
            p->unk74C = 0;
            p->unk89 = 0;
            func_8011B994(p->unk740);
        }
    }
}

void func_8014936C(Player *p)
{
    p->unk82A = 0;
    if (p->unk7B8 == 2)
    {
        func_800F7E84((UDEC *)p);
    }
}

void func_801493A0(Player *p, U5C *q)
{
    s32 big = q->unk5C > 14;

    if (big)
    {
        p->unk7E4++;
        p->unk7F0 += q->unk48;
    }
    else
    {
        func_800F90BC((UDEC *)p, (U20 *)q);
    }
    p->unk7EC += q->unk48;
    p->unk7E8++;
}

void func_80149444(Player *p, s32 v)
{
    p->unk7F4 += v;
}

void func_8014945C(Player *p)
{
    Vec3 v;
    VECTOR d;
    Car *cs;
    s32 dip;

    v.vx = 0;
    v.vy = -80;
    v.vz = rcos(p->unk738->rot.vx) * 24 >> 12;
    if (p->wheels[0].unk3C < -1)
    {
        v.vz -= p->wheels[0].unk3C;
    }
    else
    {
        v.vz -= p->wheels[0].unk3C >> 3;
    }
    mathMulTransVec(&p->unk738->mat, (VECTOR *)&v, &d);
    cs = D_801C34EC->unk610C[p->unk78];
    cs->unkC = p->unk738->unkC;
    cs->pos.vx = p->unk738->pos.vx + d.vx;
    cs->pos.vy = p->unk738->pos.vy + d.vy;
    cs->pos.vz = p->unk738->pos.vz + d.vz;
    if (p->unkA4 != 0)
    {
        cs->unkA = p->unk738->unkA;
        cs->pos.vz -= p->unk738->unkA * -24 / 128 + 24;
    }
    else
    {
        cs->unkA = p->unk738->unkA;
    }
    func_80125464(&cs->rot, &p->unk738->rot);
    func_80125490((s32 *)&cs->mat, (s32 *)&p->unk738->mat);
}

void func_80149628(Player *p)
{
    VECTOR at;
    VECTOR ofs;
    Vec3 vel;
    s32 on, r, skip, off;

    on = p->unk829 == 0 || p->unk10C > p->unk110 >> 1;
    if (!on)
    {
        r = rand();
        if (p->unk7B8 == 1)
        {
            skip = (r & 7) != 0;
        }
        else
        {
            skip = r & 1;
        }
        if (!skip)
        {
            vel.vx = p->unk244.vx;
            vel.vy = p->unk244.vy;
            vel.vz = p->unk244.vz + 2;
            ofs.vx = p->unk744[0];
            ofs.vy = p->unk744[1];
            ofs.vz = p->unk744[2];
            mathMulTransVec(&p->unk738->mat, &ofs, &at);
            at.vx += p->unk1E4.vx - vel.vx;
            at.vy += p->unk1E4.vy - vel.vy;
            at.vz += p->unk1E4.vz - vel.vz;
            if (p->unk10C < p->unk110 >> 2)
            {
                r = func_8011BC6C((Vec3 *)&at, &vel, (u16)((((p->unk110 >> 2) - p->unk10C) >> 4) + 4), 9, 0, 0);
            }
            else
            {
                r = func_8011BC6C((Vec3 *)&at, &vel, (u16)(9 - (p->unk10C >> 4)), 11, 0, 0);
            }
            func_8011D3E4(r, 7);
            on = p->unk10C < p->unk110 >> 3 && p->unk208.vy >> 9 > 0;
            if (on)
            {
                off = p->unk90 != 0 || p->unk9A != 0 || p->unk9B != 0 || p->unk8A != 0 || p->unk9F != 0;
                if (!off)
                {
                    s32 jitter = (rand() & 0x1F) - 16;

                    ofs.vx = p->unk748[0] + jitter;
                    ofs.vy = p->unk748[1];
                    ofs.vz = p->unk748[2];
                    mathMulTransVec(&p->unk738->mat, &ofs, &at);
                    vel.vx >>= 1;
                    at.vx += p->unk1E4.vx - vel.vx;
                    vel.vy >>= 1;
                    at.vy += p->unk1E4.vy - vel.vy;
                    vel.vz >>= 1;
                    at.vz += p->unk1E4.vz - vel.vz;
                    func_8011BC6C((Vec3 *)&at, &vel, (u16)(p->unk208.vy >> 9), 20, 0, 0);
                }
            }
        }
    }
}

void func_80149950(Player *p, s32 v)
{
    p->unk808 = 1800;
    p->unk82B = 1;
    p->unk73C = v;
}
}
