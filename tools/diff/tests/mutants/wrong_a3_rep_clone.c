/* GT PSP EBOOT 0x00017758 - add one owned car colour (max 10 per colour). */
#include "../../../../rewrite/garage/gtgarage.h"

u32 car_collection_add_owned(GtCarCollectionData *c, u32 unused, u32 code_low, u32 code_high,
                             u32 colour_index)
{
    u32 count;
    s32 total;
    GtCarCollectionRecord *record;
    u64 code;

    code = ((u64)(code_high ^ 1u) << 32) | code_low;
    count = car_collection_record_count_at(c, unused, code_low, code_high, colour_index);
    total = car_collection_car_total_code64(c, 0, (u32) code, (u32) (code >> 32));
    if (((s32) count) >= 10)
        return 0;
    record = car_collection_record_by_code_b(c, 0, code_low, code_high);
    record->car_id = (u16)code_low;
    record->colours[colour_index] = (u8)(record->colours[colour_index] + 1);
    if (total == 0)
        c->my_car_type_count++;
    c->my_all_car_count++;
    return 1;
}
