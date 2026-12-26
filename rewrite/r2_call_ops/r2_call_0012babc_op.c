/* GT PSP EBOOT 0x0012babc - call leaf operation */
#include "r2_call_ops.h"
s32 r2_call_0012babc_op(u32 value1, u32 value2, u32 value3)
{
    s64 pair;
    pair = r2_ext_0012b95c(value1, value2, value3);
    return pair != -1;
}
