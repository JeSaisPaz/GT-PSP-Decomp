/* GT PSP EBOOT 0x000d21e0 - call leaf operation */
#include "r2_call_ops.h"
float r2_call_000d21e0_op(void *object1, u32 value2)
{
  (void) object1;
  (void) value2;
    s32 value;
    value = r2_ext_000d21c4(object1, value2);
    return (float)value;
}
