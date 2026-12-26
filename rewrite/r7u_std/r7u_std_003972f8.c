/* GT PSP EBOOT 0x003972f8 - leaf helper */
#include "r7u_std.h"

void r7u_std_003972f8(u32 value, R7uObj_003972f8_value2 *value2)
{
  s32 tmp;
  (void) value;
  tmp = value2->f_10 + (-1);
  value2->f_10 = tmp;
  if (tmp == (-1))
  {
    r7u_callee2_00360654(value2);
    return;
  }
  return;
}
