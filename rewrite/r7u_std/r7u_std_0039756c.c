/* GT PSP EBOOT 0x0039756c - leaf helper */
#include "r7u_std.h"

void r7u_std_0039756c(u32 value, R7uObj_0039756c_value2 *value2)
{
  s32 tmp;
  (void) value;
  tmp = value2->f_c + (-1);
  value2->f_c = tmp;
  if (tmp == (-1))
  {
    r7u_callee2_00360654(value2);
    return;
  }
  return;
}
