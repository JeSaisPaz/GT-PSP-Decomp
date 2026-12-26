/* GT PSP EBOOT 0x000a1938 - MCarParameter.setTarget. */
#include "gtgarage.h"

GtCarParameterData *car_parameter_set_target(GtCarParameterHandle *h, u32 value_word)
{
    u8 value = (u8) value_word;
    GtCarParameterData *data = GT_LOAD_P(CarParameterData, h->data);

    data->target = (s8)value;
    return data;
}
