/* GT PSP EBOOT 0x003b8168 - leaf helper */
#include "r7u_world.h"

void r7u_world_003b8168(u32 value, R7uObj_003b8168_object2 *object2, R7uObj_003b8168_object3 *object3)
{
  u32 tmp;
  (void) value;
  tmp = object3->f_4;
  object2->f_0 = object3->f_0;
  object2->f_4 = tmp;
  return;
}
