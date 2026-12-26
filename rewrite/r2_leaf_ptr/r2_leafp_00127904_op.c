/* GT PSP EBOOT 0x00127904 - leaf operation (pointer return/params) */
#include "r2_leaf_ptr.h"
void r2_leafp_00127904_op(s32 value, u32 value_b_word)
{
    u8 value_b = (u8) value_b_word;
    (r2_data_004ee948)[value] = value_b;
    return;
}
