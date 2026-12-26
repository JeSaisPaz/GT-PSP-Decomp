/* GT PSP EBOOT 0x00248e60 - leaf helper */
#include "r4u_io.h"

void r4u_io_00248e60(R4uObj_00248e60_value *value, float r, float g, float b, float a)
{
  u32 result;
  result = r4u_callee_00248df4(r, g, b, a);
  value->f_40 = result;
  return;
}
