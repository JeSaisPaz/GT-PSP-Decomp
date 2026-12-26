/* GT PSP EBOOT 0x000ca7b0 - returns what the entry's method returns, 0 without one */
#include "r2_rem_ops.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

u32 r2_rem_000ca7b0_op(GenObj_rem_arg0_5f5451 *value, u32 value2)
{
  GenObj_rem_000ca7b0_ptr *entry;
  entry = gen_callee_64d5f1_000d65f4(value->f_4, value2);
  if (entry == 0)
  {
    return 0;
  }
  return GT_LOAD_FN(GenVfn_000ca7b0_1, GT_LOAD_P(GenVt_000ca7b0_ptr, entry->f_0)->f_8)(entry, 1);
}
