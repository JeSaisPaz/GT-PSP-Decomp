/* GT PSP EBOOT 0x002af420 - leaf helper */
#include "r5_up64.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"
#pragma GCC diagnostic ignored "-Wunused-but-set-variable"
#pragma GCC diagnostic ignored "-Wunused-variable"
#pragma GCC diagnostic ignored "-Waddress-of-packed-member"
#pragma GCC diagnostic ignored "-Wcast-align"
#pragma GCC diagnostic ignored "-Wsign-compare"
#pragma GCC diagnostic ignored "-Wimplicit-fallthrough"
#pragma GCC diagnostic ignored "-Wreturn-type"
#pragma GCC diagnostic ignored "-Wstrict-aliasing"

void fn_str_htextreader_002af420(u32 *source_object, void *object2)
{
  GenFrame_002af420 frame;
  s32 status;
  callee_002aed80(&frame.f_28, object2);
  if (frame.f_28 == 0)
  {
    callee_00257b7c(gen_str_004afba0);
  }
  callee_002af330(&frame.f_24, frame.f_28);
  callee_5725f3_002579ec(&frame.f_28);
  callee_90caa8_002692d4(&frame.f_2c, &frame.f_24);
  if (source_object != (&frame.f_2c))
  {
    callee_a4acde_00257ad8(source_object, frame.f_2c);
  }
  callee_3403e7_002579ec(&frame.f_2c);
  if (((GT_LOAD_P(u8, frame.f_24) + (-0xc)) != gen_arru8_00570fd0) && ((status = callee_0035c804(GT_LOAD_P(u8, frame.f_24) + (-4), 0xffffffff), status < 1)))
  {
    callee_0038142c(GT_LOAD_P(u8, frame.f_24) + (-0xc), frame.f_30);
  }
  return;
}
