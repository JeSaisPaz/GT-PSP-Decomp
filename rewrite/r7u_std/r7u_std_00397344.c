/* GT PSP EBOOT 0x00397344 - leaf helper */
#include "r7u_std.h"

void r7u_std_00397344(u32 value, R7uObj_00397344_value2 *value2)
{
  (void) value;
  value2->f_74 = value2->f_74 + 1;
  return;
}
