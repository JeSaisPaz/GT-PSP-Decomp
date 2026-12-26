/* GT PSP EBOOT 0x000179b4 - remove one owned car colour (and its list entries). */
#include "gtgarage.h"

u32 car_collection_remove_owned(GtCarCollectionData *c, u32 unused, u32 code_low, u32 code_high,
                                u32 colour_index)
{
    u32 count;
    s32 total;
    GtCarCollectionRecord *record;

    count = car_collection_record_count_at(c, unused, code_low, code_high, colour_index);
    total = car_collection_car_total(c, unused, code_low, code_high);
    if (count == 0)
        return 0;
    record = car_collection_record_by_code_b(c, 0, code_low, code_high);
    record->colours[colour_index] = (u8)(record->colours[colour_index] - 1);
    if (total == 1)
        c->my_car_type_count--;
    c->my_all_car_count--;
    if (count == 1) {
        car_collection_remove_favorite(c, 1, code_low, code_high, colour_index);
        car_collection_clear_recent(c, 0u, code_low, code_high, colour_index);
        car_collection_clear_newly(c, 0u, code_low, code_high, colour_index);
    }
    return 1;
}
