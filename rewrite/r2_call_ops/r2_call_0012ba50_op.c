/* GT PSP EBOOT 0x0012ba50 - call leaf operation */
#include "r2_call_ops.h"
u32 r2_call_0012ba50_op(u32 value, u32 value_b)
{
    s32 value_c;
    u64 pair;
    value_c = r2_ext_0012b8a4(value, value_b);
    if (value_c != 0) {
        if (value_c != 1) {
            return 1;
        }
        pair = r2_ext_0012b95c(value, value_b, 0);
        if ((s32)pair != -1) {
            return 0;
        }
        if ((s32)((u64)pair >> 0x20) == -1) {
            return 1;
        }
    }
    return 0;
}
