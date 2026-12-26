/* GT PSP EBOOT 0x000a1ae4 - get the selected spec's PP float. */
#include "gtgarage.h"

float car_parameter_pp(GtCarParameterHandle *h)
{
    return GT_LOAD_P(CarParameterSpec, GT_LOAD_P(CarParameterData, h->data)->spec)->ratios.pp;
}
