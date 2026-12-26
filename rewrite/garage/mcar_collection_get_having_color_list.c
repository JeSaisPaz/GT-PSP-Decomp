/* GT PSP EBOOT 0x00019f14 - MCarCollection.getHavingColorList. */
#include "gtgarage.h"

void mcar_collection_get_having_color_list(GtHValue *out, GtAdhocContext *ctx, s32 argc,
                                           GT_PTR32(GtHObject) *argv)
{
    GtCarCollectionData *c;
    GtHObject *arg;
    GtHValue array;
    GtHValue elem;
    GtCarCollectionRecord *record;
    u64 code;
    s32 count;
    s32 i;

    if (argc <= 0)
        return;
    GT_CAR_COLLECTION_CORE(c, ctx);
    arg = GT_LOAD_P(GtHObject, argv[0]);
    if (arg == 0)
        gt_hvalue_throw(s_HObject_00494efc);
    code = GT_LOAD_FN(GtFn_GtHObjectVtbl_to_long, GT_LOAD_P(const GtHObjectVtbl, arg->vtbl)->to_long)(arg);
    gt_harray_new(&array);
    count = specdb_car_colour_count((u32)code, (u32)(code >> 32));
    record = car_collection_record_by_code(c, 0, (u32)code, (u32)(code >> 32));
    for (i = 0; i < count; ++i) {
        if ((record->colours[i] & 0x0f) != 0) {
            gt_hvalue_new_int(&elem, i);
            GT_ARRAY_APPEND(GT_LOAD_P(GtHObject, array.object), elem);
            gt_hvalue_release(&elem);
        }
    }
    gt_hvalue_assign(out, GT_LOAD_P(GtHObject, array.object));
    gt_hvalue_release(&array);
}
