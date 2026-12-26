/* GT PSP EBOOT 0x0003fd64 - leaf helper */
#include "gen_front_02.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

u32 fn_str_mracebuildparameter_0003fd64(u32 *object, void *object2)
{
  (void) object2;
  GenFrame_0003fd64 frame;
  u32 result;
  u32 result2;
  gen_callee_0003f5a8(&frame.f_20, object2);
  if (frame.f_20 == 0)
  {
    gen_callee_00257b7c(gen_str_004987cc);
  }
  result = gen_callee4_0003f404(frame.f_20);
  result2 = gen_callee_000d06b8(result);
  gen_callee_00281b1c(frame.f_1c, result2);
  if (object != frame.f_1c)
  {
    gen_callee3_00257ad8(object, frame.f_1c[0]);
  }
  gen_callee_002579ec(frame.f_1c);
  return gen_callee2_002579ec(&frame.f_20);
}
