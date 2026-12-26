/* GT PSP EBOOT 0x00399a78 - leaf helper */
#include "r7u_light.h"

R7uObj_00399a78_object *r7u_light_00399a78(R7uObj_00399a78_object *object, R7uObj_00399a78_value2 *value2, s32 value3)
{
  s32 tmp;
  tmp = value2->f_c;
  object->f_0 = 0;
  object->f_4 = 0;
  object->f_8 = 0;
  r7u_callee_00399a24(object, value3 + tmp, 0);
  return object;
}
