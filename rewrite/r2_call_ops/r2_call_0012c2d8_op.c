/* GT PSP EBOOT 0x0012c2d8 - call leaf operation */
#include "r2_call_ops.h"
s32 r2_call_0012c2d8_op(void *object1)
{
  (void) object1;
    s32 value;
    value = r2_ext_0012c2d0(object1);
    if (value < 0) {
        value = value + 3;
    }
    return value >> 2;
}
