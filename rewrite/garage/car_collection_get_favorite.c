/* GT PSP EBOOT 0x00016ec8 - favourite handle matching a car code and colour. */
#include "gtgarage.h"

GtCarParameterHandle *car_collection_get_favorite(GtCarCollectionData *c, u32 unused,
                                                  u32 code_low, u32 code_high, u32 colour)
{
    s32 index;

    index = car_collection_find_favorite(c, unused, code_low, code_high, colour);
    if (index < 0)
        return 0;
    return &c->favorites[index];
}
