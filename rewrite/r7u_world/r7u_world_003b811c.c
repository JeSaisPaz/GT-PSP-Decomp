/* GT PSP EBOOT 0x003b811c - leaf helper */
#include "r7u_world.h"

void r7u_world_003b811c(u32 value, R7uObj_003b811c_object2 *object2, R7uObj_003b811c_object3 *object3)
{
  u32 tmp;
  (void) value;
  tmp = object3->f_4;
  object2->f_0 = object3->f_0;
  object2->f_4 = tmp;
  return;
}
