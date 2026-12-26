/* GT PSP EBOOT 0x0027c468 - leaf helper */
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

void *fn_str_hmethodvalue_0027c468(void *source, GenObj_up50_arg1_6216ce *input)
{
  GenFrame_0027c468 frame;
  void *data_ptr;
  u32 outcome;
  s32 status;
  u32 computed;
  void *frame_ptr;
  s32 lock_status;
  callee_002a75dc(frame.f_2c);
  data_ptr = callee_8b64cd_002a7a8c(frame.f_2c, gen_str_004ad514);
  status = input->f_18;
  if (status == 0)
  {
    callee_00257b7c(gen_str_004ad524);
  }
  outcome = callee_00259454(status);
  computed = callee_7ddcb1_002a7a8c(data_ptr, outcome);
  callee_f35fd8_002a7a8c(computed, gen_arru8_004ad534);
  frame_ptr = callee_002a7540(frame.f_2c);
  callee_5728a8_00384f44(source, frame_ptr);
  if (((GT_LOAD_P(u8, frame.f_2c[0]) + (-0xc)) != gen_arru8_00570fd0) && ((lock_status = callee_fd4175_0035c804(GT_LOAD_P(u8, frame.f_2c[0]) + (-4), 0xffffffff), lock_status < 1)))
  {
    callee_0038142c(GT_LOAD_P(u8, frame.f_2c[0]) + (-0xc), frame.f_30);
  }
  return source;
}
