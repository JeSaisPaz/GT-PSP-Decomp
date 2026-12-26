/* GT PSP EBOOT 0x001fd9a0 - MComposite.clearWindow native. */
/* Adapted in part from amt911/gran-turismo-decomp, MIT by permission (see THIRD_PARTY.md) */
#include "adhoc.h"

void adhoc_mcomposite_clear_window(GT_PTR32(GtAdhocObject) *result, GT_PTR32(GtAdhocObject) *self,
                                   u32 argc, GT_PTR32(GtAdhocObject) *argv)
{
    GtAdhocObject *composite GT_SLOT_INIT;
    GtAdhocObject *context GT_SLOT_INIT;

    (void)result;
    if ((s32)argc <= 0)
        return;
    composite = 0;
    adhoc_as_class_001fd338(&composite, self);
    context = 0;
    adhoc_as_class_001a7370(&context, argv);
    if (composite == 0)
        gt_assert_fail(s_MComposite_004a4b14);
    GT_LOAD_FN(GtFn_GtAdhocValueVtbl_clear_window, GT_LOAD_P(const GtAdhocValueVtbl, composite->vtbl)->clear_window)(composite, context);
    gt_holder_release(&context);
    gt_holder_release(&composite);
}
