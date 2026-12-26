/* GT PSP EBOOT 0x000ceb34 - leaf helper */
#include "r2_rem_ops.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

u32 r2_rem_000ceb34_op(GenObj_rem_arg0_b35013 *value)
{
  s32 state;
  GenObj_rem_000ceb34_ptr *entry;
  u32 result;
  result = GT_LOAD_P(GenObj_rem_GenObjNest_000ceb34_2, GT_LOAD_P(GenObj_rem_GenObjNest_000ceb34_1, value->f_4)->f_0)->f_8;
  state = gen_callee_7f2c3c_000ad330();
  if (state != 0)
  {
    entry = gen_callee_8156aa_000ad330();
    state = GT_LOAD_FN(GenVfn_000ceb34_1, GT_LOAD_P(GenVt_000ceb34_ptr, entry->f_0)->f_8)(entry, 0);
    if (state != 0)
    {
      entry = gen_callee_8156aa_000ad330();
      result = GT_LOAD_FN(GenVfn_000ceb34_1, GT_LOAD_P(GenVt_000ceb34_ptr, entry->f_0)->f_8)(entry, 0);
      return result;
    }
  }
  return result;
}
