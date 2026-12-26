/* GT PSP EBOOT 0x00017ac0 - push a car parameter into the favourite list. */
#include "gtgarage.h"

u32 car_collection_push_favorite_obj(GtCarCollectionData *c, u32 unused, u32 code_low,
                                     u32 code_high, u32 colour_index)
{
    GtCarParameterHandle *slot;
    GtCarParameterHandle temp;
    u64 code;
    s32 col;
    s32 i;
    u64 want;

    (void)unused;
    want = ((u64)code_high << 32) | code_low;
    for (i = 0; i < 30; ++i) {
        slot = &c->favorites[i];
        code = car_parameter_code(slot);
        col = car_parameter_colour(slot);
        if (code == 0xFFFFFFFFFFFFFFFFULL) {
            /* first vacant slot */
            car_parameter_handle_new(&temp, 0);
            car_parameter_sync_blocks(&temp, 0, code_low, code_high);
            car_parameter_set_colour(&temp, colour_index);
            car_parameter_handle_copy(slot, &temp);
            car_parameter_handle_free(&temp);
            return 1;
        }
        if (code == want && col == (s32)colour_index)
            return 0;
    }
    car_collection_favorites_move(c, 1, 1);
    car_parameter_handle_new(&temp, 0);
    car_parameter_sync_blocks(&temp, 0, code_low, code_high);
    car_parameter_set_colour(&temp, colour_index);
    car_parameter_handle_copy(&c->favorites[29], &temp);
    car_parameter_handle_free(&temp);
    return 1;
}
