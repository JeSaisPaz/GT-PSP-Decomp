/* GT PSP EBOOT 0x000d5e60 - leaf helper */
#include "r2_rem_ops.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void r2_rem_000d5e60_op(GenObj_rem_arg0_35da2d *value, GenObj_rem_arg1_b3c73c *object2)
{
  s32 state;
  u32 result;
  u32 result2;
  GenFp_000d5e60_ptr word;
  GT_STORE_P(value->f_5c8_ptr1 , object2);
  state = gen_callee_364710_000d5e58(value);
  if ((state == 0) || (object2 == 0))
  {
    return;
  }
  word = GT_LOAD_FN(GenFp_000d5e60_ptr, GT_LOAD_P(GenVt_000d5e60_object2, object2->f_0)->f_34);
  result = gen_callee_770b01_000fa6a0(GT_LOAD_P(s32, value->f_14));
  result2 = gen_callee_f51d7f_000fa3a4(GT_LOAD_P(s32, value->f_14));
  (*word)(object2, result, result2);
  return;
}
