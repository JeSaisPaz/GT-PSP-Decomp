/* GT PSP EBOOT 0x00275128 - Object.toULong native. */
/* Adapted in part from amt911/gran-turismo-decomp, MIT by permission (see THIRD_PARTY.md) */
#include "adhoc.h"

void adhoc_object_to_ulong(GT_PTR32(GtAdhocObject) *result, GT_PTR32(GtAdhocObject) *self)
{
    GtAdhocObject *object;
    u64 value;

    object = GT_LOAD_P(GtAdhocObject, *self);
    if (object == 0)
        gt_assert_fail(s_HObject_004ace38);
    value = GT_LOAD_FN(GtFn_GtAdhocValueVtbl_to_ulong, GT_LOAD_P(const GtAdhocValueVtbl, object->vtbl)->to_ulong)(object);
    gt_ad_hoc_return_long(result, self, (u32)value, (u32)(value >> 32));
}
