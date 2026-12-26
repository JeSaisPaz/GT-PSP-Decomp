/* GT PSP EBOOT 0x0001d3bc - leaf helper */
#include "gen_front_00.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void fn_str_getgtbversion_0001d3bc(s32 *object)
{
  s32 state;
  s32 state2;
  s32 state3;
  s32 state4;
  s32 state5;
  state = *object;
  if (state == 0)
  {
    gen_callee_00257b7c(gen_str_004955f4);
  }
  gen_calleefix1_00382fb0(state, gen_str_004955fc, gen_func_0001d4cc);
  state2 = *object;
  if (state2 == 0)
  {
    gen_callee_00257b7c(gen_str_004955f4);
  }
  gen_calleefix1_00382fb0(state2, gen_str_0049560c, gen_func_0001d514);
  state3 = *object;
  if (state3 == 0)
  {
    gen_callee_00257b7c(gen_str_004955f4);
  }
  gen_callee_00382fb0(state3, gen_str_00495620, gt_u32_from_ptr((const void *)gen_func_0001d6c0));
  state4 = *object;
  if (state4 == 0)
  {
    gen_callee_00257b7c(gen_str_004955f4);
  }
  gen_calleefix1_00382fb0(state4, gen_str_00495638, gen_func_0001dc4c);
  state5 = *object;
  if (state5 == 0)
  {
    gen_callee_00257b7c(gen_str_004955f4);
  }
  gen_calleefix1_00382fb0(state5, gen_str_00495650, gen_func_0001d60c);
  return;
}
