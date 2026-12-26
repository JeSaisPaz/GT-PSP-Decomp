/* GT PSP EBOOT 0x0001d4cc - leaf helper */
#include "gen_front_00.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

u32 gen_front_0001d4cc(u8 *object)
{
  GenFrame_0001d4cc frame;
  u32 result;
  result = gen_callee_0009f64c();
  gen_callee_00281b1c(frame.f_20, result);
  if (((void *) object) != frame.f_20)
  {
    gen_callee3_00257ad8(object, frame.f_20[0]);
  }
  return gen_callee2_002579ec(frame.f_20);
}
