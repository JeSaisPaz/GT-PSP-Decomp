/* GT PSP EBOOT 0x002183b0 - leaf helper */
#include "gen_save_21.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

u32 fn_str_musbpspcommpsp_002183b0(u32 value1, void *object2)
{
  (void) value1;
  GenFrame_002183b0 frame;
  u32 result;
  gen_callee_16d70a_00218370(frame.f_20, object2);
  if (frame.f_20[0] == 0)
  {
    gen_callee_c7890d_00257b7c(gen_str_004a6224);
  }
  result = gen_callee_806223_002180f4(frame.f_20[0]);
  gen_callee_5725f3_002579ec(frame.f_20);
  return gen_callee_67912e_002180fc(result);
}
