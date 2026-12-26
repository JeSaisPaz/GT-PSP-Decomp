/* GT PSP EBOOT 0x003b6268 - leaf helper */
#include "r7u_world.h"

R7uObj_003b6268_object *r7u_world_003b6268(R7uObj_003b6268_object *object)
{
  R7uObj_003b6268_tmp *tmp;
  tmp = r7u_callee_0035e344(8);
  r7u_callee_003b61dc(tmp);
  tmp->f_4 = 0;
  object->f_0 = 0;
  object->f_4 = 0;
  object->f_8 = 0;
  r7u_callee2_003b592c(object, tmp, 0);
  object->f_8 = 1;
  return object;
}
