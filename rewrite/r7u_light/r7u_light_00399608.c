/* GT PSP EBOOT 0x00399608 - leaf helper */
#include "r7u_light.h"

R7uObj_00399608_object *r7u_light_00399608(R7uObj_00399608_object *object, R7uObj_00399608_value2 *value2, s32 value3)
{
  s32 tmp;
  tmp = value2->f_c;
  object->f_0 = 0;
  object->f_4 = 0;
  object->f_8 = 0;
  r7u_callee_003995b4(object, value3 + tmp, 0);
  return object;
}
