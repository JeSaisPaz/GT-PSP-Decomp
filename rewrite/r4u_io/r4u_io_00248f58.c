/* GT PSP EBOOT 0x00248f58 - leaf helper */
#include "r4u_io.h"

void r4u_io_00248f58(R4uObj_00248f58_value *value, u32 value2)
{
  value->f_58 = (value->f_58 & 0xfffffeff) | ((value2 & 1) << 8);
  return;
}
