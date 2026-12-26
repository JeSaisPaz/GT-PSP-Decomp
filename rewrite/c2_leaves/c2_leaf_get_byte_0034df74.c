/* GT PSP EBOOT 0x0034df74 - load byte field at +0x24. */
#include "c2_leaves.h"

u32 c2_leaf_get_byte_0034df74(C2LeafByte_0024 *self)
{
    return self->value;
}
