/* GT PSP EBOOT 0x00019994 - build the HArray of recently-rode cars. */
#include "gtgarage.h"

GtHValue *car_collection_make_recent_array(GtHValue *out, GtCarCollectionData *c)
{
    u32 slot;
    GtCarListEntry *entry;
    u64 code;
    u32 colour;
    u32 record;
    GtHValue elem;

    gt_harray_new(out);
    for (slot = 0; slot < 100; ++slot) {
        entry = car_collection_recent_at(c, (s32)slot);
        if (entry->car_id == 0)
            continue;
        code = specdb_car_id_to_code32(entry->car_id);
        colour = (u8)entry->flag;
        record = car_collection_record_count_at_code64(c, 0, (u32) code, (u32) (code >> 32), colour);
        gt_harray_insert_code64(&elem, 0, (u32) code, (u32) (code >> 32), colour, record);
        GT_ARRAY_APPEND(GT_LOAD_P(GtHObject, out->object), elem);
        gt_hvalue_release(&elem);
    }
    return out;
}
