/* GT PSP EBOOT 0x0027d838 - leaf helper */
#include "r5_up52.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"
#pragma GCC diagnostic ignored "-Wunused-but-set-variable"
#pragma GCC diagnostic ignored "-Wunused-variable"
#pragma GCC diagnostic ignored "-Waddress-of-packed-member"
#pragma GCC diagnostic ignored "-Wcast-align"
#pragma GCC diagnostic ignored "-Wsign-compare"
#pragma GCC diagnostic ignored "-Wimplicit-fallthrough"

void r5_up52_0027d838(u32 source, u32 input, s32 target, void *payload)
{
  GenFrame_0027d838 frame;
  (void) source;
  (void) input;
  if (target == 1)
  {
    callee_0027d0f4(frame.f_20, gt_ptr_from_u32(input));
    if (frame.f_20[0] == 0)
    {
      callee_00257b7c(gen_arru8_004ad5fc);
    }
    callee_0027d6c4(frame.f_20[0], payload);
    callee_5725f3_002579ec(frame.f_20);
  }
  return;
}
