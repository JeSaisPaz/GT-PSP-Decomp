/* GT PSP EBOOT 0x0027b870 - leaf helper */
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

void *r5_up50_0027b870(void *source, u32 input, u32 target)
{
  GenFrame_0027b870 frame;
  callee_bb2c6c_00265654(frame.f_20, target);
  callee_0027b5fc(frame.f_1c, input, frame.f_20);
  callee_9f4c7e_00384f44(source, frame.f_1c[0] + 4);
  callee_18c4d0_00265d68(frame.f_1c);
  callee_00f46b_00265d68(frame.f_20);
  return source;
}
