/* GT PSP EBOOT 0x0001a0ac - MCarCollection.getCarsForMenu. */
#include "gtgarage.h"

u32 mcar_collection_get_cars_for_menu(GtHValue *out, GtAdhocContext *ctx, s32 argc,
                                       GT_PTR32(GtHObject) *argv)
{
    GtCarCollectionData *c;
    GtHValue input;
    GtHValue array;
    GtHValue elem;
    GtHValueArray *src;
    GtCarCollectionRecord *record;
    GtHObject *arg;
    u64 code;
    s32 count;
    s32 i;
    s32 colour;
    s32 owned;

    (void)argc;
    (void)argv;
    GT_CAR_COLLECTION_CORE(c, ctx);
    gt_hobject_to_array(&input, (void *)argv);
    gt_harray_new(&array);
    src = (GtHValueArray *)GT_LOAD_P(GtHObject, input.object);
    for (i = 0; src != 0 && GT_LOAD_P(GtHValue, src->begin) + i < GT_LOAD_P(GtHValue, src->end); ++i) {
        arg = GT_LOAD_P(GtHObject, (GT_LOAD_P(GtHValue, src->begin) + i)->object);
        if (arg == 0)
            gt_hvalue_throw(s_HObject_00494efc);
        code = GT_LOAD_FN(GtFn_GtHObjectVtbl_to_long, GT_LOAD_P(const GtHObjectVtbl, arg->vtbl)->to_long)(arg);
        count = specdb_car_colour_count((u32)code, (u32)(code >> 32));
        record = car_collection_record_by_code(c, 0, (u32)code, (u32)(code >> 32));
        if (count < 1) {
            gt_harray_insert(&elem, 0, (u32)code, (u32)(code >> 32), 0, 0);
            GT_ARRAY_APPEND(GT_LOAD_P(GtHObject, array.object), elem);
            gt_hvalue_release(&elem);
        } else {
            owned = 0;
            for (colour = 0; colour < count; ++colour) {
                if ((record->colours[colour] & 0x0f) != 0) {
                    owned = 1;
                    gt_harray_insert(&elem, 0, (u32)code, (u32)(code >> 32),
                                     (u32)colour, (u32)(record->colours[colour] & 0x0f));
                    GT_ARRAY_APPEND(GT_LOAD_P(GtHObject, array.object), elem);
                    gt_hvalue_release(&elem);
                }
            }
            if (!owned) {
                gt_harray_insert(&elem, 0, (u32)code, (u32)(code >> 32), 0, 0);
                GT_ARRAY_APPEND(GT_LOAD_P(GtHObject, array.object), elem);
                gt_hvalue_release(&elem);
            }
        }
    }
    gt_hvalue_assign(out, GT_LOAD_P(GtHObject, array.object));
    gt_hvalue_release(&array);
    return gt_hvalue_release(&input);
}
