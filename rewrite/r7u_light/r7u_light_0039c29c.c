/* GT PSP EBOOT 0x0039c29c - leaf helper */
#include "r7u_light.h"

R7uObj_0039c29c_object *r7u_light_0039c29c(R7uObj_0039c29c_object *object)
{
  R7uObj_0039c29c_tmp *tmp;
  tmp = r7u_callee_0035e344(8);
  r7u_callee_0039c210(tmp);
  tmp->f_4 = 0;
  object->f_0 = 0;
  object->f_4 = 0;
  object->f_8 = 0;
  r7u_callee2_0039a774(object, tmp, 0);
  object->f_8 = 1;
  return object;
}
