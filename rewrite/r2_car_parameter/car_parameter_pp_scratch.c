/* GT PSP EBOOT 0x000a3618 - CarParameter::pp_scratch */
#include "r2_car_parameter.h"

u32 car_parameter_pp_scratch(const GtCarParameterHandle *h)
{
    return (u16) (r2_bswap16(GT_LOAD_P(CarParameterData, h->data)->pp_scratch));
}
