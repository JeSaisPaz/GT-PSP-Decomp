/* GT PSP EBOOT 0x00050acc - MCarParameter.endPartsChange native. */
/* Adapted in part from amt911/gran-turismo-decomp, MIT by permission (see THIRD_PARTY.md) */
#include "adhoc.h"

u32 adhoc_mcar_parameter_end_parts_change(GT_PTR32(GtAdhocObject) *result, GT_PTR32(GtAdhocObject) *self)
{
    GtAdhocObject *holder GT_SLOT_INIT;
    GtAdhocObject *core;

    (void)result;
    holder = 0;
    adhoc_as_class_000507c4(&holder, self);
    if (holder == 0)
        gt_assert_fail(s_MCarParameter_0049a188);
    core = gt_car_parameter_core_00050678(holder);
    gt_car_parameter_end_parts_change_000a1cd0(core);
    return gt_holder_release(&holder);
}
