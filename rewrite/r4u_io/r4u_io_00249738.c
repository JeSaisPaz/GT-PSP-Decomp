/* GT PSP EBOOT 0x00249738 - leaf helper */
#include "r4u_io.h"

void r4u_io_00249738(R4uObj_00249738_value3 *value3, float fvalue, float fvalue2)
{
  value3->f_28 = fvalue;
  value3->f_58 = value3->f_58 & 0xfffffeff;
  value3->f_2c = (value3->f_24 * 11.5f) + fvalue2;
  return;
}
