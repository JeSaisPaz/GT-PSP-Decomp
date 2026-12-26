/* GT PSP EBOOT 0x00065514 - leaf helper */
#include "gen_sg2_b3.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"
#pragma GCC diagnostic ignored "-Wunused-but-set-variable"
#pragma GCC diagnostic ignored "-Wunused-variable"
#pragma GCC diagnostic ignored "-Waddress-of-packed-member"
#pragma GCC diagnostic ignored "-Wcast-align"
#pragma GCC diagnostic ignored "-Wsign-compare"
#pragma GCC diagnostic ignored "-Wimplicit-fallthrough"
#pragma GCC diagnostic ignored "-Wreturn-type"

void gen_sg2_b3_00065514(GenObj_sg2_b3_arg0_9b5d38 *value)
{
  GenFrame_00065514 frame;
  s32 state;
  u32 result;
  void *handle;
  void *handle2;
  handle = ((void *) value) + 0x90;
  handle2 = ((void *) value) + 0x1b0;
  gen_callee_7f0cb0_0010756c(handle);
  gen_callee_58a701_001073d8(handle);
  state = gen_callee_195f2b_00065e84(handle2, 0);
  if (state != 0)
  {
    result = gen_callee_bfe11d_00065ec0(handle2, 0);
    state = gen_callee_a9e0c4_00065ecc(handle2, 0);
    gen_callee_43df98_001073e0(gt_fpu_from_bits(0x3f800000), handle, result, 0);
    value->f_c0 = state;
    if (state != 0)
    {
      gen_callee_6009e1_0010700c(state, value->f_b0, value->f_98, result, value->f_18c != 0);
    }
  }
  result = value->f_170;
  frame.f_38 = gen_callee_a9e0c4_00065ecc(handle2, 0);
  frame.f_3c = value->f_b8;
  frame.f_4c = value->f_b0;
  frame.f_48 = value->f_98;
  frame.f_44 = value->f_a0;
  frame.f_40 = value->f_a8;
  GT_STORE_P(frame.f_50 , ((void *) value) + 0x1a0);
  frame.f_34 = 0;
  frame.f_30 = 0;
  frame.f_28 = 0;
  frame.f_24 = 0;
  frame.f_2c = result;
  gen_callee_9c4a44_001058b8(&frame.f_50, 0);
  GT_LOAD_FN(GenVfn_00065514_1, GT_LOAD_P(GenVt_00065514_obj1, ((GenObj_sg2_b3_00065514_obj1 *) GT_LOAD_P(void, value->f_1c0))->f_0)->f_30)(GT_LOAD_P(void, value->f_1c0), &frame.f_50);
  gen_callee_a875ed_003304e0(value);
  GT_LOAD_FN(GenVfn_00065514_2, GT_LOAD_P(GenVt_00065514_obj1, ((GenObj_sg2_b3_00065514_obj1 *) GT_LOAD_P(void, value->f_1c0))->f_0)->f_14)(((GenObj_sg2_b3_00065514_obj1 *) GT_LOAD_P(void, value->f_1c0)));
  gen_callee_bdf83c_0033057c(value);
  GT_LOAD_FN(GenVfn_00065514_1, GT_LOAD_P(GenVt_00065514_obj1, ((GenObj_sg2_b3_00065514_obj1 *) GT_LOAD_P(void, value->f_1c0))->f_0)->f_30)(GT_LOAD_P(void, value->f_1c0), 0);
  return;
}
