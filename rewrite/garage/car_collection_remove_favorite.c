/* GT PSP EBOOT 0x00016e5c - remove the favourite matching a car code and colour. */
#include "gtgarage.h"

s32 car_collection_remove_favorite(GtCarCollectionData *c, u32 unused, u32 code_low,
                                   u32 code_high, u32 colour)
{
    s32 index;

    index = car_collection_find_favorite(c, unused, code_low, code_high, colour);
    if (index >= 0)
        car_collection_favorites_move(c, index + 1, 1);
    return index >= 0 ? 1 : 0;
}
