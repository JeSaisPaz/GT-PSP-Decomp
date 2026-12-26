/* GT PSP EBOOT 0x002b6d70 - leaf helper */
#include "r5_up94.h"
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
#pragma GCC diagnostic ignored "-Wstrict-aliasing"

void *r5_up94_002b6d70(void)
{
  void *frame_ptr;
  frame_ptr = 0;
  callee_003304e0(gen_arru8_004fba2c);
  if ((gen_data_004fba6c != 0) && ((frame_ptr = callee_003277d8(gen_arru8_004fba54, 0), frame_ptr != 0)))
  {
    callee_002b6848(frame_ptr);
  }
  callee_0033057c(gen_arru8_004fba2c);
  return frame_ptr;
}
