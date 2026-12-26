/* GT PSP EBOOT 0x000930a0 - CarDriverParameter::set_rta_unadjustable */
#include "r1b_leaves.h"

CarDriverParameterState *CarDriverParameter__set_rta_unadjustable(CarDriverParameter *self, u32 value_word)
{
    u8 value = (u8) value_word;
    GT_LOAD_P(CarDriverParameterData, self->data)->state.rta_unadjustable |= value;
    return &GT_LOAD_P(CarDriverParameterData, self->data)->state;
}
