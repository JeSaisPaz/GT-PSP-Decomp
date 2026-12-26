/* GT PSP EBOOT 0x003b86ac - leaf helper */
#include "r7u_world.h"

void r7u_world_003b86ac(u32 value, R7uObj_003b86ac_object2 *object2, R7uObj_003b86ac_object3 *object3)
{
  u32 tmp;
  u32 tmp2;
  u32 tmp3;
  u32 tmp4;
  (void) value;
  tmp = object3->f_0;
  tmp2 = object3->f_4;
  tmp3 = object3->f_8;
  tmp4 = object3->f_c;
  object2->f_10 = object3->f_10;
  object2->f_0 = tmp;
  object2->f_4 = tmp2;
  object2->f_8 = tmp3;
  object2->f_c = tmp4;
  return;
}
