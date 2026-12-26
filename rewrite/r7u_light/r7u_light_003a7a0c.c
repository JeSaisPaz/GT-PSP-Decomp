/* GT PSP EBOOT 0x003a7a0c - leaf helper */
#include "r7u_light.h"

void r7u_light_003a7a0c(u32 value, s32 value2)
{
  (void) value;
  if (value2 == 0)
  {
    return;
  }
  r7u_callee_00324dc4(value2 + 4);
  r7u_callee3_00360654(value2);
  return;
}
