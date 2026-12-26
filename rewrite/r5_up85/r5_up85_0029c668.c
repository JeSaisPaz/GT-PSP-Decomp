/* GT PSP EBOOT 0x0029c668 - leaf helper */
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

u32 r5_up85_0029c668(u32 source, u32 input)
{
  GenFrame_0029c668 frame;
  frame.f_20[0] = input;
  callee_0029c528(frame.f_20,gt_ptr_from_u32(source));
  return frame.f_20[0];
}
