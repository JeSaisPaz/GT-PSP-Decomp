/* GT PSP EBOOT 0x000d6088 - leaf helper */
#include "r2_rem_ops.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void r2_rem_000d6088_op(GenObj_rem_arg0_46d6fb *value, u32 value2)
{
  GenObj_rem_000d6088_ptr *entry;
  entry = GT_LOAD_P(GenObj_rem_000d6088_ptr, value->f_5cc);
  if (entry == 0)
  {
    return;
  }
  GT_LOAD_FN(GenVfn_000d6088_1, GT_LOAD_P(GenVt_000d6088_ptr, entry->f_0)->f_48)(entry, gt_ptr_from_u32(value2));
  return;
}
