#include "main.h"

extern "C" {

/* this file's own variables: defined here, so reached through $gp */
s32 D_801C3348;
s32 D_801C334C;
s32 D_801C3350;
s32 D_801C37DC;
s32 D_801C37E0;
s32 D_801C37E4;
s8 D_801C37E8;
s8 D_801C37E9;

void func_8012E3AC(void) {
    s32 i;

    D_801C37DC = 0;
    D_801C37E8 = 0;
    D_801C37E9 = 0;
    D_801C37E0 = 0;
    D_801C37E4 = 0;
    for (i = 0; i < 19; i++) {
        D_801CB990[i].word = 2;
    }
    switch (D_801C34EC->unk7D4) {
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
    if (func_8013B69C() >= 2) {
        D_801C3348 >>= 1;
        D_801C334C >>= 1;
    }
    D_801C3350 = 1;
}

void func_8012E484(Obj *o, Vec3 *pos) {
    func_8012E9C0(&D_8018462C[D_801C37DC], o, pos);
    if (*(u16 *)o >> 4 < 404) {
        D_801CBA30[D_801C37E9] = D_801C37DC;
        D_801C37E9++;
    } else {
        D_801CB9E0[D_801C37E8] = D_801C37DC;
        D_801C37E8++;
    }
    D_801C37DC++;
}

INCLUDE_ASM("asm/main/nonmatchings/link_events", func_8012E544);

s32 func_8012E738(Vec3 *pos) {
    s32 r = 0;
    s32 i;

    for (i = 0; i < D_801C37DC; i++) {
        ObjRec18 *o = &D_8018462C[i];

        if ((u8)func_8012EAEC((UCar8 *)o)) {
            if (func_80125094(pos, &o->pos) < 80) {
                r = 1;
                break;
            }
        }
    }
    return r;
}

INCLUDE_ASM("asm/main/nonmatchings/link_events", func_8012E7D4);

void func_8012E9C0(ObjRec18 *r, Obj *o, Vec3 *pos) {
    r->obj = o;
    r->pos.vx = pos->vx;
    r->pos.vy = pos->vy;
    r->pos.vz = pos->vz;
    r->unk4 = D_801CB990[OBJ_TYPE(r->obj) - 400].unk0;
    r->obj->hdr.f.unk2 = func_8012A0B8((U7D0 *)D_801C34F0, 28, (s32 *)r, (s32)&r->pos);
}

static inline Focus *GameFocus(Game *g) {
    return &g->focus;
}

void func_8012EA50(ObjRec18 *r, void *b, void *c, s32 kind) {
    if (kind == 1) {
        s32 i;

        if (func_80124A94(D_801C34EC, GameFocus(D_801C34EC)->unk18, &i)) {
            func_801244FC(D_801C34EC, i);
            r->obj->hdr.f.level = 0;
        }
    } else {
        func_8011BC6C(&r->pos, 0, 4, 5, 0, 0);
    }
}

s32 func_8012EAEC(UCar8 *p) {
    return OBJ_LEVEL(p->unk8) != 0;
}

void func_8012EB08(s32 i) {
    if (func_8013A06C() == 2) {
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

void func_8012EB68(Player *p, Car *cs, s32 who, s32 kind, GamePath *path, s32 e) {

    p->unk7B8 = 1;
    p->unk738 = cs;
    p->unk750 = who;
    p->unk7C0 = kind;
    p->unk7C4 = e;
    p->unk7C8 = func_801233B4(D_801C34EC, e);
    p->unk7D0 = (s16)who;
    p->unk82F = 0;
    p->unk890 = 0;
    if (p->unk7C0 != 0xF0) {
        func_8012A120((s32 **)D_801C34F0, e, (s32 *)p, (s32)&p->unk1E4);
    }
    func_800FF890(PlayerFollower(p), (s32)p->unk738, (s32)path);
    p->unk4 = 0;
    p->unk40 = cs;
    func_80111068((U1122D0 *)p->pad830, p->unk7D0);
    func_80142918((UDEC *)p);
    if (func_8013A06C() == 0) {
        p->unk110 += p->unk110 >> 1;
        if (D_801C34EC->unk7D8 < 3) {
            switch (D_801C34EC->unk12688) {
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
    if (flagC6(D_801C34EC, p->unk7D0)) {
        p->unk1A2 = 33;
        func_80147934(p);
    }
    p->unk7B4 = func_8016BDC0(func_8016BE60(p->unk750));
    if (func_8016BDA8(p->unk7D0) != 0) {
        func_80102E88((U3F4 *)&D_801C34EC->unk6220, func_8016BE60(p->unk750), &p->unk1E4, 0);
        func_801011E4((s32 *)&D_801C34EC->unk6220, func_8016BE60(p->unk750), 6, 0);
        ((U3F4 *)&D_801C34EC->unk6220)->unk3E8[func_8016BE60(p->unk750)] = 0;
    }
    func_8012EEA0(p);
}

} /* extern "C" */
