/* GT PSP EBOOT 0x002751a0 - Object.toFloat native. */
/* Adapted in part from amt911/gran-turismo-decomp, MIT by permission (see THIRD_PARTY.md) */
#include "adhoc.h"

void adhoc_object_to_float(GT_PTR32(GtAdhocObject) *result, GT_PTR32(GtAdhocObject) *self)
{
    GtAdhocObject *object;

    object = GT_LOAD_P(GtAdhocObject, *self);
    if (object == 0)
        gt_assert_fail(s_HObject_004ace38);
    gt_ad_hoc_return_float(result, GT_LOAD_FN(GtFn_GtAdhocValueVtbl_to_float, GT_LOAD_P(const GtAdhocValueVtbl, object->vtbl)->to_float)(object));
}
