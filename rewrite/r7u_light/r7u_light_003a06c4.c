/* GT PSP EBOOT 0x003a06c4 - leaf helper */
#include "r7u_light.h"

void r7u_light_003a06c4(u32 value, void *value2)
{
  (void) value;
  if (value2 == 0)
  {
    return;
  }
  r7u_callee_00080b0c(value2 + 0x3c);
  r7u_callee_0006d04c(value2 + 0x28, 0, 0, 0.0f);
  r7u_callee_0006bca4(value2 + 0x14, 0, 0, 0.0f);
  r7u_callee_0007edc0(value2);
  r7u_callee2_00360654(value2);
  return;
}
