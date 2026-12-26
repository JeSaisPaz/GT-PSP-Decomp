/* GT PSP EBOOT 0x003b7d08 - leaf helper */
#include "r7u_world.h"

s32 r7u_world_003b7d08(R7uObj_003b7d08_value *value)
{
  return (value->f_8 - value->f_4) >> 2;
}
