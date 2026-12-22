#include "main.h"

extern "C" {

/* this file's own variables: defined here, so reached through $gp */
s32 D_801C3614;
Car *D_801C3618;
DbScanRec *D_801C361C;
DbScanRec *D_801C3620;
s32 D_801C3624;
s32 D_801C3634;
s32 D_801C3638;
s16 D_801C363C;
s16 D_801C363E;
s32 D_801C3640;
s32 D_801C3644;
s32 *D_801C3648;
s32 D_801C386C;
s32 D_801C3870;
s32 D_801C3874;
LightList *D_801C3878;
s32 D_801C387C;
HdpPoints *D_801C3880;

void clutAnimInit(void) {
    s32 i;

    for (i = 0; i < 7; i++) {
        D_801ECB48[i].active = 0;
    }
    D_801C3614 = -1;
}

void clutAnimStartSweep(s32 id, s32 sub, s32 rate) {
    ClutDef *def;
    ClutAnim *a;

    def = clutAnimFindDef(id, sub);
    if (def != 0) {
        a = clutAnimFreeSlot();
        if (a != 0) {
            a->active = 1;
            a->tick = 0;
            a->pos = -1;
            a->rate = rate;
            a->def = def;
            a->toggle = 0;
            gpuStoreImageLine(a->cur, def->x, def->y, def->count);
            gpuStoreImageLine(a->orig, def->x, def->y, def->count);
            a->last = 8;
        }
    }
}

INCLUDE_RODATA("asm/main/nonmatchings/engine_a", D_800F5074);

void func_80163A60(ClutSrc *d, u32 rate) {
    ClutDef *a;

    if (d->hdr.kind) {
        printf(D_800F5074, d->hdr.kind);
        return;
    }
    a = clutAnimNewDef(d->hdr.type, d->hdr.unk2);
    if (a != 0) {
        s32 old;
        u16 clut;

        old = d->unk4;
        clut = d->prim->clut;

        a->x = (clut & 63) * 16;
        a->y = clut >> 6;
        a->count = 8;
        a->id = d->hdr.type;
        a->sub = d->hdr.unk2;
        a->type = rate;
        if ((u32)a->type < 9) {
            clutAnimStartSweep(a->id, a->sub, a->type);
        }
    }
}

void func_80163B54(void) {
    s32 i;
    ClutAnim *a;

    for (i = 0, a = D_801ECB48; i < 7; i++, a++) {
        if (a->active) {
            if ((u32)a->def->type < 9) {
                clutAnimStepCycle(a);
                clutAnimStepCycle(a);
            }
        }
    }
}

/* palette animation types 0/3: rotate the palette by one colour, ping-ponging the two buffers */
void clutAnimStepCycle(ClutAnim *a) {
    s32 i;

    a->tick++;
    if (a->tick > a->rate) {
        if (a->toggle != 0) {
            for (i = 0; i < a->last; i++) {
                a->orig[i + 1] = a->cur[i];
            }
            a->orig[0] = a->cur[a->last];
            gpuLoadImageLine(a->orig, a->def->x, a->def->y, a->def->count);
        } else {
            for (i = 0; i < a->last; i++) {
                a->cur[i + 1] = a->orig[i];
            }
            a->cur[0] = a->orig[a->last];
            gpuLoadImageLine(a->cur, a->def->x, a->def->y, a->def->count);
        }
        a->toggle = (a->toggle == 0);
        a->tick = 0;
    }
}

ClutDef *clutAnimNewDef(s32 id, s32 sub) {
    s32 i;

    for (i = 0; i <= D_801C3614; i++) {
        if (D_801ECA18[i].id == id && D_801ECA18[i].sub == sub) {
            return 0;
        }
    }
    D_801C3614++;
    if (D_801C3614 < 15) {
        return &D_801ECA18[D_801C3614];
    }
    return 0;
}

ClutDef *clutAnimFindDef(s32 id, s32 sub) {
    s32 i;

    for (i = 0; i <= D_801C3614; i++) {
        if (D_801ECA18[i].id == id && D_801ECA18[i].sub == sub) {
            return &D_801ECA18[i];
        }
    }
    return 0;
}

/* the first free palette animation slot */
ClutAnim *clutAnimFreeSlot(void) {
    s32 i;

    for (i = 0; i < 7; i++) {
        if (D_801ECB48[i].active == 0) {
            return &D_801ECB48[i];
        }
    }
    return 0;
}

/* wrap three angles into [-2048, 2048) */
void mathBoundVector(VECTOR *v) {
    while (v->vx >= 2048) {
        v->vx -= 4096;
    }
    while (v->vx < -2048) {
        v->vx += 4096;
    }
    while (v->vy >= 2048) {
        v->vy -= 4096;
    }
    while (v->vy < -2048) {
        v->vy += 4096;
    }
    while (v->vz >= 2048) {
        v->vz -= 4096;
    }
    while (v->vz < -2048) {
        v->vz += 4096;
    }
}

/* wrap three halfword angles into [-2048, 2048) */
void mathBoundSVector(SVECTOR *v) {
    while (v->vx >= 2048) {
        v->vx -= 4096;
    }
    while (v->vx < -2048) {
        v->vx += 4096;
    }
    while (v->vy >= 2048) {
        v->vy -= 4096;
    }
    while (v->vy < -2048) {
        v->vy += 4096;
    }
    while (v->vz >= 2048) {
        v->vz -= 4096;
    }
    while (v->vz < -2048) {
        v->vz += 4096;
    }
}

/* wrap an angle into [-2048, 2048) */
void mathBoundAngle(s32 *a) {
    while (*a >= 2048) {
        *a -= 4096;
    }
    while (*a < -2048) {
        *a += 4096;
    }
}

/* mathBoundAngle for a halfword angle */
void mathBoundSAngle(s16 *a) {
    while (*a >= 2048) {
        *a -= 4096;
    }
    while (*a < -2048) {
        *a += 4096;
    }
}

/* the first coordinate system in the list */
Car *func_8016415C(void) {
    return D_801C3618;
}

/* TM2 csListAdd: put it in front of the list */
void func_80164168(Car *cs) {
    Car *head = D_801C3618;

    D_801C3618 = cs;
    cs->next = head;
}

void csReset(Car *cs) {
    cs->obj = 0;
    cs->light = func_8016F210(0);
    *(u32 *)&cs->unk8 = 0x808080;
    cs->unkC = 1;
    cs->unkD = 1;
    cs->next = 0;
    cs->rot.vx = 0;
    cs->rot.vy = 0;
    cs->rot.vz = 0;
    cs->pos.vx = 0;
    cs->pos.vy = 0;
    cs->pos.vz = 0;
    memcpy(&cs->mat, D_801BC150, sizeof(MATRIX));
}

Car *csAlloc(void) {
    Car *cs;

    if (D_801C3870 < 128) {
        cs = (Car *)&D_801ECD60[D_801C3870];
        csReset(cs);
        D_801C3870++;
        return cs;
    }
    printf("internal error: too many coordinate systems (%d)\n", D_801C3870);
    return 0;
}

/* TM2 csSetModel */
void func_80164274(Car *cs, Obj *model) {
    cs->obj = model;
}

void func_80164280(s32 v) {
    D_801C386C = v;
}

void func_8016428C(void) {
    D_801C3870 = 0;
    D_801C3618 = 0;
}

void csSetDrawEnable(Car *cs, s32 on) {
    cs->unkC = on;
}

static inline void putRec(DbScanRec *r, s32 a, s32 b, Vec3 *v, s32 c, s32 d) {
    r->a = a;
    r->b = b;
    r->v.vx = v->vx;
    r->v.vy = v->vy;
    r->v.vz = v->vz;
    r->c = c;
    r->d = d;
}

static inline void getRec(DbScanRec *out, DbScanRec *r) {
    out->a = r->a;
    out->b = r->b;
    out->v.vx = r->v.vx;
    out->v.vy = r->v.vy;
    out->v.vz = r->v.vz;
    out->c = r->c;
    out->d = r->d;
}

void dbscanPush(s32 a, s32 b, Vec3 *v, s32 c, s32 d) {
    s32 n = D_801C3874;

    if (n < 35) {
        putRec((DbScanRec *)(n * sizeof(DbScanRec) + (u32)D_801C3620), a, b, v, c, d);
    } else {
        putRec((DbScanRec *)(n * sizeof(DbScanRec) + (u32)D_801C361C), a, b, v, c, d);
    }
    if (D_801C3874 < 0x4B78) {
        D_801C3874++;
    } else {
        printf("********Overflow of db scan stack********** \n");
    }
}

s32 dbscanPop(DbScanRec *out) {
    s32 n = D_801C3874 - 1;

    D_801C3874 = n;
    if (n >= 0) {
        if (n < 35) {
            getRec(out, (DbScanRec *)(n * sizeof(DbScanRec) + (u32)D_801C3620));
        } else {
            getRec(out, (DbScanRec *)(n * sizeof(DbScanRec) + (u32)D_801C361C));
        }
    }
    return D_801C3874;
}


static inline void toMatrix(s32 i, VECTOR *in, VECTOR *out) {
    mathMulVec(&D_801BF968[i], in, out);
}
void func_801643F8(Obj *o, s32 shift, void (*fn)(...)) {
    VECTOR at, out, turned;
    DbScanRec rec;
    Vec3 zero = { 0, 0, 0 };
    MATRIX ident = { { { 0x1000, 0, 0 }, { 0, 0x1000, 0 }, { 0, 0, 0x1000 } }, { 0, 0, 0 } };
    s32 scale;
    u32 type;

    if (D_801C361C == 0) {
        printf("Memory stack not set via dbscanInit, can't scan \n");
        return;
    }
    scale = shift;
    D_801C3874 = 0;
    dbscanPush((s32)o, 0, &zero, scale, 0);
    D_801BF968[0] = ident;
    while (dbscanPop(&rec) >= 0) {
        switch (((DbNode *)rec.a)->hdr.f.kind) {
        case 0: {
            SpriteSource *s = (SpriteSource *)rec.a;

            type = ((DbNode *)s)->hdr.f.type;
            if (s->depth >= 0x600) {
                s->depth = 0;
            }
            func_80166340(s);
            break;
        }
        case 14: {
            DbNode *n = (DbNode *)rec.a;

            type = n->hdr.f.type;
            dbscanPush((s32)n->u.child, rec.b, &rec.v, rec.c, rec.d);
            break;
        }
        case 1: {
            DbNode *n = (DbNode *)rec.a;

            type = n->hdr.f.type;
            s32 i;

            for (i = 0; i < (s32)n->hdr.f.count; i++) {
                dbscanPush((s32)n->u.parts.child[i], rec.b, &rec.v, rec.c, (s32)n);
            }
            break;
        }
        case 2: {
            DbNode *n = (DbNode *)rec.a;

            type = n->hdr.f.type;
            s32 i;

            for (i = 0; i < (s32)n->hdr.f.count; i++) {
                dbscanPush((s32)n->u.levels.of[i].child, rec.b, &rec.v, rec.c, rec.d);
            }
            break;
        }
        case 3: {
            Anim *n = (Anim *)rec.a;

            type = n->hdr.f.type;
            if (n->manual == 1) {
                animRegister(n);
            }
            s32 i;

            for (i = 0; i < n->padB; i++) {
                dbscanPush((s32)((DbNode *)n)->u.frames.child[i], rec.b, &rec.v, rec.c, rec.d);
            }
            break;
        }
        case 4: {
            DbNode *n = (DbNode *)rec.a;

            type = n->hdr.f.type;
            rec.v.vx += n->u.moved.at.vx;
            rec.v.vy += n->u.moved.at.vy;
            rec.v.vz += n->u.moved.at.vz;
            s32 i;

            for (i = 0; i < (s32)n->hdr.f.count; i++) {
                dbscanPush((s32)n->u.moved.child[i], rec.b, &rec.v, rec.c, rec.d);
            }
            break;
        }
        case 5: {
            DbNode *n = (DbNode *)rec.a;
            MATRIX inv;
            s32 top;

            type = n->hdr.f.type;
            rec.v.vx += n->u.turned.mat.t[0];
            rec.v.vy += n->u.turned.mat.t[1];
            rec.v.vz += n->u.turned.mat.t[2];
            turned.vx = rec.v.vx;
            turned.vy = rec.v.vy;
            turned.vz = rec.v.vz;
            mathMulVec(&n->u.turned.mat, &turned, (VECTOR *)&rec.v);
            TransposeMatrix(&n->u.turned.mat, &inv);
            SetRotMatrix(&D_801BF968[rec.b]);
            MulRotMatrix0(&inv, &D_801BF968[D_801C3874 + 1]);
            top = D_801C3874 + 1;
            s32 i;

            for (i = 0; i < (s32)n->hdr.f.count; i++) {
                dbscanPush((s32)n->u.turned.child[i], top, &rec.v, rec.c, rec.d);
            }
            break;
        }
        case 8:
            type = ((DbNode *)rec.a)->hdr.f.type;
            break;
        case 10:
            type = ((DbNode *)rec.a)->hdr.f.type;
            break;
        case 13: {
            DbNode *n = (DbNode *)rec.a;

            type = n->hdr.f.type;
            if (type == 0x191) {
                rec.v.vx += n->u.light.at.vx;
                rec.v.vy += n->u.light.at.vy;
                rec.v.vz += n->u.light.at.vz;
            }
            break;
        }
        case 9: {
            DbNode *n = (DbNode *)rec.a;

            type = n->hdr.f.type;
            s32 i;

            for (i = 0; i < (s32)n->hdr.f.count; i++) {
                dbscanPush((s32)n->u.group.child[i], rec.b, &rec.v, rec.c, rec.d);
            }
            break;
        }
        case 11: {
            DbNode *n = (DbNode *)rec.a;

            type = n->hdr.f.type;
            dbscanPush((s32)n->u.pair.child[0], rec.b, &rec.v, rec.c, rec.d);
            dbscanPush((s32)n->u.pair.child[1], rec.b, &rec.v, rec.c, rec.d);
            break;
        }
        case 12: {
            DbNode *n = (DbNode *)rec.a;
            s32 d = rec.c - n->u.scaled.shift;

            type = 0;
            if (d < 0) {
                d = ABS(d);
                rec.v.vx <<= d;
                rec.v.vy <<= d;
                rec.v.vz <<= d;
            } else if (d > 0) {
                rec.v.vx >>= d;
                rec.v.vy >>= d;
                rec.v.vz >>= d;
            }
            s32 i;

            for (i = 0; i < (s32)n->hdr.f.count; i++) {
                dbscanPush((s32)n->u.scaled.child[i], rec.b, &rec.v, n->u.scaled.shift, rec.d);
            }
            break;
        }
        case 15: {
            DbNode *n = (DbNode *)rec.a;

            type = n->hdr.f.type;
            s32 i;

            for (i = 0; i < (s32)n->hdr.f.count; i++) {
                dbscanPush((s32)n->u.group.child[i], rec.b, &rec.v, rec.c, rec.d);
            }
            break;
        }
        case 6:
            type = 0;
            break;
        default:
            printf("Bad hierarchy opcode %d \n", ((DbNode *)rec.a)->hdr.f.kind);
            type = 0;
            break;
        }
        if (type != 0) {
            s32 d = rec.c - scale;
            VECTOR *from;

            if (d < 0) {
                s32 n = ABS(d);

                at.vx = rec.v.vx << n;
                at.vy = rec.v.vy << n;
                at.vz = rec.v.vz << n;
            } else if (d > 0) {
                at.vx = rec.v.vx >> d;
                at.vy = rec.v.vy >> d;
                at.vz = rec.v.vz >> d;
            } else {
                at.vx = rec.v.vx;
                at.vy = rec.v.vy;
                at.vz = rec.v.vz;
            }
            if (((DbNode *)rec.a)->hdr.f.kind == 5) {
                if (d < 0) {
                    s32 n = ABS(d);

                    turned.vx <<= n;
                    turned.vy <<= n;
                    turned.vz <<= n;
                } else if (d > 0) {
                    turned.vx >>= d;
                    turned.vy >>= d;
                    turned.vz >>= d;
                }
                from = &turned;
            } else {
                from = &at;
            }
            toMatrix(rec.b, from, &out);
            fn(type, rec.a, &D_801BF968[rec.b], &out, rec.d);
        }
    }
}

INCLUDE_ASM("asm/main/nonmatchings/engine_a", MulRotMatrix0);

void func_80164D98(void) {
    s32 i;
    Car *cs;

    for (i = 0; i < 8; i++) {
        cs = csAlloc();
        D_801F2360[i].cs = cs;
        func_80164168(cs);
        csSetDrawEnable(D_801F2360[i].cs, 0);
        D_801F2360[i].active = 0;
    }
    for (i = 0; i < 4; i++) {
        D_801F25E0[i].active = 0;
    }
    csReset(&D_801F2480);
    csReset(&D_801F2530);
}

void debrisClear(void) {
    s32 i;

    for (i = 0; i < 8; i++) {
        D_801F2360[i].active = 0;
        csSetDrawEnable(D_801F2360[i].cs, 0);
    }
    for (i = 0; i < 4; i++) {
        D_801F25E0[i].active = 0;
    }
}

void func_80164EA0(void) {
    func_801652F4();
}

void debrisDraw(s32 a, s32 b) {
    s32 i;

    for (i = 0; i < 4; i++) {
        if (D_801F25E0[i].active != 0) {
            func_80165438((RenderFrame *)a, &D_801F25E0[i], b);
        }
    }
}

void func_80164F34(Obj *o, Vec3 *pos, SVECTOR *rot, s32 a, s32 b) {
    if (o != 0) {
        if (OBJ_KIND(o) == 4) {
            D_801F2530.pos.vx = pos->vx - ((ObjPos *)o)->pos.vx;
            D_801F2530.pos.vy = pos->vy - ((ObjPos *)o)->pos.vy;
            D_801F2530.pos.vz = pos->vz - ((ObjPos *)o)->pos.vz;
        } else {
            D_801F2530.pos.vx = pos->vx;
            D_801F2530.pos.vy = pos->vy;
            D_801F2530.pos.vz = pos->vz;
        }
        D_801F2530.obj = o;
        func_80164FEC(&D_801F2530, rot, a, b);
    }
}

void func_80164FEC(Car *cs, SVECTOR *rot, s32 a, s32 b) {
    SVECTOR n;
    s32 i;
    Slot218 *s = func_801652BC();

    if (s != 0) {
        s->vel[0].vx = rand() & 0x1F;
        s->vel[0].vy = rand() & 0x1F;
        s->vel[0].vz = (rand() & 0xF) + a;
        s->vel[1].vx = rand() & 0x1F;
        s->vel[1].vy = -(rand() & 0x1F);
        s->vel[1].vz = (rand() & 7) + 5;
        s->vel[2].vx = -(rand() & 0x1F);
        s->vel[2].vy = rand() & 0x1F;
        s->vel[2].vz = a;
        s->vel[3].vx = -(rand() & 0x1F);
        s->vel[3].vy = -(rand() & 0x1F);
        s->vel[3].vz = (rand() & 0x1F) + a;
        s->vel[4].vx = rand() & 0x1F;
        s->vel[4].vy = rand() & 0x1F;
        s->vel[4].vz = (rand() & 0x1F) + a;
        s->vel[5].vx = rand() & 0x1F;
        s->vel[5].vy = -(rand() & 0x1F);
        s->vel[5].vz = (rand() & 7) + a;
        s->vel[6].vx = -(rand() & 0x1F);
        s->vel[6].vy = rand() & 0x1F;
        s->vel[6].vz = (rand() & 7) + a;
        s->vel[7].vx = -(rand() & 0x1F);
        s->vel[7].vy = -(rand() & 0x1F);
        s->vel[7].vz = (rand() & 7) + a;
        for (i = 0; i < 8; i++) {
            s->pos[i].vx = 0;
            s->pos[i].vy = 0;
            s->pos[i].vz = 0;
        }
        if (rot == 0) {
            s->unkD0 = 0;
            s->unkD2 = 0;
            s->unkD4 = 0;
        } else {
            VectorNormalSS(rot, &n);
            s->unkD0 = n.vx / 64;
            s->unkD2 = n.vy / 64;
            s->unkD4 = n.vz / 64;
        }
        if (cs != 0) {
            s->unk8 = 0;
            s->unkC = b;
            D_801C3878 = (LightList *)s;
            s->count = 0;
            func_8016CD60(cs);
            s->active = 1;
        }
    }
}

/* the first free slot of D_801F25E0 */
Slot218 *func_801652BC(void) {
    s32 i;

    for (i = 0; i < 4; i++) {
        if (D_801F25E0[i].active == 0) {
            return &D_801F25E0[i];
        }
    }
    return 0;
}

void func_801652F4(void) {
    Slot218 *s;
    s32 i, n;

    for (n = 0; n < 4; n++) {
        s = &D_801F25E0[n];
        if (s->active != 0) {
            for (i = 0; i < 8; i++) {
                s->pos[i].vx += s->vel[i].vx;
                s->pos[i].vy += s->vel[i].vy;
                s->pos[i].vz += s->vel[i].vz;
                s->vel[i].vz -= 5;
                if (s->unk8 > D_801F25E0[n].unkC) {
                    s->active = 0;
                    s->count = 0;
                }
            }
            for (i = 0; i < s->count; i++) {
                s->unkD8[i].pos.vx += s->unkD0;
                s->unkD8[i].pos.vy += s->unkD2;
                s->unkD8[i].pos.vz += s->unkD4;
            }
            s->unk8++;
        }
    }
}

void func_80165438(RenderFrame *f, Slot218 *s, s32 b) {
    Vec3 at[8];
    SVECTOR v0, v1, v2, v3;
    MATRIX zero;
    long p, flag;
    s32 sz0, sz1, sz2;
    s32 otz;
    s32 sz3;
    long sxy;
    SVECTOR *norms;
    View *view;
    SpriteSource *src;
    s32 shift, k, i;
    s32 tpage = 0;
    LightEnv *l;
    SVECTOR *verts;
    ModelPoly *poly;
    s32 *data;
    u8 *prim;
    u8 *xy;
    u16 *idx;
    s32 j, x, y, z, kind, stride, shade;

    prim = (u8 *)f->unk8;
    SetDrawMode(&DRAW_SPAD->plain, f->draw.dfe, f->draw.dtd, f->draw.tpage, &f->draw.tw);
    SetDrawMode(&DRAW_SPAD->unk6C, f->draw.dfe, 1, f->draw.tpage, &f->draw.tw);
    view = func_801793C0(b);
    SetRotMatrix((MATRIX *)&view->unk14);
    l = func_8016F210(0);
    SetLightMatrix(&l->light);
    SetColorMatrix(&l->color);
    SetBackColor(l->unk0[0], l->unk0[1], l->unk0[2]);
    zero.t[0] = 0;
    zero.t[1] = 0;
    zero.t[2] = 0;
    SetTransMatrix(&zero);
    for (i = 0; i < s->count; i++) {
        x = s->unkD8[i].pos.vx + view->unk8.vx;
        y = s->unkD8[i].pos.vy + view->unk8.vy;
        z = s->unkD8[i].pos.vz + view->unk8.vz;
        for (j = 0; j < 8; j++) {
            at[j].vx = x + s->pos[j].vx;
            at[j].vy = y + s->pos[j].vy;
            at[j].vz = z + s->pos[j].vz;
        }
        src = (SpriteSource *)s->unkD8[i].unk0;
        shift = s->unkD8[i].unk10;
        verts = (SVECTOR *)src->unk4;
        norms = (SVECTOR *)src->unk8;
        poly = (ModelPoly *)src->prims;
        for (k = 0; k < src->count; k++, poly = (ModelPoly *)((s32 *)poly + poly->len)) {
            if ((u8 *)f->end < prim) {
                goto done;
            }
            if (s->pos[poly->piece].vz + s->unkD8[i].pos.vz < -view->unk8.vz - 500) {
                continue;
            }
            xy = prim + 8;
            idx = poly->idx;
            kind = POLY_FLAGS(poly) & 0xF;
            stride = poly->stride;
            x = at[poly->piece].vx;
            y = at[poly->piece].vy;
            z = at[poly->piece].vz;
            if (kind == 0) {
                PIECE_CORNER(v0, idx[0]);
                PIECE_CORNER(v1, idx[1]);
                PIECE_CORNER(v2, idx[2]);
                RotTransPers3(&v0, &v1, &v2, (long *)xy, (long *)(xy + stride * 4), (long *)(xy + stride * 8), &p, &flag);
                ReadSZfifo3((long *)&sz0, (long *)&sz1, (long *)&sz2);
                otz = LARGER(LARGER(sz0, sz1), sz2);
                otz = otz >> shift;
                func_801661D4(&otz);
            } else if (kind == 3) {
                PIECE_CORNER(v0, idx[0]);
                PIECE_CORNER(v1, idx[1]);
                PIECE_CORNER(v2, idx[2]);
                PIECE_CORNER(v3, idx[3]);
                RotTransPers4(&v0, &v1, &v2, &v3, (long *)xy, (long *)(xy + stride * 4), (long *)(xy + stride * 8),
                              (long *)(xy + stride * 12), &p, &flag);
                ReadSZfifo4((long *)&sz0, (long *)&sz1, (long *)&sz2, (long *)&sz3);
                otz = LARGER(LARGER(LARGER(sz0, sz1), sz2), sz3);
                otz = otz >> shift;
                func_801661D4(&otz);
            } else if (kind == 7 || kind == 5) {
                s32 w, h;

                PIECE_CORNER(v0, idx[0]);
                RotTransPers(&v0, &sxy, &p, &flag);
                ReadSZfifo4((long *)&sz0, (long *)&sz1, (long *)&sz2, (long *)&sz3);
                otz = sz3 >> shift;
                func_801661D4(&otz);
                if (otz <= 0 || otz >= 0x1000) {
                    continue;
                }
                w = idx[1] * func_801797B4(0) / sz3;
                h = idx[2] * func_801797B4(0) / sz3;
                if (w < 1) {
                    w = 1;
                }
                if (h < 1) {
                    h = 1;
                }
                if (w > 500) {
                    w = 500;
                }
                if (h > 500) {
                    h = 500;
                }
                *(s32 *)xy = sxy;
                ((DVECTOR *)xy)->vx -= w;
                ((DVECTOR *)xy)->vy -= h;
                w *= 2;
                h *= 2;
                ((DVECTOR *)(xy + stride * 4))->vx = ((DVECTOR *)xy)->vx + w;
                ((DVECTOR *)(xy + stride * 4))->vy = ((DVECTOR *)xy)->vy;
                ((DVECTOR *)(xy + stride * 8))->vx = ((DVECTOR *)xy)->vx;
                ((DVECTOR *)(xy + stride * 8))->vy = ((DVECTOR *)xy)->vy + h;
                ((DVECTOR *)(xy + stride * 12))->vx = ((DVECTOR *)xy)->vx + w;
                ((DVECTOR *)(xy + stride * 12))->vy = ((DVECTOR *)xy)->vy + h;
            }
            if (otz <= 0 || otz >= 0x1000) {
                continue;
            }
            data = poly->data;
            if (POLY_FLAGS(poly) & POLY_TEXTURED) {
                xy = prim + 12;
                *(s32 *)xy = *data;
                xy += stride * 4;
                data++;
                tpage = ((s16 *)data)[1];
                *(s32 *)xy = *data;
                xy += stride * 4;
                data++;
                *(s32 *)xy = *data;
                if (kind != 0) {
                xy += stride * 4;
                *(s32 *)xy = ((s16 *)data)[1];
                }
                data++;
            }
            xy = prim + 4;
            shade = poly->shade;
            if (shade == 0) {
                *(s32 *)xy = *data;
            } else if (shade == 2) {
                *(s32 *)xy = *data;
                data++;
                xy += stride * 4;
                *(s32 *)xy = *data;
                data++;
                xy += stride * 4;
                *(s32 *)xy = *data;
                if (kind != 0) {
                data++;
                xy += stride * 4;
                *(s32 *)xy = *data;
                }
            } else if (shade == 1) {
                s32 n = 1;
                s32 c;
                u16 *normal;

                if (POLY_FLAGS(poly) & POLY_COLORS) {
                    n = 3;
                    if (POLY_FLAGS(poly) & POLY_QUAD) {
                        n = 4;
                    }
                }
                normal = (u16 *)(data + n);
                for (c = 0; c < n; c++) {
                    NormalColorCol(&norms[*normal], (CVECTOR *)data, (CVECTOR *)xy);
                    data++;
                    xy += stride * 4;
                }
            } else {
                s32 n = 1;
                s32 m, c;
                u16 *normal;

                if (POLY_FLAGS(poly) & POLY_COLORS) {
                    n = 3;
                    if (POLY_FLAGS(poly) & POLY_QUAD) {
                        n = 4;
                    }
                }
                m = 3;
                if (POLY_FLAGS(poly) & POLY_QUAD) {
                    m = 4;
                }
                normal = (u16 *)(data + n);
                for (c = 0; c < m; c++) {
                    NormalColorCol(&norms[*normal], (CVECTOR *)data, (CVECTOR *)xy);
                    if (POLY_FLAGS(poly) & POLY_COLORS) {
                        data++;
                    }
                    xy += stride * 4;
                    normal++;
                }
            }
            if (src->depth != 0) {
                otz = src->depth;
            }
            if (POLY_FLAGS(poly) & POLY_WINDOW) {
                u8 *first = prim;

                prim = prim + poly->words * 4 + 4;
                ((DR_MODE *)prim)->tag = DRAW_SPAD->plain.tag;
                ((DR_MODE *)prim)->code[0] = DRAW_SPAD->plain.code[0];
                ((DR_MODE *)prim)->code[1] = DRAW_SPAD->plain.code[1];
                AddPrim((s32 *)f->ot + otz, prim);
                setlen(first, poly->words);
                AddPrim((s32 *)f->ot + otz, first);
                prim += sizeof(DR_MODE);
                ((DR_MODE *)prim)->tag = DRAW_SPAD->plain.tag;
                ((DR_MODE *)prim)->code[0] = DRAW_SPAD->plain.code[0];
                ((DR_MODE *)prim)->code[1] = DRAW_SPAD->plain.code[1];
                {
                    s32 *end = (s32 *)poly + poly->len;

                    ((DR_MODE *)prim)->code[1] = end[-1]; /* its texture window */
                }
                *(u8 *)&((DR_MODE *)prim)->code[0] = tpage;
                AddPrim((s32 *)f->ot + otz, prim);
                prim += sizeof(DR_MODE);
            } else {
                setlen(prim, poly->words);
                AddPrim((s32 *)f->ot + otz, prim);
                prim = prim + poly->words * 4 + 4;
            }
        }
    }
done:
    f->unk8 = (s32)prim;
}

void func_801661D4(s32 *p) {
    if (*p >= 0x400) {
        if (*p < 0x1000) {
            *p = (*p >> 3) + 0x380;
        } else {
            *p = (*p >> 8) + 0x570;
        }
    }
}

void func_80166234(LightRec *r, s32 n, MATRIX *m) {
    LightRec *p = r;
    VECTOR v;
    s32 i, color;

    for (i = 0; i < n; i++) {
        color = p->unk0;
        if (p->len >= 3) {
            v.vx = p->unk8.vx;
            v.vy = p->unk8.vy;
            v.vz = p->unk8.vz;
        }
        if (i < 16) {
            D_801C3878->count++;
            D_801C3878->ent[i].unk0 = color;
            D_801C3878->ent[i].unk10 = p->unk6;
            mathMulVec(&m[p->unk7], &v, (VECTOR *)&D_801C3878->ent[i].dir);
        }
        p = (LightRec *)((s32 *)p + p->len);
    }
}

/* number the primitives of a sprite 0 to 7, in turn */
void func_80166340(SpriteSource *source) {
    PrimHead *prim;
    s32 i;

    if (D_801C3624 < 0) {
        D_801C3624 = 0;
    }
    prim = (PrimHead *)source->prims;
    for (i = 0; i < source->count; i++) {
        prim->order = D_801C3624;
        D_801C3624++;
        if (D_801C3624 >= 8) {
            D_801C3624 = 0;
        }
        prim = (PrimHead *)((u32 *)prim + prim->len);
    }
}

INCLUDE_ASM("asm/main/nonmatchings/engine_a", SetLightMatrix);

INCLUDE_ASM("asm/main/nonmatchings/engine_a", SetColorMatrix);

INCLUDE_ASM("asm/main/nonmatchings/engine_a", SetTransMatrix);

INCLUDE_ASM("asm/main/nonmatchings/engine_a", ReadSZfifo3);

INCLUDE_ASM("asm/main/nonmatchings/engine_a", ReadSZfifo4);

INCLUDE_ASM("asm/main/nonmatchings/engine_a", SetBackColor);

INCLUDE_ASM("asm/main/nonmatchings/engine_a", LocalLight);

INCLUDE_ASM("asm/main/nonmatchings/engine_a", DpqColor);

INCLUDE_ASM("asm/main/nonmatchings/engine_a", NormalColor);

INCLUDE_ASM("asm/main/nonmatchings/engine_a", NormalColor3);

INCLUDE_ASM("asm/main/nonmatchings/engine_a", NormalColorDpq);

INCLUDE_ASM("asm/main/nonmatchings/engine_a", NormalColorDpq3);

INCLUDE_ASM("asm/main/nonmatchings/engine_a", NormalColorCol);

INCLUDE_ASM("asm/main/nonmatchings/engine_a", NormalColorCol3);

INCLUDE_ASM("asm/main/nonmatchings/engine_a", ColorDpq);

INCLUDE_ASM("asm/main/nonmatchings/engine_a", ColorCol);

INCLUDE_ASM("asm/main/nonmatchings/engine_a", AverageSZ3);

INCLUDE_ASM("asm/main/nonmatchings/engine_a", AverageSZ4);

INCLUDE_ASM("asm/main/nonmatchings/engine_a", RotTransPers);

INCLUDE_ASM("asm/main/nonmatchings/engine_a", RotTransPers3);

INCLUDE_ASM("asm/main/nonmatchings/engine_a", RotTransPers4);

void func_8016679C(void *ot, void *spad) {
    func_800EFA28((PrimCtx *)ot, (WorldPrim *)spad);
}

void func_801667BC(s32 i) {
    MATRIX zero;
    LightEnv *l = func_8016F210(0);
    View *v;
    RenderFrame *f;
    u32 mode;

    HDP_SPAD->unk3C0 = func_8016CE84();
    v = func_801793C0(i);
    HDP_SPAD->unk3B4.vx = v->unk8.vx;
    HDP_SPAD->unk3B4.vy = v->unk8.vy;
    HDP_SPAD->unk3B4.vz = v->unk8.vz;
    zero.t[0] = 0;
    zero.t[1] = 0;
    zero.t[2] = 0;
    SetRotMatrix((MATRIX *)&v->unk14);
    SetLightMatrix(&l->light);
    SetTransMatrix(&zero);
    SetColorMatrix(&l->color);
    SetBackColor(l->unk0[0], l->unk0[1], l->unk0[2]);
    f = (RenderFrame *)func_80179894(i);
    HDP_SPAD->unk3C7 = 1;
    mode = 0xE1000000;
    if (f->draw.dtd != 0) {
        mode |= 0x200;
    }
    if (f->draw.dfe != 0) {
        mode |= 0x400;
    }
    HDP_SPAD->mode = mode;
}

s32 func_801668B0(s32 fd) {
    fd &= 3;
    return *D_801F2E40[fd]++;
}

s32 func_801668E0(s32 unused, s32 i) {
    i &= 3;
    return --D_801F2E40[i];
}

s32 func_80166908(u8 *buf, char *name) {
    s32 i;

    for (i = 0; i < 4; i++) {
        if (!D_801BC170[i]) {
            D_801BC170[i] = 1;
            D_801F2E50[i] = func_80166D2C((u32)buf, name);
            D_801F2E40[i] = buf;
            buf[D_801F2E50[i]] = 0xFF;
            return i;
        }
    }
    return -1;
}

void func_801669B4(s32 i) {
    D_801BC170[i] = 0;
}

s32 fileioOpenFile(char *name, s32 *size) {
    char path[40];
    u8 param[8];
    u8 result[8];
    u8 failed = 1;
    u8 done = 0;
    u8 mode;
    s32 tries = 0;

    sprintf(path, D_801C3628, name);
    fileioWaitCdSync();
    param[0] = CdlModeSpeed;
    CdControl(CdlGetparam, param, result);
    mode = result[1];
    param[0] = CdlModeSpeed;
    while (!CdControl(CdlSetmode, param, 0)) {
    }
    if (!(mode & CdlModeSpeed)) {
        VSync(3);
    }
    while (!done) {
        if (CdSearchFile(&D_801F2E60, path)) {
            done = 1;
            failed = 0;
        } else if (tries >= 300) {
            done = 1;
        } else {
            tries++;
            VSync(0);
        }
    }
    if (failed) {
        *size = 0;
        return 0;
    }
    *size = D_801F2E60.size;
    do {
        fileioWaitCdSync();
    } while (!CdControl(CdlSetloc, (u_char *)&D_801F2E60, 0));
    return 1;
}

s32 func_80166B20(char *name, s32 *size) {
    return fileioOpenFile(name, size);
}

/* seek (blocking) to byte offset off inside the open file; whence must be 0 */
s32 fileioSeek(s32 fd, s32 off, s32 whence) {
    CdlLOC loc;

    if (whence) {
        return -1;
    }
    CdIntToPos(CdPosToInt(&D_801F2E60.pos) + off / 2048, &loc);
    do {
        fileioWaitCdSync();
    } while (!CdControlB(CdlSeekL, (u_char *)&loc, 0));
    return 1;
}

/* look a file up and seek to it */
s32 fileioSeekToFile(char *name) {
    CdSearchFile(&D_801F2E60, name);
    do {
        fileioWaitCdSync();
    } while (!CdControl(CdlSeekL, (u_char *)&D_801F2E60, 0));
    return 0;
}

s32 fileioReadFile(s32 fd, void *buf, s32 size) {
    u8 result[8];
    s32 ret = 0;
    s32 sectors = (size + 2047) / 2048;
    s32 done = 0;

    for (;;) {
        if (done) {
            goto out;
        }
        func_8015828C(sectors, buf, 0x81);
        CdReadSync(0, result);
        if (result[0] == 0x22) {
            ret = size;
            done = 1;
        } else {
            do {
                fileioWaitCdSync();
            } while (!CdControl(CdlSetloc, (u_char *)&D_801F2E60, 0));
            ret = 0;
        }
    }
out:
    return ret;
}

/* start reading size bytes into buf */
s32 fileioReadFileAsync(s32 fd, void *buf, s32 size) {
    return func_8015828C((size + 2047) / 2048, buf, CdlModeSpeed | CdlModeDA);
}

/* 1 when the asynchronous read is done */
s32 fileioAsyncReadCompleted(void) {
    u_char result[8];

    return CdReadSync(1, result) == 0;
}

s32 func_80166D24(...) {
    return 0;
}

#ifdef NON_MATCHING
s32 func_80166D2C(void *buf, char *name) {
    s32 size = -1;
    s32 fd;

    do {
        fd = fileioOpenFile(name, &size);
        if (fd == -1) {
            fd = 0;
            break;
        }
        {
            s32 n = fileioReadFile(fd, buf, size);
            func_80166D24(fd);
            fd = n;
        }
    } while (size != fd);
    return fd;
}
#else
INCLUDE_ASM("asm/main/nonmatchings/engine_a", func_80166D2C);
#endif

s32 func_80166DC0(void) {
    return 0;
}

void fileioInit(s32 a, s32 b) {
    D_801C3634 = a;
    D_801C3638 = b;
    func_80166E90();
    CdSetDebug(0);
}

s32 func_80166DF8(void) {
    return 1;
}

/* format a file name into buf */
char *fileioFormatName(char *buf, char *name) {
    sprintf(buf, D_801C3630, name);
    return buf;
}

void func_80166E34(void) {
    func_80166E54();
}

s32 func_80166E54(void) {
    return 0x44;
}

/* wait for the CD command to complete */
void fileioWaitCdSync(void) {
    u_char result[8];

    while (CdSync(1, result) != CdlComplete) {
    }
}

INCLUDE_ASM("asm/main/nonmatchings/engine_a", func_80166E90);

INCLUDE_ASM("asm/main/nonmatchings/engine_a", func_80166F14);

INCLUDE_ASM("asm/main/nonmatchings/engine_a", func_80166F3C);

INCLUDE_ASM("asm/main/nonmatchings/engine_a", func_80166F64);

s32 fontStringWidth(s32 font, char *text) {
    FontState *f = &D_801BC180[font];
    s32 w = 0;
    u8 c;

    while ((c = *(u8 *)text) != 0) {
        switch (c) {
        case '\n':
            w = 0;
            break;
        case '\b':
            w--;
            break;
        case '\t':
        case '\r':
            break;
        case ' ':
        default:
            w += f->w + f->unk2;
            break;
        }
        text++;
    }
    return w;
}

s32 fontPrintCenteredXY(s32 font, s32 x, s32 y, char *text) {
    s32 w = fontStringWidth(font, text);

    D_801C363C = x - (w >> 1);
    D_801C363E = y;
    return fontPrint(font, text);
}

void fontSetColor(s32 i, s32 r, s32 g, s32 b) {
    FontSprite *base = D_801BC188;
    FontSprite *s = &base[i];
    s->r = r;
    s->g = g;
    s->b = b;
}

void func_801670B4(s32 font) {
    FontSprite *f = &D_801BC188[font];

    switch (font) {
    case 0:
        f->r = 50;
        f->g = 90;
        f->b = 60;
        break;
    case 1:
        f->r = 50;
        f->g = 90;
        f->b = 60;
        break;
    }
}

void func_80167104(s32 font) {
    FontSprite *f = &D_801BC188[font];

    switch (font) {
    case 0:
        f->r = 62;
        f->g = 230;
        f->b = 46;
        break;
    case 1:
        f->r = 62;
        f->g = 230;
        f->b = 46;
        break;
    }
}

void func_80167154(s32 font) {
    SPRT *s = &D_801BC180[font].sprite;

    switch (font) {
    case 0:
        D_801BC180[0].r = 47;
        D_801BC180[0].g = 82;
        D_801BC180[0].b = 37;
        s->r0 = 47;
        s->g0 = 82;
        s->b0 = 37;
        break;
    case 1:
        D_801BC180[1].r = 62;
        D_801BC180[1].g = 230;
        D_801BC180[1].b = 46;
        s->r0 = 62;
        s->g0 = 230;
        s->b0 = 46;
        break;
    case 2:
        D_801BC180[2].r = 120;
        D_801BC180[2].g = 130;
        D_801BC180[2].b = 160;
        s->r0 = 120;
        s->g0 = 130;
        s->b0 = 160;
        break;
    }
}

void func_80167208(s32 font, u8 v) {
    D_801BC180[font].unk2 = v;
}

void fontPrintXY(s32 font, s32 x, s32 y, char *text) {
    D_801C363C = x;
    D_801C363E = y;
    fontPrint(font, text);
}

static inline void fontRestore(s32 font, FontState *f) {
    f->sprite.r0 = f->r;
    f->sprite.g0 = f->g;
    f->sprite.b0 = f->b;
    if (font == 1) {
        f->unk2 = 1;
    } else if (font == 0 || font == 2) {
        f->unk2 = 3;
    }
    DrawSync(0);
}

s32 fontPrint(s32 font, char *text) {
    FontState *f = &D_801BC180[font];
    u8 c;

    DrawSync(0);
    DrawPrim(f->unk1C);
    while ((c = *(u8 *)text) != 0) {
        switch (c) {
        case '\n':
            D_801C363C = 0;
            D_801C363E += D_801BC180[font].h;
            break;
        case '\r':
            D_801C363E += D_801BC180[font].h;
            break;
        case ' ':
            D_801C363C += f->w + f->unk2;
            break;
        case '\t':
            D_801C363C += f->w + (f->unk2 >> 1);
            break;
        case '\b':
            D_801C363C--;
            break;
        default:
            func_801679F0(&f->sprite, font, c);
            DrawSync(0);
            DrawPrim(&f->sprite);
            break;
        }
        text++;
    }
    fontRestore(font, f);
}

void func_8016740C(s32 font, s16 x, s16 y, u8 c) {
    D_801C363C = x;
    D_801C363E = y;
    func_80167434(font, c);
}

void func_80167434(s32 font, u8 c) {
    FontState *f = &D_801BC180[font];
    u8 ch;

    DrawSync(0);
    DrawPrim(f->unk1C);
    ch = c;
    switch (ch) {
    case '\n':
        D_801C363C = 0;
        D_801C363E += D_801BC180[font].h;
        break;
    case '\r':
        D_801C363E += D_801BC180[font].h;
        break;
    case ' ':
        D_801C363C += f->w + f->unk2;
        break;
    case '\t':
        D_801C363C += f->w + (f->unk2 >> 1);
        break;
    case '\b':
        D_801C363C--;
        break;
    default:
        func_801679F0(&f->sprite, font, ch);
        DrawSync(0);
        DrawPrim(&f->sprite);
        break;
    }
    fontRestore(font, f);
}

s32 func_801675F4(s32 font, s32 x, s32 y, char *text, TextPrims *t) {
    D_801C363C = x;
    D_801C363E = y;
    return func_80167698(font, text, t);
}

s32 func_80167620(s32 font, s32 x, s32 y, char *text, TextPrims *t) {
    s32 w = fontStringWidth(font, text);

    D_801C363C = x - (w >> 1);
    D_801C363E = y;
    return func_80167698(font, text, t);
}

s32 func_80167698(s32 font, char *text, TextPrims *t) {
    FontState *f = &D_801BC180[font];
    u8 *prim = t->prim;
    u8 c;

    while ((c = *(u8 *)text) != 0) {
        switch (c) {
        case '\n':
            D_801C363C = 0;
        case '\r':
            D_801C363E += f->h;
            break;
        case ' ':
            D_801C363C += f->w + f->unk2;
            break;
        case '\t':
            D_801C363C += f->w + (f->unk2 >> 1);
            break;
        case '\b':
            D_801C363C--;
            break;
        default:
            memCopyWords((s32 *)prim, (s32 *)&f->sprite, 5);
            func_801679F0((SPRT *)prim, font, c);
            AddPrim(t->ot, prim);
            prim += 20;
            break;
        }
        text++;
    }
    f->sprite.r0 = f->r;
    f->sprite.g0 = f->g;
    f->sprite.b0 = f->b;
    memCopyWords((s32 *)prim, (s32 *)f->unk1C, 3);
    AddPrim(t->ot, prim);
    t->prim = prim + 12;
}

void func_80167844(void *buf, char *name) {
    GsIMAGE tim;
    RECT rc;
    FontState *p;
    FontState *f;
    s32 i = 0;
    u16 clut;

    D_801C363C = 0;
    D_801C363E = 0;
    p = D_801BC180;
    p->unk2 = 3;
    p->w = 8;
    p->h = 13;
    p->cellW = 8;
    p->v0 = 0;
    p++;
    p->unk2 = 1;
    p->w = 5;
    p->h = 8;
    p->cellW = 8;
    p->v0 = 26;
    p++;
    p->unk2 = 3;
    p->w = 8;
    p->h = 13;
    p->cellW = 8;
    p->v0 = 42;
    if (name != 0) {
        func_80166D2C(buf, name);
    }
    GsGetTimInfo((u_long *)buf + 1, &tim);
    rc.x = 960;
    rc.y = 256;
    rc.w = tim.pw;
    rc.h = tim.ph;
    LoadImage(&rc, tim.pixel);
    clut = 0;
    if (tim.clut != 0) {
        clut = Load4BitClut(tim.clut, 960, 319);
    }
    do {
        s32 w, h;
        u16 page;

        f = &D_801BC180[i];
        f->sprite.clut = clut;
        setSprt(&f->sprite);
        func_80167154(i);
        w = D_801BC180[i].w;
        h = D_801BC180[i].h;
        setUV0(&f->sprite, 0, 0);
        setWH(&f->sprite, w, h);
        func_8015B7B4(&f->sprite, 0);
        setSemiTrans(&f->sprite, 1);
        page = GetTPage(tim.pmode, 0, rc.x, rc.y);
        setDrawTPage((DR_TPAGE *)f->unk1C, 0, 0, page);
        i++;
    } while (i < 3);
    DrawSync(0);
}

/* place the sprite of a character at the cursor */
void func_801679F0(SPRT *s, s32 font, u8 c) {
    FontState *f = &D_801BC180[font];
    s32 n, row, col;
    s16 x;

    if (c >= 'a' && c <= 'z') {
        c -= 0x20;
    }
    n = c - 0x21;
    row = n >> 5;
    col = n - row * 32;
    s->u0 = f->cellW * col;
    s->v0 = f->v0 + f->h * row;
    x = D_801C363C;
    s->x0 = x;
    s->y0 = D_801C363E;
    D_801C363C = x + (f->w + f->unk2);
}

/* upload a 16-colour CLUT to (x, y) */
u16 Load4BitClut(u_long *clut, s32 x, s32 y) {
    RECT r;

    r.x = x;
    r.y = y;
    r.w = 16;
    r.h = 1;
    LoadImage(&r, clut);
    DrawSync(0);
    return func_8015B5E8(x, y);
}

/* upload one VRAM line of w pixels */
void gpuLoadImageLine(void *p, s32 x, s32 y, s32 w) {
    RECT r;

    r.x = x;
    r.y = y;
    r.w = w;
    r.h = 1;
    LoadImage(&r, p);
    DrawSync(0);
}

/* read one VRAM line of w pixels back */
void gpuStoreImageLine(void *p, s32 x, s32 y, s32 w) {
    RECT r;

    r.x = x;
    r.y = y;
    r.w = w;
    r.h = 1;
    StoreImage(&r, p);
    DrawSync(0);
}

#define UV_MAX(a, b) ((a) < (b) ? (b) : (a))

/* the box around the texture coordinates of a four-cornered primitive */
void grutilsUvBounds(u8 *uv, u16 *x0, u16 *y0, u16 *x1, u16 *y1) {
    s32 right, bottom;

    *x0 = uv[0];
    *y0 = uv[1];
    right = uv[0];
    bottom = uv[1];
    *x0 = MIN(*x0, uv[4]);
    *y0 = MIN(*y0, uv[5]);
    right = UV_MAX(right, uv[4]);
    bottom = UV_MAX(bottom, uv[5]);
    *x0 = MIN(*x0, uv[8]);
    *y0 = MIN(*y0, uv[9]);
    right = UV_MAX(right, uv[8]);
    bottom = UV_MAX(bottom, uv[9]);
    *x0 = MIN(*x0, uv[10]);
    *y0 = MIN(*y0, uv[11]);
    right = UV_MAX(right, uv[10]);
    bottom = UV_MAX(bottom, uv[11]);
    *x1 = right - *x0;
    *y1 = bottom - *y0;
}

static inline s32 spriteSourceClamp(SpriteSource *source, s32 n) {
    if (n >= source->count) {
        return source->count;
    }
    return n;
}

s32 grutilsParseSpriteRects(SpriteSource *source, SpriteRect *rec, s32 requested) {
    u8 *prim;
    u8 *points;
    s32 i;
    s32 unused;
    u16 bounds[4];

    if (!source || (source->kind & 0xF) != 0) {
        return 0;
    }
    unused = source->unk4;
    prim = source->prims;
    requested = spriteSourceClamp(source, requested);
    for (i = 0; i < requested; i++) {
        points = prim + 12;
        *(u32 *)&rec->r = *(u32 *)(prim + 0x18);
        grutilsUvBounds(points, &bounds[0], &bounds[1], &bounds[2], &bounds[3]);
        rec->u = bounds[0];
        rec->v = bounds[1];
        rec->w = bounds[2];
        rec->h = bounds[3];
        rec->clut = *(u16 *)(points + 2);
        rec->tpage = *(u16 *)(points + 6);
        prim += (prim[1] >> 4) * 4;
        rec++;
    }
    return requested;
}

/* sprite rectangles; their extents include the last pixel */
s32 grutilsParse2DSprite(SpriteSource *source, SpriteRect *rec, s32 requested) {
    s32 count = grutilsParseSpriteRects(source, rec, requested);
    s32 i;

    for (i = 0; i < count; i++) {
        rec->w += 1;
        rec->h += 1;
        rec++;
    }
    return count;
}

void func_80167F30(s32 n, SPRT *s, SpriteRect *font, u_long *ot) {
    s32 h, t, u;

    if (n < 10) {
        s->u0 = font[n].u;
        s->v0 = font[n].v;
        s->w = font[n].w;
        s->h = font[n].h;
        AddPrim(ot, s);
    } else if (n < 100) {
        s32 u;

        u = n / 10;
        h = n % 10;
        s->u0 = font[u].u;
        s->v0 = font[u].v;
        s->w = font[u].w;
        s->h = font[u].h;
        AddPrim(ot, s);
        s[1].x0 = s->x0 + s->w + 1;
        s[1].u0 = font[h].u;
        s[1].v0 = font[h].v;
        s[1].w = font[h].w;
        s[1].h = font[h].h;
        AddPrim(ot, &s[1]);
    } else {
        if (n >= 1000) {
            n %= 1000;
        }
        u = n % 10;
        t = n % 100 / 10;
        h = n / 100;
        s->u0 = font[h].u;
        s->v0 = font[h].v;
        s->w = font[h].w;
        s->h = font[h].h;
        AddPrim(ot, s);
        s[1].x0 = s->x0 + s->w + 1;
        s[1].u0 = font[t].u;
        s[1].v0 = font[t].v;
        s[1].w = font[t].w;
        s[1].h = font[t].h;
        AddPrim(ot, &s[1]);
        s[2].x0 = s[1].x0 + s[1].w + 1;
        s[2].u0 = font[u].u;
        s[2].v0 = font[u].v;
        s[2].w = font[u].w;
        s[2].h = font[u].h;
        AddPrim(ot, &s[2]);
    }
}

/* a second copy of timIntoVRAM */
void timIntoVRAM2(u_long *tim) {
    RECT rect;
    GsIMAGE img;

    GsGetTimInfo(tim + 1, &img);
    rect.x = img.px;
    rect.y = img.py;
    rect.w = img.pw;
    rect.h = img.ph;
    LoadImage(&rect, img.pixel);
    if ((img.pmode >> 3) & 1) {
        rect.x = img.cx;
        rect.y = img.cy;
        rect.w = img.cw;
        rect.h = img.ch;
        LoadImage(&rect, img.clut);
    }
}

u32 bitmapParseContainer2(u32 *data) {
    u32 size;
    u32 result;
    s32 count;
    s32 i;

    if (data == 0) {
        return 0;
    }
    if (*data != 0x50535854) { /* "TXSP" */
        exit(-1);
    }
    data++;
    if (*data != 0x43) {
        exit(-1);
    }
    data++;
    result = *data++;
    count = *data++;
    data += count;
    size = *data;
    for (i = 0; i < count; i++) {
        data++;
        timIntoVRAM2((u_long *)data);
        data += size >> 2;
        size = *data;
    }
    return result;
}

void func_801683EC(Car *cs, HdpPoints *hp, s32 a, s32 b, s32 c) {
    VECTOR v;
    s32 i;
    s32 n;

    HdpKindFn *kinds;

    HDP_SPAD->unk10.half[1] = D_801C3640;
    D_801C3648[0] = D_801C387C;
    kinds = D_801F3108;
    D_801C3648[1] = (s32)kinds;
    D_801C3648[7] = (s32)func_801793C0(0);
    D_801C3648[8] = (s32)D_801F2E78;
    D_801C3648[40] = (s32)D_801F3148;
    D_801C3648[45] = (s32)D_801F30D8;
    D_801C3648[54] = (s32)func_8016415C();
    n = 0;
    for (i = 0; i < cs->unk48; i++) {
        hp->pts[i].hit = 0;
        mathMulTransVecShort(&cs->mat, &(&cs->unk4C)[i], &v);
        v.vx += cs->pos.vx;
        v.vy += cs->pos.vy;
        v.vz += cs->pos.vz;
        if (func_8016B374(v.vx >> D_801C3640, v.vy >> D_801C3640, v.vz >> D_801C3640)) {
            hp->pts[i].hit = 2;
            n++;
        }
    }
    if (n == cs->unk48) {
        D_801C3648[9] = 1;
    } else {
        D_801C3648[9] = 0;
    }
    D_801C3880 = hp;
    func_80169BB8(cs, hp, a, b, c);
    if (D_801BC204[0] == 1) {
        hdpTestPlane(cs, (s32 *)&cs->pos, hp);
    } else if (D_801BC204[0] == 2) {
        func_80168840(cs, (s32 *)&cs->pos, hp);
    }
}

void func_801685F8(s32 v) {
    D_801BC204[0] = 0;
    D_801C387C = v;
    hdpInitKindTable(D_801F3108);
}

void func_80168628(s32 v) {
    D_801C3640 = v;
}

void func_80168634(s32 v) {
    D_801C3644 = v;
}

/* set the global hit plane */
void hdpSetPlane(s16 *normal, s32 d, u8 unkD, u16 unkE) {
    D_801BC1F8.x = normal[0];
    D_801BC1F8.y = normal[1];
    D_801BC1F8.z = normal[2];
    D_801BC1F8.d = d;
    D_801BC1F8.unkC = 1;
    D_801BC1F8.unkD = unkD;
    D_801BC1F8.unkE = unkE;
}

/* the hit volume is a sphere */
void func_80168678(Vec3 *centre, s32 r, u8 unkD, u16 unkE) {
    D_801BC1F8.cx = centre->vx;
    D_801BC1F8.cy = centre->vy;
    D_801BC1F8.cz = centre->vz;
    D_801BC1F8.r2 = r * r;
    D_801BC1F8.unkD = unkD;
    D_801BC1F8.unkE = unkE;
    D_801BC1F8.unkC = 2;
}

void func_801686BC(void) {
    D_801BC204[0] = 0;
}

/* test the car's hit box corners against the global hit plane */
void hdpTestPlane(Car *car, s32 *pos, HdpPoints *hp) {
    s32 i;
    s32 d;
    VECTOR v;

    for (i = 0; i < car->unk48; i++) {
        if (hp->pts[i].hit == 0) {
            mathMulTransVecShort(&car->mat, &(&car->unk4C)[i], &v);
            v.vx += pos[0];
            v.vy += pos[1];
            v.vz += pos[2];
            d = (v.vx * D_801BC1F8.x + v.vy * D_801BC1F8.y + v.vz * D_801BC1F8.z) / 4096;
            if (d + D_801BC1F8.d > 0) {
                hp->pts[i].hit = 1;
                hp->pts[i].unk14 = 0;
                hp->pts[i].unk1E = D_801BC1F8.unkE;
                hp->pts[i].unk1C = 0;
                hp->pts[i].unk18 = D_801BC1F8.unkD;
                hp->pts[i].nx = D_801BC1F8.x;
                hp->pts[i].ny = D_801BC1F8.y;
                hp->pts[i].nz = D_801BC1F8.z;
                hp->pts[i].depth = d + D_801BC1F8.d;
            }
        }
    }
}

/* the points of a car that a sphere has reached */
void func_80168840(Car *car, s32 *pos, HdpPoints *hp) {
    s32 i;
    s32 d;
    VECTOR v;
    Vec3 u;
    VECTOR n;

    for (i = 0; i < car->unk48; i++) {
        if (hp->pts[i].hit == 0) {
            mathMulTransVecShort(&car->mat, &(&car->unk4C)[i], &v);
            v.vx += pos[0];
            v.vy += pos[1];
            v.vz += pos[2];
            u.vx = v.vx - D_801BC1F8.cx;
            u.vy = v.vy - D_801BC1F8.cy;
            u.vz = v.vz - D_801BC1F8.cz;
            d = u.vx * u.vx + u.vy * u.vy + u.vz * u.vz;
            if (d > D_801BC1F8.r2) {
                hp->pts[i].hit = 1;
                hp->pts[i].unk14 = 0;
                hp->pts[i].unk1E = D_801BC1F8.unkE;
                hp->pts[i].unk1C = 0;
                hp->pts[i].unk18 = D_801BC1F8.unkD;
                VectorNormal((VECTOR *)&u, &n);
                hp->pts[i].nx = n.vx;
                hp->pts[i].ny = n.vy;
                hp->pts[i].nz = n.vz;
                hp->pts[i].depth = SquareRoot0(d) - SquareRoot0(D_801BC1F8.r2);
            }
        }
    }
}

void func_801689D4(ObjRef *a, s32 x, s32 y, s32 z) {
    u16 i;
    Car *cs;

    cs = (Car *)D_801C3648[2];
    for (i = 0; i < (u16)HDP_SPAD->unk10.half[0]; i++) {
        s32 j, d, s;
        VECTOR v, t;
        SVECTOR p, q;
        VECTOR n;

        if (D_801C3880->pts[i].hit == 0) {
            mathMulTransVecShort(&cs->mat, &(&cs->unk4C)[i], &v);
            for (j = 0; j < D_801C3648[10]; j++) {
                t.vx = v.vx;
                t.vy = v.vy;
                t.vz = v.vz;
                mathMulVec(((MATRIX **)D_801F2E78)[j], &t, &v);
            }
            s = D_801C3648[9] - D_801C3640;
            if (s < 0) {
                s = ABS(s);
                v.vx >>= s;
                v.vy >>= s;
                v.vz >>= s;
            } else if (s > 0) {
                v.vx <<= s;
                v.vy <<= s;
                v.vz <<= s;
            }
            v.vx += x;
            v.vy += y;
            v.vz += z;
            if (func_80169F08(a, (Vec3 *)&v, D_801C3648[9], &p, &q)) {
                if (!(((u16 *)*(void **)((u8 *)a + 4))[9] & 1)) {
                    d = ((p.vx * v.vx + p.vy * v.vy + p.vz * v.vz) >> 12) + p.pad;
                    n.vx = p.vx;
                    n.vy = p.vy;
                    n.vz = p.vz;
                } else {
                    d = ((p.vx * v.vx + p.vy * v.vy + p.vz * v.vz) >> 12) + p.pad;
                    n.vx = p.vx;
                    n.vy = p.vy;
                    n.vz = p.vz;
                    if (d >= 0) {
                        d = ((q.vx * v.vx + q.vy * v.vy + q.vz * v.vz) >> 12) + q.pad;
                        n.vx = q.vx;
                        n.vy = q.vy;
                        n.vz = q.vz;
                    }
                }
                if (d < 0) {
                    if (d > -30 << D_801C3648[9]) {
                        D_801C3880->pts[i].hit = 1;
                        D_801C3880->pts[i].unk14 = D_801C3648[43];
                        D_801C3880->pts[i].unk1E = D_801C3648[12];
                        D_801C3880->pts[i].unk1C = D_801C3648[13];
                        D_801C3880->pts[i].unk18 = ((u8 *)a)[0xB];
                        for (j = D_801C3648[10] - 1; j >= 0; j--) {
                            VECTOR w;

                            w.vx = n.vx;
                            w.vy = n.vy;
                            w.vz = n.vz;
                            mathMulTransVec(((MATRIX **)D_801F2E78)[j], &w, &n);
                        }
                        D_801C3880->pts[i].nx = -n.vx;
                        D_801C3880->pts[i].ny = -n.vy;
                        D_801C3880->pts[i].nz = -n.vz;
                        D_801C3880->pts[i].depth = -d;
                    }
                }
            }
        }
    }
}

} /* extern "C" */
