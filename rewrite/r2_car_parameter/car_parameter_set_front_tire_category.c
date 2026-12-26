/* GT PSP EBOOT 0x000a2494 - CarParameter::set_front_tire_category */
#include "r2_car_parameter.h"

u32 car_parameter_set_front_tire_category(GtCarParameterHandle *h, u32 value)
{
    GtCarParameterData *d = GT_LOAD_P(CarParameterData, h->data);
    u64 pair = r2_car_record_lookup_0012b95c(GT_LOAD_P(void, d->part_change), 0x19u, value);
    u32 kind = 0x19u;
    if ((u32)pair == 0xFFFFFFFFu) {
        kind = 0u;
        if ((u32)(pair >> 32) == 0xFFFFFFFFu)
            return 0u;
    }
    r2_record_apply4_001308d0(&d->blocks[d->selected_block], kind, (u32)pair, (u32)(pair >> 32));
    return 1u;
}
