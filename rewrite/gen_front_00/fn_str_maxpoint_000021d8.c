/* GT PSP EBOOT 0x000021d8 - leaf helper */
#include "gen_front_00.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void fn_str_maxpoint_000021d8(s32 *object)
{
  GenFrame_000021d8 frame;
  s32 state;
  s32 state2;
  s32 state3;
  s32 state4;
  state = *object;
  if (state == 0)
  {
    gen_callee_00257b7c(gen_str_00493dcc);
  }
  gen_callee_00281b1c(frame.f_20, 100);
  gen_callee_00382e98(state, gen_str_00493df0, frame.f_20);
  gen_callee2_002579ec(frame.f_20);
  state2 = *object;
  if (state2 == 0)
  {
    gen_callee_00257b7c(gen_str_00493dcc);
  }
  gen_callee_00383108(state2, gen_str_00493dfc, gt_u32_from_ptr((const void *)gen_func_00002408));
  state3 = *object;
  if (state3 == 0)
  {
    gen_callee_00257b7c(gen_str_00493dcc);
  }
  gen_callee_00383108(state3, gen_str_00493e08, gt_u32_from_ptr((const void *)gen_func_00002558));
  state4 = *object;
  if (state4 == 0)
  {
    gen_callee_00257b7c(gen_str_00493dcc);
  }
  gen_callee_00383108(state4, gen_str_00493e10, gt_u32_from_ptr((const void *)gen_func_00002628));
  return;
}
