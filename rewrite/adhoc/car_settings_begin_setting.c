/* GT PSP EBOOT 0x0004b760 - car-settings beginSetting native. */
/* Adapted in part from amt911/gran-turismo-decomp, MIT by permission (see THIRD_PARTY.md) */
#include "adhoc.h"

u32 adhoc_car_settings_begin_setting(GT_PTR32(GtAdhocObject) *result, GT_PTR32(GtAdhocObject) *self)
{
    GtAdhocObject *holder GT_SLOT_INIT;
    GtAdhocObject *core;

    (void)result;
    holder = 0;
    adhoc_as_class_000507c4(&holder, self);
    if (holder == 0)
        gt_assert_fail(s_MCarParameter_004993bc);
    core = gt_car_parameter_core_00050678(holder);
    gt_car_settings_begin_000a257c(core);
    return gt_holder_release(&holder);
}
