#include "path.h"
#include "engine_draw.h"
#include "engine_font.h"
#include "engine_math.h"
#include "game_a.h"
#include "game_mode.h"
#include "objects.h"
#include "sdk.h"
#include "timer.h"
#include "world.h"

extern "C"
{

char D_801806C8[12][20] = {
    "PTS\\AIR.PTS", "PTS\\HOLLY.PTS", "PTS\\DC.PTS", "PTS\\A51.PTS", "PTS\\FUN.PTS", "PTS\\VEGAS.PTS",
    "PTS\\GREEK.PTS", "PTS\\SOCAL.PTS", "PTS\\PARK.PTS", "PTS\\SAN.PTS", "PTS\\GHOST.PTS",
    "PTS\\NUKE.PTS"};

SVECTOR D_801C3240[1] = {{0, 0, -4096, 0}};

void func_800FF4C8(GamePath *path, s32 i, Vec3 *out, s32 v)
{
    GamePathPt *pt;

    pt = path->pts + i;
    out->vx = 0;
    out->vy = 0;
    out->vz = 0;
    if (v == 0)
    {
        if ((s8)pt->unk1C >= 2)
        {
            if ((rand() & 3) == 1)
            {
                out->vx = 96;
                out->vy = 96;
            }
            else if (rand() & 1)
            {
                out->vx = -96;
                out->vy = -96;
            }
        }
        if ((s8)pt->unk1C == 2)
        {
            out->vx >>= 1;
            out->vy >>= 1;
        }
    }
}

s32 func_800FF594(GamePath *path, Vec3 *pos)
{
    s32 r = -1;
    s32 i;

    for (i = 0; i < path->nodeCount; i++)
    {
        s32 in;

        if (path->nodes[i]->z < pos->vz)
        {
            if (D_801C34EC->unk12688 == 8 && i == 3)
            {
                if (func_800FF710(path, pos, 3, -512) != 0)
                {
                    r = 3;
                    break;
                }
            }
            else
            {
                s32 x = (*(path->nodes + i))->x;

                in = x < pos->vx && x + (*(path->nodes + i))->w >= pos->vx;
                if (in)
                {
                    s32 y = (*(path->nodes + i))->y;

                    in = y < pos->vy && y + (*(path->nodes + i))->h >= pos->vy;
                    if (in)
                    {
                        r = i;
                        break;
                    }
                }
            }
        }
    }
    if (r == -1)
    {
        r = 0;
    }
    return r;
}

/* is a point inside of node i, turned by angle? */
s32 func_800FF710(GamePath *path, Vec3 *pos, s32 i, s32 angle)
{
    s32 r = 0;
    s32 dx = pos->vx - path->nodes[i]->x;
    s32 dy = pos->vy - path->nodes[i]->y;
    s32 c = rcos(angle);
    s32 s = rsin(angle);
    s32 x = (dx * c - dy * s) / 4096;
    s32 y = (dy * c + dx * s) / 4096;

    if (x >= 0 && y >= 0 && x <= path->nodes[i]->w && y <= path->nodes[i]->h)
    {
        r = 1;
    }
    return r;
}

s32 func_800FF828(GamePath *path, Vec3 *pos)
{
    s16 i = func_800FF594(path, pos);

    return path->nodes[i]->unk4C;
}

void func_800FF868(UDEC *p)
{
    p->unkDEC = func_80100CBC(p);
}

void func_800FF890(U6C *p, s32 a, s32 b)
{
    p->unk40 = b;
    p->unk38 = a;
    p->unk50 = 2;
    p->unk6C = 0;
    p->unk24 = 0;
    p->unk28 = 0;
    p->unk2C = 0;
}

void func_800FF8B8(UDEC2 *p, s16 i)
{
    if (i >= 0)
    {
        GamePathPt *pt = p->path->pts + i;

        func_801253C8(&p->car->pos, &pt->pos);
        p->unk58 = i;
        p->unk5C = pt->link[0];
        func_800FECB4(p->path, &p->car->pos, p->unk5C, &p->step);
        func_800FF164(p->path, p->unk58, p->unk5C, (PathDir *)&p->step);
        p->car->rot.vx = p->step.pitch;
        p->car->rot.vy = 0;
        p->car->rot.vz = p->step.yaw;
        RotMatrixYXZ(&p->car->rot, &p->car->mat);
    }
    else
    {
        p->unk5A = 0;
        p->unk58 = 0;
        p->unk5C = 0;
    }
    p->unk66 = 0;
}

void func_800FF9C8(UDEC2 *p)
{
    GamePathPt *pt;

    p->unk5A = p->unk58;
    p->unk58 = p->unk5C;
    p->unk5C = p->unk5A;
    p->unk64 = 0;
    p->unk65 = 0;
    func_800FF4C8(p->path, p->unk58, &p->step.ofs, p->unk0);
    func_800FECB4(p->path, &p->car->pos, p->unk58, &p->step);
    func_800FF164(p->path, p->unk58, p->unk5C, (PathDir *)&p->step);
    p->unk44 = p->step.dist + 1;
    pt = p->path->pts + p->unk58;
    p->unk34 = pt;
    p->unk6D = 0;
    p->unk6E = 0;
    if (pt->unk1F < 3)
    {
        p->unk6D = pt->unk1F;
    }
    else if (pt->unk1F == 3)
    {
        p->unk6E = 1;
    }
    if (pt->node == func_800FF594(p->path, &p->car->pos))
    {
        p->unk6B = 1;
    }
    if (pt->pos.vz < p->car->pos.vz)
    {
        p->unk48 = pt->pos.vz;
    }
    else
    {
        p->unk48 = p->car->pos.vz - 8;
    }
}

void func_800FFB58(UDEC2 *p, s32 a)
{
    VECTOR to, v;
    s32 near, link, i;
    s32 dir;
    Player *q;

    p->unk6B = 0;
    if (a != -1)
    {
        p->unk5C = a;
    }
    else
    {
        if (p->unk54 == 15)
        {
            v.vx = 0;
            v.vy = 2400;
            if (rand() & 1)
            {
                if (rand() & 1)
                {
                    v.vx = 4000;
                }
                else
                {
                    v.vx = -4000;
                }
            }
            v.vz = 0;
            mathMulTransVec(&p->car->mat, &v, &to);
            func_80124FC8((Vec3 *)&to, &p->path->pts[p->unk58].pos, (Vec3 *)&to);
            dir = -1;
        }
        else if (p->unk54 == 14)
        {
            i = func_800FF594(p->path, &p->car->pos);
            if ((s16)p->unk62 == i)
            {
                func_8010058C(p, (Vec3 *)&to, (s16)p->unk62);
                dir = -1;
            }
            else
            {
                dir = func_800FFF7C(p, (Vec3 *)&to, func_800FF594(p->path, (Vec3 *)p->unk30));
            }
        }
        else if (p->unk4 == 1)
        {
            if (p->unk54 == 3)
            {
                v.vx = 0;
                v.vy = -4000;
                v.vz = 0;
                mathMulTransVec(&((Car *)p->unk3C)->mat, &v, &to);
                func_80124FC8((Vec3 *)&to, &((Car *)p->unk3C)->pos, (Vec3 *)&to);
                dir = -1;
            }
            else if (p->unk54 == 4)
            {
                q = (Player *)D_801C34EC->unk124DC;
                if (q)
                {
                    func_80125050(&((Car *)p->unk3C)->pos, &q->unk1E4, (Vec3 *)&to);
                }
                else
                {
                    func_80125050(&((Car *)p->unk3C)->pos, &p->car->pos, (Vec3 *)&to);
                }
                func_80124FC8((Vec3 *)&to, &p->car->pos, (Vec3 *)&to);
                p->unk60 = -1;
                dir = -1;
            }
            else
            {
                near = 0;
                if (p->unk60 == -1)
                {
                    near = 1;
                }
                else
                {
                    link = p->unk60;
                    if (link == func_800FF594(p->path, &p->car->pos))
                    {
                        near = 1;
                    }
                }
                if (near)
                {
                    func_80125050(&((Car *)p->unk3C)->pos, &p->car->pos, (Vec3 *)&v);
                    while (v.vx > 16383 || v.vx < -16383 || v.vy > 16383 || v.vy < -16383 || v.vz > 16383 || v.vz < -16383)
                    {
                        v.vx >>= 2;
                        v.vy >>= 2;
                        v.vz >>= 2;
                    }
                    VectorNormal(&v, &to);
                    func_80124FC8((Vec3 *)&to, &p->car->pos, (Vec3 *)&to);
                    p->unk60 = -1;
                    dir = -1;
                }
                else
                {
                    dir = func_800FFF7C(p, (Vec3 *)&to, p->unk60);
                }
            }
        }
        else
        {
            dir = func_800FFF7C(p, (Vec3 *)&to, func_800FF594(p->path, (Vec3 *)p->unk30));
        }
        if (p->unk54 < 7)
        {
            i = func_80100228(p, (Vec3 *)&to, p->unk58, dir);
        }
        else
        {
            i = func_801003CC(p, (Vec3 *)&to, p->unk58, dir);
        }
        if (i == p->unk5A)
        {
            p->unk4C++;
        }
        else
        {
            p->unk4C = 0;
        }
        p->unk5C = i;
    }
    func_800FECB4(p->path, &p->car->pos, p->unk58, &p->step);
    func_800FF164(p->path, p->unk58, p->unk5C, (PathDir *)&p->step);
    p->unk64 = 1;
}

s32 func_800FFF7C(UDEC2 *p, Vec3 *out, s32 want)
{
    GamePathPt *pt = &p->path->pts[p->unk58];
    s32 dir = pt->node;
    s32 link, next, i;

    if (p->unk0 == 1 || want == -1)
    {
        link = -1;
        next = -1;
        dir = -1;
    }
    else if (dir == want)
    {
        link = -1;
        next = dir;
    }
    else
    {
        PathNode *n = p->path->nodes[dir];

        link = n->exits[want];
        next = n->via[want];
        if (next == -1)
        {
            dir = -1;
        }
    }
    if (link >= 0 && next >= 0)
    {
        if (link == p->unk58)
        {
            s32 to = pt->link[0];

            for (i = 0; i < pt->unk1E; i++)
            {
                s32 l = pt->link[i];

                GamePathPt *q = p->path->pts;

                q += l;
                if (q->node == next)
                {
                    to = l;
                    dir = next;
                    if (func_80178A70() & 1)
                    {
                        break;
                    }
                }
            }
            link = to;
        }
        func_801253C8(out, &p->path->pts[link].pos);
    }
    else if (p->unk4 == 1)
    {
        func_800FF47C(p->path, out, p->unk60);
    }
    else
    {
        s32 chase = 0;

        p->unk6B = 1;
        if (p->unk4 == 3)
        {
            chase = p->unk54 >= 14;
        }
        if (chase && p->unk6C != 0)
        {
            func_801241AC(&p->car->pos, 40, (Car *)p->unk3C, out);
            if (func_8016FEA4(&p->car->pos, (Vec3 *)p->unk30) > 4000)
            {
                VECTOR v, w;

                v.vx = p->ofs.vx;
                v.vy = p->ofs.vy;
                v.vz = p->ofs.vz;
                mathMulTransVec(&((Car *)p->unk3C)->mat, &v, &w);
                func_80124FC8((Vec3 *)&w, out, out);
            }
        }
        else
        {
            func_801253C8(out, (Vec3 *)p->unk30);
        }
    }
    return dir;
}

s32 func_80100228(UDEC2 *p, Vec3 *pos, s32 i, s32 c)
{
    s32 best = 0x7FFFFFFF;
    s32 k;
    GamePathPt *from = &p->path->pts[i];
    s32 r = from->link[0];

    for (k = 0; k < from->unk1E; k++)
    {
        s32 id = from->link[k];
        GamePathPt *pt = pathPt(id, p->path);
        s32 dx, dy, d, no6;

        if (c < 0 || pt->node == c)
        {
            s32 no5 = pt->unk1C == 5 && p->unk70 == 0;

            if (no5)
            {
                continue;
            }
            no6 = pt->unk1C >= 6 && p->unk71 == 0;
            if (!no6)
            {
                dx = pos->vx - pt->pos.vx;
                dy = pos->vy - pt->pos.vy;
                d = dx * dx + dy * dy;
                if (d < best)
                {
                    if (id != p->unk5A)
                    {
                        r = id;
                        best = d;
                    }
                    else if (p->unk4C < p->unk50)
                    {
                        s32 ok = p->unk0 != 1 || p->unk54 == 18;
                        if (ok)
                        {
                            r = id;
                            best = d + 80;
                        }
                    }
                }
            }
        }
    }
    return r;
}

s32 func_801003CC(UDEC2 *p, Vec3 *pos, s32 b, s32 c)
{
    s32 r = func_80100228(p, pos, b, c);
    GamePathPt *pt = &p->path->pts[b];
    s32 best, done;

    if (pt->unk1C == 4)
    {
        best = func_801250C8(pos, &pt->pos);
        done = 0;
        while (!done)
        {
            pt = &p->path->pts[r];
            done = 1;
            if (pt->unk1C == 4)
            {
                s32 next = func_80100228(p, pos, r, -1);
                s32 d = func_801250C8(pos, &pt->pos);

                if (d < best)
                {
                    r = next;
                    best = d;
                    done = 0;
                }
            }
        }
    }
    return r;
}

s32 func_801004E4(UDEC2 *p)
{
    GamePathPt *pt = p->path->pts + p->unk58;
    s32 node = pt->node;
    s32 n = func_800FF594(p->path, &p->car->pos);
    s32 r;

    if (n != node)
    {
        r = p->unk58;
    }
    else
    {
        r = func_801003CC(p, (Vec3 *)p->unk30, func_800FF2B0(p->path, &p->car->pos, n), n);
    }
    return r;
}

void func_8010058C(UDEC2 *p, Vec3 *out, s32 node)
{
    s32 i;

    for (i = 0; i < 8; i++)
    {
        s16 k = func_800FF040(p->path, p->unk58, p->unk5A);
        GamePathPt *pt = &p->path->pts[k];

        if (pt->node == node)
        {
            func_801253C8(out, &pt->pos);
            return;
        }
    }
}

static inline UDEC *followerCar(UDEC2 *p) { return p != 0 ? (UDEC *)((u8 *)p - 4) : 0; }

static inline s32 followerArrived(UDEC2 *p)
{
    if (p->unk0 == 0)
    {
        return func_800FB590(followerCar(p));
    }
    else if (p->unk0 == 1)
    {
        return func_80117AEC((Camera *)p);
    }
    return 1;
}

void func_80100630(UDEC2 *p)
{
    s32 yaw, pitch;

    if (p->step.dist > p->unk44)
    {
        p->unk69 = 1;
    }
    else
    {
        p->unk69 = 0;
    }
    p->unk44 = p->step.dist;
    func_800FECB4(p->path, &p->car->pos, p->unk58, &p->step);
    if (p->unk66 != 0)
    {
        if (p->unk0 == 0)
        {
            p->unk66 = func_800FAF70(followerCar(p));
        }
        else if (p->unk0 == 1)
        {
            p->unk66 = func_80117578((Flyer *)p);
        }
        else
        {
            p->unk66 = 0;
        }
    }
    else if (!followerArrived(p))
    {
        p->unk66 = 1;
        func_800FF9C8(p);
        p->unk6F = 0;
        yaw = p->step.yaw - p->car->rot.vz;
        mathBoundAngle(&yaw);
        pitch = p->step.pitch - p->car->rot.vx;
        mathBoundAngle(&pitch);
        if (ABS(yaw) > 0x600 || ABS(pitch) > 0x600)
        {
            s32 kind;

            p->unk67 = 1;
            kind = pathPt(p->unk5A, p->path)->unk1C;
            if (kind == 1)
            {
                p->unk6F = kind;
            }
        }
        else
        {
            p->unk67 = 0;
        }
    }
}

void func_8010085C(void)
{
    char name[24];
    Game *g = D_801C34EC;
    u8 *a = (u8 *)g + 0x3CC4;
    u8 *b = (u8 *)g + 0x164C;
    u8 *c = (u8 *)g + 0x7DC;
    u8 *d = (u8 *)g + 0x4944;
    u8 *e = (u8 *)g + 0x3BCC;
    u8 *out;
    s32 i, size;

    strcpy(name, D_801806C8[g->unk12688]);
    out = (u8 *)func_80132F8C();
    memcpy(out, b, 0x2580);
    out += 0x2580;
    for (i = 0; i < 30; i++)
    {
        e[i * 4 + 2] = 0;
    }
    memcpy(out, e, 0x78);
    out += 0x78;
    memcpy(out, a, 0xC80);
    out += 0xC80;
    for (i = 0; i < 10; i++)
    {
        d[i * 4 + 2] = 0;
    }
    memcpy(out, d, 0x28);
    out += 0x28;
    memcpy(out, c, 0xDEC);
    out += 0xDEC;
    *(BxC0 *)out = *(BxC0 *)D_801C34EC->unk12208;
    out += 0xC0;
    *(Bx20 *)out = *(Bx20 *)D_801C34EC->unk12324;
    out += 0x20;
    *(Bx40 *)out = *(Bx40 *)D_801C34EC->unk122D8;
    out += 0x80;
    size = out - (u8 *)func_80132F8C();
    out = (u8 *)func_80132F8C();
    DrawSync(0);
    VSync(0);
    func_80166DC0((char *)out, name, size);
}

void func_80100A28(void)
{
    char name[20];
    Game *g = D_801C34EC;
    u8 *a = &g->unk3C44[0x80];
    Light *lights = g->lights;
    GameNodes *nodes = &g->nodes;
    u8 *b = &g->unk3C44[0xD00];
    u8 *more = (u8 *)&g->lights[300];
    u8 *buf;
    s32 i, n;

    strcpy(name, D_801806C8[g->unk12688]);
    buf = (u8 *)func_80132F8C();
    DrawSync(0);
    VSync(0);
    func_80166D2C(buf, name);
    memcpy(lights, buf, 0x2580);
    buf += 0x2580;
    n = 120;
    memcpy(more, buf, n);
    for (i = 0; i < 30; i++)
    {
        more[i * 4 + 2] = 0;
    }
    buf += n;
    memcpy(a, buf, 0xC80);
    buf += 0xC80;
    n = 40;
    memcpy(b, buf, n);
    for (i = 0; i < 10; i++)
    {
        b[i * 4 + 2] = 0;
    }
    buf += n;
    memcpy(nodes, buf, 0xDEC);
    buf += 0xDEC;
    *(BxC0 *)D_801C34EC->unk12208 = *(BxC0 *)buf;
    buf += 0xC0;
    *(Bx20 *)D_801C34EC->unk12324 = *(Bx20 *)buf;
    buf += 0x20;
    *(Bx40 *)D_801C34EC->unk122D8 = *(Bx40 *)buf;
}

void func_80100BE0(GamePath *p, s32 n, s32 m)
{
    s32 i, j;
    GamePathPt *pt = p->pts;
    Rec4B *q;

    for (i = 0; i < n; i++, pt++)
    {
        pt->unk1F = 0;
        pt->node = 0;
        pt->unk1E = 0;
        for (j = 0; j < 8; j++)
        {
            pt->link[j] = -1;
        }
        pt->unk1C = 0;
    }
    q = p->unk4;
    for (i = 0; i < m; i++)
    {
        q->unk0 = -1;
        q->unk2 = 0;
        q++;
    }
}

s32 func_80100C5C(Rec20 *p)
{
    s32 n = 0;

    while (p->unk1C)
    {
        p++;
        n++;
    }
    return n;
}

s32 func_80100C88(SVECTOR *p)
{
    s32 n = 0;

    while (((s16 *)p)[0] >= 0)
    {
        p = (SVECTOR *)((s16 *)p + 2);
        n++;
    }
    return n;
}

s32 func_80100CBC(UDEC *p)
{
    SVECTOR n;
    s32 d;
    s32 r;

    n = D_801C3240[0];
    d = -96;
    switch (D_801C34EC->unk12688)
    {
    case 2:
        r = func_80100E50(p);
        break;
    case 3:
        r = func_80100E58(p);
        break;
    case 1:
        r = func_80100E48(p);
        break;
    case 6:
        r = func_80100E70(p);
        break;
    case 5:
        r = func_80100E68(p);
        break;
    case 7:
        d = 0;
        r = func_80100E78(p);
        break;
    case 4:
        r = func_80100E60(p);
        break;
    case 8:
        d = -3312;
        r = func_80100E80(p);
        break;
    case 9:
        d = 0;
        r = func_80100E88(p);
        break;
    case 10:
        d = -4000;
        r = func_80100E90(p);
        break;
    case 11:
        d = -4800;
        r = func_80100E98(p);
        break;
    default:
        func_80100EA0((Rec84 *)p);
    case 0:
        r = func_80100E40(p);
        break;
    }
    hdpSetPlane((s16 *)&n, d, 3, 1);
    return r;
}

s32 func_80100E40(UDEC *p)
{
    return 17;
}

s32 func_80100E48(UDEC *p)
{
    return 13;
}

s32 func_80100E50(UDEC *p)
{
    return 27;
}

s32 func_80100E58(UDEC *p)
{
    return 19;
}

s32 func_80100E60(UDEC *p)
{
    return 1;
}

s32 func_80100E68(UDEC *p)
{
    return 11;
}

s32 func_80100E70(UDEC *p)
{
    return 9;
}

s32 func_80100E78(UDEC *p)
{
    return 12;
}

s32 func_80100E80(UDEC *p)
{
    return 10;
}

s32 func_80100E88(UDEC *p)
{
    return 10;
}

s32 func_80100E90(UDEC *p)
{
    return 4;
}

s32 func_80100E98(UDEC *p)
{
    return 7;
}

void func_80100EA0(Rec84 *p)
{
    s32 i, j;

    for (i = 0; i < 27; i++, p++)
    {
        p->unk4A = 0;
        p->unk4C = -1;
        for (j = 0; j < 27; j++)
        {
            p->unk14[j] = 0;
            p->unk4E[j] = -1;
        }
    }
}

} /* extern "C" */
