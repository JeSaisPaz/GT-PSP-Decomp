/* GT PSP EBOOT 0x00141654 - copy the word at +0x534 to +0x570 and clear +0x574. */
#include "r3_leaves.h"

void leaf_00141654_state_copy_534(R3CarPhysics *self)
{
    self->field_574 = 0u;
    self->field_570 = r3_f32_bits(self->throttle_534);
}
