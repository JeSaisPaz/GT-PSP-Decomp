/* GT PSP EBOOT 0x003973e4 - leaf helper */
#include "r7u_std.h"

void r7u_std_003973e4(u32 value, R7uObj_003973e4_value2 *value2)
{
  s32 tmp;
  (void) value;
  tmp = value2->f_1c + (-1);
  value2->f_1c = tmp;
  if (tmp == (-1))
  {
    r7u_callee2_00360654(value2);
    return;
  }
  return;
}
