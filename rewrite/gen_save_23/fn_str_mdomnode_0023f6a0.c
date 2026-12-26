/* GT PSP EBOOT 0x0023f6a0 - leaf helper */
#include "gen_save_23.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

u32 fn_str_mdomnode_0023f6a0(u32 value, u32 value2, void *value3)
{
  GenFrame_0023f6a0 frame;
  gen_callee_1d9f6d_0023f1f8(frame.f_30);
  if (frame.f_30[0] == 0)
  {
    gen_callee_c7890d_00257b7c(gen_str_004a9bfc);
  }
  gen_callee_e4e01c_003815e0(frame.f_30[0] + 0x44, value3);
  gen_callee_61cc22_0023ef54(value, value2, frame.f_30);
  return gen_callee_5725f3_002579ec(frame.f_30);
}
