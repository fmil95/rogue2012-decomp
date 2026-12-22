#include "main.h"

extern "C" {

/* this file's own variables: defined here, so reached through $gp */
s32 D_801C37DC;

INCLUDE_ASM("asm/main/nonmatchings/link_events", func_8012E3AC);

INCLUDE_ASM("asm/main/nonmatchings/link_events", func_8012E484);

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

INCLUDE_ASM("asm/main/nonmatchings/link_events", func_8012EB68);

} /* extern "C" */
