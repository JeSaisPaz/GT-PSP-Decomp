/* GT PSP EBOOT 0x001b22bc - MOptionMenu.applyAppend native. */
/* Adapted in part from amt911/gran-turismo-decomp, MIT by permission (see THIRD_PARTY.md) */
#include "adhoc.h"

void adhoc_moption_menu_apply_append(GT_PTR32(GtAdhocObject) *result, GT_PTR32(GtAdhocObject) *self,
                                     u32 argc, GT_PTR32(GtAdhocObject) *argv)
{
    GtAdhocObject *context GT_SLOT_INIT;
    GtAdhocObject *menu GT_SLOT_INIT;

    (void)result;
    if ((s32)argc <= 0)
        return;
    context = 0;
    adhoc_as_class_001a7370(&context, argv);
    menu = 0;
    adhoc_as_class_001b2204(&menu, self);
    if (menu == 0)
        gt_assert_fail(s_MOptionMenu_004a1920);
    GT_LOAD_FN(GtFn_GtAdhocValueVtbl_apply_append, GT_LOAD_P(const GtAdhocValueVtbl, menu->vtbl)->apply_append)(menu, context);
    gt_holder_release(&menu);
    gt_holder_release(&context);
}
