/* GT PSP EBOOT 0x00093290 - CarDriverParameter::set_ai_level */
#include "gtparams.h"

u32 CarDriverParameter__set_ai_level(CarDriverParameter *self, u32 value)
{
    CarDriverParameterData *data = GT_LOAD_P(CarDriverParameterData, self->data);
    s32 v = (s32)value;
    u32 clamped = 100u;

    if (v < 101) {
        clamped = 0u;
        if (v >= 0)
            clamped = (u8)v;
    }
    data->ai_level = (u8)(clamped + 1u);
    return clamped + 1u;
}
