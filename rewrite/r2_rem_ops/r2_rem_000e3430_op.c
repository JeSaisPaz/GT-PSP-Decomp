/* GT PSP EBOOT 0x000e3430 - leaf helper */
#include "r2_rem_ops.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

u32 r2_rem_000e3430_op(GenObj_rem_arg0_04f7e0 *value, u32 value2, u32 value3, u32 value4, u32 value5, float fvalue6)
{
  (void) value2;
  u32 result;
  GenObj_rem_000e3430_ptr *entry;
  result = 0;
  entry = GT_LOAD_P(GenObj_rem_000e3430_ptr, value->f_c);
  if (entry != 0)
  {
    result = GT_LOAD_FN(GenVfn_000e3430_1, GT_LOAD_P(GenVt_000e3430_ptr, entry->f_0)->f_3c)(entry, value->f_4, gt_ptr_from_u32(value3), value4, value5, fvalue6);
  }
  return result;
}
