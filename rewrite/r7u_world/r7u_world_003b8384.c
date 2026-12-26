/* GT PSP EBOOT 0x003b8384 - leaf helper */
#include "r7u_world.h"

void r7u_world_003b8384(u32 value, R7uObj_003b8384_value2 *value2)
{
  s32 tmp;
  (void) value;
  tmp = value2->f_4ac + (-1);
  value2->f_4ac = tmp;
  if (tmp == (-1))
  {
    r7u_callee3_00360654(value2);
    return;
  }
  return;
}
