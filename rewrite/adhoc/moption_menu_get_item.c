/* GT PSP EBOOT 0x001b2ce8 - MOptionMenu.getItem native. */
/* Adapted in part from amt911/gran-turismo-decomp, MIT by permission (see THIRD_PARTY.md) */
#include "adhoc.h"

u32 adhoc_moption_menu_get_item(GT_PTR32(GtAdhocObject) *result, GT_PTR32(GtAdhocObject) *self,
                                 u32 argc, GT_PTR32(GtAdhocObject) *argv)
{
    GtAdhocObject *menu GT_SLOT_INIT;
    GtAdhocObject *arg;
    GtAdhocObject *value GT_SLOT_INIT;
    u32 index;

    if ((s32)argc < 1) {
        menu = 0;
        adhoc_as_class_001b2204(&menu, self);
        if (menu == 0)
            gt_assert_fail(s_MOptionMenu_004a1920);
        value = 0;
        gt_option_menu_current_001b1e18((GT_PTR32(GtAdhocObject) *) &value, menu);
        if (result != (GT_PTR32(GtAdhocObject) *) &value)
            gt_holder_assign(result, value);
        gt_holder_release(&value);
        return gt_holder_release(&menu);
    } else {
        menu = 0;
        adhoc_as_class_001b2204(&menu, self);
        if (menu == 0)
            gt_assert_fail(s_MOptionMenu_004a1920);
        arg = GT_LOAD_P(GtAdhocObject, argv[0]);
        if (arg == 0)
            gt_assert_fail(s_HObject_004a1908);
        index = (u32)GT_LOAD_FN(GtFn_GtAdhocValueVtbl_to_int, GT_LOAD_P(const GtAdhocValueVtbl, arg->vtbl)->to_int)(arg);
        value = 0;
        gt_option_menu_item_001b1db4((GT_PTR32(GtAdhocObject) *) &value, menu, index);
        if (result != (GT_PTR32(GtAdhocObject) *) &value)
            gt_holder_assign(result, value);
        gt_holder_release(&value);
        return gt_holder_release(&menu);
    }
}
