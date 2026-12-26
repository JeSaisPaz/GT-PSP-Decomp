/* GT PSP EBOOT 0x0003516c - leaf helper */
#include "gen_front_02.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

u32 fn_str_mracespec_0003516c(u8 *object, void *object2)
{
  u64 code;
  GenFrame_0003516c frame;
  u32 result;
  gen_callee_00034fbc(frame.f_1c, object2);
  if (frame.f_1c[0] == 0)
  {
    gen_callee_00257b7c(gen_str_00497bf8);
  }
  result = gen_callee_00034dc4(frame.f_1c[0]);
  gen_callee2_002579ec(frame.f_1c);
  code = gen_callee_0012d970(result);
  gen_callee_00259ee8(&frame.f_20, 0, (u32) code, (u32) (code >> 32));
  if (((void *) object) != (&frame.f_20))
  {
    gen_callee4_00257ad8(object, frame.f_20);
  }
  return gen_callee_002579ec(&frame.f_20);
}
