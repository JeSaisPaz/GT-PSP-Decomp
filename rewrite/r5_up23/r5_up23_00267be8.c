/* GT PSP EBOOT 0x00267be8 - leaf helper */
#include "r5_up23.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"
#pragma GCC diagnostic ignored "-Wunused-but-set-variable"
#pragma GCC diagnostic ignored "-Wunused-variable"
#pragma GCC diagnostic ignored "-Waddress-of-packed-member"
#pragma GCC diagnostic ignored "-Wcast-align"
#pragma GCC diagnostic ignored "-Wsign-compare"

u32 r5_up23_00267be8(s32 *source_object, u32 source)
{
  GenFrame_00267be8 frame;
  u32 outcome;
  s32 status;
  s32 lock_status;
  status = *source_object;
  if (status == 0)
  {
    callee_00257b7c(gen_arru8_004ac5d8);
  }
  callee_d63559_00381eb8(&frame.f_2c, source, frame.f_2f);
  callee_002692d4(frame.f_28, &frame.f_2c);
  outcome = callee_0027e20c(status, frame.f_28);
  callee_002579ec(frame.f_28);
  if (((GT_LOAD_P(u8, frame.f_2c) + (-0xc)) != gen_arru8_00570fd0) && ((lock_status = callee_fd4175_0035c804(GT_LOAD_P(u8, frame.f_2c) + (-4), 0xffffffff), lock_status < 1)))
  {
    callee_0038142c(GT_LOAD_P(u8, frame.f_2c) + (-0xc), &frame.f_30);
  }
  return outcome;
}
