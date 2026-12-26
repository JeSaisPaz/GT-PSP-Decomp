/* GT PSP EBOOT 0x00051d78 - MCarParameter.setFrontTireCategory native. */
/* Adapted in part from amt911/gran-turismo-decomp, MIT by permission (see THIRD_PARTY.md) */
#include "adhoc.h"

void adhoc_mcar_parameter_set_front_tire_category(GT_PTR32(GtAdhocObject) *result,
                                                  GT_PTR32(GtAdhocObject) *self,
                                                  u32 argc, GT_PTR32(GtAdhocObject) *argv)
{
    GtAdhocObject *holder GT_SLOT_INIT;
    GtAdhocObject *core;
    u32 category;
    u32 ok;

    if ((s32)argc <= 0)
        return;
    holder = 0;
    adhoc_as_class_000507c4(&holder, self);
    if (holder == 0)
        gt_assert_fail(s_MCarParameter_0049a188);
    core = gt_car_parameter_core_00050678(holder);
    gt_holder_release(&holder);
    if (GT_LOAD_P(GtAdhocObject, argv[0]) == 0)
        gt_assert_fail(s_HObject_0049a14c);
    category = (u32)gt_ad_hoc_to_int(GT_LOAD_P(GtAdhocObject, argv[0]));
    ok = gt_car_parameter_set_front_tire_000a2494(core, category);
    gt_ad_hoc_return_int(result, ok);
}
