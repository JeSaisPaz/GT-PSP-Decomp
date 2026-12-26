/* GT PSP EBOOT 0x003b5298 - leaf helper */
#include "r7u_world.h"

void r7u_world_003b5298(u32 value, void *value2)
{
  (void) value;
  if (value2 == 0)
  {
    return;
  }
  r7u_callee_000f00cc(value2);
  r7u_callee3_00360654(value2);
  return;
}
