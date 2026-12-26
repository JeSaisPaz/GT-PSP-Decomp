/* GT PSP EBOOT 0x000a2344 - CarParameter::quicktune_maxspeed */
#include "r2_car_parameter.h"

u32 car_parameter_quicktune_maxspeed(const GtCarParameterHandle *h)
{
    const GtCarParameterData *d = GT_LOAD_P(CarParameterData, h->data);

    return (u8) (d->blocks[d->selected_block].quicktune_maxspeed);
}
