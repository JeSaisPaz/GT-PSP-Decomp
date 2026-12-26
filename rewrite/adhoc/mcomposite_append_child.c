/* GT PSP EBOOT 0x001fd668 - MComposite.appendChild native. */
/* Adapted in part from amt911/gran-turismo-decomp, MIT by permission (see THIRD_PARTY.md) */
#include "adhoc.h"

void adhoc_mcomposite_append_child(GT_PTR32(GtAdhocObject) *result, GT_PTR32(GtAdhocObject) *self,
                                   u32 argc, GT_PTR32(GtAdhocObject) *argv)
{
    GtAdhocObject *composite GT_SLOT_INIT;
    GtAdhocObject *context GT_SLOT_INIT;
    GtAdhocObject *child GT_SLOT_INIT;

    (void)result;
    if (argc == 1u) {
        composite = 0;
        adhoc_as_class_001fd338(&composite, self);
        child = 0;
        adhoc_as_class_00165244(&child, argv);
        if (composite == 0)
            gt_assert_fail(s_MComposite_004a4b14);
        GT_LOAD_FN(GtFn_GtAdhocValueVtbl_append_child, GT_LOAD_P(const GtAdhocValueVtbl, composite->vtbl)->append_child)(composite, 0, child);
        gt_holder_release(&child);
        gt_holder_release(&composite);
    } else if (argc == 2u) {
        composite = 0;
        adhoc_as_class_001fd338(&composite, self);
        context = 0;
        adhoc_as_class_001a7370(&context, argv);
        child = 0;
        adhoc_as_class_00165244(&child, argv + 1);
        if (composite == 0)
            gt_assert_fail(s_MComposite_004a4b14);
        GT_LOAD_FN(GtFn_GtAdhocValueVtbl_append_child, GT_LOAD_P(const GtAdhocValueVtbl, composite->vtbl)->append_child)(composite, context, child);
        gt_holder_release(&child);
        gt_holder_release(&context);
        gt_holder_release(&composite);
    }
}
