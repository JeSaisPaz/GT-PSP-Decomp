/* GT PSP EBOOT 0x00399834 - leaf helper */
#include "r7u_light.h"

R7uObj_00399834_object *r7u_light_00399834(R7uObj_00399834_object *object, R7uObj_00399834_value2 *value2, s32 value3, s32 value4)
{
  s32 tmp;
  tmp = value2->f_c;
  object->f_0 = 0;
  object->f_4 = 0;
  object->f_8 = 0;
  r7u_callee_003997e0(object, (value3 + tmp) + (value4 * 0x74), 0);
  return object;
}
