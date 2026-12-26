/* GT PSP EBOOT 0x00016f30 - index of the first vacant favourite slot, else 30. */
#include "gtgarage.h"

s32 car_collection_favorite_count(GtCarCollectionData *c)
{
    s32 i;
    u64 code;

    for (i = 0; i < 30; ++i) {
        code = car_parameter_code(&c->favorites[i]);
        if (code == 0xFFFFFFFFFFFFFFFFULL)
            return i;
    }
    return 30;
}
