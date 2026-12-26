/* GT PSP EBOOT 0x00163510 - store value into allowed +0xc4 and set bit 20 of flags +0xE0. */
#include "r3_leaves.h"

void leaf_00163510_store_and_flag_c4(float value, R3LeafAllowed *self)
{
    self->f_c4 = value;
    self->flags_e0 = self->flags_e0 | 0x100000u;
}
