/* GT PSP EBOOT 0x00295198 - leaf helper */
#include "r5_up80.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"
#pragma GCC diagnostic ignored "-Wunused-but-set-variable"
#pragma GCC diagnostic ignored "-Wunused-variable"
#pragma GCC diagnostic ignored "-Waddress-of-packed-member"
#pragma GCC diagnostic ignored "-Wcast-align"
#pragma GCC diagnostic ignored "-Wsign-compare"
#pragma GCC diagnostic ignored "-Wimplicit-fallthrough"

void r5_up80_00295198(u32 source, u32 input, s32 target)
{
  GenFrame_00295198 frame;
  (void) source;
  (void) input;
  if (target == 0)
  {
    callee_00294674(frame.f_20, gt_ptr_from_u32(input));
    if (frame.f_20[0] == 0)
    {
      callee_00257b7c(gen_str_004ae3cc);
    }
    callee_002950d4(frame.f_20[0]);
    callee_5725f3_002579ec(frame.f_20);
  }
  return;
}
