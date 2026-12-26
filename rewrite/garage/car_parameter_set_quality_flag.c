/* GT PSP EBOOT 0x000a1974 - MCarParameter.quality_flag setter (big-endian). */
#include "gtgarage.h"

GtCarParameterData *car_parameter_set_quality_flag(GtCarParameterHandle *h, u32 value)
{
    GtCarParameterData *data = GT_LOAD_P(CarParameterData, h->data);

    data->quality_flag = car_parameter_bswap32(value);
    return data;
}
