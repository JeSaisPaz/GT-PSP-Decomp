/* GT PSP EBOOT 0x000a22c4 - CarParameter::quicktune_power */
#include "r2_car_parameter.h"

s32 car_parameter_quicktune_power(const GtCarParameterHandle *h)
{
    const GtCarParameterData *d = GT_LOAD_P(CarParameterData, h->data);

    return (s32)d->blocks[d->selected_block].quicktune_power;
}
