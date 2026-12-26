/* GT PSP EBOOT 0x00053584 - MCarParameter.getPowerScratch native. */
/* Adapted in part from amt911/gran-turismo-decomp, MIT by permission (see THIRD_PARTY.md) */
#include "adhoc.h"

void adhoc_mcar_parameter_get_power_scratch(GT_PTR32(GtAdhocObject) *result, GT_PTR32(GtAdhocObject) *self)
{
    GtAdhocObject *holder GT_SLOT_INIT;
    GtAdhocObject *core;
    u32 power;

    holder = 0;
    adhoc_as_class_000507c4(&holder, self);
    if (holder == 0)
        gt_assert_fail(s_MCarParameter_0049a188);
    core = gt_car_parameter_core_00050678(holder);
    gt_holder_release(&holder);
    power = gt_car_parameter_power_scratch_000a3608(core);
    gt_ad_hoc_return_int(result, power);
}
