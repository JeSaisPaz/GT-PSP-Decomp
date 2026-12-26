/* GT PSP EBOOT 0x00127918 - leaf operation (pointer return/params) */
#include "r2_leaf_ptr.h"
s32 r2_leafp_00127918_op(s32 value)
{
    return (s32)(s8)(r2_data_004d9da4)[value];
}
