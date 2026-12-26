/* GT PSP EBOOT 0x003976ac - leaf helper */
#include "r7u_std.h"

void r7u_std_003976ac(u32 value, R7uObj_003976ac_value2 *value2)
{
  s32 tmp;
  (void) value;
  tmp = value2->f_4 + (-1);
  value2->f_4 = tmp;
  if (tmp == (-1))
  {
    r7u_callee2_00360654(value2);
    return;
  }
  return;
}
