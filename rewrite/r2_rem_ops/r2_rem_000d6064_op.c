/* GT PSP EBOOT 0x000d6064 - leaf helper */
#include "r2_rem_ops.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void r2_rem_000d6064_op(GenObj_rem_arg0_506ec9 *value, u32 value2)
{
  GenObj_rem_000d6064_ptr *entry;
  entry = GT_LOAD_P(GenObj_rem_000d6064_ptr, value->f_5cc);
  if (entry == 0)
  {
    return;
  }
  GT_LOAD_FN(GenVfn_000d6064_1, GT_LOAD_P(GenVt_000d6064_ptr, entry->f_0)->f_44)(entry, gt_ptr_from_u32(value2));
  return;
}
