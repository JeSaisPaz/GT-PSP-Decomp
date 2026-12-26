/* GT PSP EBOOT 0x000168c0 - owned count (low nibble) of one colour of a car. */
#include "gtgarage.h"

u32 car_collection_record_count_at(GtCarCollectionData *c, u32 unused, u32 code_low,
                                   u32 code_high, u32 colour_index)
{
    GtCarCollectionRecord *record;

    record = car_collection_record_by_code(c, unused, code_low, code_high);
    return record->colours[colour_index] & 0xFu;
}
