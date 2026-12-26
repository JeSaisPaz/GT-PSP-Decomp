/* GT PSP EBOOT 0x00175174 - MUpdateContext.getPadButtonState native. */
/* Adapted in part from amt911/gran-turismo-decomp, MIT by permission (see THIRD_PARTY.md) */
#include "adhoc.h"

void adhoc_mupdate_context_get_pad_button_state(GT_PTR32(GtAdhocObject) *result, GT_PTR32(GtAdhocObject) *self,
                                                u32 argc, GT_PTR32(GtAdhocObject) *argv)
{
    GtAdhocObject *update GT_SLOT_INIT;
    GtAdhocObject *arg;
    u32 button;
    u32 state;

    if (argc != 1u)
        return;
    update = 0;
    adhoc_as_class_00174000(&update, self);
    if (update == 0)
        gt_assert_fail(s_MUpdateContext_0049ef94);
    arg = GT_LOAD_P(GtAdhocObject, argv[0]);
    if (arg == 0)
        gt_assert_fail(s_HObject_0049ef84);
    button = (u32)GT_LOAD_FN(GtFn_GtAdhocValueVtbl_to_int, GT_LOAD_P(const GtAdhocValueVtbl, arg->vtbl)->to_int)(arg);
    state = gt_update_context_pad_button_00173270(update, button);
    gt_ad_hoc_return_int(result, state);
    gt_holder_release(&update);
}
