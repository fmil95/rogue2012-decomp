#include "camera.h"
#include "engine_b.h"
#include "engine_c.h"
#include "engine_draw.h"
#include "engine_interp.h"
#include "engine_math.h"
#include "engine_sfx.h"
#include "funcs_a.h"
#include "game_a.h"
#include "game_c.h"
#include "game_main.h"
#include "hud.h"
#include "main_b.h"
#include "objects.h"
#include "particles.h"
#include "path.h"
#include "player.h"
#include "timer.h"
#include "world.h"

extern "C"
{

s32 D_801B447C[2][26] = {
    {1010843903, 1010323580, 1009803456, 1009283232, 1008763008, 1008242784, 1007982656, 1007720480,
        1007718418, 1007716372, 1007714326, 1007712280, 1007710234, 1007708188, 1007706142, 1007704096,
        1007702050, 1007700004, 1007173670, 1006647336, 1006645286, 1006643236, 1006641186, 1006639136,
        1006637086, 0x3C000000},
    {1023366272, 1021333112, 1020282992, 1019757160, 1019231328, 1018705496, 1018179664, 1017653832,
        1017128000, 1016602168, 1016076336, 1015550504, 1015024672, 1014498840, 1013973008, 1013448712,
        1012924422, 1012400132, 1011875842, 0x3C480000, 0x3C400000, 1010302980, 1009778696, 1009254412,
        1008730128, 0x3C000000}};

UnkB4 D_801B454C[5];
s32 D_801C35C0;
s32 D_801C35C4;
s32 D_801C35C8;
s32 D_801C35CC;
s32 D_801C35D0;
s32 D_801C35D4;

void func_8013FF74(void)
{
    s32 i;
    UnkB4 *p = D_801B454C;

    for (i = 0; i < 5; i++, p++)
    {
        p->unkAC = 0;
        p->unk0 = 0;
        p->unk8 = 0;
        p->unk4 = 0;
        p->unkC = 0;
        p->unk1C = p->unk1E = p->unk20 = 0;
        p->unkAE = 0;
        p->unkB3 = 8;
    }
}

UnkB4 *func_8013FFD0(void)
{
    s32 i;

    for (i = 0; i < 5; i++)
    {
        if (D_801B454C[i].unkAC <= 0)
        {
            return &D_801B454C[i];
        }
    }
    return 0;
}

UnkB4 *func_80140008(s32 i)
{
    return &D_801B454C[i];
}

void func_8014002C(UnkB4 *p)
{
    Vec3 *from = &p->unk10;
    Vec3 *to;
    SVECTOR *a, *b, *m;
    s32 n, d, sh, half, inc, i, r, x, y;
    Vec3 step;

    if (p->unkC == 0)
    {
        to = 0;
        d = 0x280;
    }
    else
    {
        to = &p->unkC->pos;
        d = func_8016FEA4(from, to);
    }
    n = d >> 7;
    if (n < 2)
    {
        n = 2;
    }
    else
    {
        n = 1 << (31 - Lzc(n));
        if (n > 16)
        {
            n = 16;
        }
    }
    b = &((SVECTOR *)&p->unk1C)[n];
    p->unkB0 = n;
    p->unkB1 = p->unkAF == 17 ? (rand() & 3) + 1 : 1;
    sh = 31 - Lzc(n);
    if (to)
    {
        step.vx = (to->vx - from->vx) >> 2;
        step.vy = (to->vy - from->vy) >> 2;
        step.vz = (to->vz - from->vz) >> 2;
        p->unkA4 = (to->vx - from->vx) >> sh;
        p->unkA6 = (to->vy - from->vy) >> sh;
        p->unkA8 = (to->vz - from->vz) >> sh;
    }
    else
    {
        step.vx = (rand() & 0xFF) - 127;
        step.vy = (rand() & 0xFF) - 127;
        step.vz = rand() & 0x7F;
        p->unkA4 = step.vx >> 1;
        p->unkA6 = step.vy >> 1;
        p->unkA8 = step.vz >> 1;
    }
    b->vx = b->vy = b->vz = 0;
    for (half = n >> 1; half != 0; half >>= 1)
    {
        a = (SVECTOR *)&p->unk1C;
        m = &((SVECTOR *)&p->unk1C)[half];
        b = &((SVECTOR *)&p->unk1C)[half << 1];
        for (i = half; i < n; i += (half << 1))
        {
            if (rand() & 7)
            {
                if (rand() & 1)
                {
                    m->vx = -step.vy;
                    m->vy = step.vx;
                }
                else
                {
                    m->vx = step.vy;
                    m->vy = -step.vx;
                }
                if (rand() & 1)
                {
                    m->vx >>= 1;
                    m->vy >>= 1;
                }
            }
            else
            {
                m->vx = m->vy = 0;
            }
            r = rand();
            x = ABS(step.vx);
            y = ABS(step.vy);
            m->vz = x < y ? r & y : r & x;
            m->vx += (a->vx + b->vx) >> 1;
            m->vy += (a->vy + b->vy) >> 1;
            m->vz += (a->vz + b->vz) >> 1;
            a = b;
            b += half << 1;
            m += half << 1;
        }
        step.vx >>= 1;
        step.vy >>= 1;
        step.vz >>= 1;
    }
}

void func_80140444(UnkB4 *p)
{
    Vec3 v;
    Vec3 *d = &v, *w;
    Player *q = p->unk0;

#ifdef PLATFORM_PC
    if (q == 0) /* not in use: nothing looks at the position */
    {
        return;
    }
#endif
    d->vx = (s8)q->unk744[0];
    d->vy = (s8)q->unk744[1];
    d->vz = (s8)q->unk744[2];
    mathMulTransVec(&p->unk0->unk738->mat, (VECTOR *)&v, (VECTOR *)&p->unk10);
    w = (Vec3 *)&p->unk0->unk1E4;
    p->unk10.vx += w->vx;
    p->unk10.vy += w->vy;
    p->unk10.vz += w->vz;
}

void func_80140500(UnkB4 *p)
{
    s32 n;

    p->unkB2 = 32 - Lzc(rand() & 0xFF);
    n = 8;
    if (p->unkAF == 0x11)
    {
        n = 24;
    }
    p->unkB3 = n;
    func_80140444(p);
    func_8014002C(p);
}

void func_80140564(void)
{
    UnkB4 *p = D_801B454C;
    s32 i, on, n;

    D_801C35C0 = 0;
    for (i = 5; i != 0; i--, p++)
    {
        func_80140444(p);
        on = p->unkAF != 0 && p->unkAC > 0;
        if (on)
        {
            D_801C35C0++;
            switch (p->unkAE)
            {
            case 1:
                p->unkB2 = 0;
                p->unkAE = 2;
                func_8014002C(p);
                p->unkB3 = 0x48;
                break;
            case 2:
                p->unkAE = 3;
                p->unkB3 = 0x30;
                break;
            case 3:
                p->unkAE = 0;
                p->unkB3 = 0x18;
                break;
            case 0:
                on = p->unkAF == 17 && (rand() & 15) == 0;
                if (on)
                {
                    p->unkAE = 4;
                }
                else
                {
                    p->unkB2 = rand() & 7;
                }
                p->unkB1--;
                if (p->unkB1 == 0)
                {
                    func_8014002C(p);
                }
                n = 8;
                if (p->unkAF == 17)
                {
                    n = 0x18;
                }
                p->unkB3 = n;
                break;
            case 4:
                p->unkAE = 5;
                break;
            case 5:
                p->unkAE = 0;
                break;
            }
        }
    }
}

void func_80140720(void *ot)
{
    s32 i, k, id;
    UnkB4 *t;
    SpriteRect *s;
    SVECTOR base, prev, cur;
    SVECTOR *pt;
    s32 *a, *b;
    Prim *spad = (Prim *)PSX_SPAD(0x1F800000);

    if (D_801C35C0 != 0)
    {
        func_800F0318(spad, 9);
        func_800F0220(spad, 1);
        ((u8 *)spad)[3] |= 0x80;
        t = D_801B454C;
        for (i = 5; i != 0; i--, t++)
        {
            if (t->unkAF != 0 && t->unkAC > 0 && t->unkAE < 4)
            {
                pt = (SVECTOR *)&t->unk1C;
                if (t->unkAF == 17)
                {
                    k = 1;
                    id = 42;
                }
                else
                {
                    k = 0;
                    id = 60;
                }
                s = func_8011BA28(id);
                func_800F01C0(spad, s->tpage, s->clut);
                func_800F023C(spad, s->u + s->w, s->v);
                func_800F0248(spad, s->u + s->w, s->v + s->h);
                func_800F0254(spad, s->u, s->v + s->h);
                func_800F0260(spad, s->u, s->v);
                func_800F01E8(spad, 0, 0);
                b = D_801B447C[k] + t->unkB2;
                base.vx = cur.vx = t->unk10.vx;
                base.vy = cur.vy = t->unk10.vy;
                base.vz = cur.vz = t->unk10.vz;
                a = b;
                for (k = 0; k < t->unkB0; k++)
                {
                    if (t->unkAE < 2)
                    {
                        a = b;
                        b++;
                    }
                    func_800F013C(spad, *a);
                    func_800F014C(spad, *a);
                    func_800F012C(spad, *b);
                    func_800F0144(spad, *b);
                    prev.vx = cur.vx;
                    prev.vy = cur.vy;
                    prev.vz = cur.vz;
                    pt++;
                    base.vx += t->unkA4;
                    cur.vx = base.vx + pt->vx;
                    base.vy += t->unkA6;
                    cur.vy = base.vy + pt->vy;
                    base.vz += t->unkA8;
                    cur.vz = base.vz + pt->vz;
                    func_800F0180(spad, cur.vx, cur.vy, cur.vz - t->unkB3);
                    func_800F0190(spad, prev.vx, prev.vy, prev.vz - t->unkB3);
                    func_800F01A0(spad, cur.vx, cur.vy, cur.vz + t->unkB3);
                    func_800F01B0(spad, prev.vx, prev.vy, prev.vz + t->unkB3);
                    func_8016679C(ot, spad);
                    func_800F01E8(spad, 0, -20);
                }
            }
        }
    }
}

void func_80140A84(Camera *p)
{
    p->unk320 = 0;
    p->unk324 = 0;
    p->unk330 = 0;
    p->unk350[0] = 40;
    p->unk350[1] = 40;
    p->unk350[2] = 40;
    p->unk350[3] = 60;
    p->unk370[0] = 20;
    p->unk370[1] = 20;
    p->unk370[2] = 20;
    p->unk370[3] = 8;
    p->unk360[0] = 32;
    p->unk360[1] = 32;
    p->unk360[2] = 32;
    p->unk360[3] = 24;
}

void func_80140AE0(U320 *p, Obj *o)
{
    p->unk320 = dbInitCsForAModel(o);
    p->unk320->light = func_8016F210(2);
    p->unk3C = D_801C34EC->unk1240C[rand() & D_801C34EC->unk12728];
    if (p->unk3C != 0)
    {
        p->unk30 = &p->unk3C->pos;
    }
    func_8012A0B8((U7D0 *)D_801C34F0, 25, p != 0 ? p->unk74 : 0, (s32)&p->unk320->pos);
}

void func_80140BA4(Player *p, Obj *o)
{
    p->unk328 = o;
    p->unk328->state = 0;
}

void func_80140BBC(Camera *cam, GamePath *path)
{
    s32 t, n;

    if (cam->unk320 != 0)
    {
        t = func_8012A0B8((U7D0 *)D_801C34F0, 25, cam != 0 ? &cam->unk74 : 0, (s32)&cam->unk320->pos);
        if (D_801C34EC->unk7D8 == 5)
        {
            n = rand() % path->count;
        }
        else
        {
            switch (D_801C34EC->unk12688)
            {
            case 0:
                n = 16;
                break;
            case 7:
                n = 97;
                break;
            case 2:
                n = 70;
                break;
            case 5:
                n = 37;
                break;
            case 3:
                n = 80;
                break;
            case 6:
                n = 42;
                break;
            case 10:
            default:
                n = 0;
                break;
            }
        }
        func_80116204(cam, cam->unk320, path, 0x17C, t, n);
    }
    cam->unk334 = 0;
    cam->unk303 = 0;
    cam->unk309 = 0;
    cam->unk308 = 0;
    cam->unk338 = 0;
    cam->unk340 = rand() % 600 + 300;
    cam->unk290 = 50;
    func_80118484(cam);
}

static inline s32 cheerQuiet(void)
{
    return func_8017D580(53) <= 0 && func_8017D580(50) <= 0 && func_8017D580(51) <= 0 && func_8017D580(52) <= 0;
}
static inline s32 nextVoice(void)
{
    return D_801C34EC->unk12794++;
}
static inline void soundSetNext(s32 id)
{
    D_801C31CC.id = id;
    D_801C31CC.idx = nextVoice();
}
static inline s32 cheerDue(Camera *cam)
{
    return cam->unk338 == 0 || cam->unk338 < cam->unk33C - 60;
}
static inline s32 isFlying(Camera *cam)
{
    return (u32)(cam->unk334 - 2) < 3 || cam->unk334 == 6;
}
static inline Player *focusPlayer(Focus *f)
{
    s32 i;

    if (func_80124A94(D_801C34EC, f->unk18, &i))
    {
        return func_801244FC(D_801C34EC, i);
    }
    return 0;
}
void func_80140D70(Camera *cam, Vec3 *v, s32 c, s32 d)
{
    s32 hit = 1;

    if (cam->unk334 == 1)
    {
        return;
    }
    if (d == 29)
    {
        cam->unk301 = 1;
        if (cheerDue(cam))
        {
            cam->unk338 = cam->unk33C = rand() % 1200 + 600;
            if (cheerQuiet())
            {
                soundSetNext(53);
                func_8013BDCC((s32 *)D_801C34F4, 0, 0);
            }
            if (cam->unk309 == 0)
            {
                cam->unk309 = 1;
                cam->unk2B8 = 5;
                cam->unk2AC = 0;
                cam->unk320->pos.vz += 8;
            }
        }
        if (v != 0)
        {
            func_801251C0(v, &cam->unk318);
        }
        else
        {
            func_801251C0(&cam->unk320->rot, &cam->unk318);
        }
        {
            s32 turn = (rand() & 0x3FF) + 255;

            if (rand() & 1)
            {
                cam->unk31C += turn;
            }
            else
            {
                cam->unk31C -= turn;
            }
        }
        mathBoundSAngle((s16 *)&cam->unk31C);
        cam->unk334 = 3;
        cam->unk27C = func_801426A0(cam);
        cam->unk284 = cam->unk27C;
        func_80118484(cam);
        cam->unk1C = cam->unk31C;
        cam->unk1E = cam->unk318;
        cam->unk14 = 800;
        cam->unk344 = 120;
        ((u8 *)cam->unk328)[4] = 0;
        if (cam->unk334 != 6)
        {
            if (cam->unk334 != 1)
            {
                cam->unk334 = 3;
            }
        }
    }
    else if (isFlying(cam) && d == 1)
    {
        Focus *f = &D_801C34EC->focus;

        if (f->unk14 == d)
        {
            Player *p = focusPlayer(f);

            if (p != 0 && func_800FE76C((UDEC *)p))
            {
                cam->unk334 = 1;
                cam->unk320->unkC = 0;
                cam->unk330 = p;
                p->unk82A = 1;
                p->unk81E = 0;
                D_801C34EC->unk127DE = 0;
                hit = 0;
                D_801C34EC->unk12790 = 0;
                if ((s8)D_801C34EC->unk12355 == -1)
                {
                    func_80125DA4(D_801C34EC);
                }
                if (cam->unk330->unk820 != 0)
                {
                    soundSetNext(50);
                    func_8013BDCC((s32 *)D_801C34F4, 0, 0);
                }
                else
                {
                    func_8010B62C(&D_801C34EC->unk6220, (cam->unk330->unk7C0 >> 4) + 38, 5);
                }
            }
            else if (cam->unk334 != 4)
            {
                if (cheerQuiet())
                {
                    soundSetNext(53);
                    soundSetPos(&cam->unk320->pos);
                    func_8013BDCC((s32 *)D_801C34F4, 0, 0);
                }
            }
        }
    }
    if (hit)
    {
        func_801168B4(cam, v, 0, d);
    }
}

static inline void hudMark(Hud *h, s32 dist, Vec3 *pos, s32 i, s32 on) { func_80108D60(h, dist, pos, i, on); }
static inline Hud *gameHud(Game *g) { return (Hud *)&g->unk6220; }
static inline void gameShow(s32 on) { D_801C34EC->unk127DE = on; }
void func_80141270(Camera *c)
{
    Vec3 at;
    struct
    {
        s32 count;
        struct
        {
            s16 type;
            s16 unk2;
            s32 unk4;
        } hits[10];
    } list;
    s32 dist;
    s32 run = 1;
    s32 i, out;
    GamePathPt *pt;
    s32 on = c->unk320 != 0 && D_801C34EC->unk127E5 != 0;

    if (!on)
    {
        return;
    }
    if (c->unk334 != 3)
    {
        c->unk344 = -1;
    }
    c->unk306 = 0;
    switch (c->unk334)
    {
    case 0:
        func_80142730((Player *)c, 0);
        gameShow(1);
        D_801C34EC->unk12790 = 0;
        c->unk334 = 2;
        c->unk348++;
        c->unk340 = rand() % 600 + 300;
        func_80179BC0(CAMERA_ANIM(c), 255);
        break;
    case 1:
    {
        Player *p;
        s32 on;

        func_80142730((Player *)c, 0);
        func_801253C8(&c->unk320->pos, &c->unk330->unk1E4);
        p = c->unk330;
        on = p->unk10C <= 0 || p->unkA0 != 0;
        if (on)
        {
            Car *cs = c->unk320;
            s32 z = cs->pos.vz + 80;

            cs->pos.vz = z - c->unk330->unk244.vz;
            func_8014245C(c);
        }
        run = 0;
        c->unk301 = 0;
        c->unk303 = 0;
        c->unk309 = 0;
        c->unk308 = 0;
        if ((func_80178A70() & 255) == 0)
        {
            Player *p = c->unk330;
            s32 on = p->unk820 != 0 && D_801C34EC->unk12355 != -1;

            if (on)
            {
                func_8010B62C(&D_801C34EC->unk6220, 38, 5);
            }
            else
            {
                func_8010B62C(&D_801C34EC->unk6220, (p->unk7C0 >> 4) + 38, 5);
            }
        }
        break;
    }
    case 7:
    {
        Car *cs;
        s32 on;

        c->unk320->rot.vz = func_80176CBC(c->unk320->rot.vz, (s16)c->unk31C, 11);
        on = ((s16)c->unk31C - (cs = c->unk320)->rot.vz >= 0 ? (s16)c->unk31C - cs->rot.vz : cs->rot.vz - (s16)c->unk31C) < 200 || D_801C35D4 == c->unk320->rot.vz;
        if (on)
        {
            func_801425C8(c);
        }
        else
        {
            func_80179F30(CAMERA_ANIM(c), func_801426D0(c));
            func_801799C0(CAMERA_ANIM(c), 0);
        }
        D_801C35D4 = c->unk320->rot.vz;
        break;
    }
    case 2:
        func_80142730((Player *)c, 1);
        if (c->unk303 != 0)
        {
            c->unk334 = 4;
            break;
        }
        if (c->unk27C != 0)
        {
            c->unk27C = 0;
            c->unk284 = 0;
            func_80118484(c);
        }
        c->unk340 -= (s16)timerGetFrameTicks();
        if (c->unk340 < 0)
        {
            c->unk340 = 0;
            c->unk2D8 = 0;
            func_801425C8(c);
        }
        else
        {
            c->unk31C = func_80176C1C((s16)c->unk31C, func_80142754(c), 5);
            c->unk320->rot.vz = c->unk31C;
            func_80179F30(CAMERA_ANIM(c), func_80142700(c));
            func_801799C0(CAMERA_ANIM(c), 1);
        }
        break;
    case 3:
    {
        s32 moved, on;

        if (c->unk303 != 0)
        {
            c->unk334 = 4;
        }
        c->unk338 -= (s16)timerGetFrameTicks();
        c->unk344 -= (s16)timerGetFrameTicks();
        moved = c->unk248 * c->unk248 + c->unk24C * c->unk24C;
        if (c->unk33C - c->unk338 > 60 && moved == 0)
        {
            D_801C35C8++;
            c->unk14 = c->unk2BC * 2;
            if (D_801C35C8 == 5)
            {
                c->unk338 = -1;
            }
        }
        else
        {
            D_801C35C8 = 0;
        }
        D_801C35CC = c->unk320->pos.vy;
        on = c->unk303 == 0 && c->unk309 == 0;
        if (on)
        {
            func_80142730((Player *)c, 1);
        }
        else
        {
            func_80142730((Player *)c, 0);
        }
        on = c->unk338 < 0 && c->unk278 < 750;
        if (on)
        {
            c->unk338 = 0;
            c->unk334 = 2;
            c->unk348++;
            D_801C35C4 = 0;
            c->unk340 = rand() % 600 + 300;
            c->unk301 = 0;
            break;
        }
        if (c->unk338 < 0)
        {
            if (c->unk27C != 0)
            {
                c->unk27C = 0;
                c->unk284 = 0;
                func_80118484(c);
            }
            else
            {
                if (D_801C35C4 == 0)
                {
                    D_801C35C4 = c->unk278;
                }
                func_80179F30(CAMERA_ANIM(c), func_801426D0(c) * c->unk278 / D_801C35C4);
            }
            break;
        }
        if (c->unk308 != 0)
        {
            c->unk300 = 0;
            c->unk320->rot.vz = c->unk264;
            c->unk31C = c->unk320->rot.vz;
            c->unk1C = c->unk31C;
            c->unk27C = func_801426A0(c);
            c->unk284 = c->unk27C;
            func_80118484(c);
        }
        if (c->unk27C != func_801426A0(c))
        {
            c->unk27C = func_801426A0(c);
            c->unk284 = c->unk27C;
            func_80118484(c);
        }
        func_80179B68(CAMERA_ANIM(c), 0, func_801426D0(c), 0);
        break;
    }
    case 4:
    {
        s32 on;

        func_80142730((Player *)c, 0);
        on = (c->unk303 == 0 && c->unk309 == 0) || c->unk308 != 0;
        if (on)
        {
            c->unk300 = 0;
            func_801425C8(c);
            c->unk320->rot.vz = c->unk264;
            c->unk31C = c->unk320->rot.vz;
            c->unk1C = c->unk31C;
            c->unk288 = 0;
            c->unk303 = 0;
            c->unk334 = 3;
        }
        func_80179F30(CAMERA_ANIM(c), func_801426D0(c));
        if (func_8013B690() == 3)
        {
            func_801799C0(CAMERA_ANIM(c), 3);
        }
        else
        {
            func_801799C0(CAMERA_ANIM(c), 0);
        }
        break;
    }
    case 5:
        func_80142730((Player *)c, 0);
        if (c->unk330 != 0)
        {
            Player *p;
            Car *cs;
            s32 n, high;

            func_8014936C(c->unk330);
            func_80119BBC((U309 *)c);
            c->unk320->unkC = 1;
            if (c->unk330->unk7B8 == 1)
            {
                D_801C34EC->unk12790 = 0;
            }
            else
            {
                s32 wait = 420;

                switch (D_801C34EC->unk7D4)
                {
                case 0:
                    wait = 1680;
                    break;
                case 1:
                    wait = 840;
                    break;
                }
                D_801C34EC->unk12790 = wait;
            }
            soundSetId(52);
            n = D_801C34EC->unk12794++;
            D_801C31CC.idx = n;
            soundSetPos(&c->unk320->pos);
            func_8013BDCC((s32 *)D_801C34F4, 0, 0);
            D_801C34EC->unk127DE = 1;
            p = c->unk330;
            cs = c->unk320;
            high = p->unk16A + 120;
            cs->pos.vz = p->unk1E4.vz + high;
            c->unk2F0 = 0;
            c->unk2F4 = 341;
            c->unk303 = 0;
            c->unk300 = 0;
            c->unk320->rot.vz = rand() & 1023;
            c->unk31C = c->unk320->rot.vz;
            c->unk1C = c->unk31C;
            D_801C35D0 = 0;
            c->unk14 = 800;
            c->unk2B8 = 50;
            c->unk2B0 = c->unk320->pos.vz + c->unk2E6;
            c->unk288 = 0;
            c->unk330 = 0;
            c->unk58 = func_800FF20C(c->unk40, &c->unk320->pos);
            pt = &c->unk40->pts[c->unk58];
            c->unk5C = pt->link[0];
            c->unk5A = c->unk5C;
            c->unk30F = 0;
            c->unk301 = 0;
            c->unk334 = 6;
        }
        break;
    case 6:
    {
        s32 on;

        func_80142730((Player *)c, 0);
        on = c->unk309 != 0 && c->unk320->pos.vz <= c->unk2B0 + c->unk2B8 * 16;
        if (on)
        {
            c->unk320->rot.vx = 0;
            c->unk320->rot.vy = 0;
            c->unk301 = 1;
            if (c->unk2B4 > 0)
            {
                func_8013CAE0((SoundBank *)D_801C34F4, 14, &c->unk320->pos);
                CAMERA_SMOKE(20);
                CAMERA_SMOKE(21);
                CAMERA_SMOKE(22);
                CAMERA_SMOKE(23);
            }
            else if (c->unk2B4 < -4)
            {
                if (D_801C35D0 == 0)
                {
                    ((Obj *)c->unk328)->state = 1;
                    c->unk2AC -= (s16)timerGetFrameTicks();
                    if (c->unk27C != 30)
                    {
                        c->unk27C = func_80176CBC(c->unk27C, 30, 1);
                        c->unk284 = 60;
                        func_80118484(c);
                    }
                }
            }
            if (func_8013B690() == 1)
            {
                ((Obj *)c->unk328)->state = 0;
                func_80179B68(CAMERA_ANIM(c), 1, 60, 0);
            }
            else
            {
                func_80179B68(CAMERA_ANIM(c), 2, 1, 0);
            }
        }
        else
        {
            ((Obj *)c->unk328)->state = 0;
            c->unk300 = 0;
            func_801425C8(c);
        }
        break;
    }
    }
    if (run)
    {
        c->unk30F = 1;
        if (c->unk334 == 3)
        {
            func_80117AEC(c);
        }
        else
        {
            func_80100630((UDEC2 *)c);
        }
        func_80118F78(c);
        out = 0;
        func_801787D8((s32)&c->unk320->pos, (s32 *)&list);
        for (i = 0; i < list.count; i++)
        {
            if (list.hits[i].type == 2002)
            {
                out = 1;
            }
        }
        if (c->unk334 == 3)
        {
            if (!out)
            {
                if (c->unk344 < 0)
                {
                    func_800FECB4(c->unk40, &c->unk320->pos, c->unk58, (PathStep *)c->unk8);
                    if (c->unk14 < c->unk2BC)
                    {
                        GamePathPt *node;

                        c->unk34C++;
                        c->unk348 = 0;
                        node = &c->unk40->pts[c->unk5C];
                        for (i = 0; i < node->unk1E; i++)
                        {
                            s32 n = rand() % node->unk1E;
                            GamePathPt *q = &c->unk40->pts[node->link[n]];
                            s32 on = n != c->unk58 && n != c->unk5A && q->unk1F == 0;

                            if (on)
                            {
                                c->unk5A = c->unk58;
                                c->unk58 = c->unk5C;
                                c->unk5C = node->link[n];
                                break;
                            }
                        }
                        if (i == node->unk1E)
                        {
                            for (i = 0; i < node->unk1E; i++)
                            {
                                s32 link = node->link[i];
                                s32 on = link != c->unk5A && link != c->unk58;

                                if (on)
                                {
                                    c->unk5A = c->unk58;
                                    c->unk58 = c->unk5C;
                                    c->unk5C = link;
                                }
                            }
                            if (i == node->unk1E)
                            {
                                c->unk5A = c->unk58;
                                c->unk58 = c->unk5C;
                                c->unk5C = node->link[0];
                            }
                        }
                        func_800FECB4(c->unk40, &c->unk320->pos, c->unk58, (PathStep *)c->unk8);
                        func_800FF164(c->unk40, c->unk58, c->unk5C, (PathDir *)c->unk8);
                    }
                }
            }
        }
        if (out)
        {
            c->unk58 = func_80120FE0((u8 *)D_801C34EC);
            pt = &c->unk40->pts[c->unk58];
            func_801253C8(&c->unk320->pos, &pt->pos);
            c->unk320->pos.vz += 800;
            c->unk5C = pt->link[0];
            c->unk5A = c->unk5C;
        }
        if (NOT_NULL(c->unk330) c->unk330->unk820 != 0)
        {
            if ((func_80178A70() & 255) == 0)
            {
                func_8010B62C(&D_801C34EC->unk6220, (rand() & 1) + 36, 5);
            }
        }
        for (i = 0; i < gameHud(D_801C34EC)->unk3CC; i++)
        {
            if ((func_80178A70() & 3) == 0)
            {
                Game *g = D_801C34EC;

                if (g->unk11D2C == 0)
                {
                    hudMark(gameHud(g), c->unk2C0, &c->unk320->pos, i, 1);
                }
            }
        }
        if (func_80122F24(D_801C34EC, &c->unk38->pos, 4000, &dist) != 0)
        {
            c->unk30F = 1;
            func_80179F50(CAMERA_ANIM(c));
        }
        else
        {
            c->unk30F = 0;
        }
    }
}

static inline s32 playerGone(Player *p) { return p->unk10C <= 0 || p->unkA0 != 0; }

static inline s32 playerDown(Player *p)
{
    return p->unk1A2 != 0 || p->unk8B != 0;
}

static inline s32 cameraLost(Camera *c)
{
    if (c->unk330 == 0)
    {
        return 0;
    }
    if (playerGone(c->unk330))
    {
        return 1;
    }
    return !playerDown(c->unk330);
}

void func_8014245C(Camera *c)
{
    if (cameraLost(c))
    {
        c->unk334 = 5;
        c->unk58 = func_800FF20C(c->unk40, &c->unk320->pos);
        c->unk5C = pathPt(c->unk58, c->unk40)->link[0];
        c->unk5A = c->unk5C;
        func_800FECB4(c->unk40, &c->unk320->pos, c->unk5C, (PathStep *)c->unk8);
        func_800FF164(c->unk40, c->unk58, c->unk5C, (PathDir *)c->unk8);
        c->unk66 = 0;
        c->unk278 = 0;
        c->unk27C = 30;
        c->unk284 = 30;
        func_80118484(c);
        c->unk338 = 0;
        c->unk33C = 0;
        func_8010B62C(&D_801C34EC->unk6220, 37, 1);
    }
}

void func_801425C8(Camera *c)
{
    c->unk334 = 3;
    c->unk5A = c->unk58;
    c->unk58 = func_800FF20C(c->unk40, &c->unk320->pos);
    func_800FECB4(c->unk40, &c->unk320->pos, c->unk58, (PathStep *)c->unk8);
    c->unk27C = func_801426A0(c);
    c->unk284 = c->unk27C;
    func_80118484(c);
    c->unk33C = rand() % 1200 + 600;
    c->unk338 = c->unk33C;
}

s32 func_801426A0(Camera *p)
{
    return p->unk350[func_8013B690()];
}

s32 func_801426D0(Camera *p)
{
    return p->unk360[func_8013B690()];
}

s32 func_80142700(Camera *p)
{
    return p->unk370[func_8013B690()];
}

void func_80142730(Player *p, s32 on)
{
    if (p->unk32C)
    {
        p->unk32C->state = on & 1;
    }
}

s32 func_80142754(Camera *c)
{
    s32 best = 0x7FFFFFFF;
    s32 ang = 0;
    s32 i, d, a, e;
    Vec3 v;

    i = D_801C34EC->unk12728 + D_801C34EC->unk12750;
    while (--i != -1)
    {
        Player *p = func_801244FC(D_801C34EC, i);

        if (p->unk8C == 0)
        {
            VECTOR *rot = (VECTOR *)&p->unk1F0;

            func_80125050(&p->unk1E4, &c->unk320->pos, &v);
            d = func_801250C8(&v, 0);
            if (d < 2400 && d < best)
            {
                a = ratan2(v.vx, v.vy);
                e = a - rot->vz;
                mathBoundAngle(&e);
                if (__builtin_abs(e) < 1137)
                {
                    best = d;
                    ang = a;
                }
            }
        }
    }
    ang += 2048;
    mathBoundAngle(&ang);
    return ang;
}

void func_801428A8(U428E4 *p)
{
    p->unk4 = 0;
    func_801254DC(&p->pos, 0, 0, 0);
    p->unk14 = 0;
}

void func_801428E4(U428E4 *p, Vec3 *v)
{
    p->unk4 = 1;
    p->pos.vx = v->vx;
    p->pos.vy = v->vy;
    p->pos.vz = v->vz;
}
}
