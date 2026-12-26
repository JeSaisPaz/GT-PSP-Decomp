/* GT PSP EBOOT 0x0001a35c - MCarCollection.addFrom. */
#include "gtgarage.h"

void mcar_collection_add_from(GtHValue *out, GtAdhocContext *ctx, s32 argc, GT_PTR32(GtHObject) *argv)
{
    GtCarCollectionData *c;
    GtCarCollectionData *other;
    GtHValue self2;
    u32 added;

    if (argc <= 0)
        return;
    GT_CAR_COLLECTION_CORE(c, ctx);
    car_collection_self(&self2, (GtAdhocContext *)argv);
    if (GT_LOAD_P(GtHObject, self2.object) == 0)
        gt_hvalue_throw(s_MCarCollection_00494f48);
    other = (GtCarCollectionData *)car_collection_engine_of((GtScriptObject *)GT_LOAD_P(GtHObject, self2.object));
    gt_hvalue_release(&self2);
    added = car_collection_copy_disable(c, other, 0);
    GT_RETURN_INT(out, added);
}
