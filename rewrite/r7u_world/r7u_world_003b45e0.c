/* GT PSP EBOOT 0x003b45e0 - leaf helper */
#include "r7u_world.h"

void r7u_world_003b45e0(u32 value, s32 value2)
{
  (void) value;
  if (value2 == 0)
  {
    return;
  }
  r7u_callee_000cde0c(value2);
  r7u_callee2_00360654(value2);
  return;
}
