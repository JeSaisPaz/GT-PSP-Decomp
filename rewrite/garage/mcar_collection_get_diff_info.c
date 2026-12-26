/* GT PSP EBOOT 0x0001a458 - MCarCollection.getDiffInfo. */
#include "gtgarage.h"

void mcar_collection_get_diff_info(GtHValue *out, GtAdhocContext *ctx, s32 argc, GT_PTR32(GtHObject) *argv)
{
    GtCarCollectionData *c;
    GtCarCollectionData *other;
    GtHValue self2;
    GtHValue tmp;
    GtHValue elem;
    GtHValueArray *arr;
    u32 a;
    u32 b;

    if (argc <= 0)
        return;
    GT_CAR_COLLECTION_CORE(c, ctx);
    car_collection_self(&self2, (GtAdhocContext *)argv);
    if (GT_LOAD_P(GtHObject, self2.object) == 0)
        gt_hvalue_throw(s_MCarCollection_00494f48);
    other = (GtCarCollectionData *)car_collection_engine_of((GtScriptObject *)GT_LOAD_P(GtHObject, self2.object));
    gt_hvalue_release(&self2);
    car_collection_diff(c, other, &a, &b);
    gt_harray_new_sized(&tmp, 2);
    arr = (GtHValueArray *)GT_LOAD_P(GtHObject, tmp.object);
    gt_hvalue_new_int(&elem, (s32)a);
    gt_hvalue_assign(GT_LOAD_P(GtHValue, arr->begin), GT_LOAD_P(GtHObject, elem.object));
    gt_hvalue_release(&elem);
    gt_hvalue_new_int(&elem, (s32)b);
    gt_hvalue_assign(GT_LOAD_P(GtHValue, arr->begin) + 1, GT_LOAD_P(GtHObject, elem.object));
    gt_hvalue_release(&elem);
    gt_hvalue_assign(out, GT_LOAD_P(GtHObject, tmp.object));
    gt_hvalue_release(&tmp);
}
