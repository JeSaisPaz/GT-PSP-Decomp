/* GT PSP EBOOT 0x000a2c48 - MCarParameter::setChangeableParams (forward to block copy). */
#include "gtgarage.h"

u32 car_parameter_set_changeable_params(GtCarParameterHandle *dst, GtCarParameterHandle *src)
{
    return car_parameter_copy_changeable(GT_LOAD_P(CarParameterData, dst->data), GT_LOAD_P(CarParameterData, src->data));
}
