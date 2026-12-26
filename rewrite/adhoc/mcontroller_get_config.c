/* GT PSP EBOOT 0x000347dc - MController.getConfig native. */
/* Adapted in part from amt911/gran-turismo-decomp, MIT by permission (see THIRD_PARTY.md) */
#include "adhoc.h"

u32 adhoc_mcontroller_get_config(GT_PTR32(GtAdhocObject) *result, GT_PTR32(GtAdhocObject) *self,
                                  u32 argc, GT_PTR32(GtAdhocObject) *argv)
{
    GtAdhocObject *holder GT_SLOT_INIT;
    GtAdhocObject *owner;
    GtAdhocObject *out GT_SLOT_INIT;
    u32 index;

    index = 0;
    if ((s32)argc > 0) {
        if (GT_LOAD_P(GtAdhocObject, argv[0]) == 0)
            gt_assert_fail(s_HObject_00497a2c);
        index = (u32)gt_ad_hoc_to_int(GT_LOAD_P(GtAdhocObject, argv[0]));
    }
    holder = 0;
    adhoc_as_class_000338f0(&holder, self);
    if (holder == 0)
        gt_assert_fail(s_MController_00497ab4);
    owner = gt_controller_core_00033498(holder, 0);
    gt_holder_release(&holder);
    out = 0;
    gt_wrap_controller_config_00034380((GT_PTR32(GtAdhocObject) *) &out, owner, index);
    if (result != (GT_PTR32(GtAdhocObject) *) &out)
        gt_holder_assign(result, out);
    return gt_holder_release(&out);
}
