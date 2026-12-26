/* GT PSP EBOOT 0x000a5c90 - call leaf operation */
#include "r2_call_ops.h"
u32 r2_call_000a5c90_op(void *object1)
{
  (void) object1;
    R2CallObjB  *object;
    u8 flag;
    object = r2_ext_000a5a0c(object1);
    flag = 0;
    if (object != 0) {
        flag = object->u8_2f;
    }
    return (u8) (flag);
}
