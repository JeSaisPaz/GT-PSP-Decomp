/* GT PSP EBOOT 0x000a1804 - MCarParameter.getTunerID (big-endian halfword). */
#include "gtgarage.h"

u32 car_parameter_tuner_id(const GtCarParameterHandle *h)
{
    return (u16) (car_parameter_bswap16(GT_LOAD_P(CarParameterData, h->data)->tuner_id));
}
