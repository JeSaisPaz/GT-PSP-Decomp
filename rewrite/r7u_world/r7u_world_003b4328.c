/* GT PSP EBOOT 0x003b4328 - leaf helper */
#include "r7u_world.h"

void r7u_world_003b4328(u32 value, u32 value2)
{
  u32 tmp;
  (void) value;
  tmp = r7u_callee_000c6548();
  r7u_callee_000c628c(tmp, value2);
  return;
}
