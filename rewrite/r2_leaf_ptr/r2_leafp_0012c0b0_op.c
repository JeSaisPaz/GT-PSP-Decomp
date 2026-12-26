/* GT PSP EBOOT 0x0012c0b0 - leaf operation (pointer return/params) */
#include "r2_leaf_ptr.h"
u64 r2_leafp_0012c0b0_op(u32 value)
{
    return r2_concat44(0x22, value);
}
