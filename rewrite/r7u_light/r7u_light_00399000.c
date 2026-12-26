/* GT PSP EBOOT 0x00399000 - leaf helper */
#include "r7u_light.h"

R7uObj_00399000_object *r7u_light_00399000(R7uObj_00399000_object *object)
{
  R7uObj_00399000_tmp *tmp;
  tmp = r7u_callee_0035e344(8);
  tmp->f_4 = 0;
  object->f_0 = 0;
  object->f_4 = 0;
  object->f_8 = 0;
  r7u_callee2_00398f6c(object, tmp, 0);
  object->f_8 = 1;
  return object;
}
