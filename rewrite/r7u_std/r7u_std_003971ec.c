/* GT PSP EBOOT 0x003971ec - leaf helper */
#include "r7u_std.h"

void r7u_std_003971ec(u32 value, R7uObj_003971ec_value2 *value2)
{
  (void) value;
  value2->f_10 = value2->f_10 + 1;
  return;
}
