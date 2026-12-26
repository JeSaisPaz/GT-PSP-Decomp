/* GT PSP EBOOT 0x002ad488 - store byte field at +0x14. */
#include "c2_leaves.h"

void c2_leaf_set_byte_002ad488(C2LeafByte_0014 *self, u8 value)
{
    self->value = value;
}
