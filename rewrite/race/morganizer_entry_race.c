/* GT PSP EBOOT 0x0002A134 - morganizer_entry_race. */
#include "race.h"

void morganizer_entry_race(GtHValue *out, GtAdhocContext *ctx, s32 argc, GT_PTR32(GtHObject) *argv)
{
    GtHValue self;
    GtHValue car_slot;
    GtHValue result;
    OrganizerHandle *h;
    CarParameterHandle *car = 0;
    s32 entry;
    s32 status;

    if (argc <= 0)
        return;
    adhoc_as_class_000257a8(&self, ctx);
    if (GT_LOAD_P(GtHObject, self.object) == 0)
        gt_hvalue_throw(s_MOrganizer_004962f8);
    h = core_accessors_000254d0((MOrganizer *)GT_LOAD_P(GtHObject, self.object));
    gt_hvalue_release(&self);
    if (argc > 1) {
        mcar_parameter_from_arg_000507c4(&car_slot, argv + 1);
        if (GT_LOAD_P(GtHObject, car_slot.object) == 0)
            gt_hvalue_throw(s_MCarParameter_00496340);
        car = mcar_parameter_handle_00050678(GT_LOAD_P(GtHObject, car_slot.object));
        gt_hvalue_release(&car_slot);
    }
    if (GT_LOAD_P(GtHObject, argv[0]) == 0)
        gt_hvalue_throw(s_HObject_004962b4);
    entry = GT_LOAD_FN(GtFn_GtHObjectVtbl_to_int, GT_LOAD_P(const GtHObjectVtbl, GT_LOAD_P(GtHObject, argv[0])->vtbl)->to_int)(GT_LOAD_P(GtHObject, argv[0]));
    status = organizer_entry_race_0005cfd8(h, entry, car);
    gt_hvalue_new_bool_00293a6c(&result, (u8)status);
    if (out != &result)
        gt_hvalue_assign(out, GT_LOAD_P(GtHObject, result.object));
    gt_hvalue_release(&result);
}
