/* GT PSP EBOOT 0x000a1968 - CarParameter::set_race_class_id */
#include "r1b_leaves.h"

CarParameterData *CarParameter__set_race_class_id(CarParameter *self, u32 value_word)
{
    u8 value = (u8) value_word;
    GT_LOAD_P(CarParameterData, self->data)->race_class_id = value;
    return GT_LOAD_P(CarParameterData, self->data);
}
