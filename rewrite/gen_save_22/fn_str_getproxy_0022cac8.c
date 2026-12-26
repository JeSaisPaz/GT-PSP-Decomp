/* GT PSP EBOOT 0x0022cac8 - leaf helper */
#include "gen_save_22.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

s32 *fn_str_getproxy_0022cac8(s32 *object)
{
  GenFrame_0022cac8 frame;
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
  gen_callee_7fecae_00265b3c(frame.f_20, gen_str_004a8870);
  handle = gen_callee_583cf8_00257c20(0x38, 4);
  gen_callee_afb6bf_0027a914(handle, frame.f_20);
  GT_STORE_P(frame.f_1c[0] , handle);
  gen_callee_e7f6ce_00272ab4(object, frame.f_1c);
  gen_callee_00f46b_00265d68(frame.f_20);
  state = *object;
  if (state == 0)
  {
    gen_callee_c7890d_00257b7c(gen_str_004a8884);
  }
  gen_callee_17e008_fix75fb97_00382fb0(state, gen_str_004a888c, gen_func_0022cd18);
  state2 = *object;
  if (state2 == 0)
  {
    gen_callee_c7890d_00257b7c(gen_str_004a8884);
  }
  gen_callee_17e008_fix75fb97_00382fb0(state2, gen_arru8_004a88a0, gen_func_0022cd5c);
  state3 = *object;
  if (state3 == 0)
  {
    gen_callee_c7890d_00257b7c(gen_str_004a8884);
  }
  gen_callee_17e008_fix75fb97_00382fb0(state3, gen_str_004a88a8, gen_func_0022d4b0);
  state4 = *object;
  if (state4 == 0)
  {
    gen_callee_c7890d_00257b7c(gen_str_004a8884);
  }
  gen_callee_17e008_00382fb0(state4, gen_str_004a88b8, gt_u32_from_ptr((const void *)gen_func_0022d244));
  state5 = *object;
  if (state5 == 0)
  {
    gen_callee_c7890d_00257b7c(gen_str_004a8884);
  }
  gen_callee_17e008_fix75fb97_00382fb0(state5, gen_str_004a88c8, gen_func_0022cdac);
  state6 = *object;
  if (state6 == 0)
  {
    gen_callee_c7890d_00257b7c(gen_str_004a8884);
  }
  gen_callee_17e008_fix75fb97_00382fb0(state6, gen_str_004a88dc, gen_func_0022ce48);
  state7 = *object;
  if (state7 == 0)
  {
    gen_callee_c7890d_00257b7c(gen_str_004a8884);
  }
  gen_callee_17e008_fix75fb97_00382fb0(state7, gen_str_004a88f0, gen_func_0022d19c);
  state8 = *object;
  if (state8 == 0)
  {
    gen_callee_c7890d_00257b7c(gen_str_004a8884);
  }
  gen_callee_17e008_fix75fb97_00382fb0(state8, gen_str_004a88fc, gen_func_0022cf24);
  state9 = *object;
  if (state9 == 0)
  {
    gen_callee_c7890d_00257b7c(gen_str_004a8884);
  }
  gen_callee_17e008_fix75fb97_00382fb0(state9, gen_str_004a8908, gen_func_0022ce98);
  state10 = *object;
  if (state10 == 0)
  {
    gen_callee_c7890d_00257b7c(gen_str_004a8884);
  }
  gen_callee_17e008_fix75fb97_00382fb0(state10, gen_str_004a8914, gen_func_0022cee0);
  return object;
}
