/* GT PSP EBOOT 0x00389b00 - leaf helper */
#include "r7u_std.h"

void r7u_std_00389b00(u32 value, s32 value2)
{
  (void) value;
  if (value2 == 0)
  {
    return;
  }
  r7u_callee_000d035c(value2);
  r7u_callee3_00360654(value2);
  return;
}
