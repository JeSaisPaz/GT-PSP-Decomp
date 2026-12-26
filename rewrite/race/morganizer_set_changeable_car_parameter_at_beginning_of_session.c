/* GT PSP EBOOT 0x00027744 - morganizer_set_changeable_car_parameter_at_beginning_of_session. */
#include "race.h"

void morganizer_set_changeable_car_parameter_at_beginning_of_session(GtHValue *out,
                                                                     GtAdhocContext *ctx,
                                                                     s32 argc, GT_PTR32(GtHObject) *argv)
{
    GtHValue self;
    GtHValue car_param;
    OrganizerHandle *h;
    CarParameterHandle *car;
    s32 slot;

    (void)out;
    if (argc <= 1)
        return;
    adhoc_as_class_000257a8(&self, ctx);
    if (GT_LOAD_P(GtHObject, self.object) == 0)
        gt_hvalue_throw(s_MOrganizer_004962f8);
    h = core_accessors_000254d0((MOrganizer *)GT_LOAD_P(GtHObject, self.object));
    gt_hvalue_release(&self);
    if (GT_LOAD_P(GtHObject, argv[0]) == 0)
        gt_hvalue_throw(s_HObject_004962b4);
    slot = GT_LOAD_FN(GtFn_GtHObjectVtbl_to_int, GT_LOAD_P(const GtHObjectVtbl, GT_LOAD_P(GtHObject, argv[0])->vtbl)->to_int)(GT_LOAD_P(GtHObject, argv[0]));
    mcar_parameter_from_arg_000507c4(&car_param, argv + 1);
    if (GT_LOAD_P(GtHObject, car_param.object) == 0)
        gt_hvalue_throw(s_MCarParameter_00496340);
    car = mcar_parameter_handle_00050678(GT_LOAD_P(GtHObject, car_param.object));
    gt_hvalue_release(&car_param);
    organizer_set_changeable_car_parameter_0005ac80(h, slot, car);
}
