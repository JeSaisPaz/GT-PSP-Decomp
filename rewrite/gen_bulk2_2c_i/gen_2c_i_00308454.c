/* GT PSP EBOOT 0x00308454 - leaf helper */
#include "gen_bulk2_2c_i.h"

u32 gen_2c_i_00308454(u32 value, u32 value2)
{
  GenObj_2c_i_00308454_ptr *entry;
  u32 result;
  entry = gen_callee_0030843c(gt_ptr_from_u32(value));
  if (entry == 0)
  {
    return 0;
  }
  result = GT_LOAD_FN(GenVfn_00308454_1, GT_LOAD_P(GenVt_00308454_ptr, entry->f_0)->f_98)(entry, value, value2);
  return result;
}
