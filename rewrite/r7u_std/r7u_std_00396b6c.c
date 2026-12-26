/* GT PSP EBOOT 0x00396b6c - leaf helper */
#include "r7u_std.h"

void r7u_std_00396b6c(u32 value, s32 value2)
{
  (void) value;
  if (value2 == 0)
  {
    return;
  }
  r7u_callee_000772ec(value2);
  r7u_callee3_00360654(value2);
  return;
}
