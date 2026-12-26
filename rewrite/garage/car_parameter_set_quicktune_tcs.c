/* GT PSP EBOOT 0x000a2f7c - quicktune TCS setter (stored as 11 - level, 0 stays 0). */
#include "gtgarage.h"

void car_parameter_set_quicktune_tcs(GtCarParameterHandle *h, u32 level)
{
    GtCarParameterData *data = GT_LOAD_P(CarParameterData, h->data);
    u32 stored = level == 0 ? 0u : (11u - level) & 0xffu;

    data->blocks[data->selected_block].quicktune_tcs = (u8)stored;
}
