/* GT PSP EBOOT 0x00397614 - leaf helper */
#include "r7u_std.h"

void r7u_std_00397614(u32 value, R7uObj_00397614_value2 *value2)
{
  (void) value;
  value2->f_4 = value2->f_4 + 1;
  return;
}
