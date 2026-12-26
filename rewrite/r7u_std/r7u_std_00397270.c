/* GT PSP EBOOT 0x00397270 - leaf helper */
#include "r7u_std.h"

void r7u_std_00397270(u32 value, R7uObj_00397270_value2 *value2)
{
  s32 tmp;
  (void) value;
  tmp = value2->f_3ec + (-1);
  value2->f_3ec = tmp;
  if (tmp == (-1))
  {
    r7u_callee2_00360654(value2);
    return;
  }
  return;
}
