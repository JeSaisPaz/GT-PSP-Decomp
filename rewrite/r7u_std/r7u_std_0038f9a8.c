/* GT PSP EBOOT 0x0038f9a8 - leaf helper */
#include "r7u_std.h"

void r7u_std_0038f9a8(u32 value, s32 value2)
{
  (void) value;
  if (value2 == 0)
  {
    return;
  }
  r7u_callee_00066804(value2);
  r7u_callee3_00360654(value2);
  return;
}
