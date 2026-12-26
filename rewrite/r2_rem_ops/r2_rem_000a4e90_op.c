/* GT PSP EBOOT 0x000a4e90 - adapted Range 2 operation */
#include "r2_rem_ops.h"
s32 r2_rem_000a4e90_op(s32 value, s32 value_b)
{
    return ((value_b * 0x1c) + value) + 0xa4;
}
