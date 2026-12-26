/* GT PSP EBOOT 0x0027528c - Object.toString native. */
/* Adapted in part from amt911/gran-turismo-decomp, MIT by permission (see THIRD_PARTY.md) */
#include "adhoc.h"

void adhoc_object_to_string(GT_PTR32(GtAdhocObject) *result, GT_PTR32(GtAdhocObject) *self)
{
    GtAdhocObject *object;
    GtAdhocObject *value GT_SLOT_INIT;
    GtAdhocString *text GT_SLOT_INIT;
    u8 tmp[16];

    object = GT_LOAD_P(GtAdhocObject, *self);
    if (object == 0)
        gt_assert_fail(s_HObject_004ace38);
    text = 0;
    GT_LOAD_FN(GtFn_GtAdhocValueVtbl_to_string, GT_LOAD_P(const GtAdhocValueVtbl, object->vtbl)->to_string)((GT_PTR32(GtAdhocString) *) &text, object);
    value = 0;
    gt_new_string_object_002692d4((GT_PTR32(GtAdhocObject) *) &value, (GT_PTR32(GtAdhocString) *) &text);
    if (result != (GT_PTR32(GtAdhocObject) *) &value)
        gt_holder_assign(result, value);
    gt_holder_release(&value);
    gt_string_drop_cow(text, tmp);
}
