/* GT PSP EBOOT 0x0027aad8 - leaf helper */
#include "r5_up50.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"
#pragma GCC diagnostic ignored "-Wunused-but-set-variable"
#pragma GCC diagnostic ignored "-Wunused-variable"
#pragma GCC diagnostic ignored "-Waddress-of-packed-member"
#pragma GCC diagnostic ignored "-Wcast-align"
#pragma GCC diagnostic ignored "-Wsign-compare"
#pragma GCC diagnostic ignored "-Wimplicit-fallthrough"

void r5_up50_0027aad8(u32 source, void *input, u32 target, u32 payload)
{
  GenFrame_0027aad8 frame;
  callee_bb2c6c_00265654(frame.f_2c, target);
  callee_bb2c6c_00265654(frame.f_30, payload);
  callee_0027a99c(source, input, frame.f_2c, frame.f_30);
  callee_00f46b_00265d68(frame.f_30);
  callee_00f46b_00265d68(frame.f_2c);
  return;
}
