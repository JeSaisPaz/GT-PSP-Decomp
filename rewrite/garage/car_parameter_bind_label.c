/* GT PSP EBOOT 0x000a1820 - bind a car spec label to block 0 and copy it to the other blocks. */
#include "gtgarage.h"

u32 car_parameter_bind_label(GtCarParameterHandle *h, const void *label)
{
    GtCarParameterData *data = GT_LOAD_P(CarParameterData, h->data);
    u32 result = FUN_00131b88(&data->blocks[0], label);
    s32 i;

    if (result != 0) {
        for (i = 1; i < 3; ++i)
            FUN_0012e450(&data->blocks[i], &data->blocks[0]);
    }
    return result;
}
