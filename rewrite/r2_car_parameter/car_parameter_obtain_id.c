/* GT PSP EBOOT 0x000a35f8 - CarParameter::obtain_id */
#include "r2_car_parameter.h"

u32 car_parameter_obtain_id(const GtCarParameterHandle *h)
{
    return (u16) (r2_bswap16(GT_LOAD_P(CarParameterData, h->data)->obtain_id));
}
