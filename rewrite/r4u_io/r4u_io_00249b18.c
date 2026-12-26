/* GT PSP EBOOT 0x00249b18 - leaf helper */
#include "r4u_io.h"

void r4u_io_00249b18(R4uObj_00249b18_value *value, void *value2, u32 value3)
{
  value->f_6c = value3;
  r4u_callee_0024979c(value, value2, 0, 0, 0);
  value->f_6c = 0;
  return;
}
