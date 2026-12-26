/* GT PSP EBOOT 0x00016ea4 - whether a favourite matching a car code and colour exists. */
#include "gtgarage.h"

u32 car_collection_has_favorite(GtCarCollectionData *c, u32 unused, u32 code_low,
                                u32 code_high, u32 colour)
{
    return car_collection_find_favorite(c, unused, code_low, code_high, colour) >= 0;
}
