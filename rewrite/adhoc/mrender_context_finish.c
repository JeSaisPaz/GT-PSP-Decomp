/* GT PSP EBOOT 0x001a75d8 - MRenderContext.finish native. */
/* Adapted in part from amt911/gran-turismo-decomp, MIT by permission (see THIRD_PARTY.md) */
#include "adhoc.h"

void adhoc_mrender_context_finish(GT_PTR32(GtAdhocObject) *result, GT_PTR32(GtAdhocObject) *self,
                                  u32 argc, GT_PTR32(GtAdhocObject) *argv)
{
    GtAdhocObject *context_holder GT_SLOT_INIT;
    GtUiRenderContext *context;

    (void)result;
    (void)argv;
    if (argc != 0u)
        return;
    context_holder = 0;
    adhoc_as_class_001a7370(&context_holder, self);
    if (context_holder == 0)
        gt_assert_fail(s_MRenderContext_004a10c4);
    context = (GtUiRenderContext *)(void *)context_holder;
    gt_render_context_finish_00177b68(GT_LOAD_P(void, context->update_context));
    gt_holder_release(&context_holder);
}
