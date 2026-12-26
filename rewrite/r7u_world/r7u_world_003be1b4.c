/* GT PSP EBOOT 0x003be1b4 - leaf helper */
#include "r7u_world.h"

R7uObj_003be1b4_object *r7u_world_003be1b4(R7uObj_003be1b4_object *object, u32 value2, void *value3)
{
  s32 tmp;
  (void) value2;
  tmp = r7u_callee_003ba2d0(value3);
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
    r7u_callee_003b90e4(object, tmp, 0);
  }
  return object;
}
