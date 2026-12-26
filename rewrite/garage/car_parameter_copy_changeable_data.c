/* GT PSP EBOOT 0x000a1660 - duplicate changeable tuning-block copy. */
#include "gtgarage.h"

u32 car_parameter_copy_changeable_data(GtCarParameterData *dst, GtCarParameterData *src)
{
    s32 i;

    dst->selected_block = src->selected_block;
    for (i = 0; i < 3; ++i)
        FUN_0012e450(&dst->blocks[i], &src->blocks[i]);
    dst->unk_00c = src->unk_00c;
    dst->unk_010 = src->unk_010;
    dst->unk_014 = src->unk_014;
    dst->unk_018 = src->unk_018;
    dst->unk_01c = src->unk_01c;
    dst->unk_020 = src->unk_020;
    dst->unk_024 = src->unk_024;
    dst->unk_028 = src->unk_028;
    dst->obtain_id = src->obtain_id;
    dst->power_scratch = src->power_scratch;
    dst->pp_scratch = src->pp_scratch;
    dst->tuner_id = src->tuner_id;
    return (u32)src->tuner_id;
}
