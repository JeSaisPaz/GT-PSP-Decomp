/* GT PSP EBOOT 0x003b5f4c - leaf helper */
#include "r7u_world.h"

R7uObj_003b5f4c_object *r7u_world_003b5f4c(R7uObj_003b5f4c_object *object, u32 value2, void *value3)
{
  s32 tmp;
  (void) value2;
  tmp = r7u_callee_003b5e4c(value3);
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
    r7u_callee_003b5718(object, tmp, 0);
  }
  return object;
}
