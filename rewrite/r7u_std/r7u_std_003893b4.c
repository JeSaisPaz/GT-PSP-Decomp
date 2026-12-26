/* GT PSP EBOOT 0x003893b4 - leaf helper */
#include "r7u_std.h"

void r7u_std_003893b4(u32 value, void *value2)
{
  (void) value;
  if (value2 == 0)
  {
    return;
  }
  r7u_callee_0012dc38(value2);
  r7u_callee2_00360654(value2);
  return;
}
