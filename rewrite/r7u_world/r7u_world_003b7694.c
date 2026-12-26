/* GT PSP EBOOT 0x003b7694 - leaf helper */
#include "r7u_world.h"

void r7u_world_003b7694(R7uObj_003b7694_value *value)
{
  value->f_2 = value->f_2 | 0x8000;
  return;
}
