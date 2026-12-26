/* GT PSP EBOOT 0x003b8204 - leaf helper */
#include "r7u_world.h"

void r7u_world_003b8204(u32 value, R7uObj_003b8204_value2 *value2)
{
  (void) value;
  value2->f_4 = value2->f_4 + 1;
  return;
}
