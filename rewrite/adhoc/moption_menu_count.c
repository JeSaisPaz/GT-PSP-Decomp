/* GT PSP EBOOT 0x001b2e00 - MOptionMenu.Count native. */
/* Adapted in part from amt911/gran-turismo-decomp, MIT by permission (see THIRD_PARTY.md) */
#include "adhoc.h"

u32 adhoc_moption_menu_count(GT_PTR32(GtAdhocObject) *result, GT_PTR32(GtAdhocObject) *self)
{
    GtAdhocObject *menu GT_SLOT_INIT;
    u32 count;

    menu = 0;
    adhoc_as_class_001b2204(&menu, self);
    if (menu == 0)
        gt_assert_fail(s_MOptionMenu_004a1920);
    count = gt_option_menu_count_001b1828(menu);
    gt_ad_hoc_return_int(result, count);
    return gt_holder_release(&menu);
}
