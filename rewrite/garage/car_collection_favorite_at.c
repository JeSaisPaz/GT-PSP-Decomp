/* GT PSP EBOOT 0x00016f04 - favourite handle at an index below 30, else null. */
#include "gtgarage.h"

GtCarParameterHandle *car_collection_favorite_at(GtCarCollectionData *c, s32 index)
{
    if (index < 0 || index > 29)
        return 0;
    return &c->favorites[index];
}
