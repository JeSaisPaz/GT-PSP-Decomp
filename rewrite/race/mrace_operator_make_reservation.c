/* GT PSP EBOOT 0x00021C00 - mrace_operator_make_reservation. */
#include "race.h"

void mrace_operator_make_reservation(GtHValue *out, GtAdhocContext *ctx, s32 argc, GT_PTR32(GtHObject) *argv)
{
    GtHValue self;
    GtHValue name;
    GtHValue owner;
    GtHValue temp;
    GtHValue car_value;
    GtHValue driver_value;
    GtHValue result;
    RaceOperatorHandle *h;
    GtHObject *arg;
    CarParameterHandle *car = 0;
    GT_PTR32(struct CarDriverParameterHandle) drivers[2] = {0, 0};
    u8 flag = 0;
    s32 consumed = 0;
    s32 slot;
    s32 i;
    u8 tag = 0;

    if (argc <= 0)
        return;
    gt_hstring_new(&name, (const char *)&DAT_00483fc0, &tag);
    gt_hstring_new(&owner, (const char *)&PTR_s_ring__S_create_00494448_8_00496180, &tag);
    arg = GT_LOAD_P(GtHObject, argv[0]);
    if (arg == 0)
        gt_hvalue_throw(s_HObject_00495b24);
    if (gt_hobject_is_instance(arg, gt_string_class_00267f34()) == 0) {
        consumed = 0;
    }
    else {
        if (GT_LOAD_P(GtHObject, argv[0]) == 0)
            gt_hvalue_throw(s_HObject_00495b24);
        GT_LOAD_FN(GtFn_GtHObjectVtbl_to_string, GT_LOAD_P(const GtHObjectVtbl, GT_LOAD_P(GtHObject, argv[0])->vtbl)->to_string)(&temp, GT_LOAD_P(GtHObject, argv[0]));
        gt_string_cell_append_003815e0(&name, &temp);
        gt_hstring_release_object(GT_LOAD_P(GtHObject, temp.object), &tag);
        if (argc < 2) {
            consumed = 1;
        }
        else {
            arg = GT_LOAD_P(GtHObject, argv[1]);
            if (arg == 0)
                gt_hvalue_throw(s_HObject_00495b24);
            if (gt_hobject_is_instance(arg, gt_string_class_00267f34()) == 0) {
                consumed = 1;
            }
            else {
                if (GT_LOAD_P(GtHObject, argv[1]) == 0)
                    gt_hvalue_throw(s_HObject_00495b24);
                GT_LOAD_FN(GtFn_GtHObjectVtbl_to_string, GT_LOAD_P(const GtHObjectVtbl, GT_LOAD_P(GtHObject, argv[1])->vtbl)->to_string)(&temp, GT_LOAD_P(GtHObject, argv[1]));
                gt_string_cell_append_003815e0(&owner, &temp);
                consumed = 2;
                gt_hstring_release_object(GT_LOAD_P(GtHObject, temp.object), &tag);
            }
        }
    }
    adhoc_as_class_000208e4(&self, ctx);
    if (GT_LOAD_P(GtHObject, self.object) == 0)
        gt_hvalue_throw(s_MRaceOperator_00495b4c);
    h = GT_LOAD_P(RaceOperatorHandle, ((MRaceOperator *)GT_LOAD_P(GtHObject, self.object))->handle);
    gt_hvalue_release(&self);
    if (consumed + 2 < argc) {
        mcar_parameter_from_arg_000507c4(&car_value, argv + consumed);
        if (GT_LOAD_P(GtHObject, car_value.object) == 0)
            gt_hvalue_throw(s_MCarParameter_00496184);
        car = mcar_parameter_handle_00050678(GT_LOAD_P(GtHObject, car_value.object));
        gt_hvalue_release(&car_value);
        if (GT_LOAD_P(GtHObject, argv[consumed + 1]) == 0)
            gt_hvalue_throw(s_HObject_00495b24);
        flag = (u8)GT_LOAD_FN(GtFn_GtHObjectVtbl_to_bool, GT_LOAD_P(const GtHObjectVtbl, GT_LOAD_P(GtHObject, argv[consumed + 1])->vtbl)->to_bool)(GT_LOAD_P(GtHObject, argv[consumed + 1]));
        for (i = 0; i < 2; i++) {
            s32 index = consumed + 2 + i;
            if (index < argc && GT_LOAD_P(GtHObject, argv[index]) != 0) {
                mcar_driver_parameter_from_arg_00049660(&driver_value, argv + index);
                if (GT_LOAD_P(GtHObject, driver_value.object) == 0)
                    gt_hvalue_throw(s_MCarDriverParameter_00496194);
                GT_STORE_P(drivers[i], mcar_driver_parameter_handle_000493d8(GT_LOAD_P(GtHObject, driver_value.object)));
                gt_hvalue_release(&driver_value);
            }
        }
    }
    slot = race_operator_make_reservation_00058bcc(h, (const char *)GT_LOAD_P(GtHObject, name.object),
                                                   (const char *)GT_LOAD_P(GtHObject, owner.object), flag, car, drivers);
    gt_hvalue_new_int(&result, slot);
    if (out != &result)
        gt_hvalue_assign(out, GT_LOAD_P(GtHObject, result.object));
    gt_hvalue_release(&result);
    gt_hstring_release_object(GT_LOAD_P(GtHObject, owner.object), &tag);
    gt_hstring_release_object(GT_LOAD_P(GtHObject, name.object), &tag);
}
