/* GT PSP EBOOT 0x0005394c - MCarParameter.isATOnly native. */
/* Adapted in part from amt911/gran-turismo-decomp, MIT by permission (see THIRD_PARTY.md) */
#include "adhoc.h"

void adhoc_mcar_parameter_is_at_only(GT_PTR32(GtAdhocObject) *result, GT_PTR32(GtAdhocObject) *self)
{
    GtAdhocObject *holder GT_SLOT_INIT;
    GtAdhocObject *core;
    GtAdhocObject *info;
    u32 only;

    holder = 0;
    adhoc_as_class_000507c4(&holder, self);
    if (holder == 0)
        gt_assert_fail(s_MCarParameter_0049a188);
    core = gt_car_parameter_core_00050678(holder);
    info = gt_car_parameter_transmission_000a2608(core);
    gt_holder_release(&holder);
    only = gt_transmission_is_at_only_0012e5e0(info, self);
    gt_ad_hoc_return_bool(result, only);
}
