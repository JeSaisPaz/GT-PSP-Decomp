/* GT PSP EBOOT 0x00249a48 - leaf helper */
#include "r4u_io.h"

float r4u_io_00249a48(R4uObj_00249a48_value *value, void *value2)
{
  u32 word;
  float value_f;
  value_f = 0.0f;
  if ((value->f_58 & 0x200) == 0)
  {
    word = value->f_3c;
    value->f_28 = 0.0f;
    r4u_callee_0024979c(value, value2, 0, 0, 1);
    value_f = value->f_28;
    value->f_3c = word;
  }
  return value_f;
}
