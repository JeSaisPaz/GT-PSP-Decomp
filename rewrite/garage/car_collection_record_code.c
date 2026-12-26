/* GT PSP EBOOT 0x00016a10 - tail-call duplicate of the record lookup. */
#include "gtgarage.h"

GtCarCollectionRecord *car_collection_record_code(GtCarCollectionData *c, u32 unused,
                                                  u32 code_low, u32 code_high)
{
    return car_collection_record_by_code_b(c, unused, code_low, code_high);
}
