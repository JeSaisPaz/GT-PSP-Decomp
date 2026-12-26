/* GT PSP EBOOT 0x0010c838 - leaf operation (pointer return/params) */
#include "r2_leaf_ptr.h"
float r2_leafp_0010c838_op(s32 value, s32 value_b)
{
    return (float)(s32)(s8)(r2_data_004d981c)[value_b + (value * 0x18)];
}
