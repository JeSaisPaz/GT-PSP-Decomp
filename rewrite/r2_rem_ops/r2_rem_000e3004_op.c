/* GT PSP EBOOT 0x000e3004 - leaf helper */
#include "r2_rem_ops.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"
#pragma GCC diagnostic ignored "-Wunused-but-set-variable"
#pragma GCC diagnostic ignored "-Wunused-variable"
#pragma GCC diagnostic ignored "-Waddress-of-packed-member"
#pragma GCC diagnostic ignored "-Wcast-align"
#pragma GCC diagnostic ignored "-Wsign-compare"

u32 r2_rem_000e3004_op(GenObj_rem_arg0_fa608d *object, u32 value2)
{
  void *handle;
  GenObj_rem_000e3004_tmp2 *entry;
  u32 result;
  s32 state;
  state = GT_LOAD_P(GenObj_rem_GenObjNest_000e3004_1, object->f_0)->f_548;
  if ((-1) < state)
  {
    gen_callee_a875ed_003304e0(((void *) GT_LOAD_P(GenObj_rem_GenObjNest_000e3004_1, object->f_0)) + 0xec);
    entry = GT_LOAD_FN(GenVfn_000e3004_1, GT_LOAD_P(GenVt_000e3004_obj1, ((GenObj_rem_000e3004_obj1 *) ((void *) GT_LOAD_P(GenObj_rem_GenObjNest_000e3004_1, object->f_0)))->f_0)->f_50)((void *) GT_LOAD_P(GenObj_rem_GenObjNest_000e3004_1, object->f_0), state);
    if (entry == 0)
    {
      gen_callee_bdf83c_0033057c(((void *) GT_LOAD_P(GenObj_rem_GenObjNest_000e3004_1, object->f_0)) + 0xec);
      return 0;
    }
    result = entry->f_38;
    gen_callee_bdf83c_0033057c(((void *) GT_LOAD_P(GenObj_rem_GenObjNest_000e3004_1, object->f_0)) + 0xec);
    handle = gen_callee_bdb3e6_0030579c();
    state = gen_callee_15e7cd_00305b5c(handle, result, value2);
    if (state != 0)
    {
      return 1;
    }
  }
  return 0;
}
