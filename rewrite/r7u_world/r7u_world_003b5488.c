/* GT PSP EBOOT 0x003b5488 - leaf helper */
#include "r7u_world.h"

void r7u_world_003b5488(u32 value, R7uObj_003b5488_object2 *object2, R7uObj_003b5488_object3 *object3)
{
  u32 tmp;
  u32 tmp2;
  u32 tmp3;
  (void) value;
  tmp = object3->f_0;
  tmp2 = object3->f_4;
  tmp3 = object3->f_8;
  object2->f_c = object3->f_c;
  object2->f_0 = tmp;
  object2->f_4 = tmp2;
  object2->f_8 = tmp3;
  return;
}
