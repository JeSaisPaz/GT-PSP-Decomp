/* GT PSP EBOOT 0x0029532c - leaf helper */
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

void r5_up80_0029532c(u32 *source_object, u32 source, s32 input)
{
  GenFrame_0029532c frame;
  (void) source;
  if (input == 0)
  {
    callee_00294674(&frame.f_20, gt_ptr_from_u32(source));
    if (frame.f_20 == 0)
    {
      callee_00257b7c(gen_str_004ae3cc);
    }
    callee_0029446c(frame.f_1c, frame.f_20);
    if (source_object != frame.f_1c)
    {
      callee_421647_00257ad8(source_object, frame.f_1c[0]);
    }
    callee_3403e7_002579ec(frame.f_1c);
    callee_5725f3_002579ec(&frame.f_20);
  }
  return;
}
