/* GT PSP EBOOT 0x000a3310 - construct a CarParameter data object (pool allocation). */
#include "gtgarage.h"

void car_parameter_data_construct(GtCarParameterData *data)
{
    s32 i;

    GT_STORE_P(data->vtbl , (const void *)PTR_FUN_004bebd0);
    FUN_00154324(&data->unk_00c);
    for (i = 0; i < 3; ++i)
        FUN_0013200c(&data->blocks[i]);
    data->code_tag = 0x65000000u;
    FUN_000a30cc(data);
    data->target_local_flag = 0;
    GT_STORE_P(data->part_change , 0);
    GT_STORE_P(data->settings , 0);
    GT_STORE_P(data->spec , 0);
    data->spec_permanent = 0;
}
