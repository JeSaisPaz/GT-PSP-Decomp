/* GT PSP EBOOT 0x0012d1cc - call leaf operation */
#include "r2_call_ops.h"
s32 r2_call_0012d1cc_op(void)
{
    s32 value;
    value = r2_ext_001323fc();
    return value + 0xc;
}
