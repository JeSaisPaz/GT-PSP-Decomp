/* GT PSP EBOOT 0x003b40dc - leaf helper */
#include "r7u_world.h"

u32 r7u_world_003b40dc(u8 *value)
{
  return r7u_callee_000c0eb0(value - 4);
}
