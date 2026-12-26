/* GT PSP EBOOT 0x0016455c - store value into allowed +0xa8 and set bit 20 of flags +0xE0. */
#include "r3_leaves.h"

void leaf_0016455c_store_and_flag_a8(float value, R3LeafAllowed *self)
{
    self->f_a8 = value;
    self->flags_e0 = self->flags_e0 | 0x100000u;
}
