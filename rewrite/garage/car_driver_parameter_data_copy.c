/* GT PSP EBOOT 0x00092efc - copy a CarDriverParameter data record between handles */
#include "gtparams.h"

void car_driver_parameter_data_copy(CarDriverParameterHandle *dst, const CarDriverParameterHandle *src)
{
    *GT_LOAD_P(CarDriverParameterData, dst->data) = *GT_LOAD_P(CarDriverParameterData, src->data);
}
