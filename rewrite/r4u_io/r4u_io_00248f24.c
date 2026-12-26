/* GT PSP EBOOT 0x00248f24 - leaf helper */
#include "r4u_io.h"

u32 r4u_io_00248f24(float fvalue, R4uObj_00248f24_value2 *value2)
{
  fvalue = value2->f_2c + fvalue;
  value2->f_2c = fvalue;
  return (u8) (fvalue < (value2->f_54 - value2->f_4c));
}
