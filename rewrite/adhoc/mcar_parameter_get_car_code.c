/* GT PSP EBOOT 0x000518f8 - MCarParameter.getCarCode native. */
/* Adapted in part from amt911/gran-turismo-decomp, MIT by permission (see THIRD_PARTY.md) */
#include "adhoc.h"

void adhoc_mcar_parameter_get_car_code(GT_PTR32(GtAdhocObject) *result, GT_PTR32(GtAdhocObject) *self)
{
    GtAdhocObject *holder GT_SLOT_INIT;
    GtAdhocObject *core;
    u64 code;

    holder = 0;
    adhoc_as_class_000507c4(&holder, self);
    if (holder == 0)
        gt_assert_fail(s_MCarParameter_0049a188);
    core = gt_car_parameter_core_00050678(holder);
    gt_holder_release(&holder);
    code = gt_car_parameter_car_code_000a1ee0(core);
    gt_ad_hoc_return_long(result, self, (u32)code, (u32)(code >> 32));
}
