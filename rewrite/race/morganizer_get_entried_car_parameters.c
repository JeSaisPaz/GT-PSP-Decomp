/* GT PSP EBOOT 0x0002C554 - morganizer_get_entried_car_parameters. */
#include "race.h"

u32 morganizer_get_entried_car_parameters(GtHValue *out, GtAdhocContext *ctx, s32 argc, GT_PTR32(GtHObject) *argv)
{
    GtHValue self;
    GtHValue result;
    GtHValue pair;
    GtHValue value;
    OrganizerHandle *h;
    CarParameterHandle *car;
    GtHValueArray *array;
    GtHValueArray *pair_array;
    u32 flag = 0;
    s32 count;
    s32 i;

    adhoc_as_class_000257a8(&self, ctx);
    if (GT_LOAD_P(GtHObject, self.object) == 0)
        gt_hvalue_throw(s_MOrganizer_004962f8);
    h = core_accessors_000254d0((MOrganizer *)GT_LOAD_P(GtHObject, self.object));
    gt_hvalue_release(&self);
    if (argc > 0) {
        if (GT_LOAD_P(GtHObject, argv[0]) == 0)
            gt_hvalue_throw(s_HObject_004962b4);
        flag = (u32)GT_LOAD_FN(GtFn_GtHObjectVtbl_to_bool, GT_LOAD_P(const GtHObjectVtbl, GT_LOAD_P(GtHObject, argv[0])->vtbl)->to_bool)(GT_LOAD_P(GtHObject, argv[0]));
    }
    gt_harray_new(&result);
    count = (s32)organizer_entry_count_0005ac1c(h);
    for (i = 0; i < count; i++) {
        car = organizer_get_entried_car_parameter_0005ac28(h, i);
        if (car == 0)
            continue;
        gt_harray_new_sized(&pair, 2);
        pair_array = (GtHValueArray *)GT_LOAD_P(GtHObject, pair.object);
        gt_hvalue_new_int(&value, i);
        gt_hvalue_assign(&GT_LOAD_P(GtHValue, pair_array->begin)[0], GT_LOAD_P(GtHObject, value.object));
        gt_hvalue_release(&value);
        gt_hvalue_new_car_parameter_00053ee4(&value, car, flag);
        gt_hvalue_assign(&GT_LOAD_P(GtHValue, pair_array->begin)[1], GT_LOAD_P(GtHObject, value.object));
        gt_hvalue_release(&value);
        if (GT_LOAD_P(GtHObject, result.object) == 0)
            gt_hvalue_throw(s_HArray_004971f8);
        array = (GtHValueArray *)GT_LOAD_P(GtHObject, result.object);
        if (GT_LOAD_P(GtHValue, array->end) == GT_LOAD_P(GtHValue, array->cap)) {
            gt_harray_vector_insert_0038603c(&array->begin, GT_LOAD_P(GtHValue, array->end), &pair);
        }
        else {
            if (GT_LOAD_P(GtHValue, array->end) != 0)
                gt_harray_copy_elem_00257a78(GT_LOAD_P(GtHValue, array->end), &pair);
            GT_STORE_P(array->end , GT_LOAD_P(GtHValue, array->end) + 1);
        }
        gt_hvalue_release(&pair);
    }
    if (out != &result)
        gt_hvalue_assign(out, GT_LOAD_P(GtHObject, result.object));
    return gt_hvalue_release(&result);
}
