/* GT PSP EBOOT 0x00398fc0 - leaf helper */
#include "r7u_light.h"

R7uObj_00398fc0_object *r7u_light_00398fc0(R7uObj_00398fc0_object *object, R7uObj_00398fc0_value2 *value2, s32 value3)
{
  s32 tmp;
  tmp = value2->f_c;
  object->f_0 = 0;
  object->f_4 = 0;
  object->f_8 = 0;
  r7u_callee_00398f6c(object, value3 + tmp, 0);
  return object;
}
