/* GT PSP EBOOT 0x003b8130 - leaf helper */
#include "r7u_world.h"

void r7u_world_003b8130(u32 value, R7uObj_003b8130_value2 *value2)
{
  (void) value;
  value2->f_8 = value2->f_8 + 1;
  return;
}
