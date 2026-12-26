/* GT PSP EBOOT 0x00330890 - leaf helper */
#include "gen_bulk2_2c_s.h"

u32 gen_2c_s_00330890(GenObj_2c_s_arg0_50abd7 *value, s8 value2)
{
  u8 word;
  s32 state;
  u32 result;
  s32 offset;
  u32 word2;
  u32 result2;
  result2 = 0xffffffff;
  state = gen_callee_0032a6dc();
  if (value2 != '\0')
  {
    result2 = gen_callee_0032a0b0();
  }
  result = gen_callee_00476888();
  offset = value->f_20;
  if (offset == 0)
  {
    word = 1;
    word2 = 1;
    value->f_18 = state;
    value->f_20_u32 = 1;
  }
  else
  {
    word = 0;
    word2 = 0;
    if (state == value->f_18)
    {
      value->f_20 = offset + 1;
      word = 1;
      word2 = 1;
    }
  }
  if (((value2 != '\0') && word) && (value->f_24 < 0))
  {
    value->f_24 = offset;
    value->f_1c = result2;
  }
  gen_callee_004768a8(result);
  if ((value2 != '\0') && (!word))
  {
    gen_callee_0032a0a4(result2);
  }
  return word2;
}
