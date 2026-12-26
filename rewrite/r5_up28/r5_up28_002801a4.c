/* GT PSP EBOOT 0x002801a4 - leaf helper */
#include "r5_up28.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"
#pragma GCC diagnostic ignored "-Wunused-but-set-variable"
#pragma GCC diagnostic ignored "-Wunused-variable"
#pragma GCC diagnostic ignored "-Waddress-of-packed-member"
#pragma GCC diagnostic ignored "-Wcast-align"
#pragma GCC diagnostic ignored "-Wsign-compare"
#pragma GCC diagnostic ignored "-Wimplicit-fallthrough"

u32 r5_up28_002801a4(GenObj_up28_arg0_f809e4 *value, u8 *object2)
{
  GenFrame_002801a4 frame;
  gen_callee_1ab2d3_0027f160(frame.f_20, ((u64) (u32) (~value->f_1c) << 32) | (u32) (~value->f_18));
  if (((void *) object2) != frame.f_20)
  {
    gen_callee_421647_00257ad8(object2, frame.f_20[0]);
  }
  return gen_callee_3403e7_002579ec(frame.f_20);
}
