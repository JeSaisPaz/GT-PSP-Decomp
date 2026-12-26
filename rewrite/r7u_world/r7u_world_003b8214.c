/* GT PSP EBOOT 0x003b8214 - leaf helper */
#include "r7u_world.h"

void r7u_world_003b8214(u32 value, R7uObj_003b8214_value2 *value2)
{
  s32 tmp;
  (void) value;
  tmp = value2->f_4 + (-1);
  value2->f_4 = tmp;
  if (tmp == (-1))
  {
    r7u_callee3_00360654(value2);
    return;
  }
  return;
}
