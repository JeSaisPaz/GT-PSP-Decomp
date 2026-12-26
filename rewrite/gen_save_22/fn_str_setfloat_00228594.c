/* GT PSP EBOOT 0x00228594 - leaf helper */
#include "gen_save_22.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

s32 *fn_str_setfloat_00228594(s32 *object)
{
  GenFrame_00228594 frame;
  void *handle;
  s32 state;
  s32 state2;
  s32 state3;
  s32 state4;
  s32 state5;
  s32 state6;
  s32 state7;
  gen_callee_7fecae_00265b3c(frame.f_20, gen_str_004a8160);
  handle = gen_callee_583cf8_00257c20(0x38, 4);
  gen_callee_afb6bf_0027a914(handle, frame.f_20);
  GT_STORE_P(frame.f_1c[0] , handle);
  gen_callee_e7f6ce_00272ab4(object, frame.f_1c);
  gen_callee_00f46b_00265d68(frame.f_20);
  state = *object;
  if (state == 0)
  {
    gen_callee_c7890d_00257b7c(gen_str_004a8168);
  }
  gen_callee_17e008_fix75fb97_00382fb0(state, gen_str_004a8170, gen_func_00228f30);
  state2 = *object;
  if (state2 == 0)
  {
    gen_callee_c7890d_00257b7c(gen_str_004a8168);
  }
  gen_callee_17e008_fix75fb97_00382fb0(state2, gen_str_004a8180, gen_func_00228dfc);
  state3 = *object;
  if (state3 == 0)
  {
    gen_callee_c7890d_00257b7c(gen_str_004a8168);
  }
  gen_callee_17e008_fix75fb97_00382fb0(state3, gen_str_004a818c, gen_func_00228cc8);
  state4 = *object;
  if (state4 == 0)
  {
    gen_callee_c7890d_00257b7c(gen_str_004a8168);
  }
  gen_callee_17e008_fix75fb97_00382fb0(state4, gen_str_004a8198, gen_func_00228b48);
  state5 = *object;
  if (state5 == 0)
  {
    gen_callee_c7890d_00257b7c(gen_str_004a8168);
  }
  gen_callee_17e008_fix75fb97_00382fb0(state5, gen_str_004a81a4, gen_func_002289a4);
  state6 = *object;
  if (state6 == 0)
  {
    gen_callee_c7890d_00257b7c(gen_str_004a8168);
  }
  gen_callee_17e008_fix75fb97_00382fb0(state6, gen_str_004a81b0, gen_func_0022887c);
  state7 = *object;
  if (state7 == 0)
  {
    gen_callee_c7890d_00257b7c(gen_str_004a8168);
  }
  gen_callee_17e008_fix75fb97_00382fb0(state7, gen_str_004a81b8, gen_func_00228754);
  return object;
}
