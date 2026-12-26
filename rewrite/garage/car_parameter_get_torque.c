/* GT PSP EBOOT 0x000a1a6c - read the selected spec's torque float and halfword. */
#include "gtgarage.h"

void car_parameter_get_torque(GtCarParameterHandle *h, float *value, u32 *half)
{
    GtCarParameterSpec *spec = GT_LOAD_P(CarParameterSpec, GT_LOAD_P(CarParameterData, h->data)->spec);

    *value = spec->curves[0].torque;
    *half = (u32)spec->curves[0].torque_half;
}
