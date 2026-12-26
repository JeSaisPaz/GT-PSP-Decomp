/* GT PSP EBOOT 0x00053a78 - MCarParameter.getPP1000 native. */
/* Adapted in part from amt911/gran-turismo-decomp, MIT by permission (see THIRD_PARTY.md) */
#include "adhoc.h"

void adhoc_mcar_parameter_get_pp1000(GT_PTR32(GtAdhocObject) *result, GT_PTR32(GtAdhocObject) *self)
{
    GtAdhocObject *holder GT_SLOT_INIT;
    GtAdhocObject *core;
    float pp;

    holder = 0;
    adhoc_as_class_000507c4(&holder, self);
    if (holder == 0)
        gt_assert_fail(s_MCarParameter_0049a188);
    core = gt_car_parameter_core_00050678(holder);
    pp = gt_car_parameter_pp_000a1ae4(core);
    gt_holder_release(&holder);
    gt_ad_hoc_return_int(result, (u32)(s32)(pp * 1000.0f));
}
