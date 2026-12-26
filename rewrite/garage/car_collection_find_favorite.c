/* GT PSP EBOOT 0x00016d9c - find a favourite by car code and colour, or -1. */
#include "gtgarage.h"

s32 car_collection_find_favorite(GtCarCollectionData *c, u32 unused, u32 code_low,
                                 u32 code_high, u32 colour)
{
    u64 code;
    s32 col;
    s32 i;
    u64 want;

    (void)unused;
    want = ((u64)code_high << 32) | code_low;
    for (i = 0; i < 30; ++i) {
        code = car_parameter_code(&c->favorites[i]);
        col = car_parameter_colour(&c->favorites[i]);
        if (code == want && col == (s32)colour)
            return i;
        if (code == 0xFFFFFFFFFFFFFFFFULL)
            return -1;
    }
    return -1;
}
