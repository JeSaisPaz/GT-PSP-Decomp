/* GT PSP EBOOT 0x000e81a8 - leaf helper */
#include "r2_rem_ops.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"
#pragma GCC diagnostic ignored "-Wunused-but-set-variable"
#pragma GCC diagnostic ignored "-Wunused-variable"
#pragma GCC diagnostic ignored "-Waddress-of-packed-member"
#pragma GCC diagnostic ignored "-Wcast-align"
#pragma GCC diagnostic ignored "-Wsign-compare"

u32 r2_rem_000e81a8_op(GenObj_rem_arg0_bedf66 *object)
{
  void *handle;
  s32 state;
  s32 state2;
  u32 tick;
  u32 ret_val;
  handle = gen_callee_bdb3e6_0030579c();
  state = gen_callee_91a564_003059a4(handle, 1);
  state2 = GT_LOAD_FN(GenVfn_000e81a8_1, GT_LOAD_P(GenVt_000e81a8_obj1, ((GenObj_rem_000e81a8_obj1 *) ((void *) GT_LOAD_P(void, object->f_538)))->f_0)->f_bc)(((GenObj_rem_000e81a8_obj1 *) ((void *) GT_LOAD_P(void, object->f_538))));
  if (state2 == 0)
  {
    tick = object->f_56c_u32;
    ret_val = 5;
    if (((u32) (state * 0x3c)) < tick)
    {
      GT_LOAD_FN(GenVfn_000e81a8_2, GT_LOAD_P(GenVt_000e81a8_object, object->f_0)->f_10)(object, gt_ptr_from_u32(0x5));
      gen_callee_7811b5_00306998(0x1e);
      tick = object->f_56c_u32;
      ret_val = 0;
    }
  }
  else
  {
    state = GT_LOAD_FN(GenVfn_000e81a8_1, GT_LOAD_P(GenVt_000e81a8_obj1, ((GenObj_rem_000e81a8_obj1 *) ((void *) GT_LOAD_P(void, object->f_538)))->f_0)->f_a0)(((GenObj_rem_000e81a8_obj1 *) ((void *) GT_LOAD_P(void, object->f_538))));
    if (state != 0)
    {
      GT_LOAD_FN(GenVfn_000e81a8_2, GT_LOAD_P(GenVt_000e81a8_object, object->f_0)->f_a8)(object, 0);
    }
    GT_LOAD_FN(GenVfn_000e81a8_2, GT_LOAD_P(GenVt_000e81a8_object, object->f_0)->f_ac)(object, 0);
    tick = object->f_56c_u32;
    ret_val = 6;
  }
  object->f_56c_u32 = tick + 1;
  return ret_val;
}
