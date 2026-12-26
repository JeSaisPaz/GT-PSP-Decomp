/* GT PSP EBOOT 0x0012792c - leaf operation (pointer return/params) */
#include "r2_leaf_ptr.h"
void r2_leafp_0012792c_op(s32 value, u32 value_b_word)
{
    u8 value_b = (u8) value_b_word;
    (r2_data_004d9da4)[value] = value_b;
    return;
}
