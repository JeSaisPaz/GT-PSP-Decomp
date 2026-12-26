/* GT PSP EBOOT 0x0031d7ac - leaf helper */
#include "gen_bulk2_2c_o.h"

void gen_2c_o_0031d7ac(GenObj_2c_o_arg0_b50a1f *value, u32 value2, s32 value3, s32 value4, s32 value5)
{
  u32 result;
  s32 result2;
  s32 offset;
  if (((s32) ((u32) value->f_4_u8)) < (value3 + value5))
  {
    value->f_4 = (s8) (value3 + value5);
  }
  if (0 < value3)
  {
    offset = 0;
    result2 = value4;
    do
    {
      result = gen_callee_0031d410(value2, result2);
      result2 = offset + value5;
      offset = offset + 1;
      gen_callee_0031d758(value, result2, result);
      result2 = value4 + offset;
    }
    while (value3 != offset);
  }
  return;
}
