/* GT PSP EBOOT 0x002de9e4 - leaf helper */
#include "gen_bulk2_2c_d.h"

void gen_2c_d_002de9e4(GenObj_2c_d_arg0_35b833 *value, u32 *object2, u32 *object3)
{
  GenObj_2c_d_002de9e4_tmp *entry;
  u32 word;
  s32 result;
  u32 result2;
  u32 result3;
  u32 result4;
  *object2 = 0x10;
  if (value->f_12 < 0)
  {
    word = value->f_14;
  }
  else
  {
    entry = gen_callee_002d7e98((s32) value->f_12, value->f_14, 0);
    if (entry != 0)
    {
      result4 = entry->f_14;
      result = (s32) entry->f_8;
      result2 = (u32) entry->f_9;
      result3 = entry->f_10;
      goto label_1;
    }
    word = value->f_14;
  }
  result3 = 0;
  result4 = 0;
  result2 = word & 0xffff;
  result = ((s32) word) >> 0x10;
  label_1:
  result3 = gen_callee_002d5cd4(result, result2, result3, result4);

  *object3 = result3;
  return;
}
