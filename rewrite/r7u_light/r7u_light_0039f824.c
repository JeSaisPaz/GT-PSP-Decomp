/* GT PSP EBOOT 0x0039f824 - leaf helper */
#include "r7u_light.h"

R7uObj_0039f824_object *r7u_light_0039f824(R7uObj_0039f824_object *object)
{
  R7uObj_0039f824_tmp *tmp;
  tmp = r7u_callee_0035e344(0x400);
  r7u_callee_00078da4(tmp);
  tmp->f_3fc = 0;
  object->f_0 = 0;
  object->f_4 = 0;
  object->f_8 = 0;
  r7u_callee2_00397d70(object, tmp, 0);
  object->f_8 = 1;
  return object;
}
