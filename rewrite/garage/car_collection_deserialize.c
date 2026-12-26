/* GT PSP EBOOT 0x00017dd8 - MCarCollection.deserializeForTransferring. */
#include "gtgarage.h"

void car_collection_deserialize(GtHValue *out, GtAdhocContext *ctx, s32 argc, GT_PTR32(GtHObject) *argv)
{
    GtHValue self;
    GtCarCollectionData *c;
    GtHObject *arg;

    (void)out;
    if (argc <= 0)
        return;
    car_collection_self(&self, ctx);
    if (GT_LOAD_P(GtHObject, self.object) == 0)
        gt_hvalue_throw("MCarCollection");
    c = car_collection_engine_of((GtScriptObject *)GT_LOAD_P(GtHObject, self.object));
    gt_hvalue_release(&self);
    arg = GT_LOAD_P(GtHObject, argv[0]);
    if (arg == 0)
        gt_hvalue_throw("HObject");
    (void)car_collection_serialize_into(c, GT_LOAD_FN(GtFn_GtHObjectVtbl_binary_data, GT_LOAD_P(const GtHObjectVtbl, arg->vtbl)->binary_data)(arg, 0));
}
