/* GT PSP EBOOT 0x000a22e4 - CarParameter::set_quicktune_power */
#include "r2_car_parameter.h"

void car_parameter_set_quicktune_power(GtCarParameterHandle *h, u32 value_word)
{
    u16 value = (u16) value_word;
    GtCarParameterData *d = GT_LOAD_P(CarParameterData, h->data);

    d->blocks[d->selected_block].quicktune_power = (s16)value;
}
