/* GT PSP EBOOT 0x0039aa18 - leaf helper */
#include "r7u_light.h"

R7uObj_0039aa18_object *r7u_light_0039aa18(R7uObj_0039aa18_object *object)
{
  R7uObj_0039aa18_tmp *tmp;
  tmp = r7u_callee_0035e344(8);
  tmp->f_4 = 0;
  object->f_0 = 0;
  object->f_4 = 0;
  object->f_8 = 0;
  r7u_callee2_0039a984(object, tmp, 0);
  object->f_8 = 1;
  return object;
}
