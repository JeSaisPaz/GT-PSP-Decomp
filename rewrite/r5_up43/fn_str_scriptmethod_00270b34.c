/* GT PSP EBOOT 0x00270b34 - leaf helper */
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

void *fn_str_scriptmethod_00270b34(void *value, GenObj_up43_arg1_11ceb2 *value2)
{
  GenFrame_00270b34 frame;
  void *handle;
  u32 result;
  GenObj_up43_00270b34_tmp3 *entry;
  u32 result2;
  u32 result3;
  u32 result4;
  void *handle2;
  u32 result5;
  s32 state;
  gen_callee_58b1fe_002a75dc(frame.f_2c);
  handle = gen_callee_8b64cd_002a7a8c(frame.f_2c, gen_str_004acc94);
  entry = GT_LOAD_P(GenObj_up43_00270b34_tmp3, value2->f_14);
  if (entry == 0)
  {
    gen_callee_c7890d_00257b7c(gen_str_004acca4);
  }
  entry = GT_LOAD_P(GenObj_up43_00270b34_tmp3, entry->f_14);
  if (entry == 0)
  {
    entry = 0;
  }
  else
    if (entry->f_4 == 0)
  {
    entry = 0;
  }
  result = gen_callee_643293_00277db0(entry);
  result2 = gen_callee_7ddcb1_002a7a8c(handle, result);
  result3 = gen_callee_f35fd8_002a7a8c(result2, gen_arru8_004accac);
  result5 = gen_callee_20bd39_00259454(value2);
  result4 = gen_callee_297d69_002a7a8c(result3, result5);
  gen_callee_f35fd8_002a7a8c(result4, gen_arru8_004accb0);
  handle2 = gen_callee_36b104_002a7540(frame.f_2c);
  gen_callee_5728a8_00384f44(value, handle2);
  if (((GT_LOAD_P(u8, frame.f_2c[0]) + (-0xc)) != gen_arru8_00570fd0) && ((state = gen_callee_fd4175_0035c804(GT_LOAD_P(u8, frame.f_2c[0]) + (-4), 0xffffffff), state < 1)))
  {
    gen_callee_dfb6e0_0038142c(GT_LOAD_P(u8, frame.f_2c[0]) + (-0xc), frame.f_30);
  }
  return value;
}
