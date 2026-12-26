/* GT PSP EBOOT 0x003993dc - leaf helper */
#include "r7u_light.h"

R7uObj_003993dc_object *r7u_light_003993dc(R7uObj_003993dc_object *object, R7uObj_003993dc_value2 *value2, s32 value3)
{
  s32 tmp;
  tmp = value2->f_c;
  object->f_0 = 0;
  object->f_4 = 0;
  object->f_8 = 0;
  r7u_callee_00399388(object, value3 + tmp, 0);
  return object;
}
