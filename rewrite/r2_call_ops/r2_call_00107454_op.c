/* GT PSP EBOOT 0x00107454 - call leaf operation */
#include "r2_call_ops.h"
u32 r2_call_00107454_op(void *object1, u32 value2)
{
  (void) object1;
  (void) value2;
    R2CallObjP  *object;
    u8 flag;
    object = r2_ext_00107428(object1, value2);
    flag = 0;
    if (object != 0) {
        flag = object->u8_8;
    }
    return (u8) (flag);
}
