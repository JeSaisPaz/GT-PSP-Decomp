/* GT PSP EBOOT 0x00268620 - leaf helper */
#include "r5_up25.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"
#pragma GCC diagnostic ignored "-Wunused-but-set-variable"
#pragma GCC diagnostic ignored "-Wunused-variable"
#pragma GCC diagnostic ignored "-Waddress-of-packed-member"
#pragma GCC diagnostic ignored "-Wcast-align"
#pragma GCC diagnostic ignored "-Wsign-compare"

void r5_up25_00268620(u32 *source_object, u32 source, s32 input)
{
  GenFrame_00268620 frame;
  u32 outcome;
  (void) source;
  if (input == 0)
  {
    callee_00268410(&frame.f_20, gt_ptr_from_u32(source));
    if (frame.f_20 == 0)
    {
      callee_c7890d_00257b7c(gen_str_004ac754);
    }
    outcome = callee_00267fcc(frame.f_20);
    callee_00281b1c(frame.f_1c, outcome);
    if (source_object != frame.f_1c)
    {
      callee_421647_00257ad8(source_object, frame.f_1c[0]);
    }
    callee_3403e7_002579ec(frame.f_1c);
    callee_5725f3_002579ec(&frame.f_20);
  }
  return;
}
