/* GT PSP EBOOT 0x003aa048 - leaf helper */
#include "r7u_world.h"

u32 r7u_world_003aa048(R7uObj_003aa048_value *value)
{
  return (u8) (value->f_18 != 0);
}
