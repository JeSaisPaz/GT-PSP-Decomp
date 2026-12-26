/* GT PSP EBOOT 0x00225408 - leaf helper */
#include "gen_save_22.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void gen_save_22_00225408(u32 *object, s32 value2, GenObj_save_22_arg2_a8bd9a *object3)
{
  GenFrame_00225408 frame;
  s32 state;
  void *handle;
  GenObj_save_22_00225408_ptr *entry;
  if (value2 < 1)
  {
    return;
  }
  entry = GT_LOAD_P(GenObj_save_22_00225408_ptr, object3->f_0);
  if (entry == 0)
  {
    gen_callee_c7890d_00257b7c(gen_str_004a754c);
    state = 0;
  }
  else
  {
    (void) state;
  }
  GT_LOAD_FN(GenVfn_00225408_1, GT_LOAD_P(GenVt_00225408_ptr, entry->f_0)->f_c)(&frame.f_14, entry);
  state = gen_callee_9c2ea0_003197bc(GT_LOAD_P(u8, frame.f_14));
  if (state != 0)
  {
    handle = gen_callee_1f908f_003197f0(GT_LOAD_P(u8, frame.f_14), 0);
    gen_callee_fedb89_00381eb8(&frame.f_1c, handle, frame.f_1e);
    gen_callee_90caa8_002692d4(&frame.f_18, &frame.f_1c);
    if (object != (&frame.f_18))
    {
      gen_callee_a4acde_00257ad8(object, frame.f_18);
    }
    gen_callee_3403e7_002579ec(&frame.f_18);
    if (((GT_LOAD_P(u8, frame.f_1c) + (-0xc)) != gen_arru8_00570fd0) && ((state = gen_callee_fd4175_0035c804(GT_LOAD_P(u8, frame.f_1c) + (-4), 0xffffffff), state < 1)))
    {
      gen_callee_dfb6e0_0038142c(GT_LOAD_P(u8, frame.f_1c) + (-0xc), &frame.f_1f);
    }
  }
  if (((GT_LOAD_P(u8, frame.f_14) + (-0xc)) != gen_arru8_00570fd0) && ((state = gen_callee_fd4175_0035c804(GT_LOAD_P(u8, frame.f_14) + (-4), 0xffffffff), state < 1)))
  {
    gen_callee_dfb6e0_0038142c(GT_LOAD_P(u8, frame.f_14) + (-0xc), &frame.f_20);
  }
  return;
}
