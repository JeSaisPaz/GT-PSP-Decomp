/* GT PSP EBOOT 0x00126958 - leaf operation (pointer return/params) */
#include "r2_leaf_ptr.h"
s32 r2_leafp_00126958_op(s32 value)
{
    s32 value_b;
    value_b = 0;
    if ((-1 < value) && (value_b = (value + 4) >> 3, 0x1000 < value_b)) {
        value_b = 0x1000;
    }
    return value_b;
}
