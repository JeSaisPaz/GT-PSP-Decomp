/* GT PSP EBOOT 0x0038a25c - leaf helper */
#include "r7u_std.h"

void r7u_std_0038a25c(u32 value, void *value2)
{
  (void) value;
  if (value2 == 0)
  {
    return;
  }
  r7u_callee_000a1160(value2);
  r7u_callee2_00360654(value2);
  return;
}
