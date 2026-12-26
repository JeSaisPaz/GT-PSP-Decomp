/* GT PSP EBOOT 0x00298c80 - leaf helper */
#include "r5_up83.h"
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

u32 r5_up83_00298c80(s32 source, void *input)
{
  GenFrame_00298c80 frame;
  s32 status;
  callee_763173_003304e0(source + 0x4c);
  callee_002a05f8(&frame.f_2c);
  callee_69e108_002a11e0(frame.f_28, &frame.f_2c, input);
  callee_e45145_003815e0(source + 0x48, frame.f_28);
  if ((GT_LOAD_P(u8, frame.f_28[0]) + (-0xc)) != gen_arru8_00570fd0)
  {
    status = callee_fd4175_0035c804(GT_LOAD_P(u8, frame.f_28[0]) + (-4), 0xffffffff);
    if (status < 1)
    {
      callee_0038142c(GT_LOAD_P(u8, frame.f_28[0]) + (-0xc), frame.f_2f);
    }
  }
  if (((GT_LOAD_P(u8, frame.f_2c) + (-0xc)) != gen_arru8_00570fd0) && ((status = callee_fd4175_0035c804(GT_LOAD_P(u8, frame.f_2c) + (-4), 0xffffffff), status < 1)))
  {
    callee_0038142c(GT_LOAD_P(u8, frame.f_2c) + (-0xc), &frame.f_30);
  }
  return callee_811320_0033057c(source + 0x4c);
}
