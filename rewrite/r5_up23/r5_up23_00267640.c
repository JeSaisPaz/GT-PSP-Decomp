/* GT PSP EBOOT 0x00267640 - leaf helper */
#include "r5_up23.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"
#pragma GCC diagnostic ignored "-Wunused-but-set-variable"
#pragma GCC diagnostic ignored "-Wunused-variable"
#pragma GCC diagnostic ignored "-Waddress-of-packed-member"
#pragma GCC diagnostic ignored "-Wcast-align"
#pragma GCC diagnostic ignored "-Wsign-compare"

void r5_up23_00267640(u32 *source_object)
{
  GenFrame_00267640 frame;
  s32 status;
  callee_fedb89_00381eb8(&frame.f_1c, gen_arru8_0048adc4, frame.f_1f);
  callee_002675e0(frame.f_18, &frame.f_1c);
  if (source_object != frame.f_18)
  {
    callee_421647_00257ad8(source_object, frame.f_18[0]);
  }
  callee_002579ec(frame.f_18);
  if (((GT_LOAD_P(u8, frame.f_1c) + (-0xc)) != gen_arru8_00570fd0) && ((status = callee_fd4175_0035c804(GT_LOAD_P(u8, frame.f_1c) + (-4), 0xffffffff), status < 1)))
  {
    callee_0038142c(GT_LOAD_P(u8, frame.f_1c) + (-0xc), &frame.f_20);
  }
  return;
}
