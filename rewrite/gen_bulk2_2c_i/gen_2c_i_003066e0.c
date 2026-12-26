/* GT PSP EBOOT 0x003066e0 - leaf helper */
#include "gen_bulk2_2c_i.h"

u32 gen_2c_i_003066e0(u32 value, s32 value2, u32 value3, u32 value4)
{
  GenObj_2c_i_003066e0_ptr *entry;
  u32 result;
  u32 result2;
  (void) value;
  result2 = 0xffffffff;
  if (value2 == 2)
  {
    result2 = value3;
  }
  entry = gen_callee_003065f0(gt_ptr_from_u32(value));
  result = 0;
  if (entry != 0)
  {
    result = GT_LOAD_FN(GenVfn_003066e0_1, GT_LOAD_P(GenVt_003066e0_ptr, entry->f_0)->f_f0)(entry, result2, value4);
  }
  return result;
}
