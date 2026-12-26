/* GT PSP EBOOT 0x0022f850 - leaf helper */
#include "gen_save_22.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void *fn_str_s_s_d_02d_02d_02d_d_0022f850(void *value, GenObj_save_22_arg1_72bb4e *value2)
{
  GenFrame_0022f850 frame;
  void *handle;
  void *handle2;
  s64 state;
  state = gen_callee_408e44_00317668(&value2->f_14);
  if (state == 0)
  {
    gen_callee_a60f40_00381eb8(value, gen_arru8_0048a69c, &frame.f_af);
  }
  else
  {
    handle = gen_callee_7c1ee5_0022f2d0(value2, gen_arru8_0048a69c, &frame.f_af);
    handle2 = gen_callee_5624b2_0022f1d4(value2);
    gen_callee_340e9a_0033367c(frame.f_ae, 0x80, gen_str_004a8d28, handle, handle2, value2->f_17, value2->f_18, value2->f_19, value2->f_1a, (s32) value2->f_14);
    gen_callee_b22c20_00381eb8(value, frame.f_ae, &frame.f_b0);
  }
  return value;
}
