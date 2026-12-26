/* GT PSP EBOOT 0x000a1814 - copy changeable tuning blocks via two handles. */
#include "gtgarage.h"

u32 car_parameter_copy_changeable_handles(GtCarParameterHandle *dst, GtCarParameterHandle *src)
{
    return car_parameter_copy_changeable_data(GT_LOAD_P(CarParameterData, dst->data), GT_LOAD_P(CarParameterData, src->data));
}
