/* GT PSP EBOOT 0x003938ac - leaf helper */
#include "r7u_std.h"

void r7u_std_003938ac(u32 value, s32 value2)
{
  (void) value;
  if (value2 == 0)
  {
    return;
  }
  r7u_callee_0006fea0(value2);
  r7u_callee3_00360654(value2);
  return;
}
