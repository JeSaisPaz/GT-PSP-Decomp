/* GT PSP EBOOT 0x00017e7c - initialise the collection from an argument size. */
#include "gtgarage.h"

void car_collection_size_from_arg(GtHValue *out, GtAdhocContext *ctx, s32 argc, GT_PTR32(GtHObject) *argv)
{
    GtHValue self;
    GtCarCollectionData *c;
    GtHObject *arg;
    u32 count;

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
    count = GT_LOAD_FN(GtFn_GtHObjectVtbl_slot_4c, GT_LOAD_P(const GtHObjectVtbl, arg->vtbl)->slot_4c)(arg);
#if !GT_GUEST_LAYOUT
    gt_native_garage(2, c, 0, 0, 0, 0); /* a new collection has no cars of mods aside */
#endif
    car_collection_init(c, (s32)count);
}
