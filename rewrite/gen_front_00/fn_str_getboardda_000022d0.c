/* GT PSP EBOOT 0x000022d0 - leaf helper */
#include "gen_front_00.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void fn_str_getboardda_000022d0(s32 *object)
{
  s32 state;
  s32 state2;
  s32 state3;
  state = *object;
  if (state == 0)
  {
    gen_callee_00257b7c(gen_str_00493dcc);
  }
  gen_callee_00383108(state, gen_str_00493e24, gt_u32_from_ptr((const void *)gen_func_00002fa0));
  state2 = *object;
  if (state2 == 0)
  {
    gen_callee_00257b7c(gen_str_00493dcc);
  }
  gen_callee_00383108(state2, gen_str_00493e30, gt_u32_from_ptr((const void *)gen_func_0000314c));
  state3 = *object;
  if (state3 == 0)
  {
    gen_callee_00257b7c(gen_str_00493dcc);
  }
  gen_callee_00383108(state3, gen_str_00493e3c, gt_u32_from_ptr((const void *)gen_func_0000202c));
  return;
}
