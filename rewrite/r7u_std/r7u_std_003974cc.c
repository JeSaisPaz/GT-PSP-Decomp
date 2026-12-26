/* GT PSP EBOOT 0x003974cc - leaf helper */
#include "r7u_std.h"

void r7u_std_003974cc(u32 value, R7uObj_003974cc_value2 *value2)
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
