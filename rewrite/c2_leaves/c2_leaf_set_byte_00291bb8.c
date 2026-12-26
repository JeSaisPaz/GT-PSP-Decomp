/* GT PSP EBOOT 0x00291bb8 - store byte field at +0x14. */
#include "c2_leaves.h"

void c2_leaf_set_byte_00291bb8(C2LeafByte_0014 *self, u8 value)
{
    self->value = value;
}
