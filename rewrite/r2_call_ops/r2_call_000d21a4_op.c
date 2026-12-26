/* GT PSP EBOOT 0x000d21a4 - call leaf operation */
#include "r2_call_ops.h"
s32 r2_call_000d21a4_op(void *object1, void *object2)
{
  (void) object1;
  (void) object2;
    s32 value;
    value = r2_ext_000d2114(object1, object2);
    return value != 0;
}
