/* GT PSP EBOOT 0x00016cc0 - shift the favourite handles left by count from index from. */
#include "gtgarage.h"

void car_collection_favorites_move(GtCarCollectionData *c, s32 from, s32 count)
{
    s32 start;
    s32 src;
    s32 i;
    GtCarParameterHandle empty;

    start = from - count;
    if (start < 0)
        start = 0;
    else if (start > 29)
        return;
    src = start + count;
    for (i = start; i < 30; ++i) {
        if (src < 30) {
            car_parameter_handle_copy(&c->favorites[i], &c->favorites[src]);
        } else {
            car_parameter_handle_new(&empty, 0);
            car_parameter_handle_copy(&c->favorites[i], &empty);
            car_parameter_handle_free(&empty);
        }
        ++src;
    }
}
