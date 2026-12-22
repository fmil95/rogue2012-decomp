#include "link_events.h"
#include "engine_anim.h"
#include "game_b.h"
#include "game_main.h"
#include "hud.h"
#include "link_packet.h"
#include "particles.h"
#include "path.h"
#include "player.h"
#include "timer.h"
#include "trails.h"
#include "world.h"

extern "C"
{

s32 D_801C3348 = 500;
s32 D_801C334C = 2000;
s32 D_801C3350 = 1;

ObjRec18 D_8018462C[78];

static s32 D_801C37DC;
static s32 D_801C37E0;
static s32 D_801C37E4;
static s8 D_801C37E8;
static s8 D_801C37E9;
static Rec4C D_801CB990[20];
static s8 D_801CB9E0[80];
static s8 D_801CBA30[80];

void func_8012E3AC(void)
{
    s32 i;

    D_801C37DC = 0;
    D_801C37E8 = 0;
    D_801C37E9 = 0;
    D_801C37E0 = 0;
    D_801C37E4 = 0;
    for (i = 0; i < 19; i++)
    {
        D_801CB990[i].word = 2;
    }
    switch (D_801C34EC->unk7D4)
    {
    case 0:
        D_801C3348 = 250;
        D_801C334C = 1000;
        break;
    case 2:
        D_801C3348 = 750;
        D_801C334C = 3000;
        break;
    default:
        D_801C3348 = 500;
        D_801C334C = 2000;
        break;
    }
    if (func_8013B69C() >= 2)
    {
        D_801C3348 >>= 1;
        D_801C334C >>= 1;
    }
    D_801C3350 = 1;
}

void func_8012E484(Obj *o, Vec3 *pos)
{
    func_8012E9C0(&D_8018462C[D_801C37DC], o, pos);
    if (*(u16 *)o >> 4 < 404)
    {
        D_801CBA30[D_801C37E9] = D_801C37DC;
        D_801C37E9++;
    }
    else
    {
        D_801CB9E0[D_801C37E8] = D_801C37DC;
        D_801C37E8++;
    }
    D_801C37DC++;
}

static inline Obj *spawnEnt(ObjRec18 *s)
{
    return s->obj;
}

static inline u8 isSmall(ObjRec18 *s)
{
    return *(u16 *)spawnEnt(s) >> 4 >= 400 && *(u16 *)spawnEnt(s) >> 4 < 404;
}

s32 func_8012E544(Vec3 *pos, Vec3 *out, s32 far, s32 small)
{
    s32 found;
    u8 same;
    GamePath *path;
    s32 sect;
    s32 best_same;
    s32 best_other;
    s32 i;
    u8 k;

    found = 0;
    same = 0;
    path = &D_801C34EC->path;
    sect = func_800FF594(path, pos);
    if (far)
    {
        best_same = 0x7FFFFFFF;
        best_other = 0x7FFFFFFF;
    }
    else
    {
        best_same = 4000;
        best_other = 4000;
    }
    for (i = 0; i < D_801C37DC; i++)
    {
        ObjRec18 *s = (ObjRec18 *)&D_8018462C[i];
        if (func_8012EAEC((UCar8 *)s))
        {
            k = isSmall(s);
            if (small)
            {
                if (!k)
                {
                    continue;
                }
            }
            else
            {
                if (k)
                {
                    continue;
                }
            }
            Vec3 *p;
            s32 d = func_80125094(pos, (p = &s->pos));
            p = &s->pos;
            if (func_800FF594(path, pos) == sect)
            {
                if (d < best_same)
                {
                    best_same = d;
                    same = 1;
                    found = 1;
                    func_801253C8(out, p);
                }
            }
            else if (!same && d < best_other)
            {
                best_other = d;
                found = 1;
                func_801253C8(out, p);
            }
        }
    }
    if (!found)
    {
        func_80124C4C(D_801C34EC, pos, out);
    }
    return found;
}

s32 func_8012E738(Vec3 *pos)
{
    s32 r = 0;
    s32 i;

    for (i = 0; i < D_801C37DC; i++)
    {
        ObjRec18 *o = &D_8018462C[i];

        if (func_8012EAEC((UCar8 *)o))
        {
            if (func_80125094(pos, &o->pos) < 80)
            {
                r = 1;
                break;
            }
        }
    }
    return r;
}

void func_8012E7D4(void)
{
    s32 r;
    ObjRec18 *s;

    if (D_801C3350 == 0 || func_8013A06C() == 2)
    {
        return;
    }
    if (D_801C37E0 < D_801C3348)
    {
        D_801C37E0 += timerGetFrameTicks();
    }
    else
    {
        D_801C37E0 = 0;
        if (D_801C37E8 <= 0)
        {
            return;
        }
        r = rand() % D_801C37E8;
        s = (ObjRec18 *)(void *)(D_801CB9E0[r] * 24 + (s32)D_8018462C);
        s->obj->hdr.f.level = 1;
        func_8012DBF8(D_801CB9E0[r]);
    }
    if (D_801C37E4 < D_801C334C)
    {
        D_801C37E4 += timerGetFrameTicks();
    }
    else
    {
        D_801C37E4 = 0;
        if (D_801C37E9 <= 0)
        {
            return;
        }
        r = rand() % D_801C37E9;
        s = (ObjRec18 *)(void *)(D_801CBA30[r] * 24 + (s32)D_8018462C);
        s->obj->hdr.f.level = 1;
        func_8012DBF8(D_801CBA30[r]);
    }
}

void func_8012E9C0(ObjRec18 *r, Obj *o, Vec3 *pos)
{
    r->obj = o;
    r->pos.vx = pos->vx;
    r->pos.vy = pos->vy;
    r->pos.vz = pos->vz;
    r->unk4 = D_801CB990[OBJ_TYPE(r->obj) - 400].unk0;
    r->obj->hdr.f.unk2 = func_8012A0B8((U7D0 *)D_801C34F0, 28, (s32 *)r, (s32)&r->pos);
}

static inline Focus *GameFocus(Game *g)
{
    return &g->focus;
}

void func_8012EA50(ObjRec18 *r, void *b, void *c, s32 kind)
{
    if (kind == 1)
    {
        s32 i;

        if (func_80124A94(D_801C34EC, GameFocus(D_801C34EC)->unk18, &i))
        {
            func_801244FC(D_801C34EC, i);
            r->obj->hdr.f.level = 0;
        }
    }
    else
    {
        func_8011BC6C(&r->pos, 0, 4, 5, 0, 0);
    }
}

u8 func_8012EAEC(UCar8 *p)
{
    return OBJ_LEVEL(p->unk8) != 0;
}

void func_8012EB08(s32 i)
{
    if (func_8013A06C() == 2)
    {
        ObjRec18 *r = &D_8018462C[i];

        r->obj->hdr.f.level = 1;
    }
}

static inline s32 flagB6(Game *g, s32 i) { return g->unk127B6[i] == 0; }
static inline s32 flagC6(Game *g, s32 i) { return g->unk127C6[i]; }
static inline u8 flagBA(Game *g, s32 i) { return g->unk127BA[i]; }
static inline u8 flagBE(Game *g, s32 i) { return g->unk127BE[i]; }
static inline u8 flagC2(Game *g, s32 i) { return g->unk127C2[i]; }
static inline U6C *PlayerFollower(Player *p) { return p != 0 ? (U6C *)&p->unk4 : 0; }

void func_8012EB68(Player *p, Car *cs, s32 who, s32 kind, GamePath *path, s32 e)
{

    p->unk7B8 = 1;
    p->unk738 = cs;
    p->unk750 = who;
    p->unk7C0 = kind;
    p->unk7C4 = e;
    p->unk7C8 = func_801233B4(D_801C34EC, e);
    p->unk7D0 = (s16)who;
    p->unk82F = 0;
    p->unk890 = 0;
    if (p->unk7C0 != 0xF0)
    {
        func_8012A120((s32 **)D_801C34F0, e, (s32 *)p, (s32)&p->unk1E4);
    }
    func_800FF890(PlayerFollower(p), (s32)p->unk738, (s32)path);
    p->unk4 = 0;
    p->unk40 = cs;
    func_80111068((U1122D0 *)&p->unk830, p->unk7D0);
    func_80142918((UDEC *)p);
    if (func_8013A06C() == 0)
    {
        p->unk110 += p->unk110 >> 1;
        if (D_801C34EC->unk7D8 < 3)
        {
            switch (D_801C34EC->unk12688)
            {
            case 0:
                p->unk110 *= 2;
                break;
            case 1:
                p->unk110 += p->unk110 >> 1;
                break;
            case 2:
                p->unk110 += p->unk110 >> 2;
                break;
            }
        }
    }
    p->unk10C = p->unk110;
    func_8012F0EC((UDEC *)p, -1);
    func_8014645C(p);
    p->unk78C = 0;
    p->unk788 = 0;
    p->unk19E = flagB6(D_801C34EC, p->unk7D0);
    p->unk19F = flagBA(D_801C34EC, p->unk7D0);
    p->unk1A0 = flagBE(D_801C34EC, p->unk7D0);
    p->unk1A1 = flagC2(D_801C34EC, p->unk7D0);
    if (flagC6(D_801C34EC, p->unk7D0))
    {
        p->unk1A2 = 33;
        func_80147934(p);
    }
    p->unk7B4 = func_8016BDC0(func_8016BE60(p->unk750));
    if (func_8016BDA8(p->unk7D0) != 0)
    {
        func_80102E88((Hud *)&D_801C34EC->unk6220, func_8016BE60(p->unk750), &p->unk1E4, 0);
        func_801011E4((Hud *)&D_801C34EC->unk6220, func_8016BE60(p->unk750), 6, 0);
        ((Hud *)&D_801C34EC->unk6220)->unk3E8[func_8016BE60(p->unk750)] = 0;
    }
    func_8012EEA0(p);
}

} /* extern "C" */
