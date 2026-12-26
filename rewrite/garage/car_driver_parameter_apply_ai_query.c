/* GT PSP EBOOT 0x00093190 - apply a parsed AI skill query to a driver */
#include "gtparams.h"

void car_driver_parameter_apply_ai_query(CarDriverParameter *self, u32 key, u32 a2, u32 a3)
{
    CarDriverParameterQuery query;
    CarDriverParameterData *data;
    u8 value;

    FUN_0012db74(&query);
    if (FUN_0012dd70(&query, key, a2, a3) == 0) {
        FUN_0012dc38(&query);
        return;
    }
    data = GT_LOAD_P(CarDriverParameterData, self->data);
    value = FUN_0012d7a8(&query);
    data->ai_second = value;
    value = FUN_0012d7cc(&query);
    data->ai_first = value;
    value = FUN_0012d79c(&query);
    data->unk_0ae = value;
    data->unk_0ac = 0;
    data->ai_grove_level = 0;
    data->ai_level = 0;
    data->unk_0a9[0] = 0;
    data->unk_0a9[1] = 0;
    FUN_0012dc38(&query);
}
