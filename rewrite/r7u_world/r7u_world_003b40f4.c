/* GT PSP EBOOT 0x003b40f4 - leaf helper */
#include "r7u_world.h"

u32 r7u_world_003b40f4(u8 *value)
{
  return r7u_callee_000c0f94(value - 12);
}
