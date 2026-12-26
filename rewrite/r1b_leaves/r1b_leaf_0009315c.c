/* GT PSP EBOOT 0x0009315c - set CarDriverParameter unk_0b2[0] complement */
#include "r1b_leaves.h"

CarDriverParameterData *CarDriverParameter__set_unk_b2(CarDriverParameter *self, u32 value_word)
{
    u8 value = (u8) value_word;
    CarDriverParameterData *data = GT_LOAD_P(CarDriverParameterData, self->data);
    data->unk_0b2[0] = value ^ 1u;
    return data;
}
