/* GT PSP EBOOT 0x00415dfc - load byte field at +0x10. */
#include "c2_leaves.h"

u32 c2_leaf_get_byte_00415dfc(C2LeafByte_0010 *self)
{
    return self->value;
}
