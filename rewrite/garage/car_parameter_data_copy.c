/* GT PSP EBOOT 0x000a1450 - copy all live CarParameter data fields (deep copy blocks). */
#include "gtgarage.h"

u32 car_parameter_data_copy(GtCarParameterData *dst, GtCarParameterData *src)
{
    s32 i;

    dst->code_tag = src->code_tag;
    dst->selected_block = src->selected_block;
    dst->unk_009 = src->unk_009;
    dst->unk_00a = src->unk_00a;
    dst->unk_00b = src->unk_00b;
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
    dst->target = src->target;
    dst->team_id = src->team_id;
    dst->race_class_id = src->race_class_id;
    dst->unk_02f = src->unk_02f;
    dst->quality_flag = src->quality_flag;
    dst->obtain_id = src->obtain_id;
    dst->power_scratch = src->power_scratch;
    dst->pp_scratch = src->pp_scratch;
    dst->tuner_id = src->tuner_id;
    dst->target_local_flag = src->target_local_flag;
    return src->target_local_flag;
}
