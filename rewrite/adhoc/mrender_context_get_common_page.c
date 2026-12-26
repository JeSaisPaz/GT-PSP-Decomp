/* GT PSP EBOOT 0x001aa57c - MRenderContext.getCommonPage native. */
/* Adapted in part from amt911/gran-turismo-decomp, MIT by permission (see THIRD_PARTY.md) */
#include "adhoc.h"

void adhoc_mrender_context_get_common_page(GT_PTR32(GtAdhocObject) *result, GT_PTR32(GtAdhocObject) *self,
                                           u32 argc, GT_PTR32(GtAdhocObject) *argv)
{
    GtAdhocObject *arg;
    GtAdhocObject *context_holder GT_SLOT_INIT;
    GtAdhocObject *page GT_SLOT_INIT;
    GtAdhocObject *value GT_SLOT_INIT;
    GtAdhocString *name GT_SLOT_INIT;
    u8 tmp[16];

    if ((s32)argc <= 0)
        return;
    arg = GT_LOAD_P(GtAdhocObject, argv[0]);
    if (arg == 0)
        gt_assert_fail(s_HObject_004a10bc);
    name = 0;
    GT_LOAD_FN(GtFn_GtAdhocValueVtbl_to_string, GT_LOAD_P(const GtAdhocValueVtbl, arg->vtbl)->to_string)((GT_PTR32(GtAdhocString) *) &name, arg);
    context_holder = 0;
    adhoc_as_class_001a7370(&context_holder, self);
    if (context_holder == 0)
        gt_assert_fail(s_MRenderContext_004a10c4);
    page = gt_render_context_common_page_001a7b0c(context_holder, name);
    gt_holder_release(&context_holder);
    if (page != 0) {
        value = 0;
        gt_holder_copy_00272aac(&value, &page);
        if (result != (GT_PTR32(GtAdhocObject) *) &value)
            gt_holder_assign(result, value);
        gt_holder_release(&value);
    }
    gt_string_drop_cow(name, tmp);
}
