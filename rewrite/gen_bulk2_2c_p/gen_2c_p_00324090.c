/* GT PSP EBOOT 0x00324090 - leaf helper */
#include "gen_bulk2_2c_p.h"

void gen_2c_p_00324090(GenObj_2c_p_arg0_37b223 *value, s32 value2, u32 value3)
{
  s32 result;
  u32 word;
  s32 offset;
  s32 word2;
  result = gen_callee_00324068(value, value3);
  word = 0x8000;
  if (value3 < 0x8001)
  {
    word = value3;
  }
  word2 = (((result * 4) + 2U) / 3) + 1;
  offset = value2 + (word * 4);
  value->f_10 = offset + (word2 * 2);
  value->f_18 = value2;
  value->f_20 = offset;
  value->f_28 = word2;
  return;
}
