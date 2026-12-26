/* GT PSP EBOOT 0x0026d294 - leaf helper */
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

void fn_str_hstreamreader_0026d294(void *source, u32 input, s32 target, u32 payload)
{
  GenFrame_0026d294 frame;
  s32 *data_ptr;
  (void) input;
  if (target == 0)
  {
    data_ptr = (void *) frame.f_18;
    callee_271567_0026cf28(data_ptr, input);
    if (GT_LOAD_P(GenObj_up40_GenObjNest_0026d294_1, frame.f_18[0]) == 0)
    {
      callee_00257b7c(gen_str_004aca14);
    }
    if (source != (((void *) GT_LOAD_P(GenObj_up40_GenObjNest_0026d294_1, frame.f_18[0])) + 0x14))
    {
      callee_10fe37_00257ad8(source, GT_LOAD_P(GenObj_up40_GenObjNest_0026d294_1, frame.f_18[0])->f_14);
    }
  }
  else
  {
    if (target != 1)
    {
      return;
    }
    data_ptr = (void *) (&frame.f_1c);
    callee_271567_0026cf28(data_ptr, input);
    if (GT_LOAD_P(u8, frame.f_1c) == 0)
    {
      callee_00257b7c(gen_str_004aca14);
    }
    callee_0026de70(&frame.f_20, payload);
    if (((void *) (GT_LOAD_P(u8, frame.f_1c) + 0x14)) != (&frame.f_20))
    {
      callee_a4acde_00257ad8(GT_LOAD_P(u8, frame.f_1c) + 0x14, frame.f_20);
    }
    callee_3403e7_002579ec(&frame.f_20);
  }
  callee_5725f3_002579ec(data_ptr);
  return;
}
