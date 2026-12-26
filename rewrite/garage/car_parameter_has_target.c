/* GT PSP EBOOT 0x000a1928 - MCarParameter.hasTarget (target byte is non-zero). */
#include "gtgarage.h"

u32 car_parameter_has_target(GtCarParameterHandle *h)
{
    return GT_LOAD_P(CarParameterData, h->data)->target != 0 ? 1u : 0u;
}
