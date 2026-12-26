/* GT PSP EBOOT 0x003b80e4 - leaf helper */
#include "r7u_world.h"

void r7u_world_003b80e4(u32 value, R7uObj_003b80e4_value2 *value2)
{
  (void) value;
  value2->f_8 = value2->f_8 + 1;
  return;
}
