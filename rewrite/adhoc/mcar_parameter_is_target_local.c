/* GT PSP EBOOT 0x0005200c - MCarParameter.isTargetLocal native. */
/* Adapted in part from amt911/gran-turismo-decomp, MIT by permission (see THIRD_PARTY.md) */
#include "adhoc.h"

void adhoc_mcar_parameter_is_target_local(GT_PTR32(GtAdhocObject) *result, GT_PTR32(GtAdhocObject) *self)
{
    GtAdhocObject *holder GT_SLOT_INIT;
    GtAdhocObject *core;
    u32 local;

    holder = 0;
    adhoc_as_class_000507c4(&holder, self);
    if (holder == 0)
        gt_assert_fail(s_MCarParameter_0049a188);
    core = gt_car_parameter_core_00050678(holder);
    gt_holder_release(&holder);
    local = 0;
    if (gt_car_parameter_has_target_000a1928(core) != 0) {
        if (gt_car_parameter_is_remote_000a1984(core) == 0)
            local = 1;
    }
    gt_ad_hoc_return_int(result, local);
}
