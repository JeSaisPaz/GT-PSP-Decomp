/* GT PSP EBOOT 0x00399ef4 - leaf helper */
#include "r7u_light.h"

R7uObj_00399ef4_object *r7u_light_00399ef4(R7uObj_00399ef4_object *object)
{
  R7uObj_00399ef4_tmp *tmp;
  tmp = r7u_callee_0035e344(8);
  tmp->f_4 = 0;
  object->f_0 = 0;
  object->f_4 = 0;
  object->f_8 = 0;
  r7u_callee2_00399e60(object, tmp, 0);
  object->f_8 = 1;
  return object;
}
