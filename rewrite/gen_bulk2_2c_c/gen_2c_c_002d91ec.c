/* GT PSP EBOOT 0x002d91ec - leaf helper */
#include "gen_bulk2_2c_c.h"

u32 gen_2c_c_002d91ec(u32 value, u32 value2, s32 value3, s32 value4, s32 value5, u32 value6)
{
  GenObj_2c_c_002d91ec_tmp *entry;
  u32 result;
  u64 result2;
  u64 result3;
  entry = gen_callee_002d7e98(value, value2, 0);
  if (entry == 0)
  {
    result = gen_data_004b25d0;
  }
  else
  {
    result = entry->f_c;
    if (value5 != 0)
    {
      value3 = gen_callee_002d8f48(entry, 0, (u32) value3, value4, value6);
      value4 = value3 >> 0x1f;
    }
    result2 = gen_callee_0036ae80(value3, value4);
    result3 = gen_callee_0036dce0(result);
    result = (u32) gen_callee_0036d720((s32) result2, (s32) (((u64) result2) >> 0x20), (s32) result3, (s32) (((u64) result3) >> 0x20));
  }
  return result;
}
