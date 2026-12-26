/* GT PSP EBOOT 0x0003f8d0 - leaf helper */
#include "gen_front_02.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

u32 fn_str_mracebuildparameter_0003f8d0(u32 value1, void *object2)
{
  (void) object2;
  (void) value1;
  GenFrame_0003f8d0 frame;
  u32 result;
  gen_callee_0003f5a8(frame.f_20, object2);
  if (frame.f_20[0] == 0)
  {
    gen_callee_00257b7c(gen_str_004987cc);
  }
  result = gen_callee3_0003f404(frame.f_20[0]);
  gen_callee_000d03a8(result);
  return gen_callee2_002579ec(frame.f_20);
}
