/* GT PSP EBOOT 0x00235230 - leaf helper */
#include "gen_save_23.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

u32 fn_str_mprogress_00235230(u32 value1, void *object2)
{
  (void) value1;
  GenFrame_00235230 frame;
  gen_callee_007bef_002351f0(frame.f_20, object2);
  if (frame.f_20[0] == 0)
  {
    gen_callee_c7890d_00257b7c(gen_str_004a9378);
  }
  gen_callee_5c1512_00234bd4(frame.f_20[0]);
  return gen_callee_5725f3_002579ec(frame.f_20);
}
