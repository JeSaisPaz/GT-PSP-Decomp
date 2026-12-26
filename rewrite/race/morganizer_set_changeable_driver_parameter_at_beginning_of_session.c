/* GT PSP EBOOT 0x000279C4 - morganizer_set_changeable_driver_parameter_at_beginning_of_session. */
#include "race.h"

void morganizer_set_changeable_driver_parameter_at_beginning_of_session(GtHValue *out,
                                                                        GtAdhocContext *ctx,
                                                                        s32 argc, GT_PTR32(GtHObject) *argv)
{
    GtHValue self;
    GtHValue driver_value;
    OrganizerHandle *h;
    CarDriverParameterHandle *driver;
    s32 entry;
    s32 slot = -1;

    (void)out;
    if (argc <= 2)
        return;
    adhoc_as_class_000257a8(&self, ctx);
    if (GT_LOAD_P(GtHObject, self.object) == 0)
        gt_hvalue_throw(s_MOrganizer_004962f8);
    h = core_accessors_000254d0((MOrganizer *)GT_LOAD_P(GtHObject, self.object));
    gt_hvalue_release(&self);
    if (GT_LOAD_P(GtHObject, argv[0]) == 0)
        gt_hvalue_throw(s_HObject_004962b4);
    entry = GT_LOAD_FN(GtFn_GtHObjectVtbl_to_int, GT_LOAD_P(const GtHObjectVtbl, GT_LOAD_P(GtHObject, argv[0])->vtbl)->to_int)(GT_LOAD_P(GtHObject, argv[0]));
    if (GT_LOAD_P(GtHObject, argv[1]) != 0)
        slot = GT_LOAD_FN(GtFn_GtHObjectVtbl_to_int, GT_LOAD_P(const GtHObjectVtbl, GT_LOAD_P(GtHObject, argv[1])->vtbl)->to_int)(GT_LOAD_P(GtHObject, argv[1]));
    mcar_driver_parameter_from_arg_00049660(&driver_value, argv + 2);
    if (GT_LOAD_P(GtHObject, driver_value.object) == 0)
        gt_hvalue_throw(s_MCarDriverParameter_0049632c);
    driver = mcar_driver_parameter_handle_000493d8(GT_LOAD_P(GtHObject, driver_value.object));
    gt_hvalue_release(&driver_value);
    organizer_set_changeable_driver_parameter_0005ad58(h, entry, slot, driver);
}
