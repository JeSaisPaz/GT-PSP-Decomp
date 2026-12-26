/* GT PSP EBOOT 0x00392e4c - leaf helper */
#include "r7u_std.h"

void r7u_std_00392e4c(s32 value, u32 value2, u32 value3)
{
  (void) value2;
  r7u_callee_0006e150(value + (-0xc), value2, value3);
  return;
}
