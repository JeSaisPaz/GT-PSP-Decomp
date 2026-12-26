/* GT PSP EBOOT 0x0027bbe8 - leaf helper */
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

u32 r5_up50_0027bbe8(u32 *source_object, void *object2)
{
  GenFrame_0027bbe8 frame;
  s32 status;
  callee_002783a4(&frame.f_2c, object2);
  if (frame.f_2c == 0)
  {
    callee_00257b7c(gen_str_004ad360);
  }
  callee_0027b8e8(&frame.f_28, frame.f_2c, 0, gen_arru8_004ad4b4);
  callee_002692d4(&frame.f_24, &frame.f_28);
  if (source_object != (&frame.f_24))
  {
    callee_a4acde_00257ad8(source_object, frame.f_24);
  }
  callee_3403e7_002579ec(&frame.f_24);
  if (((GT_LOAD_P(u8, frame.f_28) + (-0xc)) != gen_arru8_00570fd0) && ((status = callee_fd4175_0035c804(GT_LOAD_P(u8, frame.f_28) + (-4), 0xffffffff), status < 1)))
  {
    callee_0038142c(GT_LOAD_P(u8, frame.f_28) + (-0xc), frame.f_30);
  }
  return callee_5725f3_002579ec(&frame.f_2c);
}
