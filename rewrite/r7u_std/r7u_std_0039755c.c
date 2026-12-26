/* GT PSP EBOOT 0x0039755c - leaf helper */
#include "r7u_std.h"

void r7u_std_0039755c(u32 value, R7uObj_0039755c_value2 *value2)
{
  (void) value;
  value2->f_c = value2->f_c + 1;
  return;
}
