/* GT PSP EBOOT 0x003b43e8 - leaf helper */
#include "r7u_world.h"

void r7u_world_003b43e8(u32 value, u32 value2)
{
  u32 tmp;
  (void) value;
  tmp = r7u_callee_000c7fd4();
  r7u_callee_000c87b0(tmp, value2);
  return;
}
