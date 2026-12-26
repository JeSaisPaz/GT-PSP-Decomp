/* GT PSP EBOOT 0x002c8070 - leaf helper */
#include "r5_up109.h"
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

u32 r5_up109_002c8070(void *source)
{
  GenFrame_002c8070 frame;
  s32 status;
  u32 outcome;
  s32 lock_status;
  s32 match_status;
  status = callee_0032d9a4(gen_arru8_00565170);
  if (((status == 0) && ((lock_status = callee_0032e7ac(gen_arru8_00565170, 1), lock_status == 0))) || ((match_status = callee_002c7910(source, frame.f_60), match_status == 0)))
  {
    outcome = 0;
  }
  else
  {
    frame.f_30 = 0;
    outcome = callee_002c7c78(source, frame.f_60);
  }
  return outcome;
}
