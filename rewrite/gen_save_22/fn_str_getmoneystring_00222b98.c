/* GT PSP EBOOT 0x00222b98 - leaf helper */
#include "gen_save_22.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

s32 *fn_str_getmoneystring_00222b98(s32 *object)
{
  GenFrame_00222b98 frame;
  void *handle;
  s32 state;
  gen_callee_7fecae_00265b3c(frame.f_20, gen_str_004a7304);
  handle = gen_callee_583cf8_00257c20(0x38, 4);
  gen_callee_afb6bf_0027a914(handle, frame.f_20);
  GT_STORE_P(frame.f_1c[0] , handle);
  gen_callee_e7f6ce_00272ab4(object, frame.f_1c);
  gen_callee_00f46b_00265d68(frame.f_20);
  state = *object;
  if (state == 0)
  {
    gen_callee_c7890d_00257b7c(gen_str_004a730c);
  }
  gen_callee_17e008_fix75fb97_00382fb0(state, gen_str_004a7314, gen_func_00222c38);
  return object;
}
