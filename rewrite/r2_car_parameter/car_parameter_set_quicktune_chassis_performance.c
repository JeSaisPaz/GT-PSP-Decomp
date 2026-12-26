/* GT PSP EBOOT 0x000a23f4 - CarParameter::set_quicktune_chassis_performance */
#include "r2_car_parameter.h"

void car_parameter_set_quicktune_chassis_performance(GtCarParameterHandle *h, u32 value_word)
{
    u8 value = (u8) value_word;
    GtCarParameterData *d = GT_LOAD_P(CarParameterData, h->data);

    d->blocks[d->selected_block].quicktune_chassis_performance = value;
}
