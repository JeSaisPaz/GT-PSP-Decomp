/* GT PSP EBOOT 0x003086b8 - leaf helper */
#include "gen_bulk2_2c_i.h"

u32 gen_2c_i_003086b8(u32 value, u32 value2)
{
  GenObj_2c_i_003086b8_ptr *entry;
  u32 result;
  entry = gen_callee_0030843c(gt_ptr_from_u32(value));
  if (entry == 0)
  {
    return 0xffffffff;
  }
  result = GT_LOAD_FN(GenVfn_003086b8_1, GT_LOAD_P(GenVt_003086b8_ptr, entry->f_0)->f_80)(entry, value, value2);
  return result;
}
