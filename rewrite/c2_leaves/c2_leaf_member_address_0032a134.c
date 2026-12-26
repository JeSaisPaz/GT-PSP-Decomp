/* GT PSP EBOOT 0x0032a134 - address of member at +-63. */
#include "c2_leaves.h"

u8 *c2_leaf_member_address_0032a134(u8 *self)
{
    return gt_ptr_from_u32(gt_u32_from_ptr(self) - 63u);
}
