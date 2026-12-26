/* GT PSP EBOOT 0x00267f80 - address of member at +20. */
#include "c2_leaves.h"

u8 *c2_leaf_member_address_00267f80(u8 *self)
{
    return self + 20;
}
