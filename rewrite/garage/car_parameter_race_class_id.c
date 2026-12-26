/* GT PSP EBOOT 0x000a195c - MCarParameter.race_class_id getter. */
#include "gtgarage.h"

s32 car_parameter_race_class_id(GtCarParameterHandle *h)
{
    GtCarParameterData *data = GT_LOAD_P(CarParameterData, h->data);

    return (s32)data->race_class_id;
}
