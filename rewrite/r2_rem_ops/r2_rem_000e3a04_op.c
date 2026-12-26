/* GT PSP EBOOT 0x000e3a04 - leaf helper */
#include "r2_rem_ops.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void r2_rem_000e3a04_op(GenObj_rem_arg0_3c211f *object, u32 value2)
{
  GenFrame_000e3a04 frame;
  GenObj_rem_000e3a04_tmp *entry;
  GenObj_rem_000e3a04_ptr *entry2;
  gen_calleefix1_000d014c(frame.f_40, GT_LOAD_P(GenObj_rem_000e3a04_tmp, object->f_0)->f_620, value2, 2);
  if (frame.f_20 == '\0')
  {
    gen_callee_000e398c(0.0f, 0.0f, object, gt_ptr_from_u32(value2));
    entry = GT_LOAD_P(GenObj_rem_000e3a04_tmp, object->f_0);
  }
  else
  {
    gen_callee_000e3894(0.0f, object, value2, frame.f_40, frame.f_34);
    entry = GT_LOAD_P(GenObj_rem_000e3a04_tmp, object->f_0);
  }
  entry2 = gt_ptr_from_u32(gen_callee_000f4d58(gt_ptr_from_u32(entry->f_14c), value2));
  GT_LOAD_FN(GenVfn_000e3a04_1, GT_LOAD_P(GenVt_000e3a04_ptr, entry2->f_0)->f_1c)(entry2, 1);
  GT_LOAD_FN(GenVfn_000e3a04_1, GT_LOAD_P(GenVt_000e3a04_ptr, entry2->f_0)->f_10)(entry2, 1);
  return;
}
