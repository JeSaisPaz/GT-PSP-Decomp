/* GT PSP EBOOT 0x000a2144 - selected block's colour limit (getColorMax). */
#include "gtgarage.h"

u32 car_parameter_color_max(GtCarParameterHandle *h)
{
    GtCarParameterData *data = GT_LOAD_P(CarParameterData, h->data);

    return FUN_0012e73c(&data->blocks[data->selected_block]);
}
