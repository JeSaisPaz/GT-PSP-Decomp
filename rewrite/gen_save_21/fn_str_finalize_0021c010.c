/* GT PSP EBOOT 0x0021c010 - leaf helper */
#include "gen_save_21.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

s32 *fn_str_finalize_0021c010(s32 *object)
{
  GenFrame_0021c010 frame;
  void *handle;
  s32 state;
  s32 state2;
  s32 state3;
  s32 state4;
  s32 state5;
  s32 state6;
  s32 state7;
  s32 state8;
  s32 state9;
  s32 state10;
  s32 state11;
  s32 state12;
  s32 state13;
  gen_callee_7fecae_00265b3c(frame.f_20, gen_str_004a66bc);
  handle = gen_callee_583cf8_00257c20(0x38, 4);
  gen_callee_afb6bf_0027a914(handle, frame.f_20);
  GT_STORE_P(frame.f_1c[0] , handle);
  gen_callee_e7f6ce_00272ab4(object, frame.f_1c);
  gen_callee_00f46b_00265d68(frame.f_20);
  state = *object;
  if (state == 0)
  {
    gen_callee_c7890d_00257b7c(gen_str_004a66c8);
  }
  gen_callee_17e008_fix75fb97_00382fb0(state, gen_arru8_004a66d0, gen_func_0021c41c);
  state2 = *object;
  if (state2 == 0)
  {
    gen_callee_c7890d_00257b7c(gen_str_004a66c8);
  }
  gen_callee_17e008_fix75fb97_00382fb0(state2, gen_arru8_004a66d8, gen_func_0021c414);
  state3 = *object;
  if (state3 == 0)
  {
    gen_callee_c7890d_00257b7c(gen_str_004a66c8);
  }
  gen_callee_17e008_fix75fb97_00382fb0(state3, gen_str_004a66e0, gen_func_0021c40c);
  state4 = *object;
  if (state4 == 0)
  {
    gen_callee_c7890d_00257b7c(gen_str_004a66c8);
  }
  gen_callee_17e008_fix75fb97_00382fb0(state4, gen_arru8_004a66e8, gen_func_0021c404);
  state5 = *object;
  if (state5 == 0)
  {
    gen_callee_c7890d_00257b7c(gen_str_004a66c8);
  }
  gen_callee_17e008_fix75fb97_00382fb0(state5, gen_arru8_004a66f0, gen_func_0021c3fc);
  state6 = *object;
  if (state6 == 0)
  {
    gen_callee_c7890d_00257b7c(gen_str_004a66c8);
  }
  gen_callee_17e008_fix75fb97_00382fb0(state6, gen_str_004a66f8, gen_func_0021c360);
  state7 = *object;
  if (state7 == 0)
  {
    gen_callee_c7890d_00257b7c(gen_str_004a66c8);
  }
  gen_callee_17e008_fix75fb97_00382fb0(state7, gen_str_004a6700, gen_func_0021bf94);
  state8 = *object;
  if (state8 == 0)
  {
    gen_callee_c7890d_00257b7c(gen_str_004a66c8);
  }
  gen_callee_17e008_fix75fb97_00382fb0(state8, gen_str_004a670c, gen_func_0021c6e8);
  state9 = *object;
  if (state9 == 0)
  {
    gen_callee_c7890d_00257b7c(gen_str_004a66c8);
  }
  gen_callee_17e008_fix75fb97_00382fb0(state9, gen_str_004a6718, gen_func_0021c424);
  state10 = *object;
  if (state10 == 0)
  {
    gen_callee_c7890d_00257b7c(gen_str_004a66c8);
  }
  gen_callee_17e008_fix75fb97_00382fb0(state10, gen_str_004a6724, gen_func_0021c514);
  state11 = *object;
  if (state11 == 0)
  {
    gen_callee_c7890d_00257b7c(gen_str_004a66c8);
  }
  gen_callee_17e008_fix75fb97_00382fb0(state11, gen_str_004a6734, gen_func_0021c55c);
  state12 = *object;
  if (state12 == 0)
  {
    gen_callee_c7890d_00257b7c(gen_str_004a66c8);
  }
  gen_callee_17e008_fix75fb97_00382fb0(state12, gen_str_004a6740, gen_func_0021c5ac);
  state13 = *object;
  if (state13 == 0)
  {
    gen_callee_c7890d_00257b7c(gen_str_004a66c8);
  }
  gen_callee_17e008_fix75fb97_00382fb0(state13, gen_str_004a674c, gen_func_0021c5fc);
  return object;
}
