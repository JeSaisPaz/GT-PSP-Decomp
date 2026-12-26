/* GT PSP EBOOT 0x000a3608 - getPowerScratch (big-endian halfword at +0x4ba). */
#include "gtgarage.h"

u32 car_parameter_power_scratch(GtCarParameterHandle *h)
{
    GtCarParameterData *data = GT_LOAD_P(CarParameterData, h->data);

    return (u32)car_parameter_bswap16(data->power_scratch);
}
