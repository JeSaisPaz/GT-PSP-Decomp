/* GT PSP EBOOT 0x002c7d20 - leaf helper */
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

u32 r5_up109_002c7d20(void *source, void *input, u32 target)
{
  GenFrame_002c7d20 frame;
  s32 status;
  u32 outcome;
  s32 lock_status;
  s32 match_status;
  status = callee_0032d990(gen_arru8_00565170);
  if (((status == 0) && ((lock_status = callee_0032e7ac(gen_arru8_00565170, 2), lock_status == 0))) || ((match_status = callee_002c7910(source, frame.f_64), match_status == 0)))
  {
    outcome = 0;
  }
  else
  {
    frame.f_34 = 5;
    frame.f_68 = 0;
    frame.f_70 = 0;
    frame.f_6c = 0;
    if (input != 0)
    {
      callee_00378830(&frame.f_70, input, 8);
    }
    frame.f_68 = target;
    GT_STORE_P(frame.f_30 , (void *) (&frame.f_70));
    outcome = callee_002c7c78(source, frame.f_64);
  }
  return outcome;
}
