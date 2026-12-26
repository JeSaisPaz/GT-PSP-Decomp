/* GT PSP EBOOT 0x000a00b0 - leaf helper */
#include "gen_front_08.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void gen_front_08_000a00b0(GenObj_front_08_arg0_cf4ad9 *value)
{
  GenFrame_000a00b0 frame;
  s32 state;
  u32 result;
  s32 state2;
  s32 state3;
  s32 state4;
  s32 state5;
  frame.f_20 = 0xffffffff;
  frame.f_30 = 0xffffffff;
  frame.f_2c = 0xffffffff;
  frame.f_28 = 0xffffffff;
  frame.f_24 = 0xffffffff;
  state = (u32) gen_callee_f2bb53_001405d8(value->f_18, 5);
  result = value->f_18;
  if (state == 1)
  {
    frame.f_30 = gen_callee_3442f7_001404f8(result, 5, 0, 0);
    result = value->f_18;
  }
  state2 = (u32) gen_callee_088fa6_001405d8(result, 6);
  result = value->f_18;
  if (state2 == 1)
  {
    frame.f_2c = gen_callee_3442f7_001404f8(result, 6, 0, 0);
    result = value->f_18;
  }
  state3 = (u32) gen_callee_088fa6_001405d8(result, 4);
  result = value->f_18;
  if (state3 == 1)
  {
    frame.f_28 = gen_callee_3442f7_001404f8(result, 4, 0, 0);
    result = value->f_18;
  }
  state4 = (u32) gen_callee_088fa6_001405d8(result, 1);
  result = value->f_18;
  if (state4 == 1)
  {
    frame.f_24 = gen_callee_3442f7_001404f8(result, 1, 0, 0);
    result = value->f_18;
  }
  state5 = (u32) gen_callee_088fa6_001405d8(result, 2);
  if (state5 == 1)
  {
    frame.f_20 = gen_callee_d4fd99_001404f8(value->f_18, 2, 0, 0);
  }
  gen_callee_d5b7f6_000a2628(((void *) value) + 8, &frame.f_30);
  return;
}
