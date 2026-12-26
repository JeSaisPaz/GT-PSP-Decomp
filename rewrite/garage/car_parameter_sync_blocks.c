/* GT PSP EBOOT 0x000a18a4 - bind a code key to block 0 and copy it to the other blocks. */
#include "gtgarage.h"

u32 car_parameter_sync_blocks(GtCarParameterHandle *h, u32 a1, u32 a2, u32 a3)
{
    GtCarParameterData *data = GT_LOAD_P(CarParameterData, h->data);
    u32 result = car_parameter_bind_code_00131b10(&data->blocks[0], a1, a2, a3);
    s32 i;

    if (result != 0) {
        for (i = 1; i < 3; ++i)
            FUN_0012e450(&data->blocks[i], &data->blocks[0]);
    }
    return result;
}
