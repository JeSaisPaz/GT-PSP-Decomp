/* GT PSP EBOOT 0x000ad888 - call leaf operation */
#include "r2_call_ops.h"
s32 r2_call_000ad888_op(u32 value1)
{
  (void) value1;
    s32 value;
    value = r2_ext_000afd20(value1);
    return value + 0x49;
}
