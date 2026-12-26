/* GT PSP EBOOT 0x003b9250 - leaf helper */
#include "r7u_world.h"

R7uObj_003b9250_object *r7u_world_003b9250(R7uObj_003b9250_object *object, u32 value2)
{
  object->f_0 = 0;
  object->f_4 = 0;
  object->f_8 = 0;
  r7u_callee_003b90e4(object, value2, 0);
  return object;
}
