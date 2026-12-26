/* GT PSP EBOOT 0x0039a7c8 - leaf helper */
#include "r7u_light.h"

R7uObj_0039a7c8_object *r7u_light_0039a7c8(R7uObj_0039a7c8_object *object, R7uObj_0039a7c8_value2 *value2, s32 value3)
{
  s32 tmp;
  tmp = value2->f_c;
  object->f_0 = 0;
  object->f_4 = 0;
  object->f_8 = 0;
  r7u_callee_0039a774(object, value3 + tmp, 0);
  return object;
}
