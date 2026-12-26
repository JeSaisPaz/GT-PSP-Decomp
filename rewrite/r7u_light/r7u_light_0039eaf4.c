/* GT PSP EBOOT 0x0039eaf4 - leaf helper */
#include "r7u_light.h"

R7uObj_0039eaf4_object *r7u_light_0039eaf4(R7uObj_0039eaf4_object *object, u32 value2, void *value3)
{
  s32 tmp;
  (void) value2;
  tmp = r7u_callee_0039cd34(value3);
  if (tmp == 0)
  {
    object->f_0 = 0;
    object->f_4 = 0;
    object->f_8 = 0;
  }
  else
  {
    object->f_0 = 0;
    object->f_4 = 0;
    object->f_8 = 0;
    r7u_callee_00399e60(object, tmp, 0);
  }
  return object;
}
