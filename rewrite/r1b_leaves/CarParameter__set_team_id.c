/* GT PSP EBOOT 0x000a1950 - CarParameter::set_team_id */
#include "r1b_leaves.h"

CarParameterData *CarParameter__set_team_id(CarParameter *self, u32 value_word)
{
    u8 value = (u8) value_word;
    GT_LOAD_P(CarParameterData, self->data)->team_id = (s8)value;
    return GT_LOAD_P(CarParameterData, self->data);
}
