/* GT PSP EBOOT 0x003a142c - leaf helper */
#include "r7u_light.h"

void r7u_light_003a142c(u32 value, s32 value2)
{
  (void) value;
  if (value2 == 0)
  {
    return;
  }
  r7u_callee_0007e9a0(value2);
  r7u_callee3_00360654(value2);
  return;
}
