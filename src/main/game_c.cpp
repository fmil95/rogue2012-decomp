#include "main.h"

extern "C" {

INCLUDE_ASM("asm/main/nonmatchings/game_c", func_8013B69C);

void func_8013B6AC(void) {
    func_801F57BC(D_801B2F1C, 2);
}

/* TM2's gameGetLevel calls sessionGetLevel(&sessionSettings) here; Rogue Trip calls into the overlay */
s32 func_8013B6D4(void) {
    return func_801F5794(D_801B2F1C);
}

INCLUDE_ASM("asm/main/nonmatchings/game_c", func_8013B6F8);

INCLUDE_ASM("asm/main/nonmatchings/game_c", func_8013B770);

INCLUDE_ASM("asm/main/nonmatchings/game_c", func_8013B7F8);

INCLUDE_ASM("asm/main/nonmatchings/game_c", func_8013B8AC);

INCLUDE_ASM("asm/main/nonmatchings/game_c", func_8013B928);

INCLUDE_ASM("asm/main/nonmatchings/game_c", func_8013BB4C);

INCLUDE_ASM("asm/main/nonmatchings/game_c", func_8013BDCC);

INCLUDE_ASM("asm/main/nonmatchings/game_c", func_8013BEA8);

INCLUDE_ASM("asm/main/nonmatchings/game_c", func_8013BED8);

INCLUDE_ASM("asm/main/nonmatchings/game_c", func_8013C120);

INCLUDE_ASM("asm/main/nonmatchings/game_c", func_8013C530);

INCLUDE_ASM("asm/main/nonmatchings/game_c", func_8013C568);

INCLUDE_ASM("asm/main/nonmatchings/game_c", func_8013C61C);

INCLUDE_ASM("asm/main/nonmatchings/game_c", func_8013C824);

INCLUDE_ASM("asm/main/nonmatchings/game_c", func_8013C918);

INCLUDE_ASM("asm/main/nonmatchings/game_c", func_8013C958);

INCLUDE_ASM("asm/main/nonmatchings/game_c", func_8013C98C);

INCLUDE_ASM("asm/main/nonmatchings/game_c", func_8013C9C0);

INCLUDE_ASM("asm/main/nonmatchings/game_c", func_8013CAE0);

INCLUDE_ASM("asm/main/nonmatchings/game_c", func_8013CD5C);

INCLUDE_ASM("asm/main/nonmatchings/game_c", func_8013CDD4);

INCLUDE_ASM("asm/main/nonmatchings/game_c", func_8013CEA0);

INCLUDE_ASM("asm/main/nonmatchings/game_c", func_8013CEBC);

INCLUDE_ASM("asm/main/nonmatchings/game_c", func_8013CF68);

INCLUDE_ASM("asm/main/nonmatchings/game_c", func_8013D090);

INCLUDE_ASM("asm/main/nonmatchings/game_c", func_8013D134);

INCLUDE_ASM("asm/main/nonmatchings/game_c", func_8013D7BC);

INCLUDE_ASM("asm/main/nonmatchings/game_c", func_8013DB18);

INCLUDE_ASM("asm/main/nonmatchings/game_c", func_8013DBB4);

INCLUDE_ASM("asm/main/nonmatchings/game_c", func_8013DD50);

INCLUDE_ASM("asm/main/nonmatchings/game_c", func_8013E2D0);

INCLUDE_ASM("asm/main/nonmatchings/game_c", func_8013E560);

INCLUDE_ASM("asm/main/nonmatchings/game_c", func_8013E598);

INCLUDE_ASM("asm/main/nonmatchings/game_c", func_8013E62C);

INCLUDE_ASM("asm/main/nonmatchings/game_c", func_8013E6C8);

INCLUDE_ASM("asm/main/nonmatchings/game_c", func_8013E77C);

INCLUDE_ASM("asm/main/nonmatchings/game_c", func_8013ED18);

INCLUDE_ASM("asm/main/nonmatchings/game_c", func_8013EEFC);

INCLUDE_ASM("asm/main/nonmatchings/game_c", func_8013EF98);

INCLUDE_ASM("asm/main/nonmatchings/game_c", func_8013F050);

INCLUDE_ASM("asm/main/nonmatchings/game_c", func_8013F4DC);

INCLUDE_ASM("asm/main/nonmatchings/game_c", func_8013F810);

INCLUDE_ASM("asm/main/nonmatchings/game_c", func_8013FD30);

INCLUDE_ASM("asm/main/nonmatchings/game_c", func_8013FF74);

UnkB4 *func_8013FFD0(void) {
    s32 i;

    for (i = 0; i < 5; i++) {
        if (D_801B454C[i].unkAC <= 0) {
            return &D_801B454C[i];
        }
    }
    return 0;
}

UnkB4 *func_80140008(s32 i) {
    return &D_801B454C[i];
}

INCLUDE_ASM("asm/main/nonmatchings/game_c", func_8014002C);

INCLUDE_ASM("asm/main/nonmatchings/game_c", func_80140444);

INCLUDE_ASM("asm/main/nonmatchings/game_c", func_80140500);

INCLUDE_ASM("asm/main/nonmatchings/game_c", func_80140564);

INCLUDE_ASM("asm/main/nonmatchings/game_c", func_80140720);

INCLUDE_ASM("asm/main/nonmatchings/game_c", func_80140A84);

INCLUDE_ASM("asm/main/nonmatchings/game_c", func_80140AE0);

INCLUDE_ASM("asm/main/nonmatchings/game_c", func_80140BA4);

INCLUDE_ASM("asm/main/nonmatchings/game_c", func_80140BBC);

INCLUDE_ASM("asm/main/nonmatchings/game_c", func_80140D70);

INCLUDE_ASM("asm/main/nonmatchings/game_c", func_80141270);

INCLUDE_ASM("asm/main/nonmatchings/game_c", func_8014245C);

INCLUDE_ASM("asm/main/nonmatchings/game_c", func_801425C8);

s32 func_801426A0(U350 *p) {
    return p->unk350[func_8013B690(p)];
}

s32 func_801426D0(U350 *p) {
    return p->unk360[func_8013B690(p)];
}

s32 func_80142700(U350 *p) {
    return p->unk370[func_8013B690(p)];
}

INCLUDE_ASM("asm/main/nonmatchings/game_c", func_80142730);

INCLUDE_ASM("asm/main/nonmatchings/game_c", func_80142754);

INCLUDE_ASM("asm/main/nonmatchings/game_c", func_801428A8);

void func_801428E4(U428E4 *p, Vec3 *v) {
    p->unk4 = 1;
    p->pos.vx = v->vx;
    p->pos.vy = v->vy;
    p->pos.vz = v->vz;
}

INCLUDE_ASM("asm/main/nonmatchings/game_c", func_80142918);

INCLUDE_ASM("asm/main/nonmatchings/game_c", func_80142AF8);

INCLUDE_ASM("asm/main/nonmatchings/game_c", func_80144150);

INCLUDE_ASM("asm/main/nonmatchings/game_c", func_801446AC);

INCLUDE_ASM("asm/main/nonmatchings/game_c", func_801446DC);

INCLUDE_ASM("asm/main/nonmatchings/game_c", func_80144BC8);

INCLUDE_ASM("asm/main/nonmatchings/game_c", func_80144EC0);

INCLUDE_ASM("asm/main/nonmatchings/game_c", func_80144EE8);

INCLUDE_ASM("asm/main/nonmatchings/game_c", func_80144FF8);

INCLUDE_ASM("asm/main/nonmatchings/game_c", func_801451E0);

INCLUDE_ASM("asm/main/nonmatchings/game_c", func_80145FDC);

INCLUDE_ASM("asm/main/nonmatchings/game_c", func_80146040);

INCLUDE_ASM("asm/main/nonmatchings/game_c", func_8014645C);

INCLUDE_ASM("asm/main/nonmatchings/game_c", func_8014662C);

INCLUDE_ASM("asm/main/nonmatchings/game_c", func_80146E4C);

INCLUDE_ASM("asm/main/nonmatchings/game_c", func_80146FA4);

INCLUDE_ASM("asm/main/nonmatchings/game_c", func_80147348);

INCLUDE_ASM("asm/main/nonmatchings/game_c", func_801476C0);

void func_80147724(Player *car) {
    func_80147764(car, 180);
    car->unk818 = 0;
}

INCLUDE_ASM("asm/main/nonmatchings/game_c", func_80147750);

INCLUDE_ASM("asm/main/nonmatchings/game_c", func_80147764);

INCLUDE_ASM("asm/main/nonmatchings/game_c", func_80147778);

INCLUDE_ASM("asm/main/nonmatchings/game_c", func_80147784);

INCLUDE_ASM("asm/main/nonmatchings/game_c", func_80147934);

INCLUDE_ASM("asm/main/nonmatchings/game_c", func_801479F0);

INCLUDE_ASM("asm/main/nonmatchings/game_c", func_80147A6C);

INCLUDE_ASM("asm/main/nonmatchings/game_c", func_80147B88);

INCLUDE_ASM("asm/main/nonmatchings/game_c", func_80147D10);

INCLUDE_ASM("asm/main/nonmatchings/game_c", func_80147DD0);

INCLUDE_ASM("asm/main/nonmatchings/game_c", func_801481F0);

INCLUDE_ASM("asm/main/nonmatchings/game_c", func_80148420);

INCLUDE_ASM("asm/main/nonmatchings/game_c", func_80148704);

INCLUDE_ASM("asm/main/nonmatchings/game_c", func_80148A00);

INCLUDE_ASM("asm/main/nonmatchings/game_c", func_80148DB0);

INCLUDE_ASM("asm/main/nonmatchings/game_c", func_801490D4);

INCLUDE_ASM("asm/main/nonmatchings/game_c", func_8014936C);

INCLUDE_ASM("asm/main/nonmatchings/game_c", func_801493A0);

INCLUDE_ASM("asm/main/nonmatchings/game_c", func_80149444);

INCLUDE_ASM("asm/main/nonmatchings/game_c", func_8014945C);

INCLUDE_ASM("asm/main/nonmatchings/game_c", func_80149628);

INCLUDE_ASM("asm/main/nonmatchings/game_c", func_80149950);

INCLUDE_ASM("asm/main/nonmatchings/game_c", func_8014996C);

INCLUDE_ASM("asm/main/nonmatchings/game_c", func_80149BA4);

INCLUDE_ASM("asm/main/nonmatchings/game_c", func_80149D40);

INCLUDE_ASM("asm/main/nonmatchings/game_c", func_80149D84);

INCLUDE_ASM("asm/main/nonmatchings/game_c", func_8014A344);

INCLUDE_ASM("asm/main/nonmatchings/game_c", func_8014A5F8);

INCLUDE_ASM("asm/main/nonmatchings/game_c", func_8014B7BC);

INCLUDE_ASM("asm/main/nonmatchings/game_c", func_8014B7D8);

INCLUDE_ASM("asm/main/nonmatchings/game_c", func_8014B840);

INCLUDE_ASM("asm/main/nonmatchings/game_c", func_8014C2C4);

INCLUDE_ASM("asm/main/nonmatchings/game_c", func_8014C57C);

INCLUDE_ASM("asm/main/nonmatchings/game_c", func_8014C81C);

INCLUDE_ASM("asm/main/nonmatchings/game_c", func_8014CB30);

INCLUDE_ASM("asm/main/nonmatchings/game_c", func_8014D1F8);

INCLUDE_ASM("asm/main/nonmatchings/game_c", func_8014D250);

INCLUDE_ASM("asm/main/nonmatchings/game_c", func_8014D260);

INCLUDE_ASM("asm/main/nonmatchings/game_c", func_8014D2E0);

INCLUDE_ASM("asm/main/nonmatchings/game_c", func_8014D388);

INCLUDE_ASM("asm/main/nonmatchings/game_c", func_8014E81C);

INCLUDE_ASM("asm/main/nonmatchings/game_c", func_8014E9F4);

INCLUDE_ASM("asm/main/nonmatchings/game_c", func_8014EAA8);

INCLUDE_ASM("asm/main/nonmatchings/game_c", func_8014F1BC);

INCLUDE_ASM("asm/main/nonmatchings/game_c", func_8014F214);

INCLUDE_ASM("asm/main/nonmatchings/game_c", func_8014F27C);

INCLUDE_ASM("asm/main/nonmatchings/game_c", func_8014F2CC);

INCLUDE_ASM("asm/main/nonmatchings/game_c", func_8014F35C);

INCLUDE_ASM("asm/main/nonmatchings/game_c", func_8015027C);

INCLUDE_ASM("asm/main/nonmatchings/game_c", func_8015069C);

INCLUDE_ASM("asm/main/nonmatchings/game_c", func_80150710);

INCLUDE_ASM("asm/main/nonmatchings/game_c", func_801507E0);

INCLUDE_ASM("asm/main/nonmatchings/game_c", func_80150BB8);

INCLUDE_ASM("asm/main/nonmatchings/game_c", func_80150E7C);

INCLUDE_ASM("asm/main/nonmatchings/game_c", func_80150E98);

INCLUDE_ASM("asm/main/nonmatchings/game_c", func_80150FE0);

INCLUDE_ASM("asm/main/nonmatchings/game_c", func_8015100C);

INCLUDE_ASM("asm/main/nonmatchings/game_c", func_8015112C);

INCLUDE_ASM("asm/main/nonmatchings/game_c", func_80151864);

INCLUDE_ASM("asm/main/nonmatchings/game_c", func_8015190C);

INCLUDE_ASM("asm/main/nonmatchings/game_c", func_80151944);

INCLUDE_ASM("asm/main/nonmatchings/game_c", func_80151B60);

INCLUDE_ASM("asm/main/nonmatchings/game_c", func_801520B4);

INCLUDE_ASM("asm/main/nonmatchings/game_c", func_80152404);

INCLUDE_ASM("asm/main/nonmatchings/game_c", func_80152434);

INCLUDE_ASM("asm/main/nonmatchings/game_c", func_801526E4);

INCLUDE_ASM("asm/main/nonmatchings/game_c", func_80152BB4);

INCLUDE_ASM("asm/main/nonmatchings/game_c", func_80152BE4);

INCLUDE_ASM("asm/main/nonmatchings/game_c", func_80152EB0);

INCLUDE_ASM("asm/main/nonmatchings/game_c", func_80153260);

INCLUDE_ASM("asm/main/nonmatchings/game_c", func_801532DC);

INCLUDE_ASM("asm/main/nonmatchings/game_c", func_8015367C);

INCLUDE_ASM("asm/main/nonmatchings/game_c", func_8015378C);

INCLUDE_ASM("asm/main/nonmatchings/game_c", func_801537C0);

INCLUDE_ASM("asm/main/nonmatchings/game_c", func_80153B20);

INCLUDE_ASM("asm/main/nonmatchings/game_c", func_80153CA0);

INCLUDE_ASM("asm/main/nonmatchings/game_c", func_80153DC8);

INCLUDE_ASM("asm/main/nonmatchings/game_c", func_80153E34);

INCLUDE_ASM("asm/main/nonmatchings/game_c", func_80153F38);

INCLUDE_ASM("asm/main/nonmatchings/game_c", func_801544D8);

INCLUDE_ASM("asm/main/nonmatchings/game_c", func_801544FC);

INCLUDE_ASM("asm/main/nonmatchings/game_c", func_8015454C);

INCLUDE_ASM("asm/main/nonmatchings/game_c", func_8015464C);

INCLUDE_ASM("asm/main/nonmatchings/game_c", func_801547DC);

INCLUDE_ASM("asm/main/nonmatchings/game_c", func_801548C8);

INCLUDE_ASM("asm/main/nonmatchings/game_c", func_80154918);

} /* extern "C" */
