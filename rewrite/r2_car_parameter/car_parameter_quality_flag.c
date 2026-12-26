/* GT PSP EBOOT 0x000a346c - CarParameter::quality_flag */
#include "r2_car_parameter.h"

u32 car_parameter_quality_flag(const GtCarParameterHandle *h)
{
    return r2_bswap32(GT_LOAD_P(CarParameterData, h->data)->quality_flag);
}
