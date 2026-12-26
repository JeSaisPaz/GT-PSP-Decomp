/* GT PSP EBOOT 0x003b4ed0 - leaf helper */
#include "r7u_world.h"

s32 r7u_world_003b4ed0(s32 value, s32 value2)
{
  return ((value2 * 4) + value) + 8;
}
