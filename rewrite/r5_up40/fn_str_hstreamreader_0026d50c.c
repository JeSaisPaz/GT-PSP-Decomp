/* GT PSP EBOOT 0x0026d50c - leaf helper */
#include "r5_up40.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"
#pragma GCC diagnostic ignored "-Wunused-but-set-variable"
#pragma GCC diagnostic ignored "-Wunused-variable"
#pragma GCC diagnostic ignored "-Waddress-of-packed-member"
#pragma GCC diagnostic ignored "-Wcast-align"
#pragma GCC diagnostic ignored "-Wsign-compare"
#pragma GCC diagnostic ignored "-Wimplicit-fallthrough"

u32 fn_str_hstreamreader_0026d50c(u32 *source_object, void *object2)
{
  GenFrame_0026d50c frame;
  u32 outcome;
  callee_2b8834_0026cf28(&frame.f_20, object2);
  if (frame.f_20 == 0)
  {
    callee_00257b7c(gen_str_004aca14);
  }
  outcome = gen_callee_f0d405_fixbd7dfb_0026d07c(frame.f_20);
  callee_00281b1c(frame.f_1c, outcome);
  if (source_object != frame.f_1c)
  {
    callee_421647_00257ad8(source_object, frame.f_1c[0]);
  }
  callee_3403e7_002579ec(frame.f_1c);
  return callee_5725f3_002579ec(&frame.f_20);
}
