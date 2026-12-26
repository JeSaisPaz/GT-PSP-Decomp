/* GT PSP EBOOT 0x00350720 - store byte field at +0x24. */
#include "c2_leaves.h"

void c2_leaf_set_byte_00350720(C2LeafByte_0024 *self, u8 value)
{
    self->value = value;
}
