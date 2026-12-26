/* GT PSP EBOOT 0x000a179c - does the part-change table own the selected block key. */
#include "gtgarage.h"

u32 car_parameter_has_parts_change(GtCarParameterData *data, u32 arg)
{
    CarParameterPartChange *table = GT_LOAD_P(void, data->part_change);
    u64 key;

    if (table == 0)
        return 0;
    key = FUN_0012e558(&data->blocks[data->selected_block]);
    return FUN_0012b848(table, arg, (u32)key, (u32)(key >> 32));
}
