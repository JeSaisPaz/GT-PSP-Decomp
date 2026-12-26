/* GT PSP EBOOT 0x003972e8 - leaf helper */
#include "r7u_std.h"

void r7u_std_003972e8(u32 value, R7uObj_003972e8_value2 *value2)
{
  (void) value;
  value2->f_10 = value2->f_10 + 1;
  return;
}
