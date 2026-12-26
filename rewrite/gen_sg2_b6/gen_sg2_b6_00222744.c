/* GT PSP EBOOT 0x00222744 - leaf helper */
#include "gen_sg2_b6.h"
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

void gen_sg2_b6_00222744(u32 *object, s32 value2, GenObj_sg2_b6_arg2_ac118c *object3)
{
  GenFrame_00222744 frame;
  s32 state;
  GenObj_sg2_b6_00222744_ptr *entry;
  void *handle;
  float fvalue;
  if (0 < value2)
  {
    entry = GT_LOAD_P(GenObj_sg2_b6_00222744_ptr, object3->f_0);
    if (entry == 0)
    {
      gen_callee_c7890d_00257b7c(gen_str_004a6fbc);
      state = 0;
    }
    else
    {
      state = (s32) (__UINTPTR_TYPE__) GT_LOAD_P(GenVt_00222744_ptr, entry->f_0);
    }
    handle = gt_ptr_from_u32(gt_fpu_bits(GT_LOAD_FN(GenVfn_00222744_2, GT_LOAD_P(GenVt_00222744_ptr, entry->f_0)->f_54)(entry)));
    fvalue = (float) gen_callee_c7872c_003451a8(gt_fpu_from_bits(gt_u32_from_ptr(handle)), gen_arrs32_0056550c);
    gen_callee_ec0066_002ba514(gt_fpu_trunc_w(GenAddF(GenMulF(fvalue, 10.0f), 0.5f)), 0, 1, frame.f_ec, 0x40);
    if (((value2 == 1) || (((void *) GT_LOAD_P(void, object3->f_4)) == 0)) || ((state = GT_LOAD_FN(GenVfn_00222744_1, GT_LOAD_P(GenVt_00222744_obj1, ((GenObj_sg2_b6_00222744_obj1 *) ((void *) GT_LOAD_P(void, object3->f_4)))->f_0)->f_3c)(((GenObj_sg2_b6_00222744_obj1 *) ((void *) GT_LOAD_P(void, object3->f_4)))), state == 0)))
    {
      gen_callee_fedb89_00381eb8(&frame.f_fc, frame.f_ec, &frame.f_fe);
      gen_callee_90caa8_002692d4(&frame.f_f8, &frame.f_fc);
      if (object != (&frame.f_f8))
      {
        gen_callee_a4acde_00257ad8(object, frame.f_f8);
      }
      gen_callee_3403e7_002579ec(&frame.f_f8);
      if (((GT_LOAD_P(u8, frame.f_fc) + (-0xc)) != gen_arru8_00570fd0) && ((state = gen_callee_fd4175_0035c804(GT_LOAD_P(u8, frame.f_fc) + (-4), 0xffffffff), state < 1)))
      {
        gen_callee_dfb6e0_0038142c(GT_LOAD_P(u8, frame.f_fc) + (-0xc), &frame.f_100);
      }
    }
    else
    {
      handle = gen_callee_89c23a_00344e44(gen_arrs32_0056550c);
      gen_callee_8992cb_00333640(frame.f_ac, gen_arru8_004a728c, frame.f_ec, handle);
      gen_callee_fedb89_00381eb8(&frame.f_f4, frame.f_ac, &frame.f_fd);
      gen_callee_90caa8_002692d4(&frame.f_f0, &frame.f_f4);
      if (object != (&frame.f_f0))
      {
        gen_callee_a4acde_00257ad8(object, frame.f_f0);
      }
      gen_callee_3403e7_002579ec(&frame.f_f0);
      if (((GT_LOAD_P(u8, frame.f_f4) + (-0xc)) != gen_arru8_00570fd0) && ((state = gen_callee_fd4175_0035c804(GT_LOAD_P(u8, frame.f_f4) + (-4), 0xffffffff), state < 1)))
      {
        gen_callee_dfb6e0_0038142c(GT_LOAD_P(u8, frame.f_f4) + (-0xc), &frame.f_ff);
      }
    }
  }
  return;
}
