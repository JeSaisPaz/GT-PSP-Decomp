/* GT PSP EBOOT 0x000d68dc - leaf helper */
#include "r2_rem_ops.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void *r2_rem_000d68dc_op(GenObj_rem_arg0_524d93 *value, s32 value2)
{
  GenObj_rem_000d68dc_ptr *entry;
  gen_callee_000e49cc(value->f_c0 + (value2 * 0x2f8));
  entry = gt_ptr_from_u32(gen_callee_000f4d58(gt_ptr_from_u32(value->f_14c), value2));
  gen_callee_000f4938(entry);
  GT_LOAD_FN(GenVfn_000d68dc_1, GT_LOAD_P(GenVt_000d68dc_ptr, entry->f_0)->f_10)(entry, 0);
  return GT_LOAD_FN(GenVfn_000d68dc_1, GT_LOAD_P(GenVt_000d68dc_ptr, entry->f_0)->f_1c)(entry, 0);
}
