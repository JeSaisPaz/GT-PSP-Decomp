/* GT PSP EBOOT 0x003a8248 - leaf helper */
#include "r7u_light.h"

u64 r7u_light_003a8248(u32 value, u32 value2)
{
  return (u64) ((((u64) value2) << 32) | ((u32) value));
}
