/* GT PSP EBOOT 0x001a9804 - MRenderContext.getUpdateContext native. */
/* Adapted in part from amt911/gran-turismo-decomp, MIT by permission (see THIRD_PARTY.md) */
#include "adhoc.h"

u32 adhoc_mrender_context_get_update_context(GT_PTR32(GtAdhocObject) *result, GT_PTR32(GtAdhocObject) *self)
{
    GtAdhocObject *context_holder GT_SLOT_INIT;
    GtAdhocObject *raw GT_SLOT_INIT;
    GtAdhocObject *value GT_SLOT_INIT;
    GtUiRenderContext *context;

    context_holder = 0;
    adhoc_as_class_001a7370(&context_holder, self);
    if (context_holder == 0)
        gt_assert_fail(s_MRenderContext_004a10c4);
    context = (GtUiRenderContext *)(void *)context_holder;
    raw = GT_LOAD_P(void, context->update_context);
    value = 0;
    gt_holder_copy_00173ae4(&value, &raw);
    if (result != (GT_PTR32(GtAdhocObject) *) &value)
        gt_holder_assign(result, value);
    gt_holder_release(&value);
    return gt_holder_release(&context_holder);
}
