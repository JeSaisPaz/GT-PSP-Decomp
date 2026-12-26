/* GT PSP EBOOT 0x003b86d8 - leaf helper */
#include "r7u_world.h"

void r7u_world_003b86d8(u32 value, R7uObj_003b86d8_value2 *value2)
{
  (void) value;
  value2->f_28 = value2->f_28 + 1;
  return;
}
