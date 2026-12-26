/* GT PSP EBOOT 0x003b5450 - leaf helper */
#include "r7u_world.h"

void r7u_world_003b5450(u32 value, R7uObj_003b5450_value2 *value2)
{
  (void) value;
  value2->f_10 = value2->f_10 + 1;
  return;
}
