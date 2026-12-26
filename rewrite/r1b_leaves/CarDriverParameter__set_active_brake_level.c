/* GT PSP EBOOT 0x00093088 - CarDriverParameter::set_active_brake_level */
#include "r1b_leaves.h"

CarDriverParameterData *CarDriverParameter__set_active_brake_level(CarDriverParameter *self, u32 value_word)
{
    u8 value = (u8) value_word;
    GT_LOAD_P(CarDriverParameterData, self->data)->state.active_brake_level = (s8)value;
    return GT_LOAD_P(CarDriverParameterData, self->data);
}
