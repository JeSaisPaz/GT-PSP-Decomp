/* GT PSP EBOOT 0x0039703c - leaf helper */
#include "r7u_std.h"

void r7u_std_0039703c(u32 value, R7uObj_0039703c_value2 *value2)
{
  s32 tmp;
  (void) value;
  tmp = value2->f_3fc + (-1);
  value2->f_3fc = tmp;
  if (tmp == (-1))
  {
    r7u_callee2_00360654(value2);
    return;
  }
  return;
}
