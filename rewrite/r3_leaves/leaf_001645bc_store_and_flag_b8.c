/* GT PSP EBOOT 0x001645bc - store value into allowed +0xb8 and set bit 20 of flags +0xE0. */
#include "r3_leaves.h"

void leaf_001645bc_store_and_flag_b8(float value, R3LeafAllowed *self)
{
    self->f_b8 = value;
    self->flags_e0 = self->flags_e0 | 0x100000u;
}
