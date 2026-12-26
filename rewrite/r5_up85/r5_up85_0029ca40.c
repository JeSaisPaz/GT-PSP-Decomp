/* GT PSP EBOOT 0x0029ca40 - leaf helper */
#include "r5_up85.h"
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

u32 r5_up85_0029ca40(u32 source, u32 input, u32 target)
{
  GenFrame_0029ca40 frame;
  u32 outcome;
  callee_00281c88(frame.f_20);
  outcome = callee_0029c690(frame.f_20,gt_ptr_from_u32(source), input, target);
  callee_3403e7_002579ec(frame.f_20);
  return outcome;
}
