/* GT PSP EBOOT 0x000a55a4 - leaf helper */
#include "r2_rem_ops.h"

void r2_rem_000a55a4_op(GenObj_rem_arg0_b1a1a1 *value, u32 value2, u32 value3, u32 value4, u32 value5, u32 value6, float fvalue7, float fvalue8, float fvalue9, float fvalue10)
{
  GenObj_rem_000a55a4_ptr *entry;
  entry = GT_LOAD_P(GenObj_rem_000a55a4_ptr, value->f_8);
  if (entry == 0)
  {
    return;
  }
  GT_LOAD_FN(GenVfn_000a55a4_1, GT_LOAD_P(GenVt_000a55a4_ptr, entry->f_0)->f_18)(entry, gt_ptr_from_u32(value2), gt_ptr_from_u32(value3), gt_ptr_from_u32(value4), gt_ptr_from_u32(value5), gt_ptr_from_u32(value6), fvalue7, fvalue8, fvalue9, fvalue10);
  return;
}
