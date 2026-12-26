/* GT PSP EBOOT 0x00225588 - leaf helper */
#include "gen_save_22.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

s32 *fn_str_execgame_00225588(s32 *object)
{
  GenFrame_00225588 frame;
  void *handle;
  s32 state;
  s32 state2;
  s32 state3;
  gen_callee_7fecae_00265b3c(frame.f_20, gen_str_004a793c);
  handle = gen_callee_583cf8_00257c20(0x38, 4);
  gen_callee_afb6bf_0027a914(handle, frame.f_20);
  GT_STORE_P(frame.f_1c[0] , handle);
  gen_callee_e7f6ce_00272ab4(object, frame.f_1c);
  gen_callee_00f46b_00265d68(frame.f_20);
  state = *object;
  if (state == 0)
  {
    gen_callee_c7890d_00257b7c(gen_str_004a7950);
  }
  gen_callee_17e008_fix75fb97_00382fb0(state, gen_str_004a7958, gen_func_00225540);
  state2 = *object;
  if (state2 == 0)
  {
    gen_callee_c7890d_00257b7c(gen_str_004a7950);
  }
  gen_callee_17e008_fix75fb97_00382fb0(state2, gen_str_004a7964, gen_func_00225530);
  state3 = *object;
  if (state3 == 0)
  {
    gen_callee_c7890d_00257b7c(gen_str_004a7950);
  }
  gen_callee_17e008_fix75fb97_00382fb0(state3, gen_str_004a7970, gen_func_00225538);
  return object;
}
