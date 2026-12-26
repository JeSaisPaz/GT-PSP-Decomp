/* GT PSP EBOOT 0x0039bee4 - leaf helper */
#include "r7u_light.h"

R7uObj_0039bee4_object *r7u_light_0039bee4(R7uObj_0039bee4_object *object)
{
  R7uObj_0039bee4_tmp *tmp;
  tmp = r7u_callee_0035e344(0x14);
  r7u_callee_0039be44(tmp);
  tmp->f_10 = 0;
  object->f_0 = 0;
  object->f_4 = 0;
  object->f_8 = 0;
  r7u_callee2_003995b4(object, tmp, 0);
  object->f_8 = 1;
  return object;
}
