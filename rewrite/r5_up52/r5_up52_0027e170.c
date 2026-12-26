/* GT PSP EBOOT 0x0027e170 - leaf helper */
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

void r5_up52_0027e170(u32 *source_object, u32 source, s32 input, u32 target)
{
  GenFrame_0027e170 frame;
  (void) source;
  if (input == 1)
  {
    callee_0027d0f4(&frame.f_30, gt_ptr_from_u32(source));
    if (frame.f_30 == 0)
    {
      callee_00257b7c(gen_arru8_004ad5fc);
    }
    callee_0027e07c(frame.f_2c, frame.f_30, target);
    if (source_object != frame.f_2c)
    {
      callee_421647_00257ad8(source_object, frame.f_2c[0]);
    }
    callee_3403e7_002579ec(frame.f_2c);
    callee_5725f3_002579ec(&frame.f_30);
  }
  return;
}
