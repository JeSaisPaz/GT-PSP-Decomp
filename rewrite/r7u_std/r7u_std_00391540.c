/* GT PSP EBOOT 0x00391540 - leaf helper */
#include "r7u_std.h"

void r7u_std_00391540(u32 value, void *value2)
{
  (void) value;
  if (value2 == 0)
  {
    return;
  }
  r7u_callee_000702c8(value2 + 0x28);
  r7u_callee_0006bca4(value2 + 0x14, 0, 0, 0.0f);
  r7u_callee_0006d72c(value2, 0, 0, 0.0f);
  r7u_callee2_00360654(value2);
  return;
}
