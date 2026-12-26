/* GT PSP EBOOT 0x000da348 - leaf helper */
#include "r2_rem_ops.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"
#pragma GCC diagnostic ignored "-Wunused-but-set-variable"
#pragma GCC diagnostic ignored "-Wunused-variable"
#pragma GCC diagnostic ignored "-Waddress-of-packed-member"
#pragma GCC diagnostic ignored "-Wcast-align"
#pragma GCC diagnostic ignored "-Wsign-compare"

void r2_rem_000da348_op(GenObj_rem_arg0_5ec7f0 *value)
{
  s32 state;
  void *handle;
  u32 result;
  s32 state2;
  state = gen_callee_4887ea_000e0aa8(GT_LOAD_P(void, value->f_640_ptr));
  if (state != 0)
  {
    gen_callee_355210_000e19a0(GT_LOAD_P(void, value->f_640_ptr));
  }
  state2 = gen_callee_d3e426_000d6168(value);
  if (state2 < 1)
  {
    result = value->f_640;
    handle = (void *) GT_LOAD_FN(GenVfn_000da348_1, GT_LOAD_P(GenVt_000da348_obj1, ((GenObj_rem_000da348_obj1 *) GT_LOAD_P(void, value->f_148))->f_0)->f_70)(((GenObj_rem_000da348_obj1 *) GT_LOAD_P(void, value->f_148)));
    gen_callee_c53d85_000e09d0(result, handle);
    handle = (void *) GT_LOAD_P(void, value->f_640_ptr);
    gen_callee_af3c56_000da24c(value, 1, 0);
    gen_callee_79d053_000e17cc(handle);
    gen_callee_c7c5f8_000d5bbc(value, 1, 0);
    return;
  }
  return;
}
