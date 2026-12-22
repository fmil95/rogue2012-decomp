#include "objects.h"
#include "camera.h"
#include "car.h"
#include "debris.h"
#include "engine_a.h"
#include "engine_anim.h"
#include "engine_b.h"
#include "engine_c.h"
#include "engine_font.h"
#include "engine_hit.h"
#include "engine_interp.h"
#include "engine_math.h"
#include "engine_render.h"
#include "game_a.h"
#include "game_b.h"
#include "game_c.h"
#include "game_main.h"
#include "game_mode.h"
#include "hud.h"
#include "link_events.h"
#include "link_packet.h"
#include "overlay.h"
#include "particles.h"
#include "path.h"
#include "player.h"
#include "timer.h"
#include "traps.h"
#include "view.h"
#include "wheels.h"
#include "world.h"

extern "C"
{

u_long D_801C32B0 = 0x80008000;

Rec32 D_80180D30[180];
u_long D_801C32B4;
s32 D_801C32B8;
s32 D_801C32BC;

static s32 D_801C3780;
static s32 D_801C3784;

void func_8011425C(s32 a, s32 b)
{
    s32 *p;
    s32 *q;
    s32 n, i, v;

    p = (s32 *)PSX_RAM(0x800201D0);
    v = *p;
    p = (s32 *)PSX_RAM(0x800201D4);
    v = *p;
    p = (s32 *)PSX_RAM(0x800201D8);
    if (a)
    {
        v = *p;
    }
    p = (s32 *)PSX_RAM(0x800201DC);
    v = *p;
    p = (s32 *)PSX_RAM(0x800201E0);
    func_8016CE78(*p);
    D_801C3780 = *p;
    p = (s32 *)PSX_RAM(0x800201E4);
    q = (s32 *)*p;
    p = (s32 *)PSX_RAM(0x800201EC);
    func_8016B1F0((s32 *)*p);
    n = *q++;
    for (i = 0; i < n; i++)
    {
        if (*q != 0)
        {
            func_801643F8((Obj *)*q, D_801C3780, b ? (void (*)(...))func_801143B0 : (void (*)(...))func_801143B8);
        }
        q++;
    }
}

/* a coordinate system for a model, added to the active list */
Car *dbInitCsForAModel(Obj *model)
{
    Car *cs = csAlloc();

    func_80164168(cs);
    func_80164274(cs, model);
    return cs;
}

void func_801143B0(void)
{
}

static inline void *blk284(Game *g, s32 i)
{
    return &g->lanes[i];
}

static inline void *blk64(Game *g, s32 i)
{
    return (u8 *)&g->unk11EB8[i];
}

static inline void *blk112(Game *g, s32 i)
{
    return g->unk11D50[i];
}

static inline void *blk32(Game *g, s32 i)
{
    return g->unk11E30[i];
}

static inline void setup_179(AnimPlayer *p, Obj *rec, s32 f)
{
    func_801798E0((s32 *)p, (s32)rec);
    func_80179BC0(p, f);
}

static inline void *blk100_515(Game *g, s32 k)
{
    return &g->unk1191C[k - 515];
}

static inline void *blk100_518(Game *g, s32 k)
{
    return &g->unk1191C[k - 518];
}

void func_801143B8(s32 kind, Obj *rec, s32 unused, s32 arg)
{
    Car *o;
    s32 slot;
    Game *p;

    if ((u32)(kind - 16) < 272)
    {
        if ((kind & 0xF) == 0)
        {
            o = dbInitCsForAModel(rec);
            slot = func_8012A0B8((U7D0 *)D_801C34F0, 1, 0, (s32)&o->pos.vx);
            rec->hdr.f.unk2 = slot;
            func_801215DC(D_801C34EC, o, kind, slot);
            func_80127284(kind, D_801C3784, (s32)o);
            if (kind == 80)
            {
                o = dbInitCsForAModel(rec);
                func_80150FE0((U17DC *)D_801C34EC->unk496C, o, D_801C3784);
                o->unkC = 0;
                o->unkD = 0;
                o->unk48 = 3;
                o->unk4C.vx = -56;
                o->unk4C.vy = 104;
                o->unk4C.vz = 0;
                o->unk54.vx = 0;
                o->unk54.vy = 144;
                o->unk54.vz = 0;
                o->unk5C.vx = 56;
                o->unk5C.vy = 104;
                o->unk5C.vz = 0;
                rec->hdr.f.unk2 = slot;
            }
        }
        else if ((kind & 0xF) < 14)
        {
            func_800FD6E0(kind, rec, D_801C3784);
        }
        else
        {
            func_80127DC4(kind, D_801C3784, (SpriteObj *)rec);
        }
    }
    else if ((u32)(kind - 300) < 100)
    {
        if (D_801C34EC->unk7D8 < 3 && func_8013A06C() == 0)
        {
            func_80119F04(D_801C34EC->unk10A60, rec, kind, (void *)arg);
        }
        else if (D_801C34EC->unk127E5 != 0 && (u32)(kind - 380) < 3)
        {
            func_80119F04(D_801C34EC->unk10A60, rec, kind, (void *)arg);
        }
    }
    else if ((u32)(kind - 400) < 19)
    {
        func_8012E484(rec, (Vec3 *)arg);
    }
    else if ((u32)(kind - 501) < 14)
    {
        func_8011A1F8(rec, (void *)arg);
    }
    else if ((u32)(kind - 900) < 62)
    {
        func_8011B4F0(kind - 900, (SpriteSource *)rec);
    }
    else if ((u32)(kind - 430) < 18)
    {
        func_8011B57C(kind, (SpriteObj *)rec);
    }
    else if ((u32)(kind - 1107) < 6)
    {
        func_80176DD8(kind - 1107, (Interp *)rec);
    }
    else if ((u32)(kind - 3000) < 9)
    {
        func_80163A60((ClutSrc *)rec, kind - 3000);
    }
    else if ((u32)(kind - 1140) < 27)
    {
        func_8013E598(rec);
    }
    else if ((u32)(kind - 681) < 18)
    {
        if (kind == 684 && rec->hdr.f.unk2 != 0)
        {
            func_801F54B4(rec);
        }
        else
        {
            func_801F56F8(rec, arg);
        }
    }
    else
    {
        switch (kind)
        {
        case 1:
            func_801793E4((s32)rec);
            break;
        case 2:
            o = csAlloc();
            func_80164274(o, rec);
            func_80179454(o, func_80133040());
            o->unkD = 0;
            break;
        case 5:
            func_801787CC((s32)rec);
            break;
        case 4000:
            func_8016FF8C(rec, 0);
            break;
        case 4009:
            func_8016FF8C(rec, 1);
            break;
        CASE_2(4020):
            func_80127148(kind - 4020, (SpriteSource *)rec);
            break;
        case 700:
            func_80149D40((U17DC *)D_801C34EC->unk496C, 0, (s32)rec, 0);
            break;
        case 701:
            func_80149D40((U17DC *)D_801C34EC->unk496C, 1, (s32)rec, 0);
            break;
        case 702:
            func_80149D40((U17DC *)D_801C34EC->unk496C, 2, (s32)rec, 0);
            break;
        case 703:
            func_80149D40((U17DC *)D_801C34EC->unk496C, 3, (s32)rec, 0);
            break;
        case 704:
            func_80149D40((U17DC *)D_801C34EC->unk496C, 4, (s32)rec, 0);
            break;
        case 705:
            func_80149D40((U17DC *)D_801C34EC->unk496C, 5, (s32)rec, 0);
            break;
        case 706:
            func_80149D40((U17DC *)D_801C34EC->unk496C, 6, (s32)rec, 0);
            break;
        case 707:
            func_80149D40((U17DC *)D_801C34EC->unk496C, 7, (s32)rec, 0);
            break;
        case 708:
            func_80149D40((U17DC *)D_801C34EC->unk496C, 8, (s32)rec, 0);
            func_80149D40((U17DC *)D_801C34EC->unk496C, 25, (s32)rec, 0);
            break;
        case 709:
            func_801544D8((U17DC *)D_801C34EC->unk496C, dbInitCsForAModel(rec));
            break;
        case 710:
            func_80149D40((U17DC *)D_801C34EC->unk496C, 10, (s32)rec, 0);
            break;
        case 711:
            func_80149D40((U17DC *)D_801C34EC->unk496C, 11, (s32)rec, 0);
            break;
        case 713:
            func_80149D40((U17DC *)D_801C34EC->unk496C, 24, (s32)rec, 0);
            break;
        case 714:
            func_80149D40((U17DC *)D_801C34EC->unk496C, 26, (s32)rec, 0);
            break;
        case 715:
            func_80149D40((U17DC *)D_801C34EC->unk496C, 23, (s32)rec, 0);
            break;
        case 750:
            func_80149D40((U17DC *)D_801C34EC->unk496C, 0, (s32)rec, 1);
            break;
        case 751:
            func_80149D40((U17DC *)D_801C34EC->unk496C, 1, (s32)rec, 1);
            break;
        case 752:
            func_80149D40((U17DC *)D_801C34EC->unk496C, 2, (s32)rec, 1);
            break;
        case 753:
            break;
        case 754:
            func_80149D40((U17DC *)D_801C34EC->unk496C, 4, (s32)rec, 1);
            break;
        case 755:
            func_80149D40((U17DC *)D_801C34EC->unk496C, 5, (s32)rec, 1);
            break;
        case 756:
            func_80149D40((U17DC *)D_801C34EC->unk496C, 6, (s32)rec, 1);
            break;
        case 757:
            func_80149D40((U17DC *)D_801C34EC->unk496C, 7, (s32)rec, 1);
            break;
        case 758:
            func_80149D40((U17DC *)D_801C34EC->unk496C, 8, (s32)rec, 1);
            break;
        case 759:
            func_80149D40((U17DC *)D_801C34EC->unk496C, 8, (s32)rec, 2);
            break;
        case 1100:
            func_80129780((Marker *)&D_801C34EC->unk12380[rec->hdr.f.unk2], (Vec3 *)arg);
            rec->hdr.f.unk2 = 0;
            break;
        case 1101:
            break;
        case 1130:
            func_801428E4((U428E4 *)((u8 *)D_801C34EC + 0x123F4), (Vec3 *)arg);
            break;
        case 1120:
            func_80125AC4(D_801C34EC, dbInitCsForAModel(rec));
            break;
        case 1121:
            func_80125AE4(D_801C34EC, (s32)rec);
            break;
        case 1106:
            *(void **)((u8 *)D_801C34EC + 0x496C) = (void *)rec;
            break;
        case 712:
            p = D_801C34EC;
            switch (rec->hdr.f.unk2)
            {
            case 0:
                *(void **)((u8 *)p + 0x4970) = (void *)rec;
                break;
            case 1:
                *(void **)((u8 *)p + 0x4974) = (void *)rec;
                break;
            default:
                *(void **)((u8 *)p + 0x4978) = (void *)rec;
                break;
            }
            rec->hdr.f.unk2 = 0;
            break;
        CASE_3(515):
            func_801F7144(blk100_515(D_801C34EC, kind), rec);
            break;
        CASE_3(518):
            o = dbInitCsForAModel(rec);
            func_801F71B0(blk100_518(D_801C34EC, kind), o);
            break;
        case 527:
            func_801F6B3C(D_801C34EC->unk11A48, rec);
            break;
        case 521:
            func_801F6548(D_801C34EC->unk12170, dbInitCsForAModel(rec));
            break;
        case 522:
            func_801F64F0(D_801C34EC->unk12170, rec);
            break;
        case 523:
            func_801F6530(D_801C34EC->unk12170, rec);
            break;
        case 525:
            func_801F5490(D_801C34EC->unk121A0, rec);
            break;
        case 524:
            func_801F54DC(D_801C34EC->unk121A0, dbInitCsForAModel(rec));
            break;
        case 526:
            func_801F54D0(D_801C34EC->unk121A0, rec);
            break;
        case 554:
            if (func_8013B69C() == 1)
            {
                func_801F5F9C(&D_801C34EC->lanes[1], dbInitCsForAModel(rec));
            }
            break;
        case 555:
            func_801F5F9C(D_801C34EC->lanes, dbInitCsForAModel(rec));
            if (func_8013B69C() == 1)
            {
                func_801F5F9C(&D_801C34EC->lanes[2], dbInitCsForAModel(rec));
                func_801F5F9C(&D_801C34EC->lanes[3], dbInitCsForAModel(rec));
            }
            break;
        case 556:
        case 560:
        case 564:
        case 568:
            if (func_8013B69C() == 1 || kind == 556)
            {
                o = dbInitCsForAModel(rec);
                func_801F5F18(blk284(D_801C34EC, (kind - 556) >> 2), o);
            }
            break;
        case 557:
        case 561:
        case 565:
        case 569:
            if (func_8013B69C() == 1 || kind == 557)
            {
                o = dbInitCsForAModel(rec);
                func_801F5FC0(blk284(D_801C34EC, (kind - 557) >> 2), o);
            }
            break;
        case 558:
        case 562:
        case 566:
        case 570:
            if (func_8013B69C() == 1 || kind == 558)
            {
                o = dbInitCsForAModel(rec);
                func_801F5FD8(blk284(D_801C34EC, (kind - 558) >> 2), o);
            }
            break;
        case 559:
        case 563:
        case 567:
        case 571:
            if (func_8013B69C() == 1 || kind == 559)
            {
                func_801F5FF0(blk284(D_801C34EC, (kind - 559) >> 2), rec);
            }
            break;
        case 583:
            func_801F5ECC(D_801C34EC->unk11870, dbInitCsForAModel(rec));
            break;
        case 584:
            func_801F5578(D_801C34EC->unk118E4, dbInitCsForAModel(rec));
            break;
        case 580:
            func_801F8610(D_801C34EC->unk117DC, dbInitCsForAModel(rec));
            break;
        case 581:
            func_801F86C4(D_801C34EC->unk117DC, dbInitCsForAModel(rec));
            break;
        case 582:
            func_801F8778(D_801C34EC->unk117DC, rec);
            break;
        case 585:
            func_801F9AA0(D_801C34EC->unk11A54, dbInitCsForAModel(rec));
            break;
        case 586:
            func_801F9B10(D_801C34EC->unk11A54, dbInitCsForAModel(rec));
            break;
        case 587:
            func_801F9B90(D_801C34EC->unk11A54, dbInitCsForAModel(rec));
            break;
        case 588:
            func_801F9C0C(D_801C34EC->unk11A54, dbInitCsForAModel(rec));
            break;
        case 589:
            func_801F9C7C(D_801C34EC->unk11A54, rec);
            break;
        case 590:
            func_801F9CD8(D_801C34EC->unk11A54, rec);
            break;
        case 591:
            func_801F9D34(D_801C34EC->unk11A54, rec);
            break;
        case 592:
            func_801F5500(D_801C34EC->unk11AC0, rec);
            break;
        case 593:
            ((void (*)(void *, Vec3 *))func_801F556C)(D_801C34EC->unk11AC0, (Vec3 *)dbInitCsForAModel(rec));
            break;
        case 595:
            if (func_8013B69C() == 1)
            {
                func_801F76A0(D_801C34EC->unk11B1C, rec);
            }
            break;
        case 597:
            func_801F6DC4(D_801C34EC->unk11ADC, rec);
            break;
        case 598:
            func_801F6E04(D_801C34EC->unk11ADC, rec);
            break;
        case 599:
            func_801F6E10(D_801C34EC->unk11ADC, rec);
            break;
        case 600:
            func_801F5E5C(D_801C34EC->unk11B70, dbInitCsForAModel(rec));
            break;
        case 601:
            func_801F5EC4(D_801C34EC->unk11B70, rec);
            break;
        case 602:
            func_801F5ED0(D_801C34EC->unk11B70, rec);
            break;
        case 603:
            func_801F5EF8(D_801C34EC->unk11B70, rec);
            break;
        case 604:
            func_801F5F20(D_801C34EC->unk11B70, dbInitCsForAModel(rec));
            break;
        CASE_3(622):
            func_801F6804(D_801C34EC->unk11C24, rec, kind - 622);
            break;
        case 626:
            func_801F6818(D_801C34EC->unk11C24, rec);
            break;
        case 627:
            func_801F6824(D_801C34EC->unk11C24, dbInitCsForAModel(rec));
            break;
        case 628:
            func_801F6848(D_801C34EC->unk11C24, rec);
            break;
        case 630:
            func_801F5C78(D_801C34EC->unk11C6C[rec->hdr.f.unk2], dbInitCsForAModel(rec));
            break;
        case 635:
            func_8011B8DC((Unk3798 *)rec);
            break;
        case 637:
            func_801F54B8(D_801C34EC->unk11CE4, rec);
            break;
        case 636:
            func_801F54C4(D_801C34EC->unk11CE4, dbInitCsForAModel(rec));
            break;
        case 639:
            func_801F76D8((u8 *)D_801C34EC + 0x11D28, rec);
            break;
        case 638:
            func_801F76F0((u8 *)D_801C34EC + 0x11D28, rec);
            break;
        case 634:
            func_801F771C((u8 *)D_801C34EC + 0x11D28, rec);
            break;
        CASE_2(641):
            o = dbInitCsForAModel(rec);
            func_801F557C(blk112(D_801C34EC, kind - 641), o);
            break;
        case 644:
            func_801F5D9C(blk32(D_801C34EC, rec->hdr.f.unk2 - 1), rec);
            break;
        case 645:
            func_801F5DDC(blk32(D_801C34EC, rec->hdr.f.unk2 - 1), rec);
            break;
        case 650:
            func_801F59C8(D_801C34EC->unk11E90, rec);
            break;
        case 651:
            func_801F5A34(D_801C34EC->unk11E90, dbInitCsForAModel(rec));
            break;
        case 655:
            func_801F54C0(D_801C34EC->unk11EA4, rec);
            break;
        case 656:
            func_801F552C(D_801C34EC->unk11EA4, dbInitCsForAModel(rec));
            break;
        case 657:
        case 662:
        case 667:
        case 672:
            func_801FB510(blk64(D_801C34EC, (kind - 657) / 5), rec);
            break;
        case 658:
        case 663:
        case 668:
        case 673:
            func_801FB550(blk64(D_801C34EC, (kind - 658) / 5), rec);
            break;
        case 659:
        case 664:
        case 669:
        case 674:
            func_801FB598(blk64(D_801C34EC, (kind - 659) / 5), rec);
            break;
        case 660:
        case 665:
        case 670:
        case 675:
            func_801FB5E0(blk64(D_801C34EC, (kind - 660) / 5), rec);
            break;
        case 661:
        case 666:
        case 671:
        case 676:
            func_801FB628(blk64(D_801C34EC, (kind - 661) / 5), rec);
            break;
        case 677:
            func_801FAB5C(D_801C34EC->unk11FB8[rec->hdr.f.unk2], rec);
            break;
        case 678:
            func_801FAB68(D_801C34EC->unk11FB8[rec->hdr.f.unk2], dbInitCsForAModel(rec));
            break;
        case 530:
            if (rec->hdr.f.unk2 == 0)
            {
                o = dbInitCsForAModel(rec);
                func_801F58A8(D_801C34EC->unk10FF4, o);
                func_80127284(530, D_801C3784, (s32)o);
            }
            else
            {
                func_801F599C(D_801C34EC->unk10FF4, rec);
            }
            break;
        CASE_4(531):
            func_80127DC4(kind, D_801C3784, (SpriteObj *)rec);
            break;
        CASE_5(4060):
            func_801F8138(rec, kind);
            break;
        case 4070:
            func_801F8234(rec);
            break;
        case 1301:
            func_8010938C((Hud *)&D_801C34EC->unk6220, (SpriteSource *)rec);
            break;
        case 1302:
            func_80109544((Hud *)&D_801C34EC->unk6220, (SpriteSource *)rec);
            break;
        case 1303:
            func_80109680((Hud *)&D_801C34EC->unk6220, (SpriteSource *)rec);
            break;
        case 1304:
            func_80109AEC((Hud *)&D_801C34EC->unk6220, (SpriteSource *)rec);
            break;
        case 1305:
            func_80109C40((Hud *)&D_801C34EC->unk6220, (SpriteSource *)rec);
            break;
        case 1307:
            func_80109F94((Hud *)&D_801C34EC->unk6220, (SpriteSource *)rec);
            break;
        case 1308:
            func_8010A208((Hud *)&D_801C34EC->unk6220, (SpriteSource *)rec);
            break;
        case 1309:
            func_8010A3B0((Hud *)&D_801C34EC->unk6220, (SpriteSource *)rec);
            break;
        case 1310:
            func_8010A558((Hud *)&D_801C34EC->unk6220, (SpriteSource *)rec);
            break;
        case 1311:
            func_8010A704((Hud *)&D_801C34EC->unk6220, (SpriteSource *)rec);
            break;
        case 1312:
            func_8010A888((Hud *)&D_801C34EC->unk6220, (SpriteSource *)rec);
            break;
        case 1314:
            func_8010AA84((Hud *)&D_801C34EC->unk6220, (SpriteSource *)rec);
            break;
        case 1315:
            func_8010ACF8((Hud *)&D_801C34EC->unk6220, (SpriteSource *)rec);
            break;
        case 1316:
            func_8010AED0((Hud *)&D_801C34EC->unk6220, (SpriteSource *)rec);
            break;
        case 1317:
            func_8010B048((Hud *)&D_801C34EC->unk6220, (SpriteSource *)rec);
            break;
        case 1318:
            func_8010B1CC((Hud *)&D_801C34EC->unk6220, (SpriteSource *)rec);
            break;
        case 1319:
            func_8010B344((Hud *)&D_801C34EC->unk6220, (SpriteSource *)rec);
            break;
        case 800:
            func_800FDDC8((U2 *)rec);
            break;
        case 1201:
            setup_179((AnimPlayer *)((u8 *)D_801C34EC + 0x11154), rec, 0);
            break;
        case 1200:
            setup_179((AnimPlayer *)&D_801C34EC->unk10DE4, rec, 1);
            break;
        }
    }
}

void func_801161F8(s32 v)
{
    D_801C3784 = v;
}

#ifdef NON_MATCHING
/* puts a computer-driven car on its path, sized and tuned for the kind of vehicle it is */
void func_80116204(Camera *cam, Car *cs, GamePath *path, s32 kind, s32 id, s32 node)
{
    s32 dist;

    cam->unk2C0 = kind;
    cam->unk0 = 1;
    cam->unk4 = 3;
    cam->unk54 = 15;
    cam->unk30B = 1;
    cam->unk30C = 1;
    cam->unk311 = 0;
    cam->unk313 = 0;
    cam->unk2A8 = 0;
    cam->unk30D = 0;
    cam->unk268 = 0;
    cam->unk2D4 = 100;
    cam->unk2FE = 0;
    cam->unk314 = 0;
    cam->unk278 = 0;
    cam->unk298 = 0;
    cam->unk29C = 0;
    cam->unk2A0 = 0;
    cam->unk2BC = 80;
    cam->unk30A = 0;
    cam->unk300 = 0;
    cam->unk2D8 = 0;
    cam->unk306 = 0;
    cam->unk2C4 = id;
    ((Node *)cs->obj)->unk2 = cam->unk2C4;
    cam->unk270 = 20;
    cam->unk28C = 50;
    cam->unk290 = 5;
    switch (cam->unk2C0)
    {
    case 303:
        cam->unk2E8 = 96;
        cam->unk2EA = 112;
        cam->unk2EC = -88;
        cam->unk2E4 = 56;
        cam->unk2E6 = -24;
        cam->unk27C = (rand() & 5) + 33;
        cam->unk2CC = 40;
        cam->unk2E2 = 15;
        cam->unk30C = 0;
        cam->unk30B = 0;
        break;
    case 310:
        cam->unk2E8 = 32;
        cam->unk2EA = 32;
        cam->unk2EC = -32;
        cam->unk2E4 = 32;
        cam->unk2E6 = -24;
        cam->unk27C = (rand() & 5) + 13;
        cam->unk2CC = 5;
        cam->unk2E2 = 18;
        cam->unk270 = 15;
        break;
    case 320:
    case 330:
    case 340:
        cam->unk4 = 3;
        cam->unk54 = 15;
        cam->unk2E8 = 64;
        cam->unk2EA = 64;
        cam->unk2EC = -96;
        cam->unk2E4 = 32;
        cam->unk2E6 = -24;
        cam->unk27C = 60;
        cam->unk2CC = 80;
        cam->unk2E2 = 6;
        break;
    case 336:
        cam->unk4 = 3;
        cam->unk54 = 15;
        cam->unk2E8 = 24;
        cam->unk2EA = 32;
        cam->unk2EC = -32;
        cam->unk2E4 = 24;
        cam->unk2E6 = -24;
        cam->unk27C = 60;
        cam->unk2CC = 5;
        cam->unk2E2 = 6;
        cam->unk30B = 0;
        cam->unk30C = 0;
        break;
    case 350:
        cam->unk2E8 = 72;
        cam->unk2EA = 120;
        cam->unk2EC = -112;
        cam->unk2E4 = 49;
        cam->unk2E6 = -27;
        cam->unk27C = (rand() & 5) + 25;
        cam->unk2CC = 60;
        cam->unk2E2 = 8;
        cam->unk30C = 0;
        cam->unk30B = 0;
        break;
    case 360:
        cam->unk2E8 = 152;
        cam->unk2EA = 112;
        cam->unk2EC = -96;
        cam->unk2E4 = 72;
        cam->unk2E6 = -48;
        cam->unk27C = (rand() & 5) + 18;
        cam->unk2CC = 80;
        cam->unk2E2 = 20;
        cam->unk30C = 0;
        cam->unk30B = 0;
        cam->unk311 = 1;
        cam->unk313 = 1;
        break;
    case 361:
        cam->unk2E8 = 80;
        cam->unk2EA = 112;
        cam->unk2EC = -112;
        cam->unk2E4 = 72;
        cam->unk2E6 = -48;
        cam->unk27C = (rand() & 5) + 18;
        cam->unk2CC = 80;
        cam->unk2E2 = 15;
        cam->unk30C = 0;
        cam->unk30B = 0;
        break;
    case 390:
        cam->unk4 = 3;
        cam->unk54 = 15;
        cam->unk2E8 = 88;
        cam->unk2EA = 160;
        cam->unk2EC = -160;
        cam->unk2E4 = 120;
        cam->unk2E6 = -8;
        cam->unk27C = 50;
        cam->unk2CC = 80;
        cam->unk2E2 = 16;
        break;
    default:
        cam->unk2E8 = 64;
        cam->unk2EA = 32;
        cam->unk2EC = -32;
        cam->unk27C = 0;
        cam->unk2CC = 2;
        cam->unk2E2 = 100;
        switch (func_8013B690())
        {
        case 0:
            cam->unk2E4 = 60;
            cam->unk2E6 = -43;
            break;
        case 1:
            cam->unk2E4 = 36;
            cam->unk2E6 = -64;
            break;
        case 2:
            cam->unk2E4 = 47;
            cam->unk2E6 = -39;
            break;
        case 3:
            cam->unk2E4 = 62;
            cam->unk2E6 = -44;
            break;
        }
        break;
    }
    if (cam->unk2C0 != 380)
    {
        func_8012376C(D_801C34EC, cs, 0);
    }
    cam->unk2E0 = cam->unk2E2;
    func_80118484(cam);
    func_800FF890((U6C *)cam, (s32)cs, (s32)path);
    if (cam->unk3C != 0)
    {
        cam->unk30 = &cam->unk3C->pos;
    }
    cam->unk5E = node;
    func_800FF8B8((UDEC2 *)cam, cam->unk5E);
    func_80125464((SVECTOR *)&cam->unk260, &cam->unk38->rot);
    func_80125490(&cam->unk78, (s32 *)&cam->unk38->mat);
    cam->unk38->unkC = 1;
    cs->unk48 = 5;
    func_80125518(&cs->unk4C, 0, 0, cam->unk2E6);
    func_80125518(&cs->unk54, -cam->unk2E8 / 2, cam->unk2EA, cam->unk2E6 + 32);
    func_80125518(&cs->unk5C, cam->unk2E8 / 2, cam->unk2EA, cam->unk2E6 + 32);
    func_80125518(&cs->unk64, cam->unk2E8 / 2, cam->unk2EC, cam->unk2E6 + 32);
    func_80125518(&cs->unk6C, -cam->unk2E8 / 2, cam->unk2EC, cam->unk2E6 + 32);
    cam->unk315 = 1;
    if (cam->unk2C0 == 380)
    {
        cam->unk315 = 0;
    }
    else if (func_80122F24(D_801C34EC, &cam->unk38->pos, 12000, &dist) == 0 && dist > 2400)
    {
        cam->unk315 = 0;
    }
    if (cam->unk315)
    {
        cam->unk38->unkC = 0;
    }
}
#else
INCLUDE_ASM("asm/main/nonmatchings/objects", func_80116204);
#endif

static inline s32 iabs(s32 v)
{
    return ABS(v);
}
void func_801168B4(Camera *cam, Vec3 *v, s32 c, s32 d)
{
    s32 n, turn;
    Player *p;
    Focus *focus;
    SVECTOR *rot;
    Game *g;

    if (cam->unk38 == 0 || (cam->unk38 != 0 && cam->unk38->unkC == 0))
    {
        return;
    }
    g = D_801C34EC;
    focus = &g->focus;
    if (func_80124A94(g, focus->unk18, &n))
    {
        p = func_801244FC(D_801C34EC, n);
        if (p->unk7B8 != 1)
            if (focus->unk14 == 1)
            {
                if (((UDEC *)p)->unk949 != 0 || p->unk74 != 0 || ((UDEC *)p)->unk952 != 0)
                {
                    if (c < cam->unk2E0)
                    {
                        func_80148A00(p, 1);
                    }
                }
            }
    }
    else
    {
        p = 0;
    }
    if (d == 1 && focus->unk14 == 1)
    {
        cam->unk301 = 1;
        cam->unk2FE++;
        if (cam->unk308 != 0)
        {
            focus->unk22 = 1;
            func_80125050(&p->unk220, &cam->unk38->pos, (Vec3 *)focus);
        }
        else
        {
            rot = (SVECTOR *)&cam->unk260;
            func_801251C0(v, rot);
            RotMatrixYXZ(rot, (MATRIX *)&cam->unk78);
            turn = cam->unk38->rot.vz - (s16)cam->unk264;
            mathBoundAngle(&turn);
            if (focus->unk22 == 0)
            {
                Crasher a, b;

                func_801253C8(&a.rot, &p->unk1FC);
                a.unk18 = &p->unk220;
                a.unk1C = &p->unk244;
                a.car = p->unk738;
                a.last = p->unk4FC;
                a.unk28 = p->unk23C;
                a.mass = p->unkD0;
                a.unk40 = p->unk160;
                a.unk44 = p->unk508;
                a.spun = 0;
                a.unk4A = p->unkA4;
                func_80125420((VECTOR *)&b.rot, rot);
                b.unk18 = (Vec3 *)&cam->unk23C;
                b.unk1C = (Vec3 *)&cam->unk248;
                b.car = cam->unk38;
                b.last = cam->unk268;
                if (cam->unk280 != 0)
                {
                    b.unk28 = cam->unk278;
                    b.mass = cam->unk280;
                }
                else
                {
                    b.unk28 = 1;
                    b.mass = 1;
                }
                b.unk40 = cam->unk2CC;
                b.unk44 = cam->unk2D4;
                b.spun = 0;
                b.unk4A = cam->unk310;
                if (func_8010FF5C(&a, &b))
                {
                    func_801253C8(&p->unk1FC, &a.rot);
                    p->unk208.vy = a.speed;
                    p->unk508 = 0;
                    p->unk50A = cam->unk2C0;
                    p->unk4FC = cam->unk38;
                    p->unk86 = 1;
                    p->unkA4 = a.unk4A;
                    if (a.turn != 0)
                    {
                        p->unk450 = p->unk738->rot.vz + a.turn;
                        mathBoundAngle(&p->unk450);
                        p->unk537 = 1;
                        if (cam->unk280 != 0)
                        {
                            p->unk50C = iabs(cam->unk278) * 120 / cam->unk280;
                            p->unk50C -= 30;
                        }
                        else
                        {
                            p->unk50C = 30;
                        }
                        if (p->unk50C < 0)
                        {
                            p->unk50C = 0;
                        }
                    }
                    func_801253F4(&cam->unk260, (VECTOR *)&b.rot);
                    cam->unk278 = b.speed;
                    cam->unk2D4 = 0;
                    cam->unk268 = p->unk738;
                    if (cam->unk310 == 0 && b.unk4A != 0)
                    {
                        func_8013FD30(p, 5, 2, 3);
                        cam->unk38->unkD = 0;
                        if (p->unk7B8 == 1)
                        {
                            func_8012EEE8(p, 0, p->unk7A4 * 255 / p->unk25C, 60);
                        }
                    }
                    cam->unk310 = b.unk4A;
                    if (b.turn != 0)
                    {
                        cam->unk30D = 1;
                        cam->unk2FC = cam->unk38->rot.vz + b.turn;
                        mathBoundSAngle(&cam->unk2FC);
                        cam->unk2FA = p->unk7A4 * 120 / p->unkD0;
                        cam->unk2FA -= 30;
                        if ((s16)cam->unk2FA < 0)
                        {
                            cam->unk2FA = 0;
                        }
                        else if ((s16)cam->unk2FA > 180)
                        {
                            cam->unk2FA = 180;
                        }
                    }
                }
                func_8010FDC4(p, (VECTOR *)&a.push, a.pushed);
                cam->unk2A8 = b.pushed;
                func_801253C8((Vec3 *)&cam->unk254, &b.push);
                cam->unk2D4 = 0;
            }
            cam->unk305 = 1;
            cam->unk304 = 1;
            cam->unk300 = 1;
            turn = cam->unk38->rot.vz - (s16)cam->unk264;
            mathBoundAngle(&turn);
            if (cam->unk2C0 == 350 || cam->unk2C0 == 361)
            {
                cam->unk306 = 1;
                cam->unk5E = -1;
            }
            else if (cam->unk30B != 0)
            {
                if (cam->unk2C0 == 380 || cam->unk278 > p->unkCC)
                {
                    cam->unk303 = 1;
                    cam->unk306 = 1;
                    cam->unk5E = -1;
                    cam->unk305 = 0;
                }
            }
            if (cam->unk305 != 0 || cam->unk303 != 0)
            {
                cam->unk2F4 = rsin(turn) * 796 >> 12;
                cam->unk2F2 = rcos(turn) * 455 >> 12;
                cam->unk2F4 = cam->unk2F4 * p->unk7A4 / p->unkCC;
                cam->unk2F2 = cam->unk2F2 * p->unk7A4 / p->unkCC;
                if (cam->unk30C == 0)
                {
                    cam->unk2F4 = cam->unk2F4 >> 2;
                    cam->unk2F2 = cam->unk2F2 >> 2;
                }
                if (cam->unk303 != 0)
                {
                    if (cam->unk30C == 0)
                    {
                        cam->unk307 = 1;
                        if (iabs(cam->unk2F4) < iabs(cam->unk2F2))
                        {
                            cam->unk303 = 0;
                            cam->unk2F4 = cam->unk2F4 >> 2;
                            cam->unk2F2 = cam->unk2F2 >> 2;
                        }
                    }
                    else if (iabs(cam->unk2F4) > iabs(cam->unk2F2))
                    {
                        cam->unk307 = 1;
                        if (iabs(cam->unk2F4) < 227)
                        {
                            if (cam->unk2F4 > 0)
                            {
                                cam->unk2F4 = 227;
                            }
                            else
                            {
                                cam->unk2F4 = -227;
                            }
                        }
                    }
                    else
                    {
                        cam->unk307 = 0;
                        if (iabs(cam->unk2F2) < 170)
                        {
                            if (cam->unk2F2 > 0)
                            {
                                cam->unk2F2 = 170;
                            }
                            else
                            {
                                cam->unk2F2 = -170;
                            }
                        }
                    }
                    if (cam->unk2C0 == 380)
                    {
                        cam->unk2F4 <<= 1;
                        cam->unk2F2 <<= 1;
                    }
                    if (cam->unk303 != 0)
                    {
                        cam->unk30D = 0;
                    }
                }
                if (cam->unk2C0 == 320 || cam->unk2C0 == 340 || cam->unk2C0 == 330 || cam->unk2C0 == 390)
                {
                    c = 19;
                }
                else
                {
                    c = (c >> 2) * p->unk7A4 / p->unkD0;
                }
            }
        }
    }
    cam->unk2E0 -= c;
    if (cam->unk2C0 == 390)
    {
        func_801F54FC(cam);
    }
    if (cam->unk2E0 < 0 && cam->unk30A == 0)
    {
        cam->unk30A = 1;
        if ((cam->unk2C0 == 320 || cam->unk2C0 == 340 || cam->unk2C0 == 330 || cam->unk2C0 == 390) && c < 20)
        {
            func_8011BC6C(&cam->unk38->pos, 0, 4, 0x49, 0, 0);
        }
        else
        {
            func_801174C8((UDEC2 *)cam, (SVECTOR *)v);
        }
        if (cam->unk2C0 == 303)
        {
            func_8015367C((U17DC *)D_801C34EC->unk496C, &cam->unk38->pos);
        }
        if (p != 0)
        {
            s32 score;

            switch (cam->unk2C0)
            {
            case 320:
            case 330:
            case 340:
            case 390:
                score = 500;
                break;
            default:
                score = 300;
                break;
            }

            if (score != 0)
            {
                if (p->unk82A != 0)
                {
                    score *= 2;
                }
                p->score += score;
                func_801544FC((U17DC *)D_801C34EC->unk496C, &cam->unk38->pos, (s32)&p->unk1E4);
            }
        }
    }
}

void func_801174C8(UDEC2 *p, SVECTOR *rot)
{
    func_80164F34(p->car->obj, &p->car->pos, rot, 20, 80);
    func_8013CAE0((SoundBank *)D_801C34F4, 15, &p->car->pos);
    func_8011D5A0(&p->car->pos, 0, 31, 7, 12, 15, 0x49, 5, 0xC0, 6);
    p->car->unkC = 0;
}

u8 func_80117578(Flyer *p)
{
    u8 yawDone = 0;
    u8 pitchDone = 0;
    u8 more = 1;
    s32 near, dist, yaw, pitch;

    if (p->unk315 != 0)
    {
        if (func_80122F24(D_801C34EC, &p->car->pos, 12000, &near) == 0)
        {
            if (near > 2400)
            {
                p->car->unkC = 1;
                p->unk315 = 0;
            }
        }
    }
    if (p->unk315 == 0)
    {
        if (p->unk300 != 0)
        {
            func_801187A0(p);
        }
        else if (p->unk2D8 != 0)
        {
            if (p->unk306 != 0)
            {
                s32 seen = 0;

                if (func_80122F24(D_801C34EC, &p->car->pos, 12000, &near) != 0)
                {
                    seen = 1;
                }
                else if (func_80122F24(D_801C34EC, (Vec3 *)p->unk30, 12000, &dist) != 0)
                {
                    seen = 1;
                }
                if (seen)
                {
                    p->unk2DC = 0;
                }
                else if (near < 4000)
                {
                    p->unk2DC = 0;
                }
                else if (dist < 4000)
                {
                    p->unk2DC = 0;
                }
            }
            else
            {
                p->unk2DC++;
            }
            if (p->unk2DC > p->unk2D8)
            {
                p->unk2D8 = 0;
                if (p->unk306 != 0)
                {
                    func_80116204((Camera *)p, p->car, p->path, p->unk2C0, p->unk2C4, p->unk5E);
                }
            }
            p->unk278 = func_80176CBC(p->unk278, 0, 1);
        }
        else
        {
            s32 to, limit, off;
            s16 ticks;

            if (p->unk278 > p->unk288)
            {
                p->unk278 -= p->unk274;
                if (p->unk278 < p->unk288)
                {
                    p->unk278 = p->unk288;
                }
            }
            else if (p->unk278 < p->unk288)
            {
                p->unk278 += p->unk274;
            }
            yaw = p->unk1C - p->car->rot.vz;
            mathBoundAngle(&yaw);
            if (p->unk301 != 0)
            {
                pitch = 0;
            }
            else
            {
                pitch = p->unk1E - p->car->rot.vx;
                mathBoundAngle(&pitch);
            }
            to = (iabs(p->unk298) > iabs(p->unk29C) ? p->unk298 : p->unk29C) >> 3;
            ticks = timerGetFrameTicks();
            limit = ABS(to) + ticks * 22;
            if (ABS(yaw) < limit)
            {
                yawDone = 1;
                p->unk298 = p->unk298 >> 1;
            }
            else if (yaw > 0)
            {
                p->unk298 = func_80176C1C(p->unk298, p->unk294, 1);
            }
            else
            {
                p->unk298 = func_80176C1C(p->unk298, -p->unk294, 1);
            }
            if (p->unk67 != 0 && ABS(yaw) > 1024)
            {
                s32 slow = 0;

                if (p->unk280 != 0)
                {
                    slow = p->unk278 < p->unk280;
                }
                if (slow)
                {
                    to = -512;
                }
                else if (p->unk280 == 0)
                {
                    to = 0;
                }
                else
                {
                    to = -(p->unk278 << 9) / p->unk280;
                }
                p->car->rot.vx = func_80176C1C(p->car->rot.vx, to, 3);
                p->unk29C = 0;
                pitch = limit;
            }
            if (ABS(pitch) < limit)
            {
                pitchDone = 1;
            }
            off = ABS(yaw);
            if (off < ABS(pitch) * 2)
            {
                if (ABS(pitch) < limit)
                {
                    pitchDone = 1;
                    p->unk29C = p->unk29C >> 1;
                }
                else
                {
                    to = 0;
                    if (off < 1024)
                    {
                        if (pitch > 0)
                        {
                            to = p->unk294;
                        }
                        else
                        {
                            to = -p->unk294;
                        }
                    }
                    p->unk29C = func_80176C1C(p->unk29C, to, 1);
                }
            }
        }
        func_801181F0(p);
        if (p->unk2C0 == 380)
        {
            yawDone = pitchDone = 1;
        }
        if (p->unk312 != 0 || (yawDone != 0 && pitchDone != 0))
        {
            more = 0;
        }
        return more;
    }
    return more;
}

u8 func_80117AEC(Camera *c)
{
    Vec3 d;
    s32 dist;
    s32 n;
    u8 r = 1;

    if (c->unk315 != 0)
    {
        if (!func_80122F24(D_801C34EC, &c->unk38->pos, 12000, &dist))
        {
            if (dist > 2400)
            {
                c->unk38->unkC = 1;
                c->unk315 = 0;
            }
        }
    }
    if (c->unk315 == 0)
    {
        s32 far;

        if (c->unk2A4 != func_80178A2C())
        {
            func_80118484(c);
        }
        if (c->unk312 != 0)
        {
            far = 0;
            if (func_801250C8(&c->unk3C->pos, &c->unk38->pos) > 1600)
            {
                far = 1;
            }
            else if (c->unk14 > 2400)
            {
                far = 1;
            }
            if (far)
            {
                goto brake;
            }
            if (func_800FF594(c->unk40, &c->unk3C->pos) == func_800FF594(c->unk40, &c->unk38->pos))
            {
                c->unk14 = c->unk2BC * 4;
                c->unk1E = 0;
                func_80125050(&c->unk38->pos, &c->unk3C->pos, &d);
                c->unk1C = ratan2(d.vx, d.vy);
                if (__builtin_abs(c->unk38->rot.vz - c->unk1C) > 341)
                {
                    c->unk278 -= c->unk274 * 2;
                    if (c->unk278 < 0)
                    {
                        c->unk278 = 0;
                    }
                }
            }
            else
            {
            brake:
                c->unk278 -= c->unk274 * 2;
                if (c->unk278 < c->unk274)
                {
                    c->unk312 = 0;
                }
            }
        }
        if (c->unk14 < c->unk2BC + (c->unk2BC >> 2))
        {
            if (c->unk64 == 0)
            {
                func_800FFB58((UDEC2 *)c, -1);
                func_80117F80((Flyer *)c);
                if (c->unk2D8 != 0)
                {
                    c->unk2DC = 0;
                }
                c->unk2FE = 0;
                c->unk314 = 0;
            }
        }
        if (c->unk298 != 0)
        {
            if (c->unk298 >> 1 != 0)
            {
                c->unk298 = c->unk298 >> 1;
            }
            else
            {
                c->unk298 = 0;
            }
        }
        if (c->unk29C != 0)
        {
            if (c->unk29C >> 1 != 0)
            {
                c->unk29C = c->unk29C >> 1;
            }
            else
            {
                c->unk29C = 0;
            }
        }
        if (c->unk14 < c->unk2BC)
        {
            r = 0;
        }
        else
        {
            s32 slow = 0;

            if (c->unk14 < c->unk2BC * 2)
            {
                slow = 1;
            }
            else if (c->unk69 != 0)
            {
                slow = 1;
            }
            if (slow)
            {
                if (c->unk69 != 0)
                {
                    if (c->unk278 < c->unk274 * 2)
                    {
                        c->unk278 = 0;
                        r = 0;
                    }
                    else
                    {
                        c->unk278 -= c->unk274;
                    }
                }
                else if (c->unk278 > c->unk288)
                {
                    c->unk278 -= c->unk274;
                }
                else if (c->unk278 < c->unk288 - c->unk274)
                {
                    c->unk278 += c->unk274;
                }
            }
            else
            {
                n = c->unk280;
                if (c->unk278 < n)
                {
                    c->unk278 += c->unk274;
                }
                else if (n < c->unk278)
                {
                    c->unk278 -= c->unk274;
                }
            }
        }
        c->unk38->rot.vz = func_80176C1C(c->unk38->rot.vz, c->unk1C, 3);
        if (c->unk301 == 0)
        {
            c->unk38->rot.vx = func_80176C1C(c->unk38->rot.vx, c->unk1E, 3);
        }
        func_801181F0((Flyer *)c);
        if (c->unk300 != 0)
        {
            r = 0;
        }
    }
    return r;
}

static inline s32 frameTicks195(void)
{
    return (s16)timerGetFrameTicks() * 195;
}
void func_80117F80(Flyer *f)
{
    s32 ang;
    s32 d;

    if (f->unk18 > 800)
    {
        f->unk284 = f->unk27C;
    }
    else
    {
        f->unk284 = f->unk27C * f->unk14 / 800;
    }
    ang = f->unk20 - f->car->rot.vz;
    mathBoundAngle(&ang);
    d = ABS(ang);
    ang = d;
    if (d > 1365)
    {
        f->unk284 >>= 2;
    }
    else if (d > 341)
    {
        f->unk284 -= (f->unk284 >> 2) * d / 1365;
    }
    if (f->unk284 < 9)
    {
        f->unk284 = 9;
    }
    f->unk2BC = 16 * f->unk284;
    f->unk288 = f->unk284 * frameTicks195() / 1000 << 6;
    f->unk280 = f->unk27C * frameTicks195() / 1000 << 6;
}

/* a random walk of up to 7 steps along the path */
s32 func_80118174(UDEC2 *p, s32 at)
{
    s32 n = rand() & 7;
    s32 i;

    for (i = 0; i < n; i++)
    {
        at = func_800FF040(p->path, at, -1);
    }
    return at;
}

void func_801181F0(Flyer *f)
{
    VECTOR v;
    Car *cs = f->car;
    SVECTOR *rot;
    MATRIX *m;
    s32 on;

    if (f->unk2D4 < 1000)
    {
        f->unk2D4 += (s16)timerGetFrameTicks();
    }
    rot = &cs->rot;
    cs->rot.vx += f->unk29C >> 3;
    cs->rot.vz += f->unk298 >> 3;
    cs->rot.vy += f->unk2A0 >> 3;
    m = &cs->mat;
    mathBoundSAngle(&rot->vx);
    mathBoundSAngle(&cs->rot.vy);
    mathBoundSAngle(&cs->rot.vz);
    RotMatrixYXZ(rot, m);
    if (f->unk302 == 0)
    {
        func_801253C8(&f->unk23C, &cs->pos);
        func_80125490((s32 *)&f->unk98, (s32 *)m);
    }
    v.vx = 0;
    v.vy = f->unk278 >> 6;
    v.vz = 0;
    if (f->unk300 == 0)
    {
        func_80125464(&f->unk260, rot);
        on = f->unk2C0 == 0x140 || f->unk2C0 == 0x154 || f->unk2C0 == 0x14A || f->unk2C0 == 0x186;
        if (on)
        {
            f->unk260.vx = func_80176C1C(f->unk260.vx, f->unk1E, 3);
        }
        RotMatrixYXZ(&f->unk260, &f->unk78);
    }
    else
    {
        on = f->unk2C0 == 0x17C && f->unk309 != 0;
        if (on)
        {
            f->unk260.vx = func_80176C1C(f->unk260.vx, 0, 3);
            RotMatrixYXZ(&f->unk260, &f->unk78);
        }
    }
    mathMulTransVec(&f->unk78, &v, &f->unk248);
    cs->pos.vx += f->unk248.vx;
    cs->pos.vy += f->unk248.vy;
    cs->pos.vz += f->unk248.vz;
    if (f->unk310 != 0)
    {
        if (f->unk2D4 >= 180)
        {
            f->unk310 = 0;
            cs->unkD = 1;
        }
        else
        {
            cs->unkA = func_80176CBC(cs->unkA, 0, 5);
        }
    }
    else if (cs->unkA != 0x80)
    {
        cs->unkA = func_80176CBC(cs->unkA, 0x80, 5);
    }
}

void func_80118484(Camera *c)
{
    s32 fps = func_80178A2C();
    s32 n;

    if (fps != 0)
    {
        c->unk274 = c->unk270 * (s16)timerGetFrameTicks();
        n = (s16)timerGetFrameTicks() * 195;
        c->unk288 = c->unk284 * n / 1000 << 6;
        n = (s16)timerGetFrameTicks() * 195;
        c->unk280 = c->unk27C * n / 1000 << 6;
        c->unk294 = c->unk28C * c->unk290 * (s16)timerGetFrameTicks();
        c->unk29C = c->unk29C * c->unk2A4 / fps;
        c->unk298 = c->unk298 * c->unk2A4 / fps;
        c->unk278 = c->unk278 * c->unk2A4 / fps;
        c->unk2F4 = c->unk2F4 * c->unk2A4 / fps;
        c->unk2F2 = c->unk2F2 * c->unk2A4 / fps;
        c->unk2A8 = c->unk2A8 * c->unk2A4 / fps;
        c->unk2A4 = fps;
    }
}

void func_801187A0(Flyer *f)
{
    s32 step, off;

    if (ABS(f->unk278) < f->unk274 * 2)
    {
        f->unk278 = 0;
    }
    else
    {
        step = f->unk274;
        if (f->unk303 != 0)
        {
            step *= 2;
        }
        if (f->unk2FC != 0)
        {
            f->unk278 -= step;
        }
        else
        {
            step *= 2;
            f->unk278 -= step;
        }
    }
    off = f->unk298 != 0 && f->unk2C0 != 0x17C;
    if (off)
    {
        f->unk298 = func_80176C1C(f->unk298, 0, 5);
    }
    if (f->unk29C != 0)
    {
        f->unk29C = func_80176C1C(f->unk29C, 0, 5);
    }
    if (f->unk303 != 0)
    {
        func_80118980(f);
    }
    else if (f->unk305 != 0)
    {
        func_80118D04(f);
    }
    else if (f->unk278 < f->unk274 * 2)
    {
        f->unk300 = 0;
        f->unk278 = 0;
    }
    if (f->unk306 != 0)
    {
        if (f->unk5E < 0)
        {
            f->unk5E = func_80118174((UDEC2 *)f, f->unk5E);
            f->unk2D8 = 100;
            f->unk30 = (s32)(f->path->pts + f->unk5E);
            f->unk2DC = 0;
        }
    }
    f->car->rot.vy = f->unk2F6 + f->unk2F0;
    f->car->rot.vx = f->unk2F8 + f->unk2EE;
}

void func_80118980(Flyer *f)
{
    s32 slow = 0;
    s32 still, done;

    if (iabs(f->unk278) < f->unk274 * 4)
    {
        slow = 1;
    }
    still = f->unk2F4 == 0 && f->unk2F2 == 0;
    if (still)
    {
        f->unk2EE = 0;
        f->unk2F0 = 0;
    }
    else if (f->unk307 != 0)
    {
        if (slow)
        {
            if (iabs(f->unk2F0) < iabs(f->unk2F4))
            {
                f->unk303 = 0;
                f->unk2F0 = 0;
            }
            else if (f->unk2C0 != 380)
            {
                if (iabs(f->unk2F0) > 2048 - iabs(f->unk2F4))
                {
                    f->unk303 = 0;
                    f->unk2F0 = 2048;
                }
            }
        }
        if (f->unk303 != 0)
        {
            f->unk2F0 += f->unk2F4;
            mathBoundSAngle(&f->unk2F0);
        }
        f->unk2EE = f->unk2F2 * rsin(f->unk2F0) >> 12;
        if (iabs(f->unk2F4) > 170)
        {
            f->unk2F4 -= f->unk2F4 >> 5;
        }
    }
    else
    {
        if (slow)
        {
            if (iabs(f->unk2EE) < iabs(f->unk2F2))
            {
                f->unk303 = 0;
                f->unk2EE = 0;
            }
            else if (f->unk2C0 != 380)
            {
                if (iabs(f->unk2EE) > 2048 - iabs(f->unk2F2))
                {
                    f->unk303 = 0;
                    f->unk2EE = 0;
                    f->unk2F0 = 2048;
                    f->car->rot.vz += 2048;
                }
            }
        }
        if (f->unk303 != 0)
        {
            f->unk2EE += f->unk2F2;
            mathBoundSAngle(&f->unk2EE);
        }
        f->unk2F0 = f->unk2F2 * rsin(f->unk2EE) >> 12;
        if (iabs(f->unk2F2) > 170)
        {
            f->unk2F2 -= f->unk2F2 >> 5;
        }
    }
    done = f->unk2EE == 0 && f->unk2F0 == 0;
    if (done)
    {
        if (f->unk278 < f->unk274 * 2)
        {
            f->unk303 = 0;
            f->unk300 = 0;
            f->unk278 = 0;
        }
    }
}

void func_80118D04(Flyer *f)
{
    s32 dx, dy;
    s32 centred, moving, still;

    centred = f->unk2F4 == 0 && f->unk2F2 == 0;
    if (centred)
    {
        f->unk2EE = 0;
        f->unk2F0 = 0;
    }
    else if (f->unk304 != 0)
    {
        f->unk2F0 = func_80176C1C(f->unk2F0, f->unk2F4, 5);
        f->unk2EE = func_80176C1C(f->unk2EE, f->unk2F2, 5);
        dx = f->unk2F0 - f->unk2F4;
        dy = f->unk2EE - f->unk2F2;
        if (__builtin_abs(dx) + __builtin_abs(dy) < 34)
        {
            f->unk304 = 0;
        }
    }
    else
    {
        moving = 0;
        if (f->unk2EE != 0)
        {
            moving = 1;
        }
        else if (f->unk2F0 != 0)
        {
            moving = 1;
        }
        if (moving)
        {
            if (f->unk2EE != 0)
            {
                s16 step = f->unk2F2 >> 3;

                if (step != 0 && __builtin_abs(step) < __builtin_abs(f->unk2EE))
                {
                    f->unk2EE -= step;
                }
                else
                {
                    f->unk2EE = 0;
                }
            }
            if (f->unk2F0 != 0)
            {
                s16 step = f->unk2F4 >> 3;

                if (step != 0 && __builtin_abs(step) < __builtin_abs(f->unk2F0))
                {
                    f->unk2F0 -= step;
                }
                else
                {
                    f->unk2F0 = 0;
                }
            }
        }
    }
    still = f->unk2EE == 0 && f->unk2F0 == 0;
    if (still)
    {
        if (f->unk278 < f->unk274 * 2)
        {
            f->unk305 = 0;
            f->unk300 = 0;
            f->unk278 = 0;
        }
    }
}

void func_80118F78(Camera *c)
{
    Vec3 n, v;
    VECTOR w;
    SVECTOR rot;
    s32 dist, turn, i, d, yaw, on, wall, flat, bad, id;
    HdpPoint *p, *q;
    Player *o;

    if (c->unk315 != 0)
    {
        if (func_80122F24(D_801C34EC, &c->unk38->pos, 12000, &dist) == 0 && dist > 2400)
        {
            c->unk38->unkC = 1;
            c->unk315 = 0;
        }
    }
    if (c->unk315 != 0)
    {
        return;
    }
    c->unk302 = 0;
    c->unk308 = 0;
    flat = c->unk38->rot.vx == 0 && c->unk38->rot.vy == 0;
    if (flat)
    {
        func_80125518(&c->unk38->unk4C, 0, 0, c->unk2E6);
    }
    else
    {
        func_801254DC(&v, 0, 0, c->unk2E6);
        mathMulVec(&c->unk38->mat, (VECTOR *)&v, &w);
        func_801253F4(&c->unk38->unk4C, &w);
    }
    if (c->unk300 != 0)
    {
        c->unk301 = 1;
    }
    else
    {
        wall = c->unk2C0 == 320 || c->unk2C0 == 330 || c->unk2C0 == 340 || c->unk2C0 == 390;
        if (wall)
        {
            c->unk301 = 0;
        }
        else
        {
            c->unk301 = c->unk30F;
        }
    }
    if (c->unk301 == 0)
    {
        return;
    }
    func_801683EC(c->unk38, (HdpPoints *)&c->unkB8, 1, (s32)&c->unk98, (s32)&c->unk23C);
    func_801196F8(c);
    if (c->unk38->unk48 > 2)
    {
        func_80119A4C(c);
    }
    for (i = 1; i < c->unk38->unk48; i++)
    {
        p = &c->pts[i];
        on = p->hit != 0 && c->unk310 == 0;
        if (on)
        {
            id = p->unk1E;
            if (c->unk2C0 == 380)
            {
                if (id == 1120 || (id >= 311 && id < 336) || id == 340 || (id >= 390 && id < 395) || (id >= 600 && id < 605))
                {
                    p->hit = 0;
                    continue;
                }
            }
            bad = p->nz < -2400 || (id >= 400 && id < 419) || (c->unk2C0 != 380 && id >= 500 && id < 503);
            if (bad)
            {
                p->hit = 0;
                continue;
            }
            c->unk302 = 1;
            if (id >= 16 && id < 288)
            {
                o = func_801244FC(D_801C34EC, func_801233B4(D_801C34EC, p->unk1C));
                if (o != 0)
                {
                    func_8010FCF0(o, c->unk2C4);
                    continue;
                }
                if (c->unk2C0 != 360)
                {
                    c->unk2FE += 2;
                }
            }
            else
            {
                c->unk308 = 1;
            }
            if (c->unk2C0 != 360)
            {
                c->unk2FE++;
                if (c->unk2FE > 8)
                {
                    c->unk306 = 1;
                    c->unk5E = -1;
                }
            }
            q = &c->pts[i];
            d = q->depth + 2;
            c->unk38->pos.vx += -q->nx * d >> 12;
            c->unk38->pos.vy += -q->ny * d >> 12;
            c->unk38->pos.vz += -q->nz * d >> 12;
            func_801256B0((HdpPoints *)&c->unkB8, i, &rot, &n, (VECTOR *)&c->unk248, 110);
            c->unk2A8 = 0;
            func_801251C0(&rot, &c->unk260);
            RotMatrixYXZ((SVECTOR *)&c->unk260, (MATRIX *)&c->unk78);
            c->unk305 = 1;
            c->unk304 = 1;
            c->unk300 = 1;
            c->unk2F4 = 0;
            c->unk2F2 = 0;
        }
    }
    if (c->unk30D != 0)
    {
        turn = c->unk2FC - c->unk38->rot.vz;
        mathBoundAngle(&turn);
        if (ABS(turn) < 22)
        {
            c->unk38->rot.vz += turn;
            c->unk30D = 0;
        }
        else
        {
            yaw = func_80176C1C(c->unk38->rot.vz, c->unk2FC, 20);
            if (c->unk2FA != 0)
            {
                turn = yaw - c->unk38->rot.vz;
                mathBoundAngle(&turn);
                if (c->unk2CC < 40)
                {
                    c->unk2FC += turn * 70 / 100;
                }
                else
                {
                    c->unk2FC = c->unk38->rot.vz;
                }
                mathBoundSAngle(&c->unk2FC);
                c->unk2FA -= timerGetFrameTicks();
                if ((s16)c->unk2FA < 0)
                {
                    c->unk2FA = 0;
                }
            }
            c->unk38->rot.vz = yaw;
        }
    }
    if (c->unk2A8 != 0)
    {
        d = c->unk2A8;
        if (d > 80)
        {
            d = 80;
        }
        c->unk38->pos.vx += c->unk254 * d >> 12;
        c->unk38->pos.vy += c->unk258 * d >> 12;
        c->unk38->pos.vz += c->unk25C * d >> 12;
        d = c->unk2A8 >> 2;
        if (d != 0)
        {
            c->unk2A8 = (s16)(c->unk2A8 - d);
        }
        else
        {
            c->unk2A8 = 0;
        }
    }
    c->unk38->rot.vy = func_80176C1C(c->unk38->rot.vy, c->unk2F6, 13);
    c->unk38->rot.vx = func_80176C1C(c->unk38->rot.vx, c->unk2F8, 13);
}

void func_801196F8(Camera *c)
{
    VECTOR ang;
    s32 dist, yaw, z, on;
    Car *cs = c->unk38;
    HdpPoint *hp;
    s32 slope, old;

    if (c->unk315 != 0)
    {
        if (func_80122F24(D_801C34EC, &c->unk38->pos, 12000, &dist) == 0 && dist > 2400)
        {
            c->unk38->unkC = 1;
            c->unk315 = 0;
        }
    }
    if (c->unk315 == 0)
    {
        slope = 0;
        hp = &c->pts[0];
        on = c->pts[0].hit != 0 && hp->nz < -2400;
        if (on)
        {
            if (hp->unk1E >= 0x334 && hp->unk1E < 0x33D)
            {
                slope = 1;
            }
            c->unk2D0 = hp->unk1E;
            z = cs->pos.vz + c->unk2E6 + (-hp->nz * hp->depth >> 12);
            if (hp->depth > 3)
            {
                cs->pos.vx += -hp->nx * hp->depth >> 12;
                cs->pos.vy += -hp->ny * hp->depth >> 12;
                cs->pos.vz = z - c->unk2E6;
            }
            if (c->unk309 != 0)
            {
                func_80119BBC((U309 *)c);
                c->unk309 = 0;
            }
            func_80125130((VECTOR *)&c->pts[0].nx, &ang);
            ang.vx -= 1024;
            mathBoundAngle((s32 *)&ang.vx);
            yaw = cs->rot.vz - ang.vz;
            mathBoundAngle(&yaw);
            c->unk2F6 = ang.vx * rsin(yaw) >> 12;
            c->unk2F8 = ang.vx * rcos(yaw) >> 12;
        }
        else if (c->unk309 == 0)
        {
            func_80119BBC((U309 *)c);
        }
        if (c->unk309 != 0)
        {
            c->unk2B4 = c->unk2B8 + ((s16)timerGetFrameTicks() * -(c->unk2AC * 18) * c->unk2AC >> 12);
            if (c->unk2AC < 600)
            {
                c->unk2AC += (s16)timerGetFrameTicks();
            }
            old = cs->pos.vz;
        }
        cs->pos.vz += c->unk2B4;
        if (c->unk310 != 0)
        {
            cs->pos.vz += c->unk2E6 - c->unk2E6 * cs->unkA / 128;
        }
        if (slope)
        {
            func_801F80A8(c);
        }
    }
}

void func_80119A4C(Camera *c)
{
    s32 i, j, bad, same;
    HdpPoint *p, *q;

    for (i = 1; i < c->unk38->unk48; i++)
    {
        p = &c->pts[i];
        if (p->hit != 0)
        {
            bad = p->nz < -2400 || (p->unk1E >= 400 && p->unk1E < 419);
            if (bad)
            {
                p->hit = 0;
            }
            else
            {
                for (j = 1; j < c->unk38->unk48; j++)
                {
                    if (i != j)
                    {
                        q = &c->pts[j];
                        if (q->hit != 0)
                        {
                            same = p->nx == q->nx && p->ny == q->ny && p->nz == q->nz;
                            if (same)
                            {
                                if (ABS(p->depth) > ABS(q->depth))
                                {
                                    q->hit = 0;
                                }
                                else
                                {
                                    p->hit = 0;
                                    p = q;
                                }
                            }
                        }
                    }
                }
            }
        }
    }
}

void func_80119BBC(U309 *p)
{
    p->unk309 = 1;
    p->unk2AC = 0;
    p->unk2B0 = p->unk38->unk24 + p->unk2E6;
    p->unk2B4 = 0;
    p->unk2B8 = 0;
}

void func_80119BF4(Camera *c)
{
    s32 dist;

    if (c->unk38->unkC != 0)
    {
        if (c->unk2A4 != func_80178A2C())
        {
            func_80118484(c);
        }
        if (func_80122F24(D_801C34EC, &c->unk38->pos, 4000, &dist) != 0)
        {
            c->unk30F = 1;
        }
        else
        {
            c->unk30F = 0;
        }
        if (c->unk310 != 0)
        {
            if (c->unk278 != 0)
            {
                c->unk278 -= c->unk274 * 4;
                if (c->unk278 < 0)
                {
                    c->unk278 = 0;
                }
            }
            func_801181F0((Flyer *)c);
        }
        else
        {
            s32 idle = c->unk311 != 0 && c->unk312 == 0 && c->unk314 == 0;

            if (idle)
            {
                s32 near;

                c->unk3C = 0;
                near = c->unk30F != 0 && c->unk14 < 1600;
                if (near)
                {
                    Player *p = func_80124820(D_801C34EC, &c->unk38->pos, &c->unk38->rot, 0, 1200);

                    if (p != 0)
                    {
                        s32 zone = func_800FF594(c->unk40, &p->unk3C->pos);

                        if (zone == func_800FF594(c->unk40, &c->unk38->pos))
                        {
                            c->unk3C = p->unk3C;
                            c->unk312 = 1;
                            c->unk66 = 0;
                        }
                    }
                }
            }
            func_80100630((UDEC2 *)c);
        }
        func_80118F78(c);
    }
    else if (c->unk315 != 0)
    {
        if (func_80122F24(D_801C34EC, &c->unk38->pos, 12000, &dist) == 0 && dist > 2400)
        {
            c->unk38->unkC = 1;
            c->unk315 = 0;
        }
    }
}

void func_80119E24(void *p)
{
    switch (D_801C34EC->unk12688)
    {
    case 0:
        func_801F5450();
        break;
    case 7:
        func_801F7B44();
        break;
    case 2:
        func_801F7F28();
        break;
    case 5:
        func_801F7538();
        func_801F5440();
        break;
    case 3:
        func_801F5E8C();
        func_801F8258();
        break;
    case 8:
        func_801F6420();
        break;
    case 6:
        func_801F5414();
        break;
    case 9:
        func_801F5DE0();
        break;
    }
}

static inline void cameraLookAt(Camera *c, Obj *o) { c->unk32C = o; }
void func_80119F04(void *unused, Obj *o, s32 kind, void *arg)
{
    if (kind == 0x17D)
    {
        if (D_801C34EC->unk127E5 != 0)
        {
            func_80140BA4((Player *)&D_801C34EC->camera, o);
        }
    }
    else if (kind == 0x17E)
    {
        if (D_801C34EC->unk127E5 != 0)
        {
            cameraLookAt(&D_801C34EC->camera, o);
        }
    }
    else if (kind == 0x17C)
    {
        if (D_801C34EC->unk127E5 != 0)
        {
            func_80140AE0((U320 *)&D_801C34EC->camera, o);
        }
    }
    else if (kind < 0x130)
    {
        func_801F54A4(o, kind);
    }
    else if (kind >= 0x168 && kind < 0x16A)
    {
        func_801F5E34(o, kind);
    }
    else if (kind == 0x136)
    {
        func_801F7B98(o, kind);
    }
    else if (kind >= 0x140 && kind < 0x146)
    {
        func_801F7F84(o, kind);
    }
    else if (kind >= 0x14A && kind < 0x150)
    {
        func_801F75EC(o, kind);
    }
    else if (kind == 0x154)
    {
        func_801F5EE4(o, kind);
    }
    else if (kind == 0x155)
    {
        func_801F82A4(o);
    }
    else if (kind == 0x15E)
    {
        func_801F64AC(o, kind);
    }
    else if (kind == 0x150)
    {
        func_801F5468(o, kind);
    }
    else if (kind >= 0x186 && kind < 0x18B)
    {
        func_801F5470(o, kind);
    }
}

void func_8011A0F4(void)
{
    switch (D_801C34EC->unk12688)
    {
    case 0:
        func_801F550C();
        break;
    case 7:
        func_801F7BF8();
        break;
    case 2:
        func_801F7FD4();
        break;
    case 5:
        func_801F763C();
        func_801F550C_g();
        break;
    case 3:
        func_801F5F14();
        func_801F82E4();
        break;
    case 8:
        func_801F6514();
        break;
    case 6:
        func_801F54A8();
        break;
    case 9:
        func_801F5E94();
        break;
    }
}

void func_8011A1D4(void)
{
    D_801C32BC = 0;
    func_8011ADE4();
}

void func_8011A1F8(Obj *o, void *b)
{
    if (OBJ_KIND(o) == 9)
    {
        func_8011A308(&D_80180D30[D_801C32BC], o, b);
        if (OBJ_TYPE(o) == 0x1FC)
        {
            D_801C32B8 = D_801C32BC;
        }
        D_801C32BC++;
    }
    else if (OBJ_KIND(o) == 0)
    {
        Rec32 *r = &D_80180D30[D_801C32B8];

        r->unk14 = o;
    }
}

void func_8011A2A8(Obj *a, Vec3 *b, s16 c, u16 d, s32 e)
{
    func_8011A430(&D_80180D30[D_801C32BC], a, b, c, d, e);
    D_801C32BC++;
}

void func_8011A308(Rec32 *r, Obj *o, void *b)
{
    switch (o->hdr.f.type)
    {
    case 0x1F5:
    case 0x1FE:
        r->unk1C = 1;
        r->unk1E = 30;
        break;
    case 0x1F7:
    case 0x200:
        r->unk1C = 10;
        r->unk1E = 40;
        break;
    case 0x1F8:
    case 0x201:
        r->unk1C = 20;
        r->unk1E = 80;
        break;
    case 0x1F9:
    case 0x202:
        r->unk1C = 40;
        r->unk1E = 150;
        break;
    case 0x1FA:
        r->unk1C = 5;
        r->unk1E = 15;
        break;
    case 0x1FB:
        r->unk1C = 1;
        r->unk1E = 5;
        break;
    case 0x1FC:
        r->unk1C = 1;
        r->unk1E = 15;
        break;
    case 0x1F6:
    case 0x1FD:
    case 0x1FF:
        r->unk1C = 5;
        r->unk1E = 20;
        break;
    }
    r->obj = o;
    r->unk14 = 0;
    r->unk18 = 0;
    func_801253C8(&r->pos, (Vec3 *)b);
    r->obj->hdr.f.unk2 = func_8012A0B8((U7D0 *)D_801C34F0, 27, (s32 *)r, (s32)&r->pos);
}

void func_8011A430(Rec32 *r, Obj *o, Vec3 *pos, s16 c, u16 d, s32 e)
{
    r->unk1C = c;
    r->unk1E = d;
    r->obj = o;
    r->unk18 = e;
    r->unk14 = 0;
    func_801253C8(&r->pos, pos);
    r->obj->hdr.f.unk2 = func_8012A0B8((U7D0 *)D_801C34F0, 27, (s32 *)r, (s32)&r->pos);
}

static inline void play_sound_at(s32 ch, Vec3 *pos)
{
    D_801C31CC.id = ch;
    D_801C31CC.idx = rand();
    D_801C3100.vx = pos->vx;
    D_801C3100.vy = pos->vy;
    D_801C3100.vz = pos->vz;
    D_801C31CC.pos = &D_801C3100;
    func_8013BDCC((s32 *)D_801C34F4, 0, 0);
}

void func_8011A4AC(Rec32 *obj, Vec3 *a1, s32 damage, s32 cause)
{
    u8 dead = 0;
    u32 size = *(u16 *)&obj->unk1E >> 3;
    s32 hp = (s16)obj->unk1C;
    Focus *hit = &D_801C34EC->focus;
    Vec3 *pos;
    s32 r;
    Vec3 v;

    if (cause == 30)
    {
        dead = 1;
        hp = -666;
    }
    if (hit->pos != 0)
    {
        pos = hit->pos;
    }
    else
    {
        pos = &obj->pos;
    }
    if (cause != 30)
    {
        if (hit->unk10->unk20 == 8)
        {
            size = *(u16 *)&obj->unk1E >> 5;
        }
        else
        {
            size = *(u16 *)&obj->unk1E >> 3;
        }
    }
    if (D_801C34EC->unk12688 == 0 && (obj->obj->hdr.word & 0xFFF0) == 0x1F80)
    {
        if (*(u8 *)(*(s8 **)((u8 *)D_801C34EC + 0x1186C) + 4) != 1)
        {
            return;
        }
    }
    if (hp >= 0)
    {
        hp -= damage;
        if (hp <= 0)
        {
            dead = 1;
            hp = -666;
            if (func_8013A06C() != 0 && cause != 30)
            {
                func_8012DC04(obj->obj->hdr.f.unk2);
            }
        }
        hit->unk1C = hp;
    }
    if (obj->unk18 != 0)
    {
        ((void (*)(s32, void *))obj->unk18)(hp, obj->obj);
    }
    obj->unk1C = hp;
    if (dead)
    {
        ObjShape *sh = (ObjShape *)obj->obj->unkC;
        switch (sh->kind & 0xF)
        {
        case 0:
            r = sh->size20;
            break;
        case 1:
            r = sh->size10;
            break;
        default:
            r = 64;
            break;
        }
        size = r >> 4;
        switch (*(u16 *)((u8 *)obj->obj) >> 4)
        {
        case 0x1F5:
        case 0x1FE:
            func_8011D5A0(pos, 0, (1 << (33 - Lzc(size))) - 1, 7, size, 7, 13, 10, 128, 5);
            func_8013CAE0((SoundBank *)D_801C34F4, 14, pos);
            break;
        case 0x1FA:
            func_8013CAE0((SoundBank *)D_801C34F4, 14, pos);
            func_8011BC6C(pos, 0, *(u16 *)&obj->unk1E >> 1, 5, 0, 0);
            break;
        case 0x1F7:
        case 0x200:
            size += 8;
        case 0x1F6:
        case 0x1FF:
            size = (s32)size >> 2;
            func_8011D5A0(pos, 0, (1 << (33 - Lzc(size))) - 1, 7, size, 7, 73, 5, 128, 8);
            if ((s32)size < 5)
            {
                func_8013CAE0((SoundBank *)D_801C34F4, 14, pos);
            }
            else
            {
                func_8013CAE0((SoundBank *)D_801C34F4, 15, pos);
            }
            break;
        case 0x1F9:
        case 0x202:
            size += 8;
        case 0x1F8:
        case 0x201:
            size += 8;
        case 0x1F4:
            size = (s32)size >> 2;
            func_8011D5A0(pos, 0, (1 << (33 - Lzc(size))) - 1, 15, size, 15, 72, 73, 128, 12);
            if ((s32)size < 5)
            {
                func_8013CAE0((SoundBank *)D_801C34F4, 15, pos);
            }
            else
            {
                func_8013CAE0((SoundBank *)D_801C34F4, 16, pos);
            }
            break;
        case 0x1FB:
            play_sound_at(13, pos);
            break;
        case 0x1FC:
            if ((u32)(hit->unk10->unk20 - 3) < 2)
            {
                s32 mask = (1 << (30 - Lzc(r))) - 1;
                s32 n = r >> 5;
                if (n > 0)
                {
                    s32 half = mask >> 1;
                    do
                    {
                        n--;
                        v.vx = obj->pos.vx + (rand() & mask) - half;
                        v.vy = obj->pos.vy + (rand() & mask) - half;
                        v.vz = obj->pos.vz + (rand() & mask);
                        func_8011BC6C(&v, 0, (*(u16 *)&obj->unk1E - (rand() & 3)) & 0xFFFF, 24, (rand() & 0x3F) + 180, 1);
                    } while (n > 0);
                }
                func_8011AC14((ObjRef *)obj, &v);
            }
            else
            {
                if ((*(u8 *)((u8 *)obj->obj + 3) & 0x7F) >= 5)
                {
                    obj->obj->state = 4;
                    func_80164F34(obj->obj, &obj->pos, (SVECTOR *)a1, 30, 45);
                }
                func_8011BC6C(pos, 0, *(u16 *)&obj->unk1E >> 1, 72, 0, 0);
                func_8016D6BC((AnimSteps *)obj->obj, 1);
                func_8013CAE0((SoundBank *)D_801C34F4, 14, pos);
            }
            break;
        case 0x1FD:
            size = (s32)size >> 2;
            func_8011D5A0(pos, 0, (1 << (33 - Lzc(size))) - 1, 15, size, 15, 72, 73, 128, 12);
            if ((s32)size < 5)
            {
                func_8013CAE0((SoundBank *)D_801C34F4, 15, pos);
            }
            else
            {
                func_8013CAE0((SoundBank *)D_801C34F4, 16, pos);
            }
            obj->unk1C = 5;
            break;
        }
        if ((obj->obj->hdr.word & 0xFFF0) != 0x1FC0)
        {
            func_8016D6BC((AnimSteps *)obj->obj, 1);
            if ((*(u8 *)((u8 *)obj->obj + 3) & 0x7F) >= 3)
            {
                obj->obj->state = 2;
                func_80164F34(obj->obj, &obj->pos, (SVECTOR *)a1, 30, 45);
            }
            obj->obj->state = 1;
        }
    }
    else if (cause != 1)
    {
        if (hit->unk10->unk20 != 3)
        {
            func_8011BC6C(pos, 0, size & 0xFFFF, 5, 0, 0);
        }
        else if ((rand() & 3) == 0)
        {
            func_8011BC6C(pos, 0, 8, 25, 0, 0);
        }
    }
}

void *func_8011ABF8(u8 *p)
{
    return p + 4;
}

u8 func_8011AC00(Obj *o)
{
    return o->unk10->hdr.f.unk2;
}

} /* extern "C" */
