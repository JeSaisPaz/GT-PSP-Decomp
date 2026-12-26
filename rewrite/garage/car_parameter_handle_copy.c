/* GT PSP EBOOT 0x000a2c18 - deep-copy a parameter handle's data and return the destination handle. */
#include "gtgarage.h"

GtCarParameterHandle *car_parameter_handle_copy(GtCarParameterHandle *dst,
                                                GtCarParameterHandle *src)
{
    car_parameter_data_copy(GT_LOAD_P(CarParameterData, dst->data), GT_LOAD_P(CarParameterData, src->data));
    return dst;
}
