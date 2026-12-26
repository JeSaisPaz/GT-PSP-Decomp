/* GT PSP EBOOT 0x000e7fdc - leaf helper */
#include "r2_rem_ops.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"
#pragma GCC diagnostic ignored "-Wunused-but-set-variable"
#pragma GCC diagnostic ignored "-Wunused-variable"
#pragma GCC diagnostic ignored "-Waddress-of-packed-member"
#pragma GCC diagnostic ignored "-Wcast-align"
#pragma GCC diagnostic ignored "-Wsign-compare"

void *r2_rem_000e7fdc_op(GenObj_rem_arg0_79a3a6 *value)
{
  void *handle;
  s32 result;
  s32 state;
  u32 offset;
  handle = gen_callee_bdb3e6_0030579c();
  result = gen_callee_91a564_003059a4(handle, 0);
  state = GT_LOAD_FN(GenVfn_000e7fdc_1, GT_LOAD_P(GenVt_000e7fdc_obj1, ((GenObj_rem_000e7fdc_obj1 *) GT_LOAD_P(void, value->f_538))->f_0)->f_a4)(((GenObj_rem_000e7fdc_obj1 *) GT_LOAD_P(void, value->f_538)));
  offset = 0;
  handle = (void *) 3;
  if (state == 0)
  {
    state = GT_LOAD_FN(GenVfn_000e7fdc_1, GT_LOAD_P(GenVt_000e7fdc_obj1, ((GenObj_rem_000e7fdc_obj1 *) GT_LOAD_P(void, value->f_538))->f_0)->f_b4)(((GenObj_rem_000e7fdc_obj1 *) GT_LOAD_P(void, value->f_538)));
    handle = 0;
    if (state == 0)
    {
      offset = value->f_560;
      handle = (void *) 2;
      if (((u32) (result * 0x3c)) < offset)
      {
        gen_callee_7811b5_00306998(0x1d);
        offset = value->f_560;
        handle = 0;
      }
    }
    else
    {
      offset = value->f_560;
    }
  }
  else
  {
    value->f_560 = 0;
  }
  value->f_560 = offset + 1;
  return handle;
}
