/* GT PSP EBOOT 0x00306650 - leaf helper */
#include "gen_bulk2_2c_i.h"

u32 gen_2c_i_00306650(u32 value, s32 value2, u32 value3, u32 value4)
{
  GenObj_2c_i_00306650_ptr *entry;
  u32 result;
  (void) value;
  entry = gen_callee_003065f0(gt_ptr_from_u32(value));
  result = 0;
  if (entry != 0)
  {
    result = 0xffffffff;
    if (value2 == 2)
    {
      result = GT_LOAD_FN(GenVfn_00306650_1, GT_LOAD_P(GenVt_00306650_ptr, entry->f_0)->f_cc)(entry, value3);
    }
    result = GT_LOAD_FN(GenVfn_00306650_2, GT_LOAD_P(GenVt_00306650_ptr, entry->f_0)->f_f0)(entry, result, value4);
  }
  return result;
}
