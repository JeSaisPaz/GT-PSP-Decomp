/* GT PSP EBOOT 0x00016fa0 - copy a parameter into the matching favourite slot. */
#include "gtgarage.h"

u32 car_collection_update_favorite(GtCarCollectionData *c, GtCarParameterHandle *handle)
{
    u64 code;
    s32 colour;
    s32 index;

    code = car_parameter_code(handle);
    colour = car_parameter_colour(handle);
    index = car_collection_find_favorite(c, 0, (u32)code, (u32)(code >> 32), (u32)colour);
    if (index < 0)
        return 0;
    car_parameter_handle_copy(&c->favorites[index], handle);
    return 1;
}
