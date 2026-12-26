/* GT PSP EBOOT 0x000a1a48 - read the selected spec's power float and halfword. */
#include "gtgarage.h"

void car_parameter_get_power(GtCarParameterHandle *h, float *value, u32 *half)
{
    GtCarParameterSpec *spec = GT_LOAD_P(CarParameterSpec, GT_LOAD_P(CarParameterData, h->data)->spec);

    *value = spec->curves[0].power;
    *half = (u32)spec->curves[0].power_half;
}
