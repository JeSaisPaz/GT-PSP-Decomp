/* GT PSP EBOOT 0x00248edc - leaf helper */
#include "r4u_io.h"

u32 r4u_io_00248edc(float fvalue, R4uObj_00248edc_value2 *value2)
{
  fvalue = value2->f_28 + fvalue;
  value2->f_28 = fvalue;
  return (u8) (fvalue < ((value2->f_50 - value2->f_48) - (value2->f_20 * 14.0f)));
}
