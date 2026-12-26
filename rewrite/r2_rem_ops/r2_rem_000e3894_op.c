/* GT PSP EBOOT 0x000e3894 - leaf helper */
#include "r2_rem_ops.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void r2_rem_000e3894_op(float fvalue, GenObj_rem_arg1_67f0ea *object2, u32 value3, u32 value4, u32 value5)
{
  GenObj_rem_000e3894_ptr *entry;
  u32 result;
  GenObj_rem_000e3894_ptr2 *entry2;
  GenFp_000e3894_ptr3 word;
  entry2 = GT_LOAD_P(void, GT_LOAD_P(GenObj_rem_000e3894_ptr, object2->f_0)->f_148_ptr1);
  entry = gt_ptr_from_u32(gen_callee_000f4d58(gt_ptr_from_u32(GT_LOAD_P(GenObj_rem_000e3894_ptr, object2->f_0)->f_14c), value3));
  word = GT_LOAD_FN(GenFp_000e3894_ptr3, GT_LOAD_P(GenVt_000e3894_ptr2, entry2->f_0)->f_30);
  result = gen_callee_000d6f88(GT_LOAD_P(GenObj_rem_000e3894_ptr, object2->f_0));
  (*word)(entry2, value3, value4, value5, 0, 0, entry, result);
  GT_LOAD_FN(GenVfn_000e3894_1, GT_LOAD_P(GenVt_000e3894_ptr2, entry2->f_0)->f_44)(fvalue * 0.2777778f, entry2, value3);
  GT_LOAD_FN(GenVfn_000e3894_2, GT_LOAD_P(GenVt_000e3894_ptr, entry->f_0)->f_1c)(entry, 1);
  GT_LOAD_FN(GenVfn_000e3894_2, GT_LOAD_P(GenVt_000e3894_ptr, entry->f_0)->f_10)(entry, 0);
  return;
}
