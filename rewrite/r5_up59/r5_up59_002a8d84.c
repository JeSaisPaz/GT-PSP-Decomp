/* GT PSP EBOOT 0x002a8d84 - leaf helper */
#include "r5_up59.h"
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

u32 r5_up59_002a8d84(s32 source, GenObj_up59_arg1_f7d7de *input)
{
  GenFrame_002a8d84 frame;
  s32 status;
  callee_003304e0(source + 0x84);
  callee_5c9747_00384f44(&frame.f_2c, &input->f_4);
  frame.f_28 = callee_8de929_00325e88(0, GT_LOAD_P(u8, input->f_4), *((u32 *) ((void *) (((u8 *) GT_LOAD_P(u8, input->f_4)) + (-0xc)))));
  callee_00430904(source + 0x68, &frame.f_2c);
  if (((GT_LOAD_P(u8, frame.f_2c) + (-0xc)) != gen_arru8_00570fd0) && ((status = callee_fd4175_0035c804(GT_LOAD_P(u8, frame.f_2c) + (-4), 0xffffffff), status < 1)))
  {
    callee_0038142c(GT_LOAD_P(u8, frame.f_2c) + (-0xc), frame.f_30);
  }
  return callee_0033057c(source + 0x84);
}
