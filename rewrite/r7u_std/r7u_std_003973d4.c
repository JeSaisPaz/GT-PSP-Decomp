/* GT PSP EBOOT 0x003973d4 - leaf helper */
#include "r7u_std.h"

void r7u_std_003973d4(u32 value, R7uObj_003973d4_value2 *value2)
{
  (void) value;
  value2->f_1c = value2->f_1c + 1;
  return;
}
