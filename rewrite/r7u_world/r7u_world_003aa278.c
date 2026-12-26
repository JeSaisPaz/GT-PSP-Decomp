/* GT PSP EBOOT 0x003aa278 - leaf helper */
#include "r7u_world.h"

u64 r7u_world_003aa278(u32 value, u32 value2)
{
  return (u64) ((((u64) value2) << 32) | ((u32) value));
}
