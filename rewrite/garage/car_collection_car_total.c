/* GT PSP EBOOT 0x000168f0 - sum of owned counts over all colours of a car. */
#include "gtgarage.h"

s32 car_collection_car_total(GtCarCollectionData *c, u32 unused, u32 code_low, u32 code_high)
{
    GtCarCollectionRecord *record;
    s32 colours;
    s32 total;
    s32 i;

    record = car_collection_record_by_code(c, unused, code_low, code_high);
    colours = specdb_car_colour_count(code_low, code_high);
    total = 0;
    for (i = 0; i < colours; ++i)
        total += record->colours[i] & 0xFu;
    return total;
}
