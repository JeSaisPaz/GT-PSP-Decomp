/* GT PSP EBOOT 0x00175514 - MUpdateContext.getRenderContext native. */
/* Adapted in part from amt911/gran-turismo-decomp, MIT by permission (see THIRD_PARTY.md) */
#include "adhoc.h"

u32 adhoc_mupdate_context_get_render_context(GT_PTR32(GtAdhocObject) *result, GT_PTR32(GtAdhocObject) *self)
{
    GtAdhocObject *update GT_SLOT_INIT;
    GtAdhocObject *raw GT_SLOT_INIT;
    GtAdhocObject *value GT_SLOT_INIT;

    update = 0;
    adhoc_as_class_00174000(&update, self);
    if (update == 0)
        gt_assert_fail(s_MUpdateContext_0049ef94);
    raw = (GtAdhocObject *)gt_update_context_render_00173260(update);
    value = 0;
    gt_holder_copy_001a7244(&value, &raw);
    if (result != (GT_PTR32(GtAdhocObject) *) &value)
        gt_holder_assign(result, value);
    gt_holder_release(&value);
    return gt_holder_release(&update);
}
