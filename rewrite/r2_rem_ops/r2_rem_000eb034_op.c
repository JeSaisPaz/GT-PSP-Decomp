/* GT PSP EBOOT 0x000eb034 - leaf helper */
#include "r2_rem_ops.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void r2_rem_000eb034_op(GenObj_rem_arg0_5c7aa3 *object)
{
  GenObj_rem_000eb034_ptr *entry;
  s32 *handle;
  handle = ((void *) object) + 8;
  gen_callee_a875ed_003304e0(handle);
  if (object->f_4 != 0)
  {
    gen_callee_f5e29f_0035dfc0(object->f_4);
  }
  entry = GT_LOAD_P(GenObj_rem_000eb034_ptr, object->f_0);
  object->f_4 = 0;
  if (entry != 0)
  {
    GT_LOAD_FN(GenVfn_000eb034_1, GT_LOAD_P(GenVt_000eb034_ptr, entry->f_0)->f_4)(entry);
  }
  gen_callee_bdf83c_0033057c(handle);
  gen_callee_ad8094_00324dc4(handle);
  return;
}
