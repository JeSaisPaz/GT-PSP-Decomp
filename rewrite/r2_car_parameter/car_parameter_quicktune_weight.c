/* GT PSP EBOOT 0x000a2304 - CarParameter::quicktune_weight */
#include "r2_car_parameter.h"

u32 car_parameter_quicktune_weight(const GtCarParameterHandle *h)
{
    const GtCarParameterData *d = GT_LOAD_P(CarParameterData, h->data);

    return (u16) (d->blocks[d->selected_block].quicktune_weight);
}
