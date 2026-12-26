/* GT PSP EBOOT 0x00249764 - leaf helper */
#include "r4u_io.h"

void r4u_io_00249764(R4uObj_00249764_value *value)
{
  if ((value->f_58 & 0x200) == 0)
  {
    return;
  }
  value->f_28 = 0;
  r4u_callee2_00248f24((value->f_68 + 14.0f) * value->f_24, value);
  return;
}
