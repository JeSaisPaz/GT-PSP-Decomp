/* GT PSP EBOOT 0x000a1d24 - selected block index getter */
#include "r2_car_parameter.h"

s32 car_parameter_selected_block(const GtCarParameterHandle *h)
{
    return (s32)GT_LOAD_P(CarParameterData, h->data)->selected_block;
}
