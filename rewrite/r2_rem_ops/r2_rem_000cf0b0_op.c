/* GT PSP EBOOT 0x000cf0b0 - leaf helper */
#include "r2_rem_ops.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"
#pragma GCC diagnostic ignored "-Wunused-but-set-variable"
#pragma GCC diagnostic ignored "-Wunused-variable"
#pragma GCC diagnostic ignored "-Waddress-of-packed-member"
#pragma GCC diagnostic ignored "-Wcast-align"
#pragma GCC diagnostic ignored "-Wsign-compare"
#pragma GCC diagnostic ignored "-Wimplicit-fallthrough"

u32 r2_rem_000cf0b0_op(GenObj_rem_arg0_9f9e83 *object)
{
  s32 state;
  GenObj_rem_000cf0b0_ptr *entry;
  u32 state2;
  u32 state3;
  GenObj_rem_000cf0b0_tmp4 *handle;
  void *handle2;
  GenObj_rem_000cf0b0_tmp4 *info;
  s32 state4;
  handle2 = ((void *) GT_LOAD_P(void, object->f_0)) + 4;
  gen_callee_57b52a_000ceb34(object);
  info = GT_LOAD_P(GenObj_rem_000cf0b0_tmp4, GT_LOAD_P(GenObj_rem_GenObjNest_000cf0b0_2, GT_LOAD_P(GenObj_rem_GenObjNest_000cf0b0_1, object->f_4)->f_0)->f_8);
  state = gen_callee_7f2c3c_000ad330();
  if (state != 0)
  {
    entry = gen_callee_8156aa_000ad330();
    info = GT_LOAD_FN(GenVfn_000cf0b0_1, GT_LOAD_P(GenVt_000cf0b0_ptr, entry->f_0)->f_8)(entry, 0);
    if (info != 0)
    {
      entry = gen_callee_8156aa_000ad330();
      info = GT_LOAD_FN(GenVfn_000cf0b0_1, GT_LOAD_P(GenVt_000cf0b0_ptr, entry->f_0)->f_8)(entry, 0);
    }
  }
  state3 = 0;
  if (info != 0)
  {
    state = gen_callee_4ac5f8_000d2358(handle2);
    if (state == 3)
    {
      state3 = ((u32) info->f_1a) * 5;
    }
    else
    {
      state3 = (u32) info->f_24;
    }
  }
  state4 = gen_callee_11a2c1_000d0fa8(handle2);
  state = 0;
  if ((-1) < state4)
  {
    state = gen_callee_5e0432_000d0fa8(handle2, 0);
    state = -state;
  }
  state2 = gen_callee_8271b7_000d0e34(handle2, state);
  if ((state2 == 0) && ((state2 = state3, state3 == 0)))
  {
    state2 = 0x50;
  }
  return state2;
}
