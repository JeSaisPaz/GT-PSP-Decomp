/* GT PSP EBOOT 0x0028254c - leaf helper */
#include "r5_up30.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"
#pragma GCC diagnostic ignored "-Wunused-but-set-variable"
#pragma GCC diagnostic ignored "-Wunused-variable"
#pragma GCC diagnostic ignored "-Waddress-of-packed-member"
#pragma GCC diagnostic ignored "-Wcast-align"
#pragma GCC diagnostic ignored "-Wsign-compare"
#pragma GCC diagnostic ignored "-Wimplicit-fallthrough"

u32 r5_up30_0028254c(GenObj_up30_arg0_5c4f79 *value, u8 *object2)
{
  GenFrame_0028254c frame;
  s32 result;
  result = value->f_14 + (-1);
  value->f_14 = result;
  gen_callee_be5e01_00281b1c(frame.f_20, result);
  if (((void *) object2) != frame.f_20)
  {
    gen_callee_421647_00257ad8(object2, frame.f_20[0]);
  }
  return gen_callee_3403e7_002579ec(frame.f_20);
}
