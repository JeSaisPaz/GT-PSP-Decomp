/* GT PSP EBOOT 0x002405f4 - leaf helper */
#include "r4u_adhoc.h"

s32 r4u_adhoc_002405f4(R4uObj_002405f4_value *value, u32 value2)
{
  s32 word;
  word = 0;
  if (value2 < value->f_18)
  {
    word = value->f_14 + value2;
  }
  return word;
}
