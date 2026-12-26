/* GT PSP EBOOT 0x001f9bbc - MEvent.dispatchEvent native. */
/* Adapted in part from amt911/gran-turismo-decomp, MIT by permission (see THIRD_PARTY.md) */
#include "adhoc.h"

u32 adhoc_mevent_dispatch_event(GT_PTR32(GtAdhocObject) *result, GT_PTR32(GtAdhocObject) *self)
{
    GtAdhocObject *event GT_SLOT_INIT;
    u32 handled;

    event = 0;
    adhoc_as_class_001f9b7c(&event, self);
    if (event == 0)
        gt_assert_fail(s_MEvent_004a4818);
    handled = GT_LOAD_FN(GtFn_GtAdhocValueVtbl_set_name, GT_LOAD_P(const GtAdhocValueVtbl, event->vtbl)->set_name)(event); /* class slot +0x108: dispatch() */
    gt_ad_hoc_return_int(result, handled);
    return gt_holder_release(&event);
}
