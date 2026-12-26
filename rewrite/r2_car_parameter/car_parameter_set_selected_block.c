/* GT PSP EBOOT 0x000a1d30 - selected block index getter */
#include "r2_car_parameter.h"

void car_parameter_set_selected_block(GtCarParameterHandle *h, u32 value)
{
    GT_LOAD_P(CarParameterData, h->data)->selected_block = (s8)(value & 0xFFu);
}
