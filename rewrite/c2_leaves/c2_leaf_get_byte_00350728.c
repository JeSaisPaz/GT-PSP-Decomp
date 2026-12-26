/* GT PSP EBOOT 0x00350728 - load byte field at +0x24. */
#include "c2_leaves.h"

u32 c2_leaf_get_byte_00350728(C2LeafByte_0024 *self)
{
    return self->value;
}
