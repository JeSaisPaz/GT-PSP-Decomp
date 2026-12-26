/* GT PSP EBOOT 0x0002C874 - morganizer_get_entried_driver_parameter. */
#include "race.h"

void morganizer_get_entried_driver_parameter(GtHValue *out, GtAdhocContext *ctx, s32 argc, GT_PTR32(GtHObject) *argv)
{
    GtHValue self;
    GtHValue result;
    OrganizerHandle *h;
    CarDriverParameterHandle *driver;
    s32 entry;
    s32 slot = -1;

    if (argc <= 0)
        return;
    adhoc_as_class_000257a8(&self, ctx);
    if (GT_LOAD_P(GtHObject, self.object) == 0)
        gt_hvalue_throw(s_MOrganizer_004962f8);
    h = core_accessors_000254d0((MOrganizer *)GT_LOAD_P(GtHObject, self.object));
    gt_hvalue_release(&self);
    if (GT_LOAD_P(GtHObject, argv[0]) == 0)
        gt_hvalue_throw(s_HObject_004962b4);
    entry = GT_LOAD_FN(GtFn_GtHObjectVtbl_to_int, GT_LOAD_P(const GtHObjectVtbl, GT_LOAD_P(GtHObject, argv[0])->vtbl)->to_int)(GT_LOAD_P(GtHObject, argv[0]));
    if (entry >= 0) {
        if (argc > 1) {
            if (GT_LOAD_P(GtHObject, argv[1]) == 0)
                gt_hvalue_throw(s_HObject_004962b4);
            slot = GT_LOAD_FN(GtFn_GtHObjectVtbl_to_int, GT_LOAD_P(const GtHObjectVtbl, GT_LOAD_P(GtHObject, argv[1])->vtbl)->to_int)(GT_LOAD_P(GtHObject, argv[1]));
        }
        driver = organizer_get_entried_driver_parameter(h, (u32)entry, slot);
        if (driver != 0) {
            gt_hvalue_new_car_driver_parameter_0004b674(&result, driver);
            if (out != &result)
                gt_hvalue_assign(out, GT_LOAD_P(GtHObject, result.object));
            gt_hvalue_release(&result);
        }
    }
}
