/* GT PSP EBOOT 0x00093118 - CarDriverParameter::special_driver_model_identity */
#include "gtparams.h"

s32 CarDriverParameter__special_identity(const CarDriverParameter *self)
{
    const CarDriverParameterData *data = GT_LOAD_P(CarDriverParameterData, self->data);
    s32 value = (s32)data->special_driver_model_identity;

    if (value <= 0)
        value = (s32)data->special_near;
    return value;
}
