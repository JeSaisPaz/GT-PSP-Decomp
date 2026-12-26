/* GT PSP EBOOT 0x000a1d3c - CarParameter::set_obtain_id */
#include "r2_car_parameter.h"

void car_parameter_set_obtain_id(GtCarParameterHandle *h, u32 value)
{
    GT_LOAD_P(CarParameterData, h->data)->obtain_id = (u16)(((value & 0xFFu) << 8) | ((value >> 8) & 0xFFu));
}
