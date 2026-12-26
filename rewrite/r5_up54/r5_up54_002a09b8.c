/* GT PSP EBOOT 0x002a09b8 - leaf helper */
#include "r5_up54.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"
#pragma GCC diagnostic ignored "-Wunused-but-set-variable"
#pragma GCC diagnostic ignored "-Wunused-variable"
#pragma GCC diagnostic ignored "-Waddress-of-packed-member"
#pragma GCC diagnostic ignored "-Wcast-align"
#pragma GCC diagnostic ignored "-Wsign-compare"
#pragma GCC diagnostic ignored "-Wimplicit-fallthrough"

void r5_up54_002a09b8(u32 *source_object)
{
  GenFrame_002a09b8 frame;
  s32 status;
  callee_002a05f8(&frame.f_1c);
  callee_002692d4(frame.f_18, &frame.f_1c);
  if (source_object != frame.f_18)
  {
    callee_00257ad8(source_object, frame.f_18[0]);
  }
  callee_002579ec(frame.f_18);
  if (((GT_LOAD_P(u8, frame.f_1c) + (-0xc)) != gen_arru8_00570fd0) && ((status = callee_fd4175_0035c804(GT_LOAD_P(u8, frame.f_1c) + (-4), 0xffffffff), status < 1)))
  {
    callee_0038142c(GT_LOAD_P(u8, frame.f_1c) + (-0xc), frame.f_20);
  }
  return;
}
