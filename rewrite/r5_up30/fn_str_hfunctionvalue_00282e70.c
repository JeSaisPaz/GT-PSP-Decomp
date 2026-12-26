/* GT PSP EBOOT 0x00282e70 - leaf helper */
#include "r5_up30.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"
#pragma GCC diagnostic ignored "-Wunused-but-set-variable"
#pragma GCC diagnostic ignored "-Wunused-variable"
#pragma GCC diagnostic ignored "-Waddress-of-packed-member"
#pragma GCC diagnostic ignored "-Wcast-align"
#pragma GCC diagnostic ignored "-Wsign-compare"
#pragma GCC diagnostic ignored "-Wimplicit-fallthrough"

void *fn_str_hfunctionvalue_00282e70(void *value, GenObj_up30_arg1_5c4f79 *value2)
{
  GenFrame_00282e70 frame;
  void *handle;
  u32 result;
  s32 state;
  u32 result2;
  void *handle2;
  s32 state2;
  gen_callee_58b1fe_002a75dc(frame.f_2c);
  handle = gen_callee_8b64cd_002a7a8c(frame.f_2c, gen_str_004ad8f8);
  state = value2->f_14;
  if (state == 0)
  {
    gen_callee_c7890d_00257b7c(gen_str_004ad90c);
  }
  result = gen_callee_73ff41_00259454(state);
  result2 = gen_callee_7ddcb1_002a7a8c(handle, result);
  gen_callee_f35fd8_002a7a8c(result2, gen_arru8_004ad91c);
  handle2 = gen_callee_36b104_002a7540(frame.f_2c);
  gen_callee_5728a8_00384f44(value, handle2);
  if (((GT_LOAD_P(u8, frame.f_2c[0]) + (-0xc)) != gen_arru8_00570fd0) && ((state2 = gen_callee_fd4175_0035c804(GT_LOAD_P(u8, frame.f_2c[0]) + (-4), 0xffffffff), state2 < 1)))
  {
    gen_callee_dfb6e0_0038142c(GT_LOAD_P(u8, frame.f_2c[0]) + (-0xc), frame.f_30);
  }
  return value;
}
