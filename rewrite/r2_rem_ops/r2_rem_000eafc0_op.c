/* GT PSP EBOOT 0x000eafc0 - leaf helper */
#include "r2_rem_ops.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

u32 r2_rem_000eafc0_op(GenObj_rem_arg0_b9a5d5 *object)
{
  GenObj_rem_000eafc0_ptr *entry;
  s32 *handle;
  handle = ((void *) object) + 8;
  gen_callee_a875ed_003304e0(handle);
  if (object->f_4 != 0)
  {
    gen_callee_f5e29f_0035dfc0(object->f_4);
  }
  entry = GT_LOAD_P(GenObj_rem_000eafc0_ptr, object->f_0);
  object->f_4 = 0;
  if (entry != 0)
  {
    GT_LOAD_FN(GenVfn_000eafc0_1, GT_LOAD_P(GenVt_000eafc0_ptr, entry->f_0)->f_4)(entry);
  }
  gen_callee_bdf83c_0033057c(handle);
  return gen_callee_ad8094_00324dc4(handle);
}
