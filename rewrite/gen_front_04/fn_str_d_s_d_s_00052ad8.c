/* GT PSP EBOOT 0x00052ad8 - leaf helper */
#include "gen_front_04.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void fn_str_d_s_d_s_00052ad8(u32 *object, u32 value2, s32 value3, GenObj_front_04_arg3_10a62c *object4)
{
  GenFrame_00052ad8 frame;
  void *handle;
  s32 state;
  void *handle2;
  GenObj_front_04_00052ad8_ptr *entry;
  float fvalue;
  (void) value2;
  gen_callee_cc26a2_000507c4(&frame.f_c4, gt_ptr_from_u32(value2));
  if (frame.f_c4 == 0)
  {
    gen_callee_c7890d_00257b7c(gen_str_0049a188);
  }
  handle = gen_callee_c5c541_00050678(frame.f_c4);
  gen_callee_bd973a_000a1a6c(handle, &frame.f_c0, &frame.f_bc);
  gen_callee_5725f3_002579ec(&frame.f_c4);
  if (0 < value3)
  {
    entry = GT_LOAD_P(GenObj_front_04_00052ad8_ptr, object4->f_0);
    if (entry == 0)
    {
      gen_callee_258272_00257b7c(gen_str_0049a14c);
      state = 0;
    }
    else
    {
      (void) state;
    }
    state = GT_LOAD_FN(GenVfn_00052ad8_1, GT_LOAD_P(GenVt_00052ad8_ptr, entry->f_0)->f_3c)(entry);
    if (state != 0)
    {
      fvalue = (float) gen_callee_5e4c3d_00344f54(gt_fpu_from_bits(frame.f_c0), gen_arru8_0056550c);
      handle = gen_callee_f3acbb_00344cb8(gen_arru8_0056550c);
      handle2 = gen_callee_7b7e59_00344cfc(gen_arru8_0056550c);
      gen_callee_3431b3_0033367c(frame.f_b8, 0x80, gen_str_0049a520, (s32) fvalue, handle, frame.f_bc, handle2);
      goto label_1;
    }
  }
  fvalue = (float) gen_callee_5e4c3d_00344f54(gt_fpu_from_bits(frame.f_c0), gen_arru8_0056550c);
  handle = gen_callee_f3acbb_00344cb8(gen_arru8_0056550c);
  gen_callee_4a2c5c_0033367c(frame.f_b8, 0x80, gen_arru8_0049a518, (s32) fvalue, handle);
  label_1:
  gen_callee_efa84e_00381eb8(&frame.f_cc, frame.f_b8, frame.f_cf);

  gen_callee_90caa8_002692d4(&frame.f_c8, &frame.f_cc);
  if (object != (&frame.f_c8))
  {
    gen_callee_a4acde_00257ad8(object, frame.f_c8);
  }
  gen_callee_3403e7_002579ec(&frame.f_c8);
  if (((GT_LOAD_P(u8, frame.f_cc) + (-0xc)) != gen_arru8_00570fd0) && ((state = gen_callee_fd4175_0035c804(GT_LOAD_P(u8, frame.f_cc) + (-4), 0xffffffff), state < 1)))
  {
    gen_callee_dfb6e0_0038142c(GT_LOAD_P(u8, frame.f_cc) + (-0xc), &frame.f_d0);
  }
  return;
}
