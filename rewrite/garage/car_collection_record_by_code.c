/* GT PSP EBOOT 0x00016840 - owned-car record for a 64-bit car code. */
#include "gtgarage.h"

GtCarCollectionRecord *car_collection_record_by_code(GtCarCollectionData *c, u32 unused,
                                                     u32 code_low, u32 code_high)
{
    s32 index;

    (void)unused;
    index = specdb_car_record_index(code_low, code_high);
    return GT_LOAD_P(CarCollectionRecord, c->records) + index;
}
