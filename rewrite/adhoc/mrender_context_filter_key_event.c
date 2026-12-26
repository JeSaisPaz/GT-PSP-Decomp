/* GT PSP EBOOT 0x001a73ec - MRenderContext.filterKeyEvent native. */
/* Adapted in part from amt911/gran-turismo-decomp, MIT by permission (see THIRD_PARTY.md) */
#include "adhoc.h"

u32 adhoc_mrender_context_filter_key_event(GT_PTR32(GtAdhocObject) *result, GT_PTR32(GtAdhocObject) *self)
{
    GtAdhocObject *context_holder GT_SLOT_INIT;
    GtUiRenderContext *context;
    void *update_context;
    void *filter;

    (void)result;
    context_holder = 0;
    adhoc_as_class_001a7370(&context_holder, self);
    if (context_holder == 0)
        gt_assert_fail(s_MRenderContext_004a10c4);
    context = (GtUiRenderContext *)(void *)context_holder;
    update_context = GT_LOAD_P(void, context->update_context);
    filter = gt_key_filter_001d1b30();
    gt_update_context_set_key_filter_00177b18(update_context, filter);
    return gt_holder_release(&context_holder);
}
