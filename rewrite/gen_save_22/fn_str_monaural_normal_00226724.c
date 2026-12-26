/* GT PSP EBOOT 0x00226724 - leaf helper */
#include "gen_save_22.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void fn_str_monaural_normal_00226724(s32 *object)
{
  GenFrame_00226724 frame;
  u8 *handle;
  void *handle2;
  s32 state;
  gen_callee_7fecae_00265b3c(frame.f_30, gen_str_004a7d04);
  handle2 = gen_callee_583cf8_00257c20(0x38, 4);
  gen_callee_afb6bf_0027a914(handle2, frame.f_30);
  GT_STORE_P(frame.f_2c , handle2);
  gen_callee_e7f6ce_00272ab4(&frame.f_24, &frame.f_2c);
  gen_callee_00f46b_00265d68(frame.f_30);
  if (frame.f_24 == 0)
  {
    gen_callee_c7890d_00257b7c(gen_str_004a7cec);
  }
  handle = GT_LOAD_P(void, gen_ptr_004dac44);
  gen_callee_be5e01_00281b1c(frame.f_28, gen_data_004dac48);
  gen_callee_a29949_00382e98(frame.f_24, handle, frame.f_28);
  gen_callee_3403e7_002579ec(frame.f_28);
  state = *object;
  if (state == 0)
  {
    gen_callee_c7890d_00257b7c(gen_str_004a7cec);
  }
  gen_callee_d8a189_00278e50(state, &frame.f_24);
  gen_callee_5725f3_002579ec(&frame.f_24);
  return;
}
