/* GT PSP EBOOT 0x001a754c - MRenderContext.pushEvent native. */
/* Adapted in part from amt911/gran-turismo-decomp, MIT by permission (see THIRD_PARTY.md) */
#include "adhoc.h"

void adhoc_mrender_context_push_event(GT_PTR32(GtAdhocObject) *result, GT_PTR32(GtAdhocObject) *self,
                                      u32 argc, GT_PTR32(GtAdhocObject) *argv)
{
    GtAdhocObject *context_holder GT_SLOT_INIT;
    GtAdhocObject *event GT_SLOT_INIT;
    GtUiRenderContext *context;
    void *events;

    (void)result;
    if (argc != 1u)
        return;
    context_holder = 0;
    adhoc_as_class_001a7370(&context_holder, self);
    if (context_holder == 0)
        gt_assert_fail(s_MRenderContext_004a10c4);
    context = (GtUiRenderContext *)(void *)context_holder;
    events = GT_LOAD_P(void, context->update_context);
    event = 0;
    adhoc_as_class_001f9b7c(&event, argv);
    gt_push_event_0017383c(events, (GT_PTR32(GtAdhocObject) *) &event);
    gt_holder_release(&event);
    gt_holder_release(&context_holder);
}
