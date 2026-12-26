/* GT PSP EBOOT 0x000c0a08 - call leaf operation */
#include "r2_call_ops.h"
u32 r2_call_000c0a08_op(void *object1)
{
  (void) object1;
    u32 value;
    value = r2_ext_000c09fc(object1);
    if (100 < value) {
        value = 100;
    }
    return value;
}
