/* GT PSP EBOOT 0x0039769c - leaf helper */
#include "r7u_std.h"

void r7u_std_0039769c(u32 value, R7uObj_0039769c_value2 *value2)
{
  (void) value;
  value2->f_4 = value2->f_4 + 1;
  return;
}
