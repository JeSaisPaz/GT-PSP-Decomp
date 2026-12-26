/* GT PSP EBOOT 0x0009393c - CarDriverParameter::set_default */
#include "gtparams.h"

u32 CarDriverParameter__set_default(CarDriverParameter *self)
{
    CarDriverParameterData *data = GT_LOAD_P(CarDriverParameterData, self->data);
    u32 i;

    gt_guest_memset(data, 0, 0x8Cu);
    FUN_00147efc(&data->state);
    data->type = 0xFFFFFFFFu;
    data->special_near = 0;
    data->player_number = 0;
    data->driver_number = 0;
    data->ai_second = 0;
    data->unk_0a9[0] = 0;
    data->unk_0a9[1] = 0;
    data->ai_first = 0;
    data->unk_0ac = 0;
    data->ai_grove_level = 0;
    data->unk_0ae = 0;
    data->ai_level = 0;
    data->special_driver_model_identity = 0;
    for (i = 0; i < 6; ++i)
        data->unk_0b2[i] = 0;
    return FUN_00092d94(&self->profile);
}
