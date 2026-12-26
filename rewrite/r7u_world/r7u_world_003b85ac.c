/* GT PSP EBOOT 0x003b85ac - leaf helper */
#include "r7u_world.h"

void r7u_world_003b85ac(u32 value, R7uObj_003b85ac_object2 *object2, R7uObj_003b85ac_object3 *object3)
{
  u32 tmp;
  u32 tmp2;
  (void) value;
  tmp = object3->f_4;
  tmp2 = object3->f_8;
  object2->f_0 = object3->f_0;
  object2->f_4 = tmp;
  object2->f_8 = tmp2;
  object2->f_c = object3->f_c;
  return;
}
