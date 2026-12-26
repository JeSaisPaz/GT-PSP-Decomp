/* GT PSP EBOOT 0x003084b8 - leaf helper */
#include "gen_bulk2_2c_i.h"

u32 gen_2c_i_003084b8(u32 value)
{
  GenObj_2c_i_003084b8_ptr *entry;
  u32 result;
  entry = gen_callee_0030843c(gt_ptr_from_u32(value));
  if (entry == 0)
  {
    return 0xffffffff;
  }
  result = GT_LOAD_FN(GenVfn_003084b8_1, GT_LOAD_P(GenVt_003084b8_ptr, entry->f_0)->f_94)(entry, value);
  return result;
}
