/* GT PSP EBOOT 0x0027fe34 - leaf helper */
#include "r5_up53.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"
#pragma GCC diagnostic ignored "-Wunused-but-set-variable"
#pragma GCC diagnostic ignored "-Wunused-variable"
#pragma GCC diagnostic ignored "-Waddress-of-packed-member"
#pragma GCC diagnostic ignored "-Wcast-align"
#pragma GCC diagnostic ignored "-Wsign-compare"
#pragma GCC diagnostic ignored "-Wimplicit-fallthrough"

u32 r5_up53_0027fe34(GenObj_up53_arg0_57db21 *value, u8 *object2)
{
  u64 code;
  GenFrame_0027fe34 frame;
  u32 state;
  u32 offset;
  code = ((((u64) value->f_1c_u32) << 32) | value->f_18);
  offset = value->f_18;
  state = offset - 1;
  value->f_18 = state;
  value->f_1c_u32 = (((u32) (state < offset)) + value->f_1c) + (-1);
  gen_callee_b5d1dd_0027f160(frame.f_20, code);
  if (((void *) object2) != frame.f_20)
  {
    gen_callee_421647_00257ad8(object2, frame.f_20[0]);
  }
  return gen_callee_3403e7_002579ec(frame.f_20);
}
