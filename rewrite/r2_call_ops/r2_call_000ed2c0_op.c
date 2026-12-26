/* GT PSP EBOOT 0x000ed2c0 - call leaf operation */
#include "r2_call_ops.h"
u32 r2_call_000ed2c0_op(void *object1)
{
  (void) object1;
    r2_ext_000ed288(object1);
    return 0;
}
