/* GT PSP EBOOT 0x0026b9ec - String.upcase native. */
/* Adapted in part from amt911/gran-turismo-decomp, MIT by permission (see THIRD_PARTY.md) */
#include "adhoc.h"

u32 adhoc_string_upcase(GT_PTR32(GtAdhocObject) *result, GT_PTR32(GtAdhocObject) *self)
{
    GtAdhocObject *string GT_SLOT_INIT;
    GtAdhocObject *value GT_SLOT_INIT;

    string = 0;
    adhoc_as_class_00268410(&string, self);
    if (string == 0)
        gt_assert_fail(s_HString_004ac754);
    value = 0;
    gt_string_upcase_0026b888((GT_PTR32(GtAdhocObject) *) &value, string);
    if (result != (GT_PTR32(GtAdhocObject) *) &value)
        gt_holder_assign(result, value);
    gt_holder_release(&value);
    return gt_holder_release(&string);
}
