/* GT PSP EBOOT 0x000a1d50 - allocate the part-change table for the selected block */
#include "r2_car_parameter.h"

void car_parameter_create_part_change(GtCarParameterData *data, u32 arg)
{
    void *object = r2_guest_alloc_0035e344(0x18u);
    u64 key;

    r2_car_record_init_0012b820(object);
    GT_STORE_P(data->part_change , object);
    key = r2_car_record_key_0012e558(&data->blocks[data->selected_block]);
    (void)r2_car_record_apply_0012bce0(object, arg, (u32)key, (u32)(key >> 32));
}
