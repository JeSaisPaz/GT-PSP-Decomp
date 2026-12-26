/* GT PSP EBOOT 0x00016cb0 - address of one newly-gained list entry. */
#include "gtgarage.h"

GtCarListEntry *car_collection_newly_at(GtCarCollectionData *c, s32 index)
{
    return &c->newly_gained[index];
}
