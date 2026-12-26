/* GT PSP EBOOT 0x00016a44 - total serialised collection size. */
#include "gtgarage.h"

s32 car_collection_copy_size(GtCarCollectionData *c)
{
    return c->record_count * 0x22 + 0x30 + car_collection_serialized_size();
}
