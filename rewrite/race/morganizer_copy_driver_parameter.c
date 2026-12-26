/* GT PSP EBOOT 0x00026B54 - morganizer_copy_driver_parameter. */
#include "race.h"

void morganizer_copy_driver_parameter(GtHValue *out, GtAdhocContext *ctx, s32 argc, GT_PTR32(GtHObject) *argv)
{
    GtHValue self;
    GtHValue driver_slot;
    OrganizerHandle *h;
    CarDriverParameterHandle *driver;
    s32 entry;
    s32 slot;

    (void)ctx;
    (void)out;
    if (argc <= 2)
        return;
    adhoc_as_class_000257a8(&self, ctx);
    if (GT_LOAD_P(GtHObject, self.object) == 0)
        gt_hvalue_throw(s_MOrganizer_004962f8);
    h = core_accessors_000254d0((MOrganizer *)GT_LOAD_P(GtHObject, self.object));
    gt_hvalue_release(&self);
    mcar_driver_parameter_from_arg_00049660(&driver_slot, argv + 2);
    if (GT_LOAD_P(GtHObject, driver_slot.object) == 0)
        gt_hvalue_throw(s_MCarDriverParameter_0049632c);
    driver = mcar_driver_parameter_handle_000493d8(GT_LOAD_P(GtHObject, driver_slot.object));
    gt_hvalue_release(&driver_slot);
    if (GT_LOAD_P(GtHObject, argv[0]) == 0)
        gt_hvalue_throw(s_HObject_004962b4);
    entry = GT_LOAD_FN(GtFn_GtHObjectVtbl_to_int, GT_LOAD_P(const GtHObjectVtbl, GT_LOAD_P(GtHObject, argv[0])->vtbl)->to_int)(GT_LOAD_P(GtHObject, argv[0]));
    if (GT_LOAD_P(GtHObject, argv[1]) == 0)
        gt_hvalue_throw(s_HObject_004962b4);
    slot = GT_LOAD_FN(GtFn_GtHObjectVtbl_to_int, GT_LOAD_P(const GtHObjectVtbl, GT_LOAD_P(GtHObject, argv[1])->vtbl)->to_int)(GT_LOAD_P(GtHObject, argv[1]));
    organizer_copy_driver_parameter_0005cff8(h, entry, slot, driver);
}
