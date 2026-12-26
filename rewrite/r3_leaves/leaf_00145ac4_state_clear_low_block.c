/* GT PSP EBOOT 0x00145ac4 - clear the low byte of +0, halfword +2, +0xE and byte +0xF. */
#include "r3_leaves.h"

void leaf_00145ac4_state_clear_low_block(R3CarPhysics *self)
{
    self->byte_01 = 0u;
    self->byte_0F = 0u;
    self->byte_00 = 0u;
    self->half_0C = 0u;
    self->byte_0E = 0u;
}
