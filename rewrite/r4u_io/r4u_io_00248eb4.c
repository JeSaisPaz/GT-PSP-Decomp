/* GT PSP EBOOT 0x00248eb4 - leaf helper */
#include "r4u_io.h"

void r4u_io_00248eb4(R4uObj_00248eb4_value *value, float r, float g, float b, float a)
{
  u32 result;
  result = r4u_callee_00248df4(r, g, b, a);
  value->f_44 = result;
  return;
}
