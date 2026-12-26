/* GT PSP EBOOT 0x00016ca0 - address of one recent list entry. */
#include "gtgarage.h"

GtCarListEntry *car_collection_recent_at(GtCarCollectionData *c, s32 index)
{
    return &c->recent[index];
}
