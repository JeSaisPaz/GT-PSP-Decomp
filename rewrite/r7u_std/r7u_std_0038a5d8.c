/* GT PSP EBOOT 0x0038a5d8 - leaf helper */
#include "r7u_std.h"

void r7u_std_0038a5d8(void *value, void *value2)
{
  for (; value != value2; value = value + 8)
  {
    r7u_callee_000835cc(value);
  }

  return;
}
