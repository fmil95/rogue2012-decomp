#include "link_packet.h"
#include "engine_anim.h"
#include "game_mode.h"
#include "link_events.h"
#include "link_session.h"
#include "world.h"

extern "C"
{

LinkPacket D_8018459C[2];
LinkPacket D_801845DC[2];
s32 D_8018461C[4];
s32 D_801C3314;
s32 D_801C3318;
s32 D_801C331C;
s32 D_801C3320;
s32 D_801C3324;
s32 D_801C3328;
s32 D_801C332C;
s32 D_801C3330;
s32 D_801C3334;
s32 D_801C3338;

#ifdef NON_MATCHING
s32 func_8012D45C(void)
{
    s32 ret = 0;
    LinkPacket *pkt = D_801845DC;
    s32 i;
    Vec3 rot;
    Vec3 *r;
    Focus *fx;

    if (func_8012D290((u8 *)pkt, D_801C3320 << 5) != 0)
    {
        i = 0;
        while (i < D_801C3320)
        {
            Player *car;
            Weapons *w;
            Vec3 *v;
            s32 dead;
            car = &D_801C34EC->players[pkt->hdr.f.player];
            v = &pkt->pos;
            car->unk1E4.vx = v->vx;
            car->unk1E4.vy = v->vy;
            car->unk1E4.vz = v->vz;
            r = &rot;
            rot.vx = pkt->rx;
            rot.vy = pkt->ry;
            rot.vz = pkt->rz;
            car->unk1F0 = r->vx;
            car->unk1F4 = r->vy;
            car->unk1F8 = r->vz;
            w = &car->weapons;
            if (car->unk10C > 0)
            {
                car->unk10C = D_801845DC[i].health;
                dead = pkt->health <= 0 && car->unk8C == 0;
                if (dead)
                {
                    fx = func_80124CBC(D_801C34EC);
                    fx->pos = &car->unk1E4;
                    func_8012A154(*(s32 *)&D_801C34F0, 0, 1, 30, car->unk7C4, 0);
                }
            }
            else
            {
                s32 u = car->unk110;
                if (pkt->health == u)
                {
                    car->unk10C = D_801845DC[i].health;
                }
            }
            func_8016BCB4(pkt->pads[0], pkt->hdr.f.player);
            func_8016BCEC(pkt->pads[1], pkt->hdr.f.player);
            w->unk41 = pkt->hdr.f.weapon;
            func_8012BD20(w, pkt->hdr.f.weapon, pkt->hdr.f.armed);
            {
                s32 k = pkt->hdr.f.weapon;
                s32 a = pkt->hdr.f.active;
                w->unk4C[k] = a;
            }
            func_8012DAC4(pkt->hdr.f.player, pkt->hdr.f.flag17);
            D_801C332C = pkt->hdr.f.flag16;
            ret = 1;
            D_801C3330 = pkt->hdr.f.flag19;
            if (pkt->hdr.word & 0x400000)
            {
                fx = func_80124CBC(D_801C34EC);
                fx->pos = &car->unk1E4;
                func_8012A154(D_801C34F0, 0, 1, 30, pkt->hdr.f.arg, 0);
            }
            if (pkt->hdr.word & 0x800000)
            {
                func_8012EB08(pkt->hdr.f.arg);
            }
            pkt++;
            i++;
        }
    }
    if (D_801C3304 >= 4)
    {
        func_80132CF4(9, 0);
    }
    return ret;
}
#else
INCLUDE_ASM("asm/main/nonmatchings/link_packet", func_8012D45C);
#endif

void func_8012D78C(void)
{
    func_8012D1AC((u8 *)D_8018459C, D_801C331C << 5);
}

void func_8012D7B8(s32 a, s32 b, s32 c, s32 d)
{
    s32 i;

    D_801C331C = a;
    D_801C3320 = b;
    D_801C3314 = c;
    D_801C3318 = d;
    D_801C3328 = -1;
    D_801C3324 = -1;
    D_801C332C = 0;
    D_801C3330 = 0;
    D_801C3334 = -1;
    D_801C3338 = -1;
    for (i = 0; i < 4; i++)
    {
        D_8018461C[i] = 0;
    }
}

void func_8012D80C(void)
{
    s32 i = 0;
    s32 *flags = D_8018461C;

    for (;;)
    {
        s32 *id;
        LinkPacket *k;
        Player *p;
        Weapons *w;
        Vec3 *v;
        Vec3 *a;
        s32 n;

        if (i >= D_801C331C)
        {
            break;
        }
        k = &D_8018459C[i];
        id = &(&D_801C3314)[i];
        p = &D_801C34EC->players[*id];
        v = &p->unk1E4;
        k->pos.vx = v->vx;
        k->pos.vy = v->vy;
        k->pos.vz = v->vz;
        a = (Vec3 *)&p->unk1F0;
        k->rz = a->vz;
        k->rx = a->vx;
        k->ry = a->vy;
        k->health = p->unk10C;
        w = &p->weapons;
        k->pads[0] = func_8016BD24(*id);
        k->pads[1] = func_8016BD5C(*id);
        k->hdr.word = 0;
        k->hdr.f.player = *id;
        n = w->unk41;
        k->hdr.f.weapon = n;
        k->hdr.f.armed = w->unk43[n] != 0;
        k->hdr.f.active = w->unk4C[n] != 0;
        k->hdr.f.flag17 = flags[*id];
        k->hdr.f.flag16 = D_801C332C;
        k->hdr.f.flag19 = D_801C3330;
        if (D_801C3334 >= 0)
        {
            k->hdr.f.eventA = 1;
            k->hdr.f.arg = D_801C3334;
            D_801C3334 = -1;
        }
        else if (D_801C3338 >= 0)
        {
            k->hdr.f.eventB = 1;
            k->hdr.f.arg = D_801C3338;
            D_801C3338 = -1;
        }
        i++;
    }
}

void func_8012DA78(s32 i)
{
    if (D_801C3328 < 0)
    {
        D_8018461C[i] = 1;
        if (D_801C32E8)
        {
            D_801C3328 = i;
        }
        else
        {
            D_801C3324 = i;
        }
    }
}

void func_8012DAC4(s32 id, s32 on)
{
    if (on)
    {
        if (!D_801C32E8 || D_801C3328 < 0)
        {
            D_801C3328 = id;
        }
    }
    else if (D_801C3328 == id)
    {
        D_801C3328 = -1;
    }
    else if (!D_801C32E8)
    {
        s32 other = D_801C3324;

        if (other >= 0)
        {
            D_801C3328 = other;
        }
    }
}

s32 func_8012DB48(s32 v)
{
    return v == D_801C3328;
}

void func_8012DB5C(void)
{
    s32 i = D_801C3328;

    D_801C3324 = D_801C3328 = -1;
    D_8018461C[i] = 0;
}

void func_8012DB84(void)
{
    D_801C332C = 1;
}

s32 func_8012DB94(void)
{
    return D_801C332C;
}

void func_8012DBA0(void)
{
    D_801C3330 = 1;
}

s32 func_8012DBB0(void)
{
    return D_801C3330;
}

void func_8012DBBC(void)
{
    s32 i;

    D_801C3324 = D_801C3328 = -1;
    D_801C332C = 0;
    D_801C3330 = 0;
    for (i = 3; i >= 0; i--)
    {
        D_8018461C[i] = 0;
    }
}

void func_8012DBF8(s32 v)
{
    D_801C3334 = v;
}

void func_8012DC04(s32 v)
{
    D_801C3338 = v;
}

} /* extern "C" */
