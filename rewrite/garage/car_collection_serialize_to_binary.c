/* GT PSP EBOOT 0x00018240 - serialise a collection into a binary HValue. */
#include "gtgarage.h"

extern char PTR_FUN_004ba450[];

void *car_collection_serialize_to_binary(GtHValue *out, void *obj)
{
    GtCarCollectionData *c;
    GtHValue buf;
    s32 size;

    c = car_collection_engine_of_script((GtScriptObject *)obj);
    size = car_collection_copy_size(c);
#if !GT_GUEST_LAYOUT
    /* Cars of mods are saved behind the game's own (runtime/mod/tables/garage_park.hpp). Without any, nothing is packed
     * or taken here: the save would take longer than the game's own. */
    if (gt_native_garage(7, c, 0, 0, 0, 0) != 0) {
        u8 *live = gt_mem_alloc(0x10u, (u32)size);
        u8 *vacant = gt_mem_alloc(0x10u, car_parameter_serialized_size());
        GtCarParameterHandle empty;
        u32 saved;

        car_collection_serialize_full(c, live);
        car_parameter_handle_new(&empty, 0);
        car_collection_serialize_favorite(&empty, vacant);
        car_parameter_handle_free(&empty);
        saved = gt_native_garage(1, c, live, (u32)size, vacant, 0);
        if (saved != 0) {
            FUN_002910d0(&buf, 0, saved, 16);
            gt_native_garage(1, c, live, (u32)size, vacant,
                             (u8 *)GT_LOAD_P(void, ((GtHValueBinary *)GT_LOAD_P(GtHObject, buf.object))->data));
        }
        gt_mem_free(vacant);
        gt_mem_free(live);
        if (saved != 0) {
            gt_harray_copy_elem(out, &buf);
            gt_hvalue_release(&buf);
            return out;
        }
    }
#endif
    FUN_002910d0(&buf, 0, (u32)size, 16);
    car_collection_serialize_full(c, GT_LOAD_P(void, ((GtHValueBinary *)GT_LOAD_P(GtHObject, buf.object))->data));
    gt_harray_copy_elem(out, &buf);
    gt_hvalue_release(&buf);
    return out;
}
