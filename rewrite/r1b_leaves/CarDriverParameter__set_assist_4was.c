/* GT PSP EBOOT 0x00093070 - CarDriverParameter::set_assist_4was */
#include "r1b_leaves.h"

CarDriverParameterData *CarDriverParameter__set_assist_4was(CarDriverParameter *self, u32 value_word)
{
    u8 value = (u8) value_word;
    GT_LOAD_P(CarDriverParameterData, self->data)->state.assist_4was = (s8)value;
    return GT_LOAD_P(CarDriverParameterData, self->data);
}
