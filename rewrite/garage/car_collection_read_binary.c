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
    const void *data = GT_LOAD_FN(GtFn_GtHObjectVtbl_binary_data, GT_LOAD_P(const GtHObjectVtbl, arg->vtbl)->binary_data)(arg, 0);
#if !GT_GUEST_LAYOUT
    {
        /* Cars of mods are saved behind the game's own (runtime/mod/tables/garage_park.hpp). */
        u32 size = GT_LOAD_FN(GtFn_GtHObjectVtbl_binary_size, GT_LOAD_P(const GtHObjectVtbl, arg->vtbl)->binary_size)(arg);
        u32 live = gt_native_garage(0, c, data, size, 0, 0);
        if (live != 0) {
            u8 *blob = gt_mem_alloc(0x10u, live);
            gt_native_garage(0, c, data, size, 0, blob);
            car_collection_unserialize_full(c, blob);
            gt_mem_free(blob);
            return;
        }
    }
#endif
    car_collection_unserialize_full(c, data);
}
