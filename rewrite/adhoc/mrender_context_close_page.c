/* GT PSP EBOOT 0x001abe00 - MRenderContext.closePage native. */
/* Adapted in part from amt911/gran-turismo-decomp, MIT by permission (see THIRD_PARTY.md) */
#include "adhoc.h"

void adhoc_mrender_context_close_page(GT_PTR32(GtAdhocObject) *result, GT_PTR32(GtAdhocObject) *self,
                                      u32 argc, GT_PTR32(GtAdhocObject) *argv)
{
    GtAdhocObject *page GT_SLOT_INIT;
    GtAdhocObject *context GT_SLOT_INIT;

    (void)result;
    if (argc != 1u)
        return;
    page = 0;
    adhoc_as_class_0019f54c(&page, argv);
    context = 0;
    adhoc_as_class_001a7370(&context, self);
    if (context == 0)
        gt_assert_fail(s_MRenderContext_004a10c4);
    gt_render_context_close_page_001abc78(context, page);
    gt_holder_release(&context);
    gt_holder_release(&page);
}
