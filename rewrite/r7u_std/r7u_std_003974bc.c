/* GT PSP EBOOT 0x003974bc - leaf helper */
#include "r7u_std.h"

void r7u_std_003974bc(u32 value, R7uObj_003974bc_value2 *value2)
{
  (void) value;
  value2->f_4 = value2->f_4 + 1;
  return;
}
