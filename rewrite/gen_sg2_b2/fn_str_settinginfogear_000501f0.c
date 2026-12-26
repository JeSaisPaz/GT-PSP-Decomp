/* GT PSP EBOOT 0x000501f0 - leaf helper */
#include "gen_sg2_b2.h"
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

void fn_str_settinginfogear_000501f0(s32 *object)
{
  GenFrame_000501f0 frame;
  void *handle;
  s32 state;
  void *handle2;
  void *handle3;
  void *handle4;
  void *handle5;
  void *handle6;
  void *handle7;
  s32 state2;
  s32 state3;
  s32 state4;
  s32 state5;
  s32 state6;
  s32 state7;
  gen_callee_7fecae_00265b3c(frame.f_30, gen_str_0049a0b0);
  handle = gen_callee_583cf8_00257c20(0x5c, 4);
  gen_callee_424cfd_00250f3c(handle, frame.f_30, 0x38);
  GT_STORE_P(frame.f_2c , handle);
  gen_callee_ee699f_0024eab0(frame.f_28, &frame.f_2c);
  gen_callee_00f46b_00265d68(frame.f_30);
  gen_callee_76046e_00050000(frame.f_28, gen_arrs32_00484ed4);
  state = *object;
  if (state == 0)
  {
    gen_callee_c7890d_00257b7c(gen_str_0049a0c8);
  }
  gen_callee_60f547_00278e50(state, frame.f_28);
  gen_data_004ded08 = frame.f_28[0];
  gen_callee_3403e7_002579ec(frame.f_28);
  gen_callee_7fecae_00265b3c(frame.f_38, gen_str_0049a0d0);
  handle2 = gen_callee_583cf8_00257c20(0x5c, 4);
  gen_callee_424cfd_00250f3c(handle2, frame.f_38, 0x1b0);
  GT_STORE_P(frame.f_34 , handle2);
  gen_callee_ee699f_0024eab0(frame.f_28, &frame.f_34);
  gen_callee_00f46b_00265d68(frame.f_38);
  gen_callee_76046e_00050000(frame.f_28, gen_arrs32_004849b8);
  state2 = *object;
  if (state2 == 0)
  {
    gen_callee_c7890d_00257b7c(gen_str_0049a0c8);
  }
  gen_callee_60f547_00278e50(state2, frame.f_28);
  gen_data_004ded04 = frame.f_28[0];
  gen_callee_3403e7_002579ec(frame.f_28);
  gen_callee_7fecae_00265b3c(frame.f_40, gen_str_0049a0e8);
  handle3 = gen_callee_583cf8_00257c20(0x5c, 4);
  gen_callee_424cfd_00250f3c(handle3, frame.f_40, 0x60);
  GT_STORE_P(frame.f_3c , handle3);
  gen_callee_ee699f_0024eab0(frame.f_28, &frame.f_3c);
  gen_callee_00f46b_00265d68(frame.f_40);
  gen_callee_76046e_00050000(frame.f_28, gen_arrs32_0048488c);
  state3 = *object;
  if (state3 == 0)
  {
    gen_callee_c7890d_00257b7c(gen_str_0049a0c8);
  }
  gen_callee_60f547_00278e50(state3, frame.f_28);
  gen_data_004ded00 = frame.f_28[0];
  gen_callee_3403e7_002579ec(frame.f_28);
  gen_callee_7fecae_00265b3c(frame.f_48, gen_str_0049a100);
  handle4 = gen_callee_583cf8_00257c20(0x5c, 4);
  gen_callee_424cfd_00250f3c(handle4, frame.f_48, 0x10);
  GT_STORE_P(frame.f_44 , handle4);
  gen_callee_ee699f_0024eab0(frame.f_28, &frame.f_44);
  gen_callee_00f46b_00265d68(frame.f_48);
  gen_callee_76046e_00050000(frame.f_28, gen_arrs32_00484850);
  state4 = *object;
  if (state4 == 0)
  {
    gen_callee_c7890d_00257b7c(gen_str_0049a0c8);
  }
  gen_callee_60f547_00278e50(state4, frame.f_28);
  gen_data_004decfc = frame.f_28[0];
  gen_callee_3403e7_002579ec(frame.f_28);
  gen_callee_7fecae_00265b3c(frame.f_50, gen_str_0049a114);
  handle5 = gen_callee_583cf8_00257c20(0x5c, 4);
  gen_callee_424cfd_00250f3c(handle5, frame.f_50, 0x38);
  GT_STORE_P(frame.f_4c , handle5);
  gen_callee_ee699f_0024eab0(frame.f_28, &frame.f_4c);
  gen_callee_00f46b_00265d68(frame.f_50);
  gen_callee_76046e_00050000(frame.f_28, gen_arrs32_0048479c);
  state5 = *object;
  if (state5 == 0)
  {
    gen_callee_c7890d_00257b7c(gen_str_0049a0c8);
  }
  gen_callee_60f547_00278e50(state5, frame.f_28);
  gen_data_004decf8 = frame.f_28[0];
  gen_callee_3403e7_002579ec(frame.f_28);
  gen_callee_7fecae_00265b3c(frame.f_58, gen_str_0049a12c);
  handle6 = gen_callee_583cf8_00257c20(0x5c, 4);
  gen_callee_424cfd_00250f3c(handle6, frame.f_58, 0x70);
  GT_STORE_P(frame.f_54 , handle6);
  gen_callee_ee699f_0024eab0(frame.f_28, &frame.f_54);
  gen_callee_00f46b_00265d68(frame.f_58);
  gen_callee_76046e_00050000(frame.f_28, gen_arrs32_00484640);
  state6 = *object;
  if (state6 == 0)
  {
    gen_callee_c7890d_00257b7c(gen_str_0049a0c8);
  }
  gen_callee_60f547_00278e50(state6, frame.f_28);
  gen_data_004decf4 = frame.f_28[0];
  gen_callee_3403e7_002579ec(frame.f_28);
  gen_callee_7fecae_00265b3c(frame.f_60, gen_str_0049a13c);
  handle7 = gen_callee_583cf8_00257c20(0x5c, 4);
  gen_callee_424cfd_00250f3c(handle7, frame.f_60, 0x18);
  GT_STORE_P(frame.f_5c , handle7);
  gen_callee_ee699f_0024eab0(frame.f_28, &frame.f_5c);
  gen_callee_00f46b_00265d68(frame.f_60);
  gen_callee_76046e_00050000(frame.f_28, gen_arrs32_004845f8);
  state7 = *object;
  if (state7 == 0)
  {
    gen_callee_c7890d_00257b7c(gen_str_0049a0c8);
  }
  gen_callee_60f547_00278e50(state7, frame.f_28);
  gen_data_004decf0 = frame.f_28[0];
  gen_callee_3403e7_002579ec(frame.f_28);
  return;
}
