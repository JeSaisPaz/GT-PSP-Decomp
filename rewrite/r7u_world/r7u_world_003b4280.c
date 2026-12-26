/* GT PSP EBOOT 0x003b4280 - leaf helper */
#include "r7u_world.h"

void r7u_world_003b4280(u32 value, u32 value2)
{
  u32 tmp;
  (void) value;
  tmp = r7u_callee_000c3f64();
  r7u_callee_000c45c0(tmp, value2);
  return;
}
