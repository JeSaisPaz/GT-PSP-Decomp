/* GT PSP EBOOT 0x00127940 - leaf operation (pointer return/params) */
#include "r2_leaf_ptr.h"
u32 r2_leafp_00127940_op(s32 value)
{
    return (u8) ((r2_data_004d9d9c)[value]);
}
