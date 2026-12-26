/* GT PSP EBOOT 0x001278f0 - leaf operation (pointer return/params) */
#include "r2_leaf_ptr.h"
u32 r2_leafp_001278f0_op(s32 value)
{
    return (u8) ((r2_data_004ee948)[value]);
}
