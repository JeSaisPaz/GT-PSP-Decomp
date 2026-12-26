/* GT PSP EBOOT 0x0012bfa0 - call leaf operation */
#include "r2_call_ops.h"
u32 r2_call_0012bfa0_op(u32 value, u32 value2)
{
    u32 global;
    global = r2_ext_001323fc();
    return r2_ext_001328dc(global, ((u64) (u32) (value2) << 32) | (u32) (value));
}
