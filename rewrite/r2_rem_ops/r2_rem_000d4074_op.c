/* GT PSP EBOOT 0x000d4074 - leaf helper */
#include "r2_rem_ops.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void r2_rem_000d4074_op(GenObj_rem_arg0_728294 *value, u32 value2, u32 value3, u32 value4)
{
  GenObj_rem_000d4074_ptr *entry;
  entry = GT_LOAD_P(GenObj_rem_000d4074_ptr, value->f_148);
  if (entry != 0)
  {
    GT_LOAD_FN(GenVfn_000d4074_1, GT_LOAD_P(GenVt_000d4074_ptr, entry->f_0)->f_8)(entry, gt_ptr_from_u32(value2), gt_ptr_from_u32(value3), gt_ptr_from_u32(value4));
  }
  value->f_708 = 0;
  value->f_70c = 0;
  return;
}
