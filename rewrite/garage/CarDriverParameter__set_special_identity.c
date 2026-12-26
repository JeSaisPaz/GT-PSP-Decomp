/* GT PSP EBOOT 0x00093130 - CarDriverParameter::set_special_driver_model_identity */
#include "gtparams.h"

CarDriverParameterData *CarDriverParameter__set_special_identity(CarDriverParameter *self, u8 value)
{
    CarDriverParameterData *data = GT_LOAD_P(CarDriverParameterData, self->data);

    if ((s32)value < 7) {
        data->special_driver_model_identity = 0;
        data->special_near = (s8)value;
    } else {
        data->special_driver_model_identity = (s8)value;
        data->special_near = 0;
    }
    return data;
}
