/* GT PSP EBOOT 0x001fe35c - MComposite.getChild native. */
/* Adapted in part from amt911/gran-turismo-decomp, MIT by permission (see THIRD_PARTY.md) */
#include "adhoc.h"

void adhoc_mcomposite_get_child(GT_PTR32(GtAdhocObject) *result, GT_PTR32(GtAdhocObject) *self,
                                u32 argc, GT_PTR32(GtAdhocObject) *argv)
{
    GtAdhocObject *composite GT_SLOT_INIT;
    GtAdhocObject *arg;
    GtAdhocObject *raw GT_SLOT_INIT;
    GtAdhocObject *value GT_SLOT_INIT;
    s32 index;

    if ((s32)argc <= 0)
        return;
    composite = 0;
    adhoc_as_class_001fd338(&composite, self);
    if (composite == 0)
        gt_assert_fail(s_MComposite_004a4b14);
    arg = GT_LOAD_P(GtAdhocObject, argv[0]);
    if (arg == 0)
        gt_assert_fail(s_HObject_004a4b0c);
    index = GT_LOAD_FN(GtFn_GtAdhocValueVtbl_to_int, GT_LOAD_P(const GtAdhocValueVtbl, arg->vtbl)->to_int)(arg);
    raw = (GtAdhocObject *)gt_composite_child_001fcbf4(composite, (u32)index);
    value = 0;
    gt_holder_copy_00165188(&value, &raw);
    if (result != (GT_PTR32(GtAdhocObject) *) &value)
        gt_holder_assign(result, value);
    gt_holder_release(&value);
    gt_holder_release(&composite);
}
