/* GT PSP EBOOT 0x000a1aa0 - weight over power as a float (getPWR). */
#include "gtgarage.h"

float car_parameter_pwr(GtCarParameterHandle *h)
{
    float power;
    u32 half;
    s32 weight;

    car_parameter_get_power(h, &power, &half);
    weight = car_parameter_get_weight(h);
    return (float)weight / power;
}
