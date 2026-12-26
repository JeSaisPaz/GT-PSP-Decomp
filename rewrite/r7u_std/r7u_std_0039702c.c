/* GT PSP EBOOT 0x0039702c - leaf helper */
#include "r7u_std.h"

void r7u_std_0039702c(u32 value, R7uObj_0039702c_value2 *value2)
{
  (void) value;
  value2->f_3fc = value2->f_3fc + 1;
  return;
}
