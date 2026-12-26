/* GT PSP EBOOT 0x0030856c - leaf helper */
#include "gen_bulk2_2c_i.h"

u64 gen_2c_i_0030856c(u32 value)
{
  GenObj_2c_i_0030856c_ptr *entry;
  u64 result;
  entry = gen_callee_0030843c(gt_ptr_from_u32(value));
  if (entry == 0)
  {
    return 0xffffffffffffffff;
  }
  result = GT_LOAD_FN(GenVfn_0030856c_1, GT_LOAD_P(GenVt_0030856c_ptr, entry->f_0)->f_8c)(entry, value);
  return result;
}
