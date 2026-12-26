/* GT PSP EBOOT 0x003b81c0 - leaf helper */
#include "r7u_world.h"

void r7u_world_003b81c0(u32 value, R7uObj_003b81c0_value2 *value2)
{
  (void) value;
  value2->f_4 = value2->f_4 + 1;
  return;
}
