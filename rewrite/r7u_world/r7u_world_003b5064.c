/* GT PSP EBOOT 0x003b5064 - leaf helper */
#include "r7u_world.h"

s32 r7u_world_003b5064(R7uObj_003b5064_value *value)
{
  return value->f_404 << 2;
}
