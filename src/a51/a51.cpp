#include "a51.h"

/* A51.BIN: area 51 level overlay */

extern "C"
{

extern const s32 D_801F5410 = 6; /* overlay id */

Vec3 D_801F90A4 = {0, 0, 0}; /* jet particle velocity */
s32 D_801F90B0 = 11;
s32 D_801F90B4;
s32 D_801F90B8;
Racer D_801F90BC[1];
s32 D_801F9424[2];
u8 D_801F942C[0x1C];
Guard D_801F9448[2];
Vec3 D_801F95C8[2];
s32 D_801F95E0[2];
s32 D_801F95E8[2];

static inline void SetSound(s32 id, s32 idx)
{
    D_801C31CC.id = id;
    D_801C31CC.idx = idx;
}

static inline void SetSoundPos(Vec3 *pos)
{
    D_801C3100.vx = pos->vx;
    D_801C3100.vy = pos->vy;
    D_801C3100.vz = pos->vz;
    D_801C31CC.pos = &D_801C3100;
}

/* the saucer */

void func_801F542C(Saucer *s)
{
    s->hp = 0x28;
    s->state = 0;
    s->timer = 0;
    s->unk6 = 0;
    func_801254DC(&s->pos, 0x1DE0, 0x11E0, 0x140);
    func_801254DC(&s->jet[0], -0x38, -0x2D0, 0);
    func_801254DC(&s->jet[1], -0x38, 0x2D0, 0);
    func_801254DC(&s->vel, 0, 0, 0);
    s->obj = 0;
    s->car = 0;
}

void func_801F54B8(Saucer *s, Obj *obj)
{
    s->obj = obj;
}

void func_801F54C4(Saucer *s, Car *car)
{
    s->car = car;
    s->car->unkC = 1;
    s->car->unkD = 3;
    func_801253C8(&s->car->pos, &s->pos);
    func_80125518(&s->car->rot, 0, 0, -0x200);
    func_8015A05C(&s->car->rot, &s->car->mat);
    s->car->obj->hdr.f.unk2 = func_8012A0B8(D_801C34F0, 0x12, s, &s->car->pos);
}

void func_801F556C(Saucer *s, s32 arg1, s32 dmg)
{
    Focus *focus;
    Player *pl;
    s32 id;
    s32 state;

    focus = &D_801C34EC->focus;
    if (func_80124A94(D_801C34EC, focus->unk18, &id))
    {
        state = D_801C34EC->focus.unk24[id];
        if (state == 1)
        {
            if (focus->unk10 != 0)
            {
                if (s->hp > 0)
                {
                    s->hp -= dmg;
                    if (focus->unk10->unk20 == 6 || focus->unk10->unk20 == 7)
                    {
                        s->hp = 0;
                    }
                    if (s->hp <= 0)
                    {
                        s->state = state;
                        func_8016D6BC(s->obj, 1);
                        s->pos.vz += 400;
                        func_8011BC6C(&s->pos, 0, 200, 5, 0, 0);
                        s->pos.vz -= 0x118;
                        pl = func_801244FC(D_801C34EC, id);
                        if (pl != 0)
                        {
                            if (pl->unk82A)
                            {
                                pl->score += 1000;
                            }
                            else
                            {
                                pl->score += 500;
                            }
                            func_801544FC(D_801C34EC->unk496C, &s->car->pos, &pl->unk1E4);
                        }
                    }
                }
            }
        }
    }
}

void func_801F5708(Saucer *s)
{
    Vec3 v;
    Vec3 d;

    s->timer++;
    if (s->timer < 100)
    {
        SetSound(0x5D, 0x5D);
        SetSoundPos(&s->car->pos);
        func_8013BDCC(D_801C34F4, 0, 0);
        if (rand() & 1)
        {
            func_80124CF4(&v, &s->pos, 0x1FF, 0x1FF, 0xFF);
            func_8013CAE0(D_801C34F4, 0xE, &v);
            func_8011BC6C(&v, 0, (rand() & 0x1F) + 0x1E, 5, 0, 0);
        }
        if (rand() & 1)
        {
            func_8016F740(&s->car->mat, &s->jet[0], &d);
            func_80124FC8(&s->car->pos, &d, &v);
            func_80124CF4(&v, &v, 0x7F, 0x7F, 0);
            D_801F90A4.vx = (rand() & 0x1F) - 0xF;
            D_801F90A4.vy = (rand() & 0x1F) - 0xF;
            D_801F90A4.vz = 0x32;
            func_8011BC6C(&v, &D_801F90A4, (rand() & 0x1F) + 0x1E, 0x49, 0, 0);
            func_8016F740(&s->car->mat, &s->jet[1], &d);
            func_80124FC8(&s->car->pos, &d, &v);
            func_80124CF4(&v, &v, 0x7F, 0x7F, 0);
            D_801F90A4.vx = (rand() & 0x1F) - 0xF;
            D_801F90A4.vy = (rand() & 0x1F) - 0xF;
            func_8011BC6C(&v, &D_801F90A4, (rand() & 0x1F) + 0x1E, 0x49, 0, 0);
        }
    }
    else if (s->timer < 500)
    {
        SetSound(0x5D, 0x5D);
        SetSoundPos(&s->car->pos);
        func_8013BDCC(D_801C34F4, 0, 0);
        if (s->timer >= 0x83)
        {
            s->car->rot.vx -= 0xB;
            s->car->rot.vz = func_80176C1C(s->car->rot.vz, 0xAA, 1);
            if (s->car->rot.vx < -0x355)
            {
                s->car->rot.vx = -0x355;
            }
            func_8015A05C(&s->car->rot, &s->car->mat);
        }
        s->vel.vz++;
        func_8016F740(&s->car->mat, &s->vel, &d);
        func_80124FC8(&s->car->pos, &d, &s->car->pos);
        if (rand() & 1)
        {
            func_8016F740(&s->car->mat, &s->jet[0], &d);
            func_80124FC8(&s->car->pos, &d, &v);
            D_801F90A4.vz = func_80176CBC(D_801F90A4.vz, -0x32, 3);
            func_8011BC6C(&v, &D_801F90A4, (rand() & 0x3F) + 0x32, 0x49, 0, 0);
            func_8016F740(&s->car->mat, &s->jet[1], &d);
            func_80124FC8(&s->car->pos, &d, &v);
            func_8011BC6C(&v, &D_801F90A4, (rand() & 0x3F) + 0x32, 0x49, 0, 0);
        }
    }
    else
    {
        SetSound(0x5D, 0x5D);
        func_8013BEA8(D_801C34F4);
        s->state = 0;
        s->car->unkC = 0;
        s->unk6 = 1;
    }
}

void func_801F5B94(Saucer *s)
{
    Vec3 v;
    Vec3 d;
    s32 any = 0;
    s32 i;

    for (i = 0; i < D_801C34EC->unk12728; i++)
    {
        Player *pl = &D_801C34EC->players[i];

        if (pl->unk738->pos.vz > 8000)
        {
            any = 1;
        }
    }
    if (any)
    {
        s->car->unkC = 1;
        if (D_801F90B8 == 0)
        {
            if (rand() < 0xE1)
            {
                D_801F90B8 = 1;
                D_801F90B4 ^= 1;
            }
        }
        if (D_801F90B8 != 0)
        {
            SetSound(0x5D, 0x5D);
            SetSoundPos(&s->car->pos);
            func_8013BDCC(D_801C34F4, 0, 0);
            if (D_801F90B4 != 0)
            {
                func_8016F740(&s->car->mat, &s->jet[0], &d);
                func_80124FC8(&s->car->pos, &d, &v);
                func_8011BC6C(&v, 0, (rand() & 0x3F) + 0x32, 5, 0, 0);
                D_801F90B0 = func_80176CBC(D_801F90B0, 0x16, 3);
                if (D_801F90B0 == 0x16)
                {
                    D_801F90B8 = 0;
                }
            }
            else
            {
                func_8016F740(&s->car->mat, &s->jet[1], &d);
                func_80124FC8(&s->car->pos, &d, &v);
                func_8011BC6C(&v, 0, (rand() & 0x3F) + 0x32, 5, 0, 0);
                D_801F90B0 = func_80176CBC(D_801F90B0, -0x16, 1);
                if (D_801F90B0 == -0x16)
                {
                    D_801F90B8 = 0;
                }
            }
        }
        else
        {
            SetSound(0x5D, 0x5D);
            func_8013BEA8(D_801C34F4);
        }
        func_80125518(&s->car->rot, (s16)(s->car->rot.vx + D_801F90B0), 0, 0x400);
        func_8015A05C(&s->car->rot, &s->car->mat);
        s->car->pos.vx += 0x28;
        s->car->pos.vy = -0x1F40;
        s->car->pos.vz = 0x3E80;
        if (s->car->pos.vx > 32000)
        {
            s->car->pos.vx = -32000;
        }
    }
    else
    {
        s->car->unkC = 0;
    }
}

/* the racer */

void func_801F5E8C(void)
{
    s32 i;

    for (i = 0; i < 1; i++)
    {
        func_801F5F64(&D_801F90BC[i], i);
    }
    func_8013CEA0(D_801F942C, 0x22);
}

void func_801F5EE4(Obj *obj, s32 kind)
{
    func_801F5F78(&D_801F90BC[0], obj, kind);
}

void func_801F5F14(void)
{
    s32 i;

    for (i = 0; i < 1; i++)
    {
        func_801F6030(&D_801F90BC[i]);
    }
    func_8013CF68(D_801F942C);
}

void func_801F5F64(Racer *rc, s32 idx)
{
    rc->idx = idx;
    rc->car2 = 0;
    rc->unk360 = 0;
}

void func_801F5F78(Racer *rc, Obj *obj, s32 kind)
{
    if (kind == 0x154)
    {
        rc->unk340 = 300;
        rc->car2 = dbInitCsForAModel(obj);
        rc->car2->unkC = 0;
        D_801F9424[rc->idx] = func_8012A0B8(D_801C34F0, 2, &D_801F90BC[rc->idx], &rc->car2->pos);
    }
}

static inline void Shoot(Game *g, s32 type, Vec3 *pos, SVECTOR *rot, s32 kind, s32 owner)
{
    func_8014A344(g->unk496C, type, pos, rot, 0, kind, owner, 0);
}

static inline s32 Frames(void)
{
    return func_80178A1C() * 195;
}

void func_801F6030(Racer *rc)
{
    Vec3 a;
    Vec3 b;
    SVECTOR r;
    s32 id;
    s32 d;
    s32 t;
    s32 u;
    s32 moving;
    s32 dz;
    Vec3 *pt;
    Driver *dr;

    if (rc->unk340 != 0)
    {
        rc->unk340 -= func_80178A1C();
        if (rc->unk340 <= 0)
        {
            s32 delay;

            rc->unk340 = 0;
            rc->unk360 = 1;
            rc->car2->unkC = 1;
            rc->unk363 = 0;
            rc->unk365 = 0;
            rc->unk358 = 0;
            rc->unk35A = 0;
            rc->unk35C = 0;
            rc->unk350 = 0;
            rc->unk330 = 0;
            rc->unk334 = rc->car2->rot.vz;
            rc->unk2AC = 0;
            if (rc->idx == 0)
            {
                delay = 0;
            }
            else
            {
                delay = 10;
            }
            rc->unk365 = 0;
            func_80116204(rc, rc->car2, D_801C34EC->unk3C44, 0x154, D_801F9424[rc->idx], delay);
            rc->car2->unk48 = 1;
            func_80125518(&rc->car2->unk4C, 0, rc->unk2EA, 0);
            pt = &rc->path->pts[rc->unk58].pos;
            rc->unk32C = pt->vz;
            func_801F75A0(rc, 0);
        }
    }
    else if (rc->unk360 != 0)
    {
        if (rc->car2->unkC != 0)
        {
            dz = rc->car->pos.vz - rc->unk32C;
            if (dz < -40)
            {
                func_801683EC(rc->car2, &rc->contact, 1, &rc->car2->mat, &rc->car2->pos);
                if (rc->contact.hit)
                {
                    Focus *f = &D_801C34EC->focus;
                    bool hit = rc->unk2FE == 0 && func_80124A94(D_801C34EC, f->unk18, &id) != 0;

                    if (hit)
                    {
                        rc->unk2FE += 2;
                        func_8010FCF0(func_801244FC(D_801C34EC, id), rc->unk2C4);
                    }
                    else if (rc->unk2E0 <= 0)
                    {
                        func_801174C8(rc, 0);
                        rc->unk360 = 0;
                        rc->unk340 = 600;
                    }
                }
            }
        }
        func_8013CEBC(D_801F942C, &rc->car2->pos, 0);
        if (rc->unk2E0 < 0)
        {
            if (rc->car2->unkC != 0)
            {
                s16 dt;

                rc->unk300 = 1;
                rc->unk294 = 0x400 - (rand() & 0x7FF);
                rc->unk2B8 = 3;
                dt = func_80178A1C();
                rc->unk2B4 = rc->unk2B8 * dt + ((func_80178A1C() * -(rc->unk2AC * 18) * rc->unk2AC) >> 12);
                rc->car2->pos.vz += rc->unk2B4;
                if (rc->unk280 >> 2 < rc->unk278)
                {
                    rc->unk278 -= rc->unk274 >> 2;
                    if (rc->unk278 < 0)
                    {
                        rc->unk278 = 0;
                    }
                }
                rc->unk2AC++;
                if ((rc->unk294 < 0 ? -rc->unk294 : rc->unk294) < 500)
                {
                    if (rc->unk294 > 0)
                    {
                        t = 3000;
                    }
                    else
                    {
                        t = -3000;
                    }
                    rc->unk2A0 = func_80176CBC(rc->unk2A0, t, 1);
                    rc->car2->rot.vx = func_80176CBC(rc->car2->rot.vx, 0x2AA, 1);
                    rc->unk300 = 0;
                }
                else
                {
                    rc->unk298 = func_80176CBC(rc->unk298, rc->unk294, 1);
                    if (rc->unk2AC < 50)
                    {
                        rc->car2->rot.vx = func_80176CBC(rc->car2->rot.vx, -0xAA, 3);
                        if (rc->unk298 > 0)
                        {
                            rc->rot.vz += 0x16;
                        }
                        else
                        {
                            rc->rot.vz -= 0x16;
                        }
                        func_8015A05C(&rc->rot, &rc->mat);
                    }
                    else
                    {
                        rc->car2->rot.vx = func_80176CBC(rc->car2->rot.vx, 0x200, 1);
                    }
                }
                func_801181F0(rc);
            }
            else
            {
                rc->unk360 = 0;
                rc->unk340 = 600;
            }
        }
        else
        {
            if (rc->unk2E0 < 5)
            {
                rc->unk2E0 = 5;
            }
            rc->unk344 += func_80178A1C();
            moving = rc->unk66;
            if (rc->mode == 1)
            {
                if (rc->timer >> 2 < rc->unk344)
                {
                    if (func_80122F24(D_801C34EC, &rc->car2->pos, 0x960, &d))
                    {
                        rc->unk344 = rc->timer + 1;
                    }
                }
                if (rc->unk344 > rc->timer)
                {
                    dr = func_8012468C(D_801C34EC, &rc->car2->pos, rc->target);

                    if (dr != 0)
                    {
                        rc->target = dr->target;
                        func_801F75A0(rc, 2);
                    }
                    else
                    {
                        rc->target = 0;
                        func_801F75A0(rc, 0);
                    }
                }
                func_800FECB4(rc->path, &rc->car2->pos, rc->unk58, rc->unk8);
                rc->car2->rot.vz = func_80176C1C(rc->car2->rot.vz, rc->unk1C, 1);
                if (rc->car2->rot.vx != 0)
                {
                    rc->car2->rot.vx = func_80176C1C(rc->car2->rot.vx, 0, 1);
                }
                if (rc->car2->rot.vy != 0)
                {
                    rc->car2->rot.vy = func_80176C1C(rc->car2->rot.vy, 0, 1);
                }
                if (rc->unk298 != 0)
                {
                    rc->unk298 = func_80176CBC(rc->unk298, 0, 5);
                }
                if (rc->unk29C != 0)
                {
                    rc->unk29C = func_80176CBC(rc->unk29C, 0, 5);
                }
                rc->unk35A = 0;
                rc->unk35C = 0;
                rc->unk358 = 0;
                if (rc->unk278 != 0)
                {
                    rc->unk278 -= rc->unk274;
                    if (rc->unk278 < 0)
                    {
                        rc->unk278 = 0;
                    }
                }
                else if (rc->car2->pos.vz < 1000)
                {
                    rc->car2->pos.vz += 4;
                }
                func_801181F0(rc);
            }
            else
            {
                func_80125464(&rc->car2->rot, &rc->rot);
                func_80125490(&rc->car2->mat, &rc->mat);
                if (rc->mode == 2)
                {
                    d = 0x7FFF;
                    u = 0x800;
                    if (rc->unk344 < rc->timer)
                    {
                        t = func_8015A62C(rc->target->pos.vx - rc->car2->pos.vx, rc->target->pos.vy - rc->car2->pos.vy);
                        t = rc->car2->rot.vz - t;
                        mathBoundAngle(&t);
                        if ((t < 0 ? -t : t) < 0x200)
                        {
                            func_801241AC(&rc->car2->pos, rc->unk278 >> 6, rc->target, &a);
                            func_80125050(&rc->car2->pos, &a, &b);
                            u = func_8015A62C(a.vx - rc->car2->pos.vx, a.vy - rc->car2->pos.vy);
                            u = rc->rot.vz - u;
                            mathBoundAngle(&u);
                            if (rc->unk363 != 0)
                            {
                                u >>= 2;
                            }
                            if ((u < 0 ? -u : u) < 0x155 || (t < 0 ? -t : t) < 0x155)
                            {
                                s32 d2;

                                d = func_801250C8(&rc->car2->pos, &a);
                                d2 = func_801250C8(&rc->car2->pos, &rc->target->pos);
                                if (d2 < d)
                                {
                                    d = d2;
                                }
                            }
                            if (rc->unk363 != 0)
                            {
                                if (rc->unk362 == 0)
                                {
                                    if (rc->unk354 != 0)
                                    {
                                        rc->unk1C = func_8015A62C(rc->target->pos.vx - rc->car2->pos.vx, rc->target->pos.vy - rc->car2->pos.vy);
                                        t = rc->unk1C - rc->car2->rot.vz;
                                        if ((t < 0 ? -t : t) < 0x22)
                                        {
                                            rc->car2->rot.vz = rc->car2->rot.vz + t;
                                        }
                                        else if (t > 0)
                                        {
                                            rc->car2->rot.vz += 0x22;
                                        }
                                        else
                                        {
                                            rc->car2->rot.vz -= 0x22;
                                        }
                                        rc->unk354--;
                                        if (rc->unk354 <= 0)
                                        {
                                            func_80125130(&b, &a);
                                            t = rc->car2->rot.vx - a.vx;
                                            mathBoundAngle(&t);
                                            if ((t < 0 ? -t : t) < 0x71)
                                            {
                                                b.vx = 0;
                                                b.vy = 0x50;
                                                b.vz = 0;
                                                func_8016F740(&rc->car2->mat, &b, &a);
                                                func_80124FC8(&a, &rc->car2->pos, &a);
                                                func_80124FC8(&a, &rc->unk248, &a);
                                                Shoot(D_801C34EC, 7, &a, &rc->car2->rot, rc->unk2C0, rc->unk2C4);
                                                rc->unk362 = 1;
                                                rc->unk344 *= 2;
                                            }
                                        }
                                    }
                                    else if ((u < 0 ? -u : u) < 0xE3)
                                    {
                                        rc->unk354 = 5;
                                    }
                                }
                            }
                        }
                    }
                    dz = rc->car->pos.vz - rc->unk32C;
                    if (d < 0xAF0)
                    {
                        if (dz > 40)
                        {
                            rc->unk1E = ((dz / 8) << 12) / 360;
                            if (rc->unk1E > 0x155)
                            {
                                rc->unk1E = 0x155;
                            }
                        }
                        else
                        {
                            rc->unk1E = 0;
                            if (dz < 0)
                            {
                                rc->car2->pos.vz = rc->unk32C;
                            }
                        }
                        if (d < 0x640)
                        {
                            rc->unk363 = 1;
                        }
                    }
                    else if (dz < 0)
                    {
                        rc->car2->pos.vz = rc->unk32C;
                    }
                    if (rc->unk363 != 0)
                    {
                        if (d > 0x960)
                        {
                            rc->unk363 = 0;
                            rc->unk27C = 0x3C;
                            func_80117F80(rc);
                            if (rc->unk344 < rc->timer - 180)
                            {
                                rc->unk344 = rc->timer - 180;
                            }
                            pt = &rc->path->pts[rc->unk58].pos;
                            if (rc->unk344 < rc->timer - 180)
                            {
                                rc->unk344 = rc->timer - 180;
                            }
                        }
                        else
                        {
                            if (rc->unk350 != 0)
                            {
                                rc->unk350 -= func_80178A1C();
                                if (rc->unk350 < 0)
                                {
                                    rc->unk350 = 0;
                                }
                            }
                            else
                            {
                                func_80125050(&rc->car2->pos, &rc->target->pos, &b);
                                func_80125130(&b, &a);
                                r.vx = rc->unk35E = func_80176C1C(rc->unk35E, a.vx, 3);
                                r.vy = 0;
                                r.vz = rc->car2->rot.vz + rc->unk358;
                                mathBoundSAngle(&r.vz);
                                if (rc->unk364 != 0)
                                {
                                    b.vx = -0x18;
                                }
                                else
                                {
                                    b.vx = 0x18;
                                }
                                rc->unk364 = rc->unk364 == 0;
                                b.vy = 0;
                                b.vz = 0;
                                func_8016F740(&rc->car2->mat, &b, &a);
                                func_80124FC8(&a, &rc->car2->pos, &a);
                                Shoot(D_801C34EC, 8, &a, &r, rc->unk2C0, rc->unk2C4);
                                rc->unk350 = 7;
                            }
                            rc->unk280 = func_80123694(D_801C34EC, rc->target) << 6;
                            if (rc->unk27C * Frames() / 1000 << 6 < rc->unk280)
                            {
                                rc->unk280 = rc->unk27C * Frames() / 1000 << 6;
                            }
                            else if (rc->unk280 < func_80178A1C() * 5850 / 1000 << 6)
                            {
                                rc->unk280 = func_80178A1C() * 5850 / 1000 << 6;
                            }
                            if (rc->unk278 > rc->unk280)
                            {
                                rc->unk278 -= rc->unk274;
                            }
                            else if (rc->unk278 < rc->unk280)
                            {
                                rc->unk278 += rc->unk274;
                            }
                        }
                    }
                    rc->car2->rot.vx = func_80176C1C(rc->car2->rot.vx, rc->unk1E, 3);
                    func_80100630(rc);
                    if (rc->unk363 == 0)
                    {
                        if (rc->unk344 > rc->timer && moving)
                        {
                            if (rc->unk66 == 0)
                            {
                                if (rc->unk365 != 0)
                                {
                                    dr = func_8012468C(D_801C34EC, &rc->car2->pos, 0);
                                }
                                else
                                {
                                    dr = 0;
                                }
                                if (dr != 0)
                                {
                                    if (rc->unk362 == 0)
                                    {
                                        u = func_8015A62C(rc->target->pos.vx - rc->car2->pos.vx, rc->target->pos.vy - rc->car2->pos.vy);
                                        u = rc->car2->rot.vz - u;
                                        mathBoundAngle(&u);
                                        if ((u < 0 ? -u : u) > 0x400)
                                        {
                                            func_800FFB58(rc, rc->unk5A);
                                            rc->unk66 = 1;
                                            func_800FF9C8(rc);
                                        }
                                    }
                                    rc->target = dr->target;
                                    func_801F75A0(rc, 2);
                                }
                                else
                                {
                                    rc->target = 0;
                                    func_801F75A0(rc, 0);
                                }
                            }
                        }
                    }
                }
                else
                {
                    func_80100630(rc);
                    if (rc->unk344 > rc->timer && moving)
                    {
                        if (rc->unk66 == 0)
                        {
                            dr = func_8012468C(D_801C34EC, &rc->car2->pos, rc->target);

                            if (dr != 0)
                            {
                                rc->target = dr->target;
                                func_801F75A0(rc, 2);
                            }
                            else
                            {
                                rc->target = 0;
                                func_801F75A0(rc, 1);
                            }
                        }
                    }
                }
                {
                    bool swerve = rc->unk66 != 0 && rc->unk67 != 0;
                    bool slow;

                    if (swerve)
                    {
                        t = -0x71;
                    }
                    else if (rc->unk363 != 0)
                    {
                        func_80125050(&rc->car2->pos, &rc->target->pos, &b);
                        func_80125130(&b, &a);
                        t = a.vx;
                    }
                    else if (rc->unk278 > rc->unk280)
                    {
                        t = 0x71;
                    }
                    else
                    {
                        t = 0x1C7 - rc->unk278 * 0x155 / rc->unk280;
                    }
                    rc->unk35A = func_80176C1C(rc->unk35A, t, 3);
                    u = rc->car2->rot.vz - rc->unk1C;
                    mathBoundAngle(&u);
                    t = u * 0x2AA / 1024;
                    if (t > 0x2AA)
                    {
                        t = 0x2AA;
                    }
                    else if (t < -0x2AA)
                    {
                        t = -0x2AA;
                    }
                    slow = rc->unk67 != 0 && rc->unk280 != 0 && rc->unk278 < rc->unk280;
                    if (slow)
                    {
                        t = t * rc->unk278 / rc->unk280;
                    }
                    rc->unk35C = func_80176C1C(rc->unk35C, t, 3);
                    if (rc->unk363 != 0)
                    {
                        t = func_8015A62C(rc->target->pos.vx - rc->car2->pos.vx, rc->target->pos.vy - rc->car2->pos.vy) - rc->car2->rot.vz;
                        mathBoundAngle(&t);
                    }
                    else
                    {
                        t = 0;
                    }
                    rc->unk358 = func_80176C1C(rc->unk358, t, 3);
                    rc->car2->rot.vx += rc->unk35A;
                    rc->car2->rot.vy += rc->unk35C;
                    rc->car2->rot.vz += rc->unk358;
                }
            }
            func_8015A05C(&rc->car2->rot, &rc->car2->mat);
            if (moving && rc->unk66 == 0)
            {
                pt = &rc->path->pts[rc->unk58].pos;
                rc->unk32C = pt->vz - 400;
                rc->unk330 = 0;
            }
        }
        rc->unk334 = rc->car2->rot.vz;
    }
}

void func_801F75A0(Racer *rc, s32 mode)
{
    rc->mode = mode;
    if (rc->mode == 2)
    {
        rc->unk54 = 0x12;
        rc->timer = 600;
        rc->unk27C = 0x52;
        func_80117F80(rc);
        rc->unk362 = 0;
        rc->unk354 = 0;
        rc->unk363 = 0;
        rc->dest = &rc->target->pos;
        rc->unk35E = 0xE3;
    }
    else
    {
        if (rc->mode == 1)
        {
            rc->timer = 0x4B0;
        }
        else
        {
            rc->timer = 0xE10;
        }
        if (rc->unk365 != 0)
        {
            rc->timer = 0xA8C;
        }
        rc->unk27C = (rand() & 0x1F) + 0x32;
        func_80117F80(rc);
        rc->unk54 = 0xF;
    }
    rc->unk344 = 0;
    if (rc->unk365 == 0)
    {
        rc->timer += rand() & 0x3FF;
    }
}

/* the beam */

void func_801F769C(Beam *b)
{
    b->state = 0;
    b->timer = 0;
    b->model = 0;
    b->unk10 = 0;
    func_801254DC(&b->pos, 0x18, 0x28A0, 0x41F8);
}

void func_801F76D8(Beam *b, Obj *m)
{
    b->model = m;
    b->obj = m->unk10;
}

void func_801F76F0(Beam *b, Obj *obj)
{
    if (obj->hdr.f.unk2 == 0)
    {
        b->unk10 = obj;
    }
    else
    {
        b->unkC = obj;
    }
    obj->hdr.f.unk2 = 0;
}

void func_801F771C(Beam *b, Lift *lift)
{
    b->lift = lift;
}

void func_801F7728(Beam *b)
{
    s32 n = D_801C34EC->unk12728;
    s32 i;

    b->state = 1;
    b->timer = 0;
    for (i = 0; i < n; i++)
    {
        Player *pl = &D_801C34EC->players[i];

        if (pl->unk1E4.vz > 8000)
        {
            func_8011FE34(D_801C34EC, i, 1);
        }
    }
}

void func_801F77C8(Beam *b)
{
    Vec3 d;
    Vec3 n;
    SVECTOR ang;
    Vec3 v;
    MATRIX m;
    Vec3 c = {0, 0x4010, 0x4D00};
    Vec3 p = {0, 0x1F40, 0x41A0};
    SVECTOR r;
    s32 np = D_801C34EC->unk1270C;
    s32 nc = D_801C34EC->unk12728;
    s32 i;
    Player *pl;

    b->timer++;
    i = 0;
    if (b->timer < 100)
    {
        for (i = 0; i < nc; i++)
        {
            Car *car = D_801C34EC->unk1240C[i];

            if (car->pos.vz > 8000)
            {
                func_80125050(&c, &D_801C34EC->unk1240C[i]->pos, &d);
            }
            else if (!(rand() & 3))
            {
                func_8013CAE0(D_801C34F4, 0xE, 0);
                func_80124CF4(&v, &D_801C34EC->unk1240C[i]->pos, 0xFF, 0xFF, 0xFF);
                func_8011BC6C(&v, 0, (rand() & 0x1F) + 0x1E, 5, 0, 0);
            }
        }
        func_80125130(&d, &n);
        func_801253F4(&ang, &n);
        mathBoundSAngle(&ang.vx);
        mathBoundSAngle(&ang.vz);
        func_8015A05C(&ang, &m);
        func_801254DC(&v, 0, 0x1F40, 0);
        func_8016F740(&m, &v, &p);
        func_80124FC8(&c, &p, &p);
        if (rand() & 1)
        {
            func_8013CAE0(D_801C34F4, 0xF, 0);
            func_80124CF4(&v, &p, 0x3FF, 0x3FF, 0x3FF);
            func_8011BC6C(&v, 0, (rand() & 0x7F) + 0x96, 4, 0, 0);
        }
        if (b->timer == 90)
        {
            SetSound(0x11, 0x11);
            func_8013BDCC(D_801C34F4, 0, 0);
            func_8011BC6C(&c, 0, 300, 4, 0, 0);
            func_8011BC6C(&c, 0, 300, 7, 0, 0);
            func_8011BC6C(&c, 0, 300, 0xE, 0, 0);
            func_80125518(&r, 0, 0, 100);
            func_80164F34(b->obj, &c, &r, 200, 100);
            func_80125518(&r, -100, 0, 0);
            func_80164F34(b->obj, &c, &r, 200, 100);
            func_80125518(&r, 100, 0, 0);
            func_80164F34(b->obj, &c, &r, 200, 100);
            func_80125518(&r, 0, 0, -100);
            func_80164F34(b->obj, &c, &r, 200, 100);
        }
        if (b->timer == 99)
        {
            func_8016D6BC(b->model, 2);
            for (i = 0; i < nc; i++)
            {
                Game *game = D_801C34EC;
                Player *p = &game->players[i];

                if (p->unk1E4.vz < 8000)
                {
                    func_80124CBC(game)->pos = &p->unk1E4;
                    func_8012A154(D_801C34F0, 0, 1000, 1, p->unk7C4, 0);
                    p->unk1E4.vx = 0;
                    p->unk1E4.vy = -4000;
                    p->unk1E4.vz = 0x3E80;
                    p->unk1F8 = 0;
                }
            }
        }
    }
    else if (b->timer < 300)
    {
        for (i = 0; i < nc; i++)
        {
            Player *p = &D_801C34EC->players[i];

            p->unk208.vy = 0;
        }
        if (!(rand() & 1))
        {
            for (i = 0; i < nc; i++)
            {
                Car *car = D_801C34EC->unk1240C[i];

                if (car->pos.vz > 8000)
                {
                    func_80125050(&p, &D_801C34EC->unk1240C[i]->pos, &d);
                }
            }
            func_80125130(&d, &n);
            func_801253F4(&ang, &n);
            mathBoundSAngle(&ang.vx);
            mathBoundSAngle(&ang.vz);
            if (rand() & 1)
            {
                ang.vx += ((rand() & 7) << 12) / 360;
            }
            else
            {
                ang.vx -= ((rand() & 7) << 12) / 360;
            }
            if (rand() & 1)
            {
                ang.vz += ((rand() & 7) << 12) / 360;
            }
            else
            {
                ang.vz -= ((rand() & 7) << 12) / 360;
            }
            func_8014A344(D_801C34EC->unk496C, 4, &p, &ang, 0, 0, 0, rand() & 1);
        }
        if (b->timer == 0x118)
        {
            for (i = 0; i < nc; i++)
            {
                Game *game = D_801C34EC;

                pl = &game->players[i];
                func_80148A00(pl, 4);
                func_801254DC(&pl->unk214, -pl->unkE0, 0, pl->unkE0);
                func_8011BC6C(&pl->unk738->pos, 0, 0x32, 5, 0, 0);
                func_8011BC6C(&pl->unk738->pos, 0, 0x14, 7, 0, 0);
                func_8011BC6C(&pl->unk738->pos, 0, 0x14, 0xE, 0, 0);
            }
        }
    }
    else if (b->timer == 300)
    {
        for (i = 0; i < nc; i++)
        {
            Vec3 *pos = &D_801C34EC->unk1240C[i]->pos;

            func_8013CAE0(D_801C34F4, 0xE, pos);
            func_8011BC6C(&D_801C34EC->unk1240C[i]->pos, 0, 0x1E, 5, 0, 0);
        }
        func_8016D6BC(b->unk10, 1);
        func_8016D6BC(b->unkC, 1);
        D_801C34EC->unk11D24->unkC = 0;
        for (i = 0; i < np; i++)
        {
            Player *p = func_801244FC(D_801C34EC, i);

            if (p->unk8C == 0)
            {
                bool back;

                p->unkF4 = 0;
                func_80144150(p);
                func_801254DC(&p->unk214, 0, 0, p->unkE0);
                func_801254DC(&p->unk208, 0, 0, 0);
                back = p->unk7B8 == 2 || p->unk1E4.vz < 8000;
                if (back)
                {
                    func_80124CBC(D_801C34EC);
                    func_8012A154(D_801C34F0, 0, 1000, 1, p->unk7C4, 0);
                }
            }
        }
        func_8010B62C(D_801C34EC->unk6220.vals, 0x5C, 0);
    }
    else
    {
        b->timer = 301;
        for (i = 0; i < nc; i++)
        {
            Game *game = D_801C34EC;

            pl = &game->players[i];
            if (pl->unk1E4.vx > 4000)
            {
                pl->unk738->pos.vx = pl->unk1E4.vx = 4000;
            }
            if (pl->unk1E4.vx < -4000)
            {
                pl->unk738->pos.vx = pl->unk1E4.vx = -4000;
            }
            if (pl->unk1E4.vy > 4000)
            {
                pl->unk738->pos.vy = pl->unk1E4.vy = 4000;
            }
            if (pl->unk1E4.vy < -4000)
            {
                pl->unk738->pos.vy = pl->unk1E4.vy = -4000;
            }
            if (pl->unk1E4.vz > 0x3E80)
            {
                pl->unk738->pos.vz = pl->unk1E4.vz = 0x3E80;
            }
            if (pl->unk1E4.vz < 0x2EE0)
            {
                pl->unk738->pos.vz = pl->unk1E4.vz = 0x2EE0;
            }
            func_801253C8(&b->lift->pos, &pl->unk1E4);
        }
        b->lift->pos.vz -= 8000;
        func_8010B62C(D_801C34EC->unk6220.vals, 0x5D, 10);
    }
}

/* the guards */

void func_801F8258(void)
{
    s32 i;

    for (i = 0; i < 2; i++)
    {
        func_801F83F4(&D_801F9448[i], i);
    }
}

void func_801F82A4(Obj *obj)
{
    s32 idx = obj->hdr.f.unk2 - 1;

    func_801F8428(&D_801F9448[idx], obj);
}

/* Same behaviour; the original loads D_801C34F4 for the final call before it copies the
 * guard's position, and adds the array base after scaling the index. */
/* plays the current sound at the guard's car */
static inline void PlayAt(Guard *gd)
{
    SetSoundPos(&gd->car->pos);
    D_801C31CC.unk18 = 0x3C;
    func_8013BDCC(D_801C34F4, 0, 0);
}

void func_801F82E4(void)
{
    s32 best = -1;
    s32 near = 0;
    s32 i = 0;
    Guard *gd = D_801F9448;
    s32 d;

next:
    if (i < 2)
    {
        func_801F8558(gd);
        d = func_8013C568(D_801C34F4, &gd->car->pos);
        if (d < best || best == -1)
        {
            best = d;
            near = i;
        }
        gd++;
        i++;
        goto next;
    }
    SetSound(0x28, 0x2A);
    PlayAt(&D_801F9448[near]);
}

void func_801F83F4(Guard *gd, s32 idx)
{
    gd->idx = idx;
    gd->car = 0;
    gd->path = 0;
    gd->unk90 = 0;
    gd->unkAC = 0;
    gd->unkA8 = 0x3C;
    gd->unkB4 = 0;
    gd->pl = 0;
    gd->hp = 0x28;
}

void func_801F8428(Guard *gd, Obj *obj)
{
    gd->car = dbInitCsForAModel(obj);
    gd->car->unk48 = 1;
    gd->car->unkC = 0;
    func_80125518(&gd->car->unk4C, 0, 0, -0x50);
    D_801F95E0[gd->idx] = func_8012A0B8(D_801C34F0, 3, &D_801F9448[gd->idx], &gd->car->pos);
    gd->car->obj->hdr.f.unk2 = D_801F95E0[gd->idx];
    gd->car->unkC = 0;
    if (gd->idx == 0)
    {
        gd->pl = &D_801C34EC->players[0];
    }
    else if (D_801C34EC->unk12728 >= 2)
    {
        gd->pl = &D_801C34EC->players[1];
    }
    else
    {
        gd->pl = &D_801C34EC->players[0];
    }
}

void func_801F8558(Guard *gd)
{
    MATRIX m;
    Vec3 d;
    Vec3 p;
    Vec3 dir;
    Vec3 off;
    SVECTOR rot;
    Contact c;
    s32 n;
    Vec3 *pt;
    s32 dt = func_80178A1C();

    if (gd->unk90 != 0)
    {
        gd->unk90 -= dt;
        if (gd->unk90 <= 0)
        {
            gd->unk90 = 0;
            gd->unkB4 = 1;
            gd->car->unkC = 1;
            func_8012376C(D_801C34EC, gd->car, 0);
            gd->unk9C = 0x88;
            gd->unkA0 = 0;
            D_801F95E8[gd->idx] = 1;
            if (gd->path == 0)
            {
                gd->active = 1;
                func_800FF890(gd, gd->car, D_801C34EC->unk3C44);
            }
            func_801F8C98(gd);
            gd->unk4 = 3;
            gd->unk54 = 0xF;
            gd->unk94 = 0;
            gd->unk98 = rand() & 0xFF;
        }
    }
    else if (gd->car != 0)
    {
        if (gd->car->unkC != 0)
        {
            s32 dz = gd->car->pos.vz - gd->pl->unk1E4.vz;

            if ((dz < 0 ? -dz : dz) > 8000)
            {
                func_801F8C98(gd);
            }
            gd->unk9C = ((0x32 - gd->hp) << 12) / 360;
            if (gd->unk9C >= 399)
            {
                gd->car->pos.vz -= 0x20;
                gd->car->pos.vx += 0x10 - (rand() & 0x1F);
                gd->car->pos.vy += 0x10 - (rand() & 0x1F);
                func_801683EC(gd->car, &c, 1, &gd->car->mat, &gd->car->pos);
                if (c.hit)
                {
                    func_801F8F04(gd);
                }
                gd->unkA0 = 0;
            }
            func_800FECB4(gd->path, &gd->car->pos, gd->unk58, gd->unk8);
            if (gd->unk14 > 40)
            {
                pt = &gd->path->pts[gd->unk58].pos;
                if (gd->unk9C > 0x88)
                {
                    gd->unkA0 = func_80176CBC(gd->unkA0, 1, 1);
                }
                else
                {
                    gd->unkA0 = func_80176CBC(gd->unkA0, 5, 5);
                }
                gd->car->pos.vx = func_80176CBC(gd->car->pos.vx, pt->vx, gd->unkA0);
                gd->car->pos.vy = func_80176CBC(gd->car->pos.vy, pt->vy, gd->unkA0);
                gd->car->pos.vz = func_80176CBC(gd->car->pos.vz, pt->vz + gd->unk10, gd->unkA0);
            }
            else
            {
                gd->unk94 += dt;
                if (gd->unkA0 != 0)
                {
                    if (rand() & 1)
                    {
                        gd->unkA0--;
                    }
                }
                if (gd->unk94 > gd->unk98)
                {
                    s32 other;

                    func_800FFB58(gd, -1);
                    func_800FF9C8(gd);
                    pt = &gd->path->pts[gd->unk58].pos;
                    func_801253C8(&D_801F95C8[gd->idx], pt);
                    other = gd->idx ^ 1;
                    if (func_801250C8(pt, &D_801F95C8[other]) < 0x960)
                    {
                        gd->unkBC = D_801F95E8[other] == 0;
                    }
                    else
                    {
                        gd->unkBC = rand() & 1;
                    }
                    D_801F95E8[gd->idx] = gd->unkBC;
                    gd->unk94 = 0;
                    n = gd->unk20 - gd->unk1C;
                    mathBoundAngle(&n);
                    if (gd->unkBC != 0)
                    {
                        gd->unk10 = (rand() & 0x7F) - 0xA0;
                    }
                    else
                    {
                        gd->unk10 = (rand() & 0xFF) + 0xA0;
                    }
                    gd->unk98 = rand() & 0xFF;
                }
            }
            if (gd->unkAC != 0)
            {
                if (gd->unkA8 != 0)
                {
                    gd->unkA8 -= dt;
                    if (gd->unkA8 < 0)
                    {
                        gd->unkA8 = 0;
                    }
                }
                else
                {
                    func_80125050(&gd->car->pos, &gd->hit->unk1E4, &d);
                    if (func_801250C8(&d, 0) < 4000)
                    {
                        func_80125130(&d, &dir);
                        rot.vy = 0;
                        rot.vx = dir.vx;
                        rot.vz = dir.vz;
                        func_8015A05C(&rot, &m);
                        off.vx = 0;
                        off.vy = 0xA0;
                        off.vz = 0;
                        func_8016F740(&m, &off, &p);
                        func_80124FC8(&p, &gd->car->pos, &p);
                        s32 id = D_801F95E0[gd->idx];

                        func_8014A344(D_801C34EC->unk496C, 0x18, &p, &rot, 0, 0x155, id, 0);
                        gd->unkA8 = 0x3C;
                    }
                }
                gd->unkAC -= dt;
                if (gd->unkAC <= 0)
                {
                    gd->unkAC = 0;
                    gd->unkA8 = 0x3C;
                    gd->hit = 0;
                }
            }
            else if (gd->hp < 40)
            {
                if ((func_80178A70() & 3) == 1)
                {
                    gd->hp++;
                }
            }
            gd->car->rot.vz += 0x16;
            if (gd->unkB8 != 0)
            {
                gd->car->rot.vx += 0xB;
                if (gd->car->rot.vx > gd->unk9C)
                {
                    gd->unkB8 = 0;
                }
            }
            else
            {
                gd->car->rot.vx -= 0xB;
                if (gd->car->rot.vx < -gd->unk9C)
                {
                    gd->unkB8 = 1;
                }
            }
            func_8015A05C(&gd->car->rot, &gd->car->mat);
            return;
        }
        gd->unk90 = 300;
    }
}

void func_801F8C98(Guard *gd)
{
    if (gd->pl->unk1E4.vz > 8000)
    {
        if (gd->idx == 0)
        {
            gd->anim = 0x4A;
        }
        else
        {
            gd->anim = 0x4B;
        }
    }
    else
    {
        if (gd->idx == 0)
        {
            gd->anim = 0x1C;
        }
        else
        {
            gd->anim = 0x36;
        }
    }
    func_800FF8B8(gd, gd->anim);
    func_801253C8(&D_801F95C8[gd->idx], &gd->car->pos);
}

void func_801F8D40(Guard *gd, s32 arg1, s32 dmg, s32 kind)
{
    Focus *focus;
    Player *pl;
    s32 id;
    s32 dead = 0;
    bool off = gd->car == 0 || gd->car->unkC == 0;

    if (!off)
    {
        focus = &D_801C34EC->focus;
        if (func_80124A94(D_801C34EC, focus->unk18, &id))
        {
            pl = func_801244FC(D_801C34EC, id);
            gd->hit = pl;
            gd->unkAC = 600;
            if (pl->unk7B8 != 1)
            {
                dmg = 0;
            }
        }
        else
        {
            pl = 0;
        }
        if (kind == 1)
        {
            if (focus->unk14 == kind)
            {
                focus->unk22 = kind;
                func_80125050(&pl->unk220, &gd->car->pos, focus);
            }
        }
        else if (kind == 0x1D && pl != 0)
        {
            gd->hp -= dmg;
            if (gd->hp <= 0)
            {
                dead = 1;
            }
        }
        if (dead && gd->car->unkC)
        {
            if (pl != 0)
            {
                if (pl->unk82A)
                {
                    pl->score += 800;
                }
                else
                {
                    pl->score += 400;
                }
                func_801544FC(D_801C34EC->unk496C, &gd->car->pos, &pl->unk1E4);
            }
            func_801F8F04(gd);
        }
    }
}

void func_801F8F04(Guard *gd)
{
    Vec3 v;
    SVECTOR rot;

    rot.vx = 0;
    rot.vy = 0;
    rot.vz = 0x1000;
    func_80164F34(gd->car->obj, &gd->car->pos, &rot, 3, 200);
    func_8013CAE0(D_801C34F4, 0xF, &gd->car->pos);
    func_8011BC6C(&gd->car->pos, 0, 0x20, 0x48, 0, 0);
    v.vx = (rand() & 0xFF) - 0x80;
    v.vy = 0;
    v.vz = 0;
    func_8011BC6C(&gd->car->pos, &v, 0x20, 0x48, 0, 0);
    v.vy = (rand() & 0xFF) - 0x80;
    func_8011BC6C(&gd->car->pos, &v, 0x18, 0x48, 0, 0);
    v.vy = (rand() & 0xFF) - 0x80;
    func_8011BC6C(&gd->car->pos, &v, 0x14, 0x48, 0, 0);
    v.vz = rand() & 0x7F;
    func_8011BC6C(&gd->car->pos, &v, 0x10, 0x48, 0, 0);
    v.vx = (rand() & 0xFF) - 0x80;
    func_8011BC6C(&gd->car->pos, &v, 0xC, 0x48, 0, 0);
    gd->car->unkC = 0;
}
}
