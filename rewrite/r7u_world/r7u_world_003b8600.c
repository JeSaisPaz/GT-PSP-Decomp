/* GT PSP EBOOT 0x003b8600 - leaf helper */
#include "r7u_world.h"

void r7u_world_003b8600(u32 value, R7uObj_003b8600_value2 *value2)
{
  (void) value;
  value2->f_10 = value2->f_10 + 1;
  return;
}
