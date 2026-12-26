/* GT PSP EBOOT 0x00016a7c - offset of the record area in a serialised collection. */
#include "gtgarage.h"

s32 car_collection_record_offset(GtCarCollectionData *c)
{
    return c->record_count * 0x22 + 0x30;
}
