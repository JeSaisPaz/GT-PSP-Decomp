/* GT PSP EBOOT 0x0027ba70 - leaf helper */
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

void *fn_str_module_0027ba70(void *source, u32 input)
{
  GenFrame_0027ba70 frame;
  void *data_ptr;
  s32 status;
  u32 outcome;
  u32 computed;
  void *frame_ptr;
  callee_002a75dc(&frame.f_34);
  callee_00299d14(&frame.f_38);
  if (frame.f_38 == 0)
  {
    callee_00257b7c(gen_str_004ad348);
  }
  data_ptr = callee_00297c30(frame.f_38);
  callee_002780f0(frame.f_30, data_ptr);
  callee_5725f3_002579ec(&frame.f_38);
  outcome = callee_8e4181_002a7a8c(&frame.f_34, gen_str_004ad4a8);
  callee_0027b8e8(&frame.f_3c, input, frame.f_30[0], gen_arru8_004ad4b4);
  computed = callee_002a7710(outcome, &frame.f_3c);
  callee_f35fd8_002a7a8c(computed, gen_arru8_004ad4b8);
  if ((GT_LOAD_P(u8, frame.f_3c) + (-0xc)) != gen_arru8_00570fd0)
  {
    status = callee_fd4175_0035c804(GT_LOAD_P(u8, frame.f_3c) + (-4), 0xffffffff);
    if (status < 1)
    {
      callee_0038142c(GT_LOAD_P(u8, frame.f_3c) + (-0xc), frame.f_3f);
    }
  }
  frame_ptr = callee_002a7540(&frame.f_34);
  callee_5728a8_00384f44(source, frame_ptr);
  callee_3403e7_002579ec(frame.f_30);
  if (((GT_LOAD_P(u8, frame.f_34) + (-0xc)) != gen_arru8_00570fd0) && ((status = callee_fd4175_0035c804(GT_LOAD_P(u8, frame.f_34) + (-4), 0xffffffff), status < 1)))
  {
    callee_0038142c(GT_LOAD_P(u8, frame.f_34) + (-0xc), &frame.f_40);
  }
  return source;
}
