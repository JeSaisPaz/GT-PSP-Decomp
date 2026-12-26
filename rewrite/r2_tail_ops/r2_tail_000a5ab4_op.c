/* GT PSP EBOOT 0x000a5ab4 - adapted tail operation */
#include "r2_tail_ops.h"
u32 r2_tail_000a5ab4_op(void *object1)
{
  (void) object1;
    R2TailObjB  *object;
    u32 value;
    object = r2_ext_000a5a0c(object1);
    value = 1;
    if ((object == 0) || ((object->u8_2f & 2) == 0)) {
        value = 0;
    }
    return value;
}
