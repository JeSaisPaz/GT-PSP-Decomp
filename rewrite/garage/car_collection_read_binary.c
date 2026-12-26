/* GT PSP EBOOT 0x00017c1c - deserialise a binary argument into the collection engine. */
#include "gtgarage.h"

void car_collection_read_binary(GtScriptObject *self, GT_PTR32(GtHObject) const *holder)
{
    GtCarCollectionData *c;
    GtHObject *arg;

    c = car_collection_engine_of(self);
    arg = GT_LOAD_P(GtHObject, *holder);
    if (arg == 0)
        gt_hvalue_throw("HObject");
    car_collection_unserialize_full(c, GT_LOAD_FN(GtFn_GtHObjectVtbl_binary_data, GT_LOAD_P(const GtHObjectVtbl, arg->vtbl)->binary_data)(arg, 0));
}
