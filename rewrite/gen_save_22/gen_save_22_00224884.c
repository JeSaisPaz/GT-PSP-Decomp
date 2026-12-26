/* GT PSP EBOOT 0x00224884 - leaf helper */
#include "gen_save_22.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void gen_save_22_00224884(u32 *object)
{
  GenFrame_00224884 frame;
  void *handle;
  s32 state;
  s8 *handle2;
  handle = gen_callee_aa9ee2_002b9974();
  state = gen_callee_83afe4_00331fd8(handle, gen_arru8_004a7898);
  if (state != 0)
  {
    handle = gen_callee_aa9ee2_002b9974();
    state = gen_callee_432b19_00331fd8(handle, gen_tbl_004a789c);
    if (state != 0)
    {
      handle = gen_callee_aa9ee2_002b9974();
      state = gen_callee_83afe4_00331fd8(handle, gen_arru8_004a78a0);
      if (state == 0)
      {
        handle2 = (void *) gen_str_004a78c4;
      }
      else
      {
        handle2 = gen_callee_e0a6bd_002b9e0c();
      }
      goto label_1;
    }
  }
  handle2 = (void *) gen_str_004a78bc;
  label_1:
  gen_callee_efa84e_00381eb8(&frame.f_1c, handle2, frame.f_1f);

  gen_callee_90caa8_002692d4(frame.f_18, &frame.f_1c);
  if (object != frame.f_18)
  {
    gen_callee_421647_00257ad8(object, frame.f_18[0]);
  }
  gen_callee_3403e7_002579ec(frame.f_18);
  if (((GT_LOAD_P(u8, frame.f_1c) + (-0xc)) != gen_arru8_00570fd0) && ((state = gen_callee_fd4175_0035c804(GT_LOAD_P(u8, frame.f_1c) + (-4), 0xffffffff), state < 1)))
  {
    gen_callee_dfb6e0_0038142c(GT_LOAD_P(u8, frame.f_1c) + (-0xc), &frame.f_20);
  }
  return;
}
