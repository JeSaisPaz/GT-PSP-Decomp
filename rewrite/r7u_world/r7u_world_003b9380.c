/* GT PSP EBOOT 0x003b9380 - leaf helper */
#include "r7u_world.h"

void r7u_world_003b9380(R7uObj_003b9380_object *object, u32 value2, u32 value3, u32 value4)
{
  u32 tmp;
  tmp = r7u_callee_003b92dc(value2, (s8) value3, value4);
  object->f_0 = tmp;
  return;
}
