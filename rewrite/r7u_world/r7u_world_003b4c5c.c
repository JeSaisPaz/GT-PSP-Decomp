/* GT PSP EBOOT 0x003b4c5c - leaf helper */
#include "r7u_world.h"

void r7u_world_003b4c5c(u32 value, R7uObj_003b4c5c_object2 *object2)
{
  (void) value;
  if (object2 == 0)
  {
    return;
  }
  if (object2->f_8 != 0)
  {
    r7u_callee2_00360654(object2->f_8);
  }
  object2->f_c = 0;
  object2->f_8 = 0;
  if (object2->f_0 != 0)
  {
    r7u_callee2_00360654(object2->f_0);
  }
  object2->f_0 = 0;
  object2->f_4 = 0;
  r7u_callee3_00360654(object2);
  return;
}
