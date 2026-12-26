/* GT PSP EBOOT 0x003b8374 - leaf helper */
#include "r7u_world.h"

void r7u_world_003b8374(u32 value, R7uObj_003b8374_value2 *value2)
{
  (void) value;
  value2->f_4ac = value2->f_4ac + 1;
  return;
}
