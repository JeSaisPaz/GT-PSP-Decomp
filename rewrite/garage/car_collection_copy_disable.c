/* GT PSP EBOOT 0x00017820 - copy missing owned cars from one collection into another. */
#include "gtgarage.h"

u32 car_collection_copy_disable(GtCarCollectionData *dst, GtCarCollectionData *src, u32 all_word)
{
    u8 all = (u8) all_word;
    u32 rows;
    u32 row;
    u32 entry;
    u32 count;
    GtCarCollectionRecord *record;

    rows = (u32)src->record_count;
    count = 0;
    if (src->record_count <= 0)
        return 0;
    for (row = 0; row < rows; ++row) {
        record = GT_LOAD_P(CarCollectionRecord, src->records) + row;
        for (entry = 0; entry < 32; ++entry) {
            if ((record->colours[entry] & 0xFu) != 0) {
                if (specdb_car_copy_disabled("copy_disable", ((u64) (u32) (0) << 32) | (u32) (record->car_id)) != 0)
                    break;
                if ((s32)car_collection_record_count_at(dst, 0, record->car_id, 0, entry) <= 0) {
                    count++;
                    if (all == 0)
                        car_collection_add_owned(dst, 0, record->car_id, 0, entry);
                }
            }
        }
    }
    return count;
}
