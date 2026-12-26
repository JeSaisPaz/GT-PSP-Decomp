/* GT PSP EBOOT 0x0007933c - leaf helper */
#include "gen_front_06.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void gen_front_06_0007933c(GenObj_front_06_arg0_9fde1e *value, u32 value2)
{
  GenObj_front_06_0007933c_ptr *entry;
  entry = GT_LOAD_P(GenObj_front_06_0007933c_ptr, value->f_50);
  if (entry == 0)
  {
    return;
  }
  GT_LOAD_FN(GenVfn_0007933c_1, GT_LOAD_P(GenVt_0007933c_ptr, entry->f_0)->f_20)(entry, gt_ptr_from_u32(value2));
  return;
}
