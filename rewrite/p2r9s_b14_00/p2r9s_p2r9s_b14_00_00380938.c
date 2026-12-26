/* GT PSP EBOOT 0x00380938 - leaf helper */
#include "p2r9s_b14_00.h"
float p2r9s_p2r9s_b14_00_00380938(u32 value, u32 value2, u32 value3, u32 value4, u32 value5, u32 value6, s32 value7)
{
  float value_f;
  (void) value;
  (void) value2;
  (void) value3;
  (void) value4;
  (void) value5;
  (void) value6;
  value_f = GenBitsF32((u32) 0xff80ffff);
  if (value7 == 0)
  {
    value_f = GenBitsF32((u32) 0xff800000);
  }
  return value_f;
}
