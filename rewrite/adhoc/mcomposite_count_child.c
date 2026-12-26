/* GT PSP EBOOT 0x001fe2dc - MComposite.countChild native. */
/* Adapted in part from amt911/gran-turismo-decomp, MIT by permission (see THIRD_PARTY.md) */
#include "adhoc.h"

u32 adhoc_mcomposite_count_child(GT_PTR32(GtAdhocObject) *result, GT_PTR32(GtAdhocObject) *self)
{
    GtAdhocObject *composite_holder GT_SLOT_INIT;
    GtUiComposite *composite;

    composite_holder = 0;
    adhoc_as_class_001fd338(&composite_holder, self);
    if (composite_holder == 0)
        gt_assert_fail(s_MComposite_004a4b14);
    composite = (GtUiComposite *)(void *)composite_holder;
    gt_ad_hoc_return_int(result, composite->child_count);
    return gt_holder_release(&composite_holder);
}
