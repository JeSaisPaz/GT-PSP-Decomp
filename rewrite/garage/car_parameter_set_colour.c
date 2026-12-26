/* GT PSP EBOOT 0x000a199c - colour setter applied to all three car blocks. */
#include "gtgarage.h"

void car_parameter_set_colour(GtCarParameterHandle *h, u32 colour)
{
    GtCarParameterData *data = GT_LOAD_P(CarParameterData, h->data);
    s32 i;

    for (i = 0; i < 3; ++i)
        FUN_0012e748(&data->blocks[i], colour);
}
