/* GT PSP EBOOT 0x0024c0d4 - leaf helper */
#include "r4u_props.h"

u32 r4u_props_0024c0d4(u32 value, R4uObj_0024c0d4_value2 *value2, u32 value3)
{
  u32 word;
  (void) value;
  if ((value2 == 0) || ((word = 0, value2->f_8 <= value3)))
  {
    word = 0x80460008;
  }
  else
  {
    value2->f_4 = value3;
  }
  return word;
}
