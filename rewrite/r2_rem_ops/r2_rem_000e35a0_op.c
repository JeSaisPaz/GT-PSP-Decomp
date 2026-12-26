/* GT PSP EBOOT 0x000e35a0 - leaf helper */
#include "r2_rem_ops.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

u32 r2_rem_000e35a0_op(GenObj_rem_arg0_fbc3b1 *value)
{
  s32 state;
  GenObj_rem_000e35a0_ptr *entry;
  s32 state2;
  s32 state3;
  if ((((GT_LOAD_P(GenObj_rem_GenObjNest_000e35a0_1, value->f_8) == 0) || ((state = GT_LOAD_P(GenObj_rem_GenObjNest_000e35a0_1, value->f_8)->f_14c, state == 0))) || ((entry = gen_callee_000f4d0c(state, value->f_4, 0), entry == 0))) || ((state2 = gen_callee_000d8858(GT_LOAD_P(GenObj_rem_GenObjNest_000e35a0_1, value->f_8), value->f_4), (state2 != 0) || ((state3 = GT_LOAD_FN(GenVfn_000e35a0_1, GT_LOAD_P(GenVt_000e35a0_ptr, entry->f_0)->f_58)(entry), state3 == 0)))))
  {
    return 0;
  }
  return 1;
}
