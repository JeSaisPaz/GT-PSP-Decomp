/* GT PSP EBOOT 0x000e6c34 - leaf helper */
#include "r2_rem_ops.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"
#pragma GCC diagnostic ignored "-Wunused-but-set-variable"
#pragma GCC diagnostic ignored "-Wunused-variable"
#pragma GCC diagnostic ignored "-Waddress-of-packed-member"
#pragma GCC diagnostic ignored "-Wcast-align"
#pragma GCC diagnostic ignored "-Wsign-compare"

u32 r2_rem_000e6c34_op(GenObj_rem_arg0_058bbc *value, u8 value2, u32 value3)
{
  GenFrame_000e6c34 frame;
  s32 state;
  u32 result;
  void *handle;
  void *handle2;
  GenObj_rem_000e6c34_ptr *entry;
  GenFp_000e6c34_ptr2 word;
  state = GT_LOAD_FN(GenVfn_000e6c34_1, GT_LOAD_P(GenVt_000e6c34_obj1, ((GenObj_rem_000e6c34_obj1 *) GT_LOAD_P(GenObj_rem_000e6c34_ptr, value->f_538))->f_0)->f_9c)(((GenObj_rem_000e6c34_obj1 *) GT_LOAD_P(GenObj_rem_000e6c34_ptr, value->f_538)), gt_ptr_from_u32(value2), gt_ptr_from_u32(value3));
  if (state != 0)
  {
    gen_callee_e5cf48_00332018(&frame.f_260, 0, 0x234);
    frame.f_260 = gen_callee_641c03_00304a88(GT_LOAD_P(s32, value->f_a8));
    frame.f_25c = gen_callee_ffd7f4_003049f8(GT_LOAD_P(s32, value->f_a8));
    gen_callee_aa5a2e_00378830(frame.f_25b, gen_arrs8_00485f2c, 0x20);
    result = gen_callee_252c24_000d0808();
    handle = gen_callee_780b2b_00304ac0(GT_LOAD_P(s32, value->f_a8));
    gen_callee_95a13e_00375a88(frame.f_23b, handle, result);
    frame.f_38 = result;
    frame.f_34 = gen_callee_906a8a_00304a70(GT_LOAD_P(s32, value->f_a8));
    entry = GT_LOAD_P(GenObj_rem_000e6c34_ptr, value->f_538);
    handle2 = GT_LOAD_P(s32, value->f_a8);
    word = GT_LOAD_FN(GenFp_000e6c34_ptr2, GT_LOAD_P(GenVt_000e6c34_ptr, entry->f_0)->f_28);
    GT_STORE_P(frame.f_30 , value);
    handle = gen_callee_780b2b_00304ac0(handle2);
    state = (*word)(entry, &frame.f_260, handle2, handle, result, value2);
    if (state != 0)
    {
      value->f_574 = 0;
      value->f_560 = 0;
      value->f_564 = 0;
      value->f_568 = 0;
      value->f_570 = 0;
      return 1;
    }
  }
  return 0;
}
