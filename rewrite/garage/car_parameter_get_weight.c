/* GT PSP EBOOT 0x000a1a90 - read the selected spec's signed weight. */
#include "gtgarage.h"

s32 car_parameter_get_weight(GtCarParameterHandle *h)
{
    return (s32)GT_LOAD_P(CarParameterSpec, GT_LOAD_P(CarParameterData, h->data)->spec)->weight;
}
