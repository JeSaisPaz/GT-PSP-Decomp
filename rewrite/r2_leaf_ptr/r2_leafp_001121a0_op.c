/* GT PSP EBOOT 0x001121a0 - leaf operation (pointer return/params) */
#include "r2_leaf_ptr.h"
void r2_leafp_001121a0_op(u32 value, u32 value_b, s32 value_c, u32 value_d_word)
{
    u8 value_d = (u8) value_d_word;
    (void)value;
    (void)value_b;
    (r2_data_004ee064)[value_c] = value_d;
    return;
}
