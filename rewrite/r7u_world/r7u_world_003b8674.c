/* GT PSP EBOOT 0x003b8674 - leaf helper */
#include "r7u_world.h"

void r7u_world_003b8674(u32 value, R7uObj_003b8674_value2 *value2)
{
  (void) value;
  value2->f_14 = value2->f_14 + 1;
  return;
}
