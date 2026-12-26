/* GT PSP EBOOT 0x001b3fd8 - MOptionMenu.setIndex native. */
/* Adapted in part from amt911/gran-turismo-decomp, MIT by permission (see THIRD_PARTY.md) */
#include "adhoc.h"

void adhoc_moption_menu_set_index(GT_PTR32(GtAdhocObject) *result, GT_PTR32(GtAdhocObject) *self,
                                  u32 argc, GT_PTR32(GtAdhocObject) *argv)
{
    GtAdhocObject *context GT_SLOT_INIT;
    GtAdhocObject *menu GT_SLOT_INIT;
    GtAdhocObject *arg;
    u32 index;

    (void)result;
    if ((s32)argc <= 1)
        return;
    context = 0;
    if (GT_LOAD_P(GtAdhocObject, argv[0]) != 0) {
        adhoc_as_class_001a7370(&context, argv);
        gt_holder_release(&context);
    }
    menu = 0;
    adhoc_as_class_001b2204(&menu, self);
    if (menu == 0)
        gt_assert_fail(s_MOptionMenu_004a1920);
    arg = GT_LOAD_P(GtAdhocObject, argv[1]);
    if (arg == 0)
        gt_assert_fail(s_HObject_004a1908);
    index = (u32)GT_LOAD_FN(GtFn_GtAdhocValueVtbl_to_int, GT_LOAD_P(const GtAdhocValueVtbl, arg->vtbl)->to_int)(arg);
    gt_option_menu_set_index_001b3c80(menu, context, index);
    gt_holder_release(&menu);
}
