/* GT PSP EBOOT 0x000930c8 - CarDriverParameter::set_academy_flag */
#include "r1b_leaves.h"

CarDriverParameterData *CarDriverParameter__set_academy_flag(CarDriverParameter *self, u32 value_word)
{
    u8 value = (u8) value_word;
    GT_LOAD_P(CarDriverParameterData, self->data)->state.academy_flag = (s8)value;
    return GT_LOAD_P(CarDriverParameterData, self->data);
}
