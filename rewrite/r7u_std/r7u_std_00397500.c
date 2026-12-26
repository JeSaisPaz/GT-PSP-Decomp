/* GT PSP EBOOT 0x00397500 - leaf helper */
#include "r7u_std.h"

void r7u_std_00397500(u32 value, R7uObj_00397500_value2 *value2)
{
  (void) value;
  value2->f_4 = value2->f_4 + 1;
  return;
}
