/* GT PSP EBOOT 0x000a5a50 - adapted tail operation */
#include "r2_tail_ops.h"
u32 r2_tail_000a5a50_op(void *object1)
{
  (void) object1;
    R2TailObjB  *object;
    u32 value;
    object = r2_ext_000a5a0c(object1);
    value = 1;
    if ((object == 0) || (object->s8_2c != '\0')) {
        value = 0;
    }
    return value;
}
