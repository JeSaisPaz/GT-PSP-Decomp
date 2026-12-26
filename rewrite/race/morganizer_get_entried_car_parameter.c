/* GT PSP EBOOT 0x0002C74C - morganizer_get_entried_car_parameter. */
#include "race.h"

void morganizer_get_entried_car_parameter(GtHValue *out, GtAdhocContext *ctx, s32 argc, GT_PTR32(GtHObject) *argv)
{
    GtHValue self;
    GtHValue result;
    OrganizerHandle *h;
    CarParameterHandle *car;
    s32 entry;
    u32 flag = 0;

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
            flag = (u32)GT_LOAD_FN(GtFn_GtHObjectVtbl_to_bool, GT_LOAD_P(const GtHObjectVtbl, GT_LOAD_P(GtHObject, argv[1])->vtbl)->to_bool)(GT_LOAD_P(GtHObject, argv[1]));
        }
        car = organizer_get_entried_car_parameter_0005ac28(h, entry);
        if (car != 0) {
            gt_hvalue_new_car_parameter_00053ee4(&result, car, flag);
            if (out != &result)
                gt_hvalue_assign(out, GT_LOAD_P(GtHObject, result.object));
            gt_hvalue_release(&result);
        }
    }
}
