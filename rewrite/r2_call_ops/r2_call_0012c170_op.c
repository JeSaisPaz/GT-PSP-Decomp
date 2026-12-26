/* GT PSP EBOOT 0x0012c170 - call leaf operation */
#include "r2_call_ops.h"
u64 r2_call_0012c170_op(u32 value)
{
    s64 pair;
    pair = r2_ext_0012c140(value);
    if (pair == -1) {
        return r2_ext_0012c110(value);
    }
    return pair;
}
