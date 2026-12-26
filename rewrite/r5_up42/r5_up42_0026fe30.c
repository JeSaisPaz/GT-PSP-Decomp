/* GT PSP EBOOT 0x0026fe30 - leaf helper */
#include "r5_up42.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"
#pragma GCC diagnostic ignored "-Wunused-but-set-variable"
#pragma GCC diagnostic ignored "-Wunused-variable"
#pragma GCC diagnostic ignored "-Waddress-of-packed-member"
#pragma GCC diagnostic ignored "-Wcast-align"
#pragma GCC diagnostic ignored "-Wsign-compare"
#pragma GCC diagnostic ignored "-Wimplicit-fallthrough"

u32 r5_up42_0026fe30(GenObj_up42_arg0_20cc72 *value, u8 *object2)
{
  GenFrame_0026fe30 frame;
  s16 offset;
  offset = value->f_14;
  value->f_14 = offset + (-1);
  gen_callee_be5e01_00281b1c(frame.f_20, (s32) offset);
  if (((void *) object2) != frame.f_20)
  {
    gen_callee_421647_00257ad8(object2, frame.f_20[0]);
  }
  return gen_callee_3403e7_002579ec(frame.f_20);
}
