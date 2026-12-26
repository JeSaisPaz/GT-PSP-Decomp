/* GT PSP EBOOT 0x0027131c - leaf helper */
#include "r5_up43.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"
#pragma GCC diagnostic ignored "-Wunused-but-set-variable"
#pragma GCC diagnostic ignored "-Wunused-variable"
#pragma GCC diagnostic ignored "-Waddress-of-packed-member"
#pragma GCC diagnostic ignored "-Wcast-align"
#pragma GCC diagnostic ignored "-Wsign-compare"
#pragma GCC diagnostic ignored "-Wimplicit-fallthrough"

void *fn_str_scriptattribute_0027131c(void *value, GenObj_up43_arg1_61a3c6 *value2)
{
  GenFrame_0027131c frame;
  void *handle;
  s32 state;
  u32 result;
  u32 result2;
  u32 result3;
  void *handle2;
  gen_callee_58b1fe_002a75dc(frame.f_1c);
  gen_callee_8e4181_002a7a8c(frame.f_1c, gen_str_004acd5c);
  handle = gen_callee_d1ba49_00259454(value2);
  result = gen_callee_8e4181_002a7a8c(frame.f_1c, handle);
  gen_callee_f35fd8_002a7a8c(result, gen_arru8_004acd70);
  result2 = gen_callee_8e4181_002a7a8c(frame.f_1c, gen_arru8_004acd74);
  result3 = gen_callee_297d69_002a7a8c(result2, GT_LOAD_P(GenObj_up43_GenObjNest_0027131c_1, value2->f_14)->f_4);
  gen_callee_f35fd8_002a7a8c(result3, gen_arru8_004acd78);
  handle2 = gen_callee_36b104_002a7540(frame.f_1c);
  gen_callee_5728a8_00384f44(value, handle2);
  if (((GT_LOAD_P(u8, frame.f_1c[0]) + (-0xc)) != gen_arru8_00570fd0) && ((state = gen_callee_fd4175_0035c804(GT_LOAD_P(u8, frame.f_1c[0]) + (-4), 0xffffffff), state < 1)))
  {
    gen_callee_dfb6e0_0038142c(GT_LOAD_P(u8, frame.f_1c[0]) + (-0xc), frame.f_20);
  }
  return value;
}
