/* GT PSP EBOOT 0x000a2324 - CarParameter::set_quicktune_weight */
#include "r2_car_parameter.h"

void car_parameter_set_quicktune_weight(GtCarParameterHandle *h, u32 value_word)
{
    u16 value = (u16) value_word;
    GtCarParameterData *d = GT_LOAD_P(CarParameterData, h->data);

    d->blocks[d->selected_block].quicktune_weight = value;
}
