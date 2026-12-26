/* GT PSP EBOOT 0x00397448 - leaf helper */
#include "r7u_std.h"

void r7u_std_00397448(u32 value, R7uObj_00397448_value2 *value2)
{
  (void) value;
  value2->f_1c = value2->f_1c + 1;
  return;
}
