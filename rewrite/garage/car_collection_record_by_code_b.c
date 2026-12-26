/* GT PSP EBOOT 0x00016880 - second entry for the owned-car record lookup. */
#include "gtgarage.h"

GtCarCollectionRecord *car_collection_record_by_code_b(GtCarCollectionData *c, u32 unused,
                                                       u32 code_low, u32 code_high)
{
    s32 index;

    (void)unused;
    index = specdb_car_record_index(code_low, code_high);
    return GT_LOAD_P(CarCollectionRecord, c->records) + index;
}
