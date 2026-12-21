#include "main.h"

extern "C" {

INCLUDE_ASM("asm/main/nonmatchings/link_events", func_8012E3AC);

INCLUDE_ASM("asm/main/nonmatchings/link_events", func_8012E484);

INCLUDE_ASM("asm/main/nonmatchings/link_events", func_8012E544);

INCLUDE_ASM("asm/main/nonmatchings/link_events", func_8012E738);

INCLUDE_ASM("asm/main/nonmatchings/link_events", func_8012E7D4);

INCLUDE_ASM("asm/main/nonmatchings/link_events", func_8012E9C0);

INCLUDE_ASM("asm/main/nonmatchings/link_events", func_8012EA50);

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
