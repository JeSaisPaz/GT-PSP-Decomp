/* GT PSP EBOOT 0x003b5d24 - leaf helper */
#include "r7u_world.h"

R7uObj_003b5d24_object *r7u_world_003b5d24(R7uObj_003b5d24_object *object, u32 value2, void *value3)
{
  s32 tmp;
  (void) value2;
  tmp = r7u_callee_003b5c24(value3);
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
    r7u_callee_003b592c(object, tmp, 0);
  }
  return object;
}
