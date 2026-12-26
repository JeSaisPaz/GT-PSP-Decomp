/* GT PSP EBOOT 0x003b6134 - leaf helper */
#include "r7u_world.h"

R7uObj_003b6134_object *r7u_world_003b6134(R7uObj_003b6134_object *object)
{
  R7uObj_003b6134_tmp *tmp;
  tmp = r7u_callee_0035e344(0x14);
  r7u_callee_003b6094(tmp);
  tmp->f_10 = 0;
  object->f_0 = 0;
  object->f_4 = 0;
  object->f_8 = 0;
  r7u_callee2_003b5718(object, tmp, 0);
  object->f_8 = 1;
  return object;
}
