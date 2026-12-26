/* GT PSP EBOOT 0x003085c0 - leaf helper */
#include "gen_bulk2_2c_i.h"

u64 gen_2c_i_003085c0(u32 value, u32 value2, u32 value3, u32 value4)
{
  GenObj_2c_i_003085c0_ptr *entry;
  u64 result;
  entry = gen_callee_0030843c(gt_ptr_from_u32(value));
  if (entry == 0)
  {
    return 0xffffffffffffffff;
  }
  result = GT_LOAD_FN(GenVfn_003085c0_1, GT_LOAD_P(GenVt_003085c0_ptr, entry->f_0)->f_88)(entry, value, value2, ((u64) value4 << 32) | value3);
  return result;
}
