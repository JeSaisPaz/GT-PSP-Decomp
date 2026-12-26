/* GT PSP EBOOT 0x00397260 - leaf helper */
#include "r7u_std.h"

void r7u_std_00397260(u32 value, R7uObj_00397260_value2 *value2)
{
  (void) value;
  value2->f_3ec = value2->f_3ec + 1;
  return;
}
