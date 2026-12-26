/* GT PSP EBOOT 0x002e3cd8 - leaf helper */
#include "gen_bulk2_2c_e.h"

void gen_2c_e_002e3cd8(u32 value, GenObj_2c_e_arg1_76a128 *value2)
{
  GenObj_2c_e_002e3cd8_tmp *entry;
  s32 offset;
  u32 result;
  u32 result2;
  u32 result3;
  u32 result4;
  u32 result5;
  u32 result6;
  u32 word;
  result = value2->f_4;
  result6 = value2->f_8;
  offset = value2->f_c;
  result5 = value2->f_20;
  result2 = value2->f_14;
  result3 = value2->f_18;
  result4 = value2->f_1c;
  word = value2->f_10;
  gen_callee_002e353c(value, result, 0);
  entry = gen_callee_002d81cc(result6);
  if (entry != 0)
  {
    entry = gen_callee_002e3618(value, result, result6, offset + (-1000), result2, result3, result4, result5);
    if (entry != 0)
    {
      entry->f_40 = (s16) word;
    }
    gen_callee_002d8230(result6);
  }
  return;
}
