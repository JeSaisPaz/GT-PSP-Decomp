/* GT PSP EBOOT 0x000a4ea8 - adapted Range 2 operation */
#include "r2_rem_ops.h"
s32 r2_rem_000a4ea8_op(s32 value, s32 value_b)
{
    return ((value_b * 0xc) + value) + 0x114;
}
