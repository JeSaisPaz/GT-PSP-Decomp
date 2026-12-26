/* GT PSP EBOOT 0x000a1990 - set the target-local flag word. */
#include "gtgarage.h"

GtCarParameterData *car_parameter_set_target_local(GtCarParameterHandle *h, u32 value)
{
    GtCarParameterData *data = GT_LOAD_P(CarParameterData, h->data);

    data->target_local_flag = value;
    return data;
}
