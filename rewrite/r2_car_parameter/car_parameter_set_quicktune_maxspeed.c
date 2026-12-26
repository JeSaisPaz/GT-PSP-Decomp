/* GT PSP EBOOT 0x000a2364 - CarParameter::set_quicktune_maxspeed */
#include "r2_car_parameter.h"

void car_parameter_set_quicktune_maxspeed(GtCarParameterHandle *h, u32 value_word)
{
    u8 value = (u8) value_word;
    GtCarParameterData *d = GT_LOAD_P(CarParameterData, h->data);
    GtCarParameterBlock *b = &d->blocks[d->selected_block];

    b->quicktune_maxspeed = value;
    (void)r2_quicktune_refresh_0012ad70(b);
}
