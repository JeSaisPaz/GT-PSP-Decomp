/* GT PSP EBOOT 0x000a2164 - selected block's colour index. */
#include "gtgarage.h"

s32 car_parameter_colour(GtCarParameterHandle *h)
{
    GtCarParameterData *data = GT_LOAD_P(CarParameterData, h->data);
    s8 selected = data->selected_block;
    GtCarParameterBlock *block = &data->blocks[selected];

    return FUN_0012e790(block);
}
