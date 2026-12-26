/* GT PSP EBOOT 0x000e809c - leaf helper */
#include "r2_rem_ops.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"
#pragma GCC diagnostic ignored "-Wunused-but-set-variable"
#pragma GCC diagnostic ignored "-Wunused-variable"
#pragma GCC diagnostic ignored "-Waddress-of-packed-member"
#pragma GCC diagnostic ignored "-Wcast-align"
#pragma GCC diagnostic ignored "-Wsign-compare"

u32 r2_rem_000e809c_op(GenObj_rem_arg0_79a3a6 *value)
{
  void *handle;
  s32 result;
  s32 state;
  u32 code;
  handle = gen_callee_bdb3e6_0030579c();
  result = gen_callee_91a564_003059a4(handle, 0);
  state = GT_LOAD_FN(GenVfn_000e809c_1, GT_LOAD_P(GenVt_000e809c_obj1, ((GenObj_rem_000e809c_obj1 *) GT_LOAD_P(void, value->f_538))->f_0)->f_ac)(((GenObj_rem_000e809c_obj1 *) GT_LOAD_P(void, value->f_538)));
  code = 4;
  if (state == 0)
  {
    state = GT_LOAD_FN(GenVfn_000e809c_1, GT_LOAD_P(GenVt_000e809c_obj1, ((GenObj_rem_000e809c_obj1 *) GT_LOAD_P(void, value->f_538))->f_0)->f_b8)(((GenObj_rem_000e809c_obj1 *) GT_LOAD_P(void, value->f_538)));
    code = 0x2e;
    if ((state == 0) && ((code = 0x2d, value->f_560 <= ((u32) (result * 0x3c)))))
    {
      return 3;
    }
    gen_callee_7811b5_00306998(code);
    code = 0;
  }
  return code;
}
