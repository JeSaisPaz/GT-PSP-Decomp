/* GT PSP EBOOT 0x000a23a0 - quicktune TCS level (stored as 11 - level, 0 stays 0). */
#include "gtgarage.h"

s32 car_parameter_quicktune_tcs(GtCarParameterHandle *h)
{
    GtCarParameterData *data = GT_LOAD_P(CarParameterData, h->data);
    u8 stored = data->blocks[data->selected_block].quicktune_tcs;

    if (stored == 0)
        return 0;
    return 11 - (s32)stored;
}
