/* GT PSP EBOOT 0x000e012c - call leaf operation */
#include "r2_call_ops.h"
u32 r2_call_000e012c_op(u32 value_word)
{
    u8 value = (u8) value_word;
    u32 value_b;
    if (value == '\0') {
        value_b = r2_ext_0030576c();
    } else {
        r2_ext_00305760();
        value_b = 1;
    }
    return value_b;
}
