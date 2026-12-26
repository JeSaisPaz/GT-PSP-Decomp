/* GT PSP EBOOT 0x000a23d4 - CarParameter::quicktune_chassis_performance */
#include "r2_car_parameter.h"

u32 car_parameter_quicktune_chassis_performance(const GtCarParameterHandle *h)
{
    const GtCarParameterData *d = GT_LOAD_P(CarParameterData, h->data);

    return (u8) (d->blocks[d->selected_block].quicktune_chassis_performance);
}
