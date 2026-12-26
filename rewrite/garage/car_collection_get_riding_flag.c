/* GT PSP EBOOT 0x000169cc - flag bit of the high nibble of a record colour byte. */
#include "gtgarage.h"

u32 car_collection_get_riding_flag(GtCarCollectionData *c, u32 unused, u32 code_low,
                                   u32 code_high, u32 colour_index, u32 bit)
{
    GtCarCollectionRecord *record;
    u8 value;

    record = car_collection_record_by_code(c, unused, code_low, code_high);
    value = record->colours[colour_index] >> 4;
    return (value >> (bit & 31u)) & 1u;
}
